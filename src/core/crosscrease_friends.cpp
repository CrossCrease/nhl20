// SPDX-FileCopyrightText: Copyright 2026 CrossCrease
// SPDX-License-Identifier: GPL-2.0-or-later

#include "core/crosscrease_friends.h"

#include <array>
#include <charconv>
#include <chrono>
#include <cstdlib>
#include <optional>
#include <thread>
#include "core/net/direct_path.h"
#include "core/net/relay_policy.h"
#include <condition_variable>
#include <map>
#include <mutex>

#include <crosscrease/friends_panel.h>
#include <nlohmann/json.hpp>

#include "common/logging/log.h"
#include "core/libraries/np/np_handler/np_handler.h"
#include "input/input_handler.h"
#include "input/input_mouse.h"

namespace CrossCreaseFriends {
namespace {

using Json = nlohmann::json;
using Reply = CrossCrease::FriendsPanel::Reply;

constexpr auto REPLY_TIMEOUT = std::chrono::seconds(10);

std::mutex g_mutex;
std::condition_variable g_replied;
std::map<u64, Reply> g_replies; // packet id -> reply, until its request picks it up

// One request through the NHL 20 server; waits for its reply (the panel's own thread).
Reply Post(const Json& request, std::chrono::milliseconds timeout = REPLY_TIMEOUT) {
    const u64 id =
        Libraries::Np::NpHandler::GetInstance().SubmitCrossCreaseFriends(request.dump());
    if (id == 0) {
        return {0, Json::object()}; // not signed in to the NHL 20 server (yet)
    }
    std::unique_lock lock(g_mutex);
    if (!g_replied.wait_for(lock, timeout, [id] { return g_replies.contains(id); })) {
        return {0, Json::object()};
    }
    Reply reply = std::move(g_replies[id]);
    g_replies.erase(id);
    return reply;
}

Input::MouseMode g_mouse_mode_before = Input::MouseMode::Off;

// The panel has the mouse and keyboard while it is open: the game must not keep keys held when it
// opened, and mouse-to-stick style input pauses until it closes.
void CaptureChanged(bool open) {
    if (open) {
        Input::ReleaseKeyboardAndMouse();
        g_mouse_mode_before = Input::GetMouseMode();
        if (g_mouse_mode_before != Input::MouseMode::Off) {
            Input::ToggleMouseModeTo(g_mouse_mode_before); // toggling the active mode turns it off
        }
    } else if (g_mouse_mode_before != Input::MouseMode::Off) {
        if (Input::GetMouseMode() == Input::MouseMode::Off) {
            Input::ToggleMouseModeTo(g_mouse_mode_before);
        }
        g_mouse_mode_before = Input::MouseMode::Off;
    }
}

} // namespace

std::string DiscordActivity(bool names) {
    auto reply = Post({{"op", "discord_activity"}, {"names", names}}, std::chrono::seconds(2));
    return reply.status == 200 ? reply.body.dump() : std::string{};
}

static int MeasureRelay(u32 ip) {
    namespace Host = Core::Net::Host;
    using namespace std::chrono;
    Host::Error error{};
    const auto socket = Host::CreateSocket(AF_INET, SOCK_DGRAM, IPPROTO_UDP, &error);
    if (socket == Host::InvalidSocket) {
        return 0;
    }
    sockaddr_in endpoint{};
    endpoint.sin_family = AF_INET;
    const bool isolated = std::getenv("CROSSCREASE_NHL20_ISOLATED_PROBE") != nullptr;
    endpoint.sin_port = htons(isolated ? 18321 : 32321);
    endpoint.sin_addr.s_addr = htonl(ip);
    Host::WakeHandle wake;
    int result = 0;
    if (wake.Valid() && Host::Connect(socket, reinterpret_cast<sockaddr*>(&endpoint),
                                      sizeof(endpoint)) == Host::Error::Ok) {
        const auto start = Host::Clock::now();
        const std::array<u64, 2> packet{0x30324343, static_cast<u64>(start.time_since_epoch().count())};
        std::array<u64, 2> response{};
        if (Host::SendTo(socket, packet.data(), sizeof(packet), 0, nullptr, 0).error == Host::Error::Ok &&
            Host::WaitOne(socket, Host::Readable, wake, start + milliseconds(600)) == Host::WaitResult::Ready &&
            Host::RecvFrom(socket, response.data(), sizeof(response), 0, nullptr, nullptr).value ==
                sizeof(response) && response == packet) {
            result = 1 + static_cast<int>(duration_cast<milliseconds>(Host::Clock::now() - start).count());
        }
    }
    Host::CloseSocket(socket);
    return result;
}

static void MeasureRoutes() {
    using namespace Core::Net::Relay;
    using namespace std::chrono_literals;
    for (;;) {
        auto reply = Post({{"op", "relay_sites"}}, 3s);
        if (reply.status != 200 || !reply.body["eu"].is_number_unsigned() ||
            !reply.body["na"].is_number_unsigned()) {
            std::this_thread::sleep_for(2s);
            continue;
        }
        const u32 eu = reply.body["eu"].get<u32>();
        const u32 na = reply.body["na"].get<u32>();
        primary.store(eu);
        regional.store(na);
        Json samples = {{"op", "relay_samples"}, {"eu", Json::array()}, {"na", Json::array()}};
        samples["direct"] = 1; // this runtime can measure the direct path (direct_path.h)
        for (int i = 0; i < 5; ++i) {
            samples["eu"].push_back(MeasureRelay(eu));
            if (na) {
                samples["na"].push_back(MeasureRelay(na));
            }
            std::this_thread::sleep_for(100ms);
        }
        Post(samples, 3s);
        std::this_thread::sleep_for(30s);
    }
}

template <size_t N>
static bool ReadHex(const Json& value, std::array<u8, N>& out) {
    if (!value.is_string() || value.get_ref<const std::string&>().size() != 2 * N) {
        return false;
    }
    const auto& text = value.get_ref<const std::string&>();
    for (size_t i = 0; i < N; ++i) {
        const char* end = text.data() + 2 * i + 2;
        if (std::from_chars(end - 2, end, out[i], 16).ptr != end) {
            return false;
        }
    }
    return true;
}

// The server's answers for the direct path. Anything unexpected means: stay on the relay.
static Core::Net::Direct::Server DirectServer() {
    using namespace Core::Net;
    using namespace std::chrono_literals;
    Direct::Server server;
    server.start = []() -> std::optional<Direct::Offer> {
        const auto reply = Post({{"op", "direct_start"}}, 5s);
        const Json& b = reply.body;
        Direct::Offer offer;
        const auto number = [&](const char* name, u64 most) -> std::optional<u64> {
            const auto it = b.find(name);
            if (it == b.end() || !it->is_number_unsigned() || it->get<u64>() > most) {
                return std::nullopt;
            }
            return it->get<u64>();
        };
        const auto slot = number("slot", 1);
        const auto port = number("port", 65535);
        const auto samples = number("samples", 100);
        if (reply.status != 200 || !slot || !port || !samples ||
            !ReadHex(b.value("id", Json{}), offer.id) ||
            !ReadHex(b.value("key", Json{}), offer.key)) {
            return std::nullopt;
        }
        offer.slot = static_cast<u8>(*slot);
        offer.probe = {Relay::primary.load(), static_cast<u16>(*port)};
        offer.samples = static_cast<size_t>(*samples);
        return offer;
    };
    server.peer = []() -> std::optional<Direct::Endpoint> {
        const auto reply = Post({{"op", "direct_peer"}}, 5s);
        if (reply.status != 200) {
            return std::nullopt;
        }
        const auto ip = reply.body.find("ip");
        const auto port = reply.body.find("port");
        if (ip == reply.body.end() || port == reply.body.end()) {
            return Direct::Endpoint{}; // the other player is not ready yet
        }
        if (!ip->is_number_unsigned() || !port->is_number_unsigned() || ip->get<u64>() == 0 ||
            ip->get<u64>() > 0xffffffff || port->get<u64>() < 1024 || port->get<u64>() > 65535) {
            return std::nullopt;
        }
        return Direct::Endpoint{ip->get<u32>(), port->get<u16>()};
    };
    server.report = [](const std::vector<int>& ms) {
        for (int i = 0; i < 2; ++i) {
            const auto reply = Post({{"op", "direct_report"}, {"samples", ms}}, 5s);
            if (reply.status != 200) {
                return false;
            }
            if (const auto route = reply.body.find("route"); route != reply.body.end()) {
                return *route == "direct";
            }
        }
        return false;
    };
    server.lost = [] { Post({{"op", "direct_lost"}}, 5s); };
    // A warning: the default log filter shows nothing below it, and support needs these lines.
    server.log = [](const std::string& line) { LOG_WARNING(Lib_Net, "{}", line); };
    return server;
}

void Start() {
    if (Core::Net::Relay::Enabled()) {
        std::thread(MeasureRoutes).detach();
        // Lives as long as the program: the game's sockets use it.
        Core::Net::Direct::g_path = new Core::Net::Direct::Path(DirectServer());
    }
    CrossCrease::FriendsPanel::Host host;
    host.game = "nhl20";
    host.modes = {{"casual", "Casual"}, {"competitive", "Competitive"}, {"unranked", "Unranked"}};
    host.post = [](const Json& request) { return Post(request); };
    host.capture_changed = CaptureChanged;
    host.log = [](const std::string& line) { LOG_INFO(Lib_NpManager, "{}", line); };
    CrossCrease::FriendsPanel::Start(std::move(host));
}

void OnReply(u64 pkt_id, u8 error, const std::vector<u8>& body) {
    // The server answers {"status": <HTTP-like status>, "value": <reply>} (the shadNet client
    // already took off the error byte in front).
    Reply reply{0, Json::object()};
    if (error == 0 && !body.empty()) {
        const Json value = Json::parse(body.begin(), body.end(), nullptr, false);
        if (value.is_object() && value.contains("status") && value["status"].is_number_integer()) {
            reply.status = value["status"].get<int>();
            if (value.contains("value") && value["value"].is_object()) {
                reply.body = value["value"];
            }
        }
    }
    {
        std::lock_guard lock(g_mutex);
        if (g_replies.size() > 64) {
            g_replies.clear(); // replies whose requests timed out
        }
        g_replies[pkt_id] = std::move(reply);
    }
    g_replied.notify_all();
}

} // namespace CrossCreaseFriends
