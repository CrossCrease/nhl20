// SPDX-FileCopyrightText: Copyright 2025-2026 shadPS4 Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#include <chrono>
#include <condition_variable>
#include <cstdlib>
#include <iostream>
#include <mutex>
#include <stop_token>
#include <string>
#include <thread>
#include <fmt/chrono.h>
#include <fmt/std.h>
#include <spdlog/sinks/async_sink.h>
#include <spdlog/sinks/dup_filter_sink.h>

#include <spdlog/details/fmt_helper.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#ifdef _WIN32
#include <spdlog/sinks/msvc_sink.h>
#include <spdlog/sinks/wincolor_sink.h>
using spdlog_stdout = spdlog::sinks::sink;
#else
using spdlog_stdout = spdlog::sinks::stdout_color_sink_mt;
#endif

#include <spdlog/spdlog.h>

#ifdef _WIN32
#include <Windows.h>
#endif

#include "common/assert.h"
#include "common/logging/log.h"
#include "common/logging/log_file_sink.h"
#include "common/path_util.h"
#include "common/runtime_diagnostics.h"
#include "common/scm_rev.h"
#include "common/thread.h"
#include "common/types.h"
#include "core/emulator_settings.h"

namespace Common::Log {

static std::shared_ptr<spdlog_stdout> g_console_sink;
static std::shared_ptr<LogFileSink> g_shad_file_sink;
static std::array<std::unique_ptr<spdlog::logger>, NUM_LOG_CLASSES> ALL_LOGGERS{};

std::array<Level, NUM_LOG_CLASSES> g_class_levels{};

// Writes the log file out once a second. Nothing else flushes it by default, so without this a
// hang, or a game closed from Windows' "not responding" prompt, loses the last few kilobytes of
// the log: exactly the lines that would show where the game stopped.
static std::jthread g_flush_thread;

static void FlushThread(std::stop_token stop) {
    Common::SetCurrentThreadName("shadPS4:LogFlush");
    std::mutex mutex;
    std::condition_variable_any cv;
    std::unique_lock lock{mutex};
    unsigned seconds = 0;
    while (!stop.stop_requested()) {
        cv.wait_for(lock, stop, std::chrono::seconds(1), [] { return false; });
        if (++seconds % 10 == 0 && !stop.stop_requested()) {
            g_shad_file_sink->WriteDiagnostic(RuntimeSnapshot(false), false);
        }
        Flush();
    }
}

static spdlog::level ToSpdlog(Level l) {
    return static_cast<spdlog::level>(l);
}

static Level FromSpdlog(spdlog::level l) {
    return static_cast<Level>(l);
}

[[nodiscard]] static constexpr std::string_view NameOf(spdlog::level lvl) noexcept {
    static constexpr std::array level_string_views{"Trace", "Debug",    "Info", "Warning",
                                                   "Error", "Critical", "Off"};
    return level_string_views[level_to_number(lvl)];
}

static std::string_view RedactPaths(std::string_view message, std::string& clean) {
    constexpr std::string_view boundaries = " \t\r\n\"'=([{<,:;";
    size_t start = 0;
    for (size_t i = message.find_first_of("/\\"); i != message.npos;
         i = message.find_first_of("/\\", i + 1)) {
        const auto tail = message.substr(i);
        const auto prefix = message.substr(0, i);
        if (tail.starts_with("//") && (prefix.ends_with("http:") || prefix.ends_with("https:"))) {
            continue;
        }
        const bool drive = i >= 2 && message[i - 1] == ':' &&
                           ((message[i - 2] >= 'A' && message[i - 2] <= 'Z') ||
                            (message[i - 2] >= 'a' && message[i - 2] <= 'z'));
        const bool network = tail.starts_with("\\\\") || tail.starts_with("//");
        const bool rooted = i == 0 || boundaries.contains(message[i - 1]) ||
                            tail.starts_with("/home/") || tail.starts_with("/Users/") ||
                            tail.starts_with("\\Users\\");
        if (!drive && !network && !rooted) {
            continue;
        }
        if (!network && !drive &&
            (tail.starts_with("/app0/") || tail.starts_with("/dev/") ||
             tail.starts_with("/sce_sys/") || tail.starts_with("/system/") ||
             tail.size() == 1 || tail[1] == ' ')) {
            continue;
        }
        // Unquoted paths can contain spaces. Resume at the next line.
        const size_t path = drive ? i - 2 : i;
        clean.append(message.substr(start, path - start));
        clean += "<path>";
        i = message.find_first_of("\r\n", i);
        if (i == message.npos) {
            return clean;
        }
        start = i;
    }
    if (start == 0) {
        return message;
    }
    clean.append(message.substr(start));
    return clean;
}

static std::recursive_mutex context_mutex;
static std::string game_context = "stage=startup";
static std::string cpu_context;
static std::string device_context;
static bool guest_started = false;
static const auto started = std::chrono::steady_clock::now();

std::string RuntimeSnapshot(bool crash) {
    using namespace std::chrono;
    const auto now = floor<seconds>(system_clock::now());
    const auto elapsed = duration_cast<seconds>(steady_clock::now() - started).count();
    const auto& c = runtime_counters;
    std::string context = "context=busy";
    // A fault can interrupt the thread that was publishing these fields.
    if (std::unique_lock lock{context_mutex, std::try_to_lock}; lock) {
        context = guest_started ? "stage=guest " + game_context : game_context;
        if (!crash) {
            context += cpu_context;
            context += device_context;
        }
    }
    return fmt::format(
        "Runtime: {:%Y-%m-%dT%H:%M:%SZ} uptime_s={} nhl20={} {} "
        "gc_ticks={} gpu_bytes={} budget_bytes={} pressure_at={} pressure_ticks={} downloads={} "
        "save_mounts={} save_unmounts={}",
        now, elapsed, g_scm_desc, context, c.ticks.load(), c.texture_bytes.load(), c.budget.load(),
        c.pressure_threshold.load(), c.pressure_ticks.load(), c.downloads.load(), c.mounts.load(),
        c.unmounts.load());
}

void RecordGame(std::string_view id, std::string_view version) {
    const auto valid = [](std::string_view value) {
        return !value.empty() && value.size() <= 16 &&
               value.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.") == value.npos;
    };
    {
        std::lock_guard lock{context_mutex};
        game_context =
            fmt::format("title={} app={} readbacks={} vblank={} window={}x{}",
                        valid(id) ? id : "unknown", valid(version) ? version : "unknown",
                        EmulatorSettings.GetReadbacksMode(), EmulatorSettings.GetVblankFrequency(),
                        EmulatorSettings.GetWindowWidth(), EmulatorSettings.GetWindowHeight());
    }
    g_shad_file_sink->WriteDiagnostic(RuntimeSnapshot(false), true);
}

void RecordDevice(std::string_view model, std::string_view driver, std::string_view api) {
    const auto text = fmt::format(" selected_gpu={} driver={} vulkan={}", model, driver, api);
    std::string clean;
    {
        std::lock_guard lock{context_mutex};
        device_context = RedactPaths(text, clean);
    }
    g_shad_file_sink->WriteDiagnostic(RuntimeSnapshot(false), true);
}

void RecordGuestStart() {
    {
        std::lock_guard lock{context_mutex};
        guest_started = true;
    }
    g_shad_file_sink->WriteDiagnostic(RuntimeSnapshot(false), true);
}

void VLog(Class log_class, Level level, const char* file, int line, const char* func,
          fmt::string_view format, fmt::format_args args) {
    const auto& logger = ALL_LOGGERS[static_cast<size_t>(log_class)];
    if (!logger) {
        return;
    }
    fmt::memory_buffer msg;
    fmt::vformat_to(fmt::appender(msg), format, args);
    std::string clean;
    const std::string_view fn = std::string_view(func) == "operator()" ? "lambda" : func;
    logger->log(ToSpdlog(level), "[{}] <{}> ({}) {}:{} {}: {}", NameOf(log_class),
                NameOf(ToSpdlog(level)), Common::GetCurrentThreadName(),
                spdlog::source_loc::basename(file), line, fn,
                RedactPaths({msg.data(), msg.size()}, clean));
}

template <typename T>
static auto UpdateColorLevels(T sink) {
#ifdef _WIN32
    using LogColor = std::uint16_t;

    const auto Grey = FOREGROUND_INTENSITY;
    const auto Cyan = FOREGROUND_GREEN | FOREGROUND_BLUE;
    const auto Bright_gray = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    const auto Bright_yellow = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    const auto Bright_red = FOREGROUND_RED | FOREGROUND_INTENSITY;
    const auto Bright_magenta = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
#else
    using LogColor = std::string_view;

#define ESC "\x1b"
    const auto Grey = ESC "[1;30m";
    const auto Cyan = ESC "[0;36m";
    const auto Bright_gray = ESC "[0;37m";
    const auto Bright_yellow = ESC "[1;33m";
    const auto Bright_red = ESC "[1;31m";
    const auto Bright_magenta = ESC "[1;35m";
#undef ESC
#endif

    const std::unordered_map<spdlog::level, LogColor> colors{
        {spdlog::level::trace, Grey},       {spdlog::level::debug, Cyan},
        {spdlog::level::info, Bright_gray}, {spdlog::level::warn, Bright_yellow},
        {spdlog::level::err, Bright_red},   {spdlog::level::critical, Bright_magenta}};

    for (const auto& [level, color] : colors) {
        sink->set_color(level, color);
    }

    return sink;
}

void Setup(std::string_view filename, std::string_view header) {
    static std::once_flag already_registered;

    std::call_once(already_registered, []() {
        std::atexit(Shutdown);
        std::at_quick_exit(Flush);
    });

    for (u32 i = 0; i < ALL_LOGGERS.size(); ++i) {
        const auto log_class = static_cast<Class>(i);
        auto& logger = ALL_LOGGERS[i];
        logger = std::make_unique<spdlog::logger>(std::string(NameOf(log_class)));
        logger->set_level(spdlog::level::trace);
    }

    // Setup console

#ifdef _WIN32
    if (EmulatorSettings.GetLogType() == "wincolor") {
        g_console_sink = std::make_shared<spdlog::sinks::wincolor_stdout_sink_mt>();
    } else {
        g_console_sink = std::make_shared<spdlog::sinks::msvc_sink_mt>();
    }

#else
    g_console_sink = UpdateColorLevels(std::make_shared<spdlog_stdout>(spdlog::color_mode::always));
#endif

    g_console_sink->set_pattern("%^%v%$");

    // A report may contain only the tail of an appended log and an older hardware header.
    if (header.starts_with("CPU: ")) {
        const auto line = header.substr(0, header.find_first_of("\r\n"));
        const auto cpu = line.substr(5);
        cpu_context = fmt::format(" cpu={}", cpu.substr(0, cpu.find_last_not_of(" \t") + 1));
    }

    g_shad_file_sink = std::make_shared<LogFileSink>(
        (GetUserPath(Common::FS::PathType::LogDir) / filename).string(), header);
    g_shad_file_sink->set_pattern("%^%v%$");

    g_shad_file_sink->WriteDiagnostic(RuntimeSnapshot(false), true);
    UpdateSinks();

    if (!g_flush_thread.joinable()) {
        g_flush_thread = std::jthread(FlushThread);
    }
}

void Switch(bool append_log) {
    UpdateSinks();
    UpdateLogLevels(EmulatorSettings.GetLogFilter());
    UpdateLogFlushLevel(EmulatorSettings.GetLogFlushLevel());

    g_shad_file_sink->OpenSession(EmulatorSettings.GetLogSizeLimit(),
                                  append_log || EmulatorSettings.IsLogAppend());
}

void Shutdown() {
    if (g_flush_thread.joinable()) {
        g_flush_thread.request_stop();
        g_flush_thread.join();
    }

    for (auto& logger : ALL_LOGGERS) {
        logger.reset();
    }

    g_shad_file_sink.reset();
    g_console_sink.reset();
}

void Flush() {
    if (g_shad_file_sink != nullptr) {
        g_shad_file_sink->flush();
    }

    if (g_console_sink != nullptr) {
        g_console_sink->flush();
    }
}

void UpdateSinks() {
    std::initializer_list<spdlog::sink_ptr> sinks{g_console_sink, g_shad_file_sink};

    std::initializer_list<spdlog::sink_ptr> async_sink{std::make_shared<spdlog::sinks::async_sink>(
        spdlog::sinks::async_sink::config{.sinks = sinks})};

    std::initializer_list<spdlog::sink_ptr> dup_filter{
        std::make_shared<spdlog::sinks::dup_filter_sink_mt>(
            std::chrono::milliseconds(EmulatorSettings.GetLogMaxSkipDuration()),
            EmulatorSettings.IsLogSync() ? sinks : async_sink)};

    for (auto& logger : ALL_LOGGERS) {
        logger->sinks() = EmulatorSettings.IsLogSkipDuplicate()
                              ? dup_filter
                              : (EmulatorSettings.IsLogSync() ? sinks : async_sink);
    }
}

void UpdateLogLevels(std::string_view log_filter) {
    spdlog::level default_log_level = spdlog::level::info;
    std::unordered_map<std::string, spdlog::level> log_level_per_class;

    if (EmulatorSettings.IsLogEnable()) {
        for (const auto class_level : std::views::split(log_filter, ' ')) {
            const auto class_level_pair =
                std::views::split(class_level, ':') | std::ranges::to<std::vector<std::string>>();

            if (class_level_pair.size() != 2) {
                LOG_ERROR(Config, "bad log filter provided");
                continue;
            }

            if (class_level_pair.front()[0] == '*') {
                default_log_level = spdlog::level_from_str(class_level_pair.back() |
                                                           std::ranges::to<std::string>());
            } else {
                log_level_per_class[class_level_pair.front() | std::ranges::to<std::string>()] =
                    spdlog::level_from_str(class_level_pair.back() |
                                           std::ranges::to<std::string>());
            }
        }
    }

    for (u32 i = 0; i < ALL_LOGGERS.size(); ++i) {
        const auto log_class = static_cast<Class>(i);
        auto& logger = ALL_LOGGERS[i];
        if (EmulatorSettings.IsLogEnable()) {
            const auto level_it = log_level_per_class.find(std::string(NameOf(log_class)));
            const auto log_level =
                level_it != log_level_per_class.end() ? level_it->second : default_log_level;
            logger->set_level(log_level);
            g_class_levels[i] = FromSpdlog(log_level);
        } else {
            logger->set_level(spdlog::level::off);
            g_class_levels[i] = Level::Off;
        }
    }
}

void UpdateLogFlushLevel(std::string_view log_flush_level) {
    if (!log_flush_level.empty()) {
        for (auto& logger : ALL_LOGGERS) {
            logger->flush_on(spdlog::level_from_str(log_flush_level.data()));
        }
    }
}

} // namespace Common::Log
