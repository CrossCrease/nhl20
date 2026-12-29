// SPDX-FileCopyrightText: Copyright 2026 CrossCrease
// SPDX-License-Identifier: GPL-2.0-or-later

#include "core/crosscrease_live.h"
#include "core/desync.h"

#include <algorithm>
#include <bit>
#include <xxhash.h>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include <nlohmann/json.hpp>

#include "common/logging/log.h"
#include "core/libraries/np/np_handler/np_handler.h"
#include "core/nhl20_version.h"

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <sys/uio.h>
#include <unistd.h>
#endif

namespace CrossCreaseLive {
namespace {

using Clock = std::chrono::steady_clock;
using Json = nlohmann::json;

// Static data of one NHL 20 executable, as offsets from its load base (ELF vaddr). 1.00 was found
// on a running game; the later versions through the code that uses each value, then checked on a
// running game (research notes: documents/live-rink.md).
struct Layout {
    const char* version;
    u64 check;       // the text "Game_Clock" (the executable is this version)
    u64 rink_half;   // float 12.954: half the rink's width in metres
    u64 ticks;       // int32: clock ticks left in the period, 30 per displayed second
    u64 period;      // int32: period, counted from 0
    u64 puck;        // float X, Y, Z: puck position (metres)
    u64 skaters;     // SKATER_SLOTS x SKATER_SIZE, see below
    u64 home_goalie; // float X, Y, Z: the home team's goalie
    u64 away_goalie; // float X, Y, Z: the away team's goalie
    u64 binding;     // vtable of the scoreboard's name -> value bindings
    u64 value;       // vtable of a value record (at record - 0x20)
    u64 variable;    // vtable of a named game variable (see FindStats)
    u64 events;      // pointer to the game's event log (see ReadPenalties)
    u64 event_log;   // vtable of that log

    // F8 match capture (CrossCrease::Desync below). A Code pair is a place in the program and the
    // eight bytes expected there: a part of the capture runs only when its code matches.
    struct Code {
        u64 offset;
        u64 bytes;
    };
    u64 sync_table;    // vtable of the Online Versus sync tracker
    Code sync_send;    // stores the checksum in the sender's history
    Code sync_compare; // compares two sync records
    u64 sync_history;  // the sender's three SyncHistory records, from the sender object
    u64 sync_next;     // which of them is written next
    u64 sync_limit;    // pointer to the setting that holds the mismatch limit
    u64 teams;         // two pointers: the teams on the ice
    u64 entities;      // 40 pointers: the players in the sync check
    u64 counter;       // u32: simulation step
    u64 countdown;     // u32: part of the sync checksum
    u64 motion;        // vtable of a player's motion state
    std::array<Code, 3> source_code;    // the loops that read the players' positions
    std::array<Code, 3> direction_code; // the writers of heading and motion
    std::array<Code, 2> distance_code;  // the two squared-distance loops
    std::array<u32, 2> distance_site;   // their VRSQRTPS instructions
    u64 heading_return;                 // return address of the heading setter's call
};
constexpr std::array<Layout, CrossCrease::Nhl20::VERSIONS.size()> LAYOUTS{{
    {
        .version = "1.00",
        .check = 0x4e23e26,
        .rink_half = 0x6184450,
        .ticks = 0x623aea0,
        .period = 0x6182048,
        .puck = 0x623ae90,
        .skaters = 0x6228730,
        .home_goalie = 0x62080a0,
        .away_goalie = 0x620b3d0,
        .binding = 0x56ae620,
        .value = 0x5795530,
        .variable = 0x56ae3a8,
        .events = 0x5fdfc68,
        .event_log = 0x5630cf8,
        .sync_table = 0x56177c8,
        .sync_send = {0x33d04f, 0x00003ed8069c8943},
        .sync_compare = {0xcdf306, 0x3a43c6014d0ab60f},
        .sync_history = 0x3c40,
        .sync_next = 0x4420,
        .sync_limit = 0x600a850,
        .teams = 0x61c4388,
        .entities = 0x61c43a0,
        .counter = 0x6181eb4,
        .countdown = 0x6182040,
        .motion = 0x5630a58,
        .source_code = {{{0xac9ed1, 0x4010f8c530478b49},
                         {0xac9f6c, 0x4110f8c530488b48},
                         {0x33d020, 0x30498b483e0c8b48}}},
        .direction_code = {{{0x7bc0b7, 0x888711fac5},
                            {0x7bc6d0, 0x888310fac5},
                            {0x7bc755, 0xc48348504311f8c5}}},
        .distance_code = {{{0xacb19f, 0x854834411879e2c4}, {0xad0be5, 0xf8c5344a1879e2c4}}},
        .distance_site = {0xacb280, 0xad0c19},
        .heading_return = 0x3d768e,
    },
    {
        .version = "1.20",
        .check = 0x4e67d9d,
        .rink_half = 0x6185890,
        .ticks = 0x623cc40,
        .period = 0x6183488,
        .puck = 0x623cc30,
        .skaters = 0x622a4d0,
        .home_goalie = 0x6209df0,
        .away_goalie = 0x620d120,
        .binding = 0x56aedd0,
        .value = 0x5795e70,
        .variable = 0x56aeb58,
        .events = 0x5fdfdb8,
        .event_log = 0x5630fe8,
        .sync_table = 0x5617ab8,
        .sync_send = {0x3426bf, 0x00004178079c8941},
        .sync_compare = {0x341cc6, 0x3a43c5014d0ab60f},
        // 1.20 keeps a copy of the first record in front of the three.
        .sync_history = 0x3ee0,
        .sync_next = 0x46c0,
        .sync_limit = 0x600ac70,
        .teams = 0x61c5e50,
        .entities = 0x61c5e60,
        .counter = 0x61832f4,
        .countdown = 0x6183480,
        .motion = 0x5630d48,
        .source_code = {{{0xad8581, 0x4010f8c530478b49},
                         {0xad861c, 0x4110f8c530488b48},
                         {0x342690, 0x30768b483a348b48}}},
        .direction_code = {{{0x7c69e7, 0x888711fac5},
                            {0x7c7000, 0x888310fac5},
                            {0x7c7085, 0xc48348504311f8c5}}},
        .distance_code = {{{0xad984f, 0x854834411879e2c4}, {0xadf295, 0xf8c5344a1879e2c4}}},
        .distance_site = {0xad9930, 0xadf2c9},
        .heading_return = 0x3de54e,
    },
}};
// Skater slots: six a team (home 0-5, away 6-11), the last of each team unused. A slot in use
// starts with a non-zero pointer; byte +0x10 is 1 while the player is on the ice (0 in the penalty
// box); int32 team at +0x1c (0 home, 1 away); float X, Y, Z at +0x160.
constexpr int SKATER_SLOTS = 12;
constexpr u64 SKATER_SIZE = 0x1870;
constexpr u64 SKATER_ON_ICE = 0x10;
constexpr u64 SKATER_TEAM = 0x1c;
// The z of the goal line the player's team attacks (about +-27.2, the other team's goal); it
// changes sides every period, as does the attack direction (+0x38, +-1).
constexpr u64 SKATER_TARGET_GOAL = 0x28;
constexpr u64 SKATER_POS = 0x160;
constexpr s32 HOME_TEAM = 0;

std::atomic<const Layout*> capture_layout{nullptr};
Clock::time_point capture_start;
constexpr auto SAMPLE_EVERY = std::chrono::milliseconds(16);
constexpr s64 STILL_FRAME_MS = 250;
constexpr s64 MIN_FRAME_MS = 30; // about 30 frames a second, as the website plays them back
constexpr auto SEND_EVERY = std::chrono::milliseconds(500);
constexpr size_t MAX_FRAMES = 120;

// Goals come from the game's own score (Team_Score, [home, away]): when a team's score goes up,
// the goal is in the net the other team defends. Watching for the puck inside a net missed goals
// in a test match (2026-12-14), the score never does.

// Team stats: the game keeps every team value as a named variable object: [vtable, name (char*),
// FNV-1 32-bit hash of the name (low half of the word), ..., value record header at +0x60]. The
// value record (header + 0x20) holds the [home, away] int32 pair. A match has more than one set of
// these objects (one stays at zero); the live set is the one whose Team_Score record the scoreboard
// binds (binding: [hash, vtable, value record, 1 << 32 while live]). Found by scanning the guest
// heap.
constexpr u64 HEAP_FROM = 0x7000000000, HEAP_TO = 0x7100000000;
constexpr size_t VAR_NAME = 1, VAR_HASH = 2, VAR_RECORD = 12; // words into a variable object
constexpr auto STATS_EVERY = std::chrono::milliseconds(250);
constexpr auto STATS_RETRY = std::chrono::seconds(10);
constexpr auto STATS_MORE = std::chrono::seconds(60); // look again for stats not bound yet
constexpr auto NAMES_AGAIN = std::chrono::seconds(5); // players changed since the last search
struct StatName {
    const char* key;
    const char* name;
};
// The score first: it picks the live set. Units as the game keeps them: attack and pim in seconds.
// "delayed": penalties called on the team and not yet whistled (a delayed penalty is on).
// "periodOver" and "intermission" (single values, not sent): 1 from the end of a period until the
// next one is set up (the intermission screen clears a few seconds earlier). The players stand
// frozen where they left the ice meanwhile, so none are sent. "goaliePulled": 1 while the team's
// goalie is pulled for an extra skater. The goalie position keeps following him to the bench and
// stays there, so his dot is left out meanwhile. "offside": 1 while the team is offside and the
// whistle waits; "offsides", "icings": whistles so far.
constexpr std::array<StatName, 21> STATS{{{"score", "Team_Score"},
                                          {"shots", "Team_TotalShots"},
                                          {"hits", "Team_Hits"},
                                          {"blocked", "Team_BlockedShots"},
                                          {"passes", "Team_PassAttempts"},
                                          {"passesDone", "Team_PassCompletions"},
                                          {"faceoffs", "Team_FaceoffsWon"},
                                          {"attack", "Team_TimeOfPosession"},
                                          {"pim", "Team_PenaltyMin"},
                                          {"ppGoals", "Team_PPGoals"},
                                          {"ppChances", "Team_PPChances"},
                                          {"shGoals", "Team_SHGoals"},
                                          {"delayed", "Team_DelayedPenaltiesWaiting"},
                                          {"powerPlay", "Team_OnPowerPlay"},
                                          {"ppMin", "Team_PPMin"},
                                          {"offside", "Team_IsOffside"},
                                          {"offsides", "Team_OffsideNum"},
                                          {"icings", "Team_IcingNum"},
                                          {"periodOver", "Game_IsPeriodOver"},
                                          {"intermission", "Game_IsIntermission"},
                                          {"goaliePulled", "Team_GoaliePulled"}}};

// Player variables, found with the team's: int32[81], index 0 unused, 1-40 home, 41-80 away.
constexpr s32 PLAYERS = 81;
constexpr s32 PLAYERS_PER_TEAM = 40;
using PlayerValues = std::array<s32, PLAYERS>;
constexpr std::array<const char*, 21> PLAYER_VARS{
    "Player_PenaltySecondsRemaining", // seconds of the game clock; 0 for everyone not in the box
    "Player_JerseyNum",
    "Player_GoalsScored",
    "Player_GoalsAssisted",
    "Player_LastName", // FNV-1 hash of the name; see FindNames
    "Player_SkaterIndex",
    "Player_GoalieIndex",
    "Player_PlayedSeconds",
    "Player_PenaltyMin",
    "Skater_Shots",
    "Skater_PlusMinus",
    "Skater_Hits",
    "Skater_BlockedShots",
    "Skater_Giveaways",
    "Skater_Takeaways",
    "Skater_FaceoffsWon",
    "Skater_FaceoffsTaken",
    "Skater_PassesCompleted",
    "Skater_PassesAttempted",
    "Goalie_ShotsAgainst",
    "Goalie_GoalsAgainst",
};
// Player_SkaterIndex and Player_GoalieIndex say where a player's Skater_* and Goalie_* values are. The
// game gives home the indices from 0 and away those from 35 (skaters) and 5 (goalies), for 40
// players a side (filled in at 1.00 0x280f88d and 1.20 0x283703d, the same numbers). Like the player
// arrays, element 0 of the value arrays is unused: a player's value is at index + 1.
constexpr s32 SKATERS_PER_TEAM = 35, GOALIES_PER_TEAM = 5;
constexpr size_t SKATER_STATS = 10, GOALIE_STATS = 2;
enum : size_t {
    PENALTY_SECONDS = STATS.size(),
    JERSEY,
    GOALS_SCORED,
    GOALS_ASSISTED,
    LAST_NAME,
    SKATER_INDEX,
    GOALIE_INDEX,
    PLAYED_SECONDS,
    PLAYER_PIM,
    FIRST_SKATER_STAT,
    FIRST_GOALIE_STAT = FIRST_SKATER_STAT + SKATER_STATS,
    TEAM_ABBR = FIRST_GOALIE_STAT + GOALIE_STATS,
    VARS
};
static_assert(TEAM_ABBR == STATS.size() + PLAYER_VARS.size());
using Records = std::array<u64, VARS>;

// The game's event log: a list of everything that happened in the game, kept for its box score.
// Log: vtable, +0xa0 first event. Event: +8 next, +0x18 u16 type, +0x24 s16 period from 0, and the
// seconds left as the clock shows them. Read the way the box score screen reads it: a "penalty
// called" event holds the player, the infraction and the severity; if it says that its whistle
// comes later (a delayed penalty), the penalty counts from the next "penalty whistle" event and its
// clock. Player: team * 20 + slot; his index in the player variables is 1 + team * 40 + slot.
constexpr u64 LOG_FIRST = 0xa0;
constexpr u64 EVENT_NEXT = 8, EVENT_TYPE = 0x18, EVENT_PERIOD = 0x24;
constexpr u16 PENALTY_CALLED = 62, PENALTY_WHISTLE = 67;
constexpr u64 EVENT_CLOCK = 0x28; // int32
constexpr u64 PENALTY_DELAYED = 0x32, PENALTY_PLAYER = 0x34, PENALTY_INFRACTION = 0x38,
              PENALTY_SEVERITY = 0x3a; // 16 bits each
using EventClock = s32;

// What the game itself adds to a player's penalty minutes (1.00 0x118390, 1.20 0x118aa0).
constexpr s32 PenaltyMinutes(u32 severity) {
    switch (severity) {
    case 1: // minor
        return 2;
    case 2: // double minor
        return 4;
    case 4: // major
    case 8: // match penalty
        return 5;
    case 0x10: // misconducts
    case 0x20:
    case 0x40:
        return 10;
    default: // 0x80 penalty shot
        return 0;
    }
}
static_assert(PenaltyMinutes(1) == 2 && PenaltyMinutes(2) == 4 && PenaltyMinutes(4) == 5);
constexpr size_t EVENT_SIZE = 0x40, MAX_EVENTS = 20000, MAX_PENALTIES = 60;
constexpr int EVENT_PLAYERS = 20; // a team
constexpr s32 TICKS_PER_SECOND = 30;
// Names by the game's infraction number, worded as in the live rink standard.
constexpr std::array<const char*, 28> INFRACTIONS{nullptr,
                                                  "Abuse of official",
                                                  "Attempt to injure",
                                                  "Boarding",
                                                  "Charging",
                                                  "Checking from behind",
                                                  "Cross-checking",
                                                  "Delay of game",
                                                  "Diving",
                                                  "Elbowing",
                                                  "Fighting",
                                                  "Instigator",
                                                  "Game misconduct",
                                                  "Goaltender interference",
                                                  "High-sticking",
                                                  "Holding",
                                                  "Holding the stick",
                                                  "Hooking",
                                                  "Interference",
                                                  "Misconduct",
                                                  "Obstruction holding",
                                                  "Obstruction hooking",
                                                  "Obstruction tripping",
                                                  "Roughing",
                                                  "Slashing",
                                                  "Spearing",
                                                  "Tripping",
                                                  "Unsportsmanlike conduct"};

struct Sample {
    s32 ticks = 0;
    s32 period = 0;
    float puck_x = 0, puck_z = 0;
};

struct Batch {
    s32 period = -1;
    s32 ticks = 0;
    std::string home_defends;
    std::vector<Json> puck;
    std::vector<Json> skaters;
    std::vector<Json> goals;
    std::vector<Json> stats;
    std::vector<Json> box;
};

std::mutex g_mutex;
Batch g_batch;
Scoreboard g_score;
std::atomic<bool> g_started{false};
std::atomic<u32> g_match{0};
std::atomic<bool> g_intermission{false};
std::atomic<int> g_goalie_pulled{0}; // bit 0 home, bit 1 away
Json g_scoring = Json::array();      // every player's numbers in this match (g_mutex)
Json g_penalties = Json::array();    // every penalty of this match (g_mutex)
std::atomic<u32> g_shown{0};         // counts how often the server started to show this match
std::atomic<int> g_answer{0}; // last reply: 0 none yet, 1 live, 2 not live, 3 busy, 4 refused
std::atomic<bool> g_logged_live{false};

bool ReadGuest(u64 address, void* out, size_t size) {
#if defined(_WIN32)
    SIZE_T got = 0;
    return ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<LPCVOID>(address), out, size,
                             &got) != 0 &&
           got == size;
#else
    iovec local{out, size};
    iovec remote{reinterpret_cast<void*>(address), size};
    return process_vm_readv(getpid(), &local, 1, &remote, 1, 0) == static_cast<ssize_t>(size);
#endif
}

int Decimetres(float metres) {
    return static_cast<int>(std::lround(metres * 10.0f));
}

bool Plausible(float x, float z) {
    return std::isfinite(x) && std::isfinite(z) && std::fabs(x) <= 13.5f && std::fabs(z) <= 31.0f;
}

bool ReadSample(u64 base, const Layout& l, Sample* sample) {
    float half = 0;
    if (!ReadGuest(base + l.rink_half, &half, 4) || std::fabs(half - 12.954f) > 0.001f) {
        return false;
    }
    float puck[3]{};
    if (!ReadGuest(base + l.ticks, &sample->ticks, 4) ||
        !ReadGuest(base + l.period, &sample->period, 4) ||
        !ReadGuest(base + l.puck, puck, sizeof(puck))) {
        return false;
    }
    if (sample->ticks < 0 || sample->ticks > 216000 || sample->period < 0 || sample->period > 9 ||
        !Plausible(puck[0], puck[2])) {
        return false;
    }
    sample->puck_x = puck[0];
    sample->puck_z = puck[2];
    return true;
}

// Active players as [x, z, ...] in decimetres per team, the goalie first, plus each team's mean Z
// in metres of its skaters (goalies left out).
bool ReadPlayers(u64 base, const Layout& l, Json* home, Json* away, float* home_z, float* away_z,
                 int* home_n, int* away_n, float* home_goal) {
    *home_goal = 0.0f;
    *home = Json::array();
    *away = Json::array();
    float sum[2]{};
    int count[2]{};
    Json* lists[2]{home, away}; // index 0 home, 1 away
    const u64 goalies[2]{l.home_goalie, l.away_goalie};
    const int pulled = g_goalie_pulled.load();
    for (int side = 0; side < 2; side++) {
        float pos[3]{};
        if (!ReadGuest(base + goalies[side], pos, sizeof(pos))) {
            return false;
        }
        if (Plausible(pos[0], pos[2]) && (pulled & (1 << side)) == 0) {
            lists[side]->push_back(Decimetres(pos[0]));
            lists[side]->push_back(Decimetres(pos[2]));
        }
    }
    for (int slot = 0; slot < SKATER_SLOTS; slot++) {
        const u64 at = base + l.skaters + slot * SKATER_SIZE;
        u64 head = 0;
        u8 on_ice = 0;
        s32 team = -1;
        float pos[3]{};
        if (!ReadGuest(at, &head, sizeof(head)) || !ReadGuest(at + SKATER_ON_ICE, &on_ice, 1) ||
            !ReadGuest(at + SKATER_TEAM, &team, 4) ||
            !ReadGuest(at + SKATER_POS, pos, sizeof(pos))) {
            return false;
        }
        // A player in the penalty box keeps his slot and stands still at the box: not on the ice.
        if (head == 0 || (team != 0 && team != 1) || !Plausible(pos[0], pos[2])) {
            continue;
        }
        if (on_ice == 0) {
            continue;
        }
        const int side = team == HOME_TEAM ? 0 : 1;
        float target = 0.0f; // home attacks this goal line, so it defends the other one
        if (side == 0 && *home_goal == 0.0f && ReadGuest(at + SKATER_TARGET_GOAL, &target, 4) &&
            std::fabs(target) > 20.0f && std::fabs(target) < 35.0f) {
            *home_goal = -target;
        }
        if (lists[side]->size() >= 14) { // seven players
            continue;
        }
        lists[side]->push_back(Decimetres(pos[0]));
        lists[side]->push_back(Decimetres(pos[2]));
        sum[side] += pos[2];
        count[side]++;
    }
    *home_n = count[0];
    *away_n = count[1];
    *home_z = count[0] > 0 ? sum[0] / static_cast<float>(count[0]) : 0.0f;
    *away_z = count[1] > 0 ? sum[1] / static_cast<float>(count[1]) : 0.0f;
    return true;
}

void SampleLoop(u64 base, const Layout* layout, Clock::time_point start) {
    const Layout& l = *layout;
    s32 last_ticks = -1, last_period = -1;
    s64 tick_ms = 0;
    bool in_match = false;
    std::string home_defends;
    Json last_frame;
    s64 last_kept = 0;
    u32 matches = 0;
    auto next = Clock::now();
    for (;;) {
        next += SAMPLE_EVERY;
        const auto late = Clock::now();
        if (next < late) {
            next = late;
        }
        std::this_thread::sleep_until(next);
        Sample sample;
        Json home, away;
        float home_z = 0, away_z = 0, home_goal = 0;
        int home_n = 0, away_n = 0;
        const bool ok =
            ReadSample(base, l, &sample) &&
            ReadPlayers(base, l, &home, &away, &home_z, &away_z, &home_n, &away_n, &home_goal) &&
            home.size() >= 6 && away.size() >= 6; // a match: three players a side
        if (!ok) {
            if (in_match) {
                in_match = false;
                g_match.store(0);
                CrossCrease::Desync::clock_key.store(0);
                std::lock_guard lock(g_mutex);
                g_batch = Batch{};
                g_scoring = Json::array();
                g_score = {};
                g_penalties = Json::array();
                LOG_INFO(NpHandler, "CrossCrease live: match over");
            }
            last_ticks = -1;
            last_frame = Json();
            continue;
        }
        if (!in_match) {
            in_match = true;
            g_match.store(++matches);
            LOG_INFO(NpHandler, "CrossCrease live: match found (NHL 20 {})", l.version);
        }
        const s64 ms =
            std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - start).count();
        if (CrossCrease::Desync::armed.load(std::memory_order_relaxed)) {
            const u64 key = (u64{matches} << 32) | (static_cast<u64>(sample.period) << 24) |
                            static_cast<u32>(sample.ticks);
            static unsigned samples = 0;
            if (CrossCrease::Desync::clock_key.exchange(key) != key && samples < 4096) {
                ++samples;
                LOG_WARNING(Core, "CCD1 C {} {} {} {} {} {}", ms, matches, sample.period,
                            sample.ticks, Decimetres(sample.puck_x), Decimetres(sample.puck_z));
            }
        }
        if (sample.period != last_period) {
            last_period = sample.period;
            home_defends.clear(); // Ends swap every period.
        }
        const bool moving = last_ticks >= 0 && sample.ticks != last_ticks;
        if (home_goal != 0.0f) { // the end the home skaters defend (the one the away team attacks)
            home_defends = home_goal > 0 ? "+z" : "-z";
        }
        // The clock shows whole seconds: it moves 1-5 times a second while it runs.
        if (moving || last_ticks < 0) {
            tick_ms = ms;
        }
        last_ticks = sample.ticks;

        if (g_intermission.load()) {
            home = Json::array();
            away = Json::array();
        }
        Json frame = Json::array(
            {sample.ticks, Decimetres(sample.puck_x), Decimetres(sample.puck_z), home, away});
        const bool moved = frame != last_frame;
        std::lock_guard lock(g_mutex);
        g_batch.period = sample.period;
        g_score.period = sample.period;
        g_batch.ticks = sample.ticks;
        g_batch.home_defends = home_defends;
        if (ms - last_kept < MIN_FRAME_MS || (!moved && ms - last_kept < STILL_FRAME_MS)) {
            continue;
        }
        last_frame = std::move(frame);
        last_kept = ms;
        g_batch.puck.push_back(
            Json::array({ms, sample.ticks, Decimetres(sample.puck_x), Decimetres(sample.puck_z)}));
        if (g_batch.puck.size() > MAX_FRAMES) {
            g_batch.puck.erase(g_batch.puck.begin());
        }
        g_batch.skaters.push_back(Json::array({ms, std::move(home), std::move(away)}));
        if (g_batch.skaters.size() > MAX_FRAMES) {
            g_batch.skaters.erase(g_batch.skaters.begin());
        }
    }
}

u32 Fnv1(const char* text) {
    u32 hash = 0x811c9dc5u;
    for (; *text != 0; text++) {
        hash = (hash * 0x01000193u) ^ static_cast<u8>(*text);
    }
    return hash;
}

const char* VarName(size_t index) {
    if (index == TEAM_ABBR) {
        return "Team_AbbrName";
    }
    return index < STATS.size() ? STATS[index].name : PLAYER_VARS[index - STATS.size()];
}

// Calls use(address, words, count) for every readable piece of the guest heap.
template <typename Use>
void ScanHeap(Use&& use) {
    std::vector<u64> chunk(512 * 1024);
#if defined(_WIN32)
    MEMORY_BASIC_INFORMATION info{};
    for (u64 at = HEAP_FROM;
         at < HEAP_TO && VirtualQuery(reinterpret_cast<LPCVOID>(at), &info, sizeof(info)) != 0;
         at = reinterpret_cast<u64>(info.BaseAddress) + info.RegionSize) {
        if (info.State != MEM_COMMIT ||
            (info.Protect != PAGE_READWRITE && info.Protect != PAGE_EXECUTE_READWRITE)) {
            continue;
        }
        const u64 from = reinterpret_cast<u64>(info.BaseAddress), to = from + info.RegionSize;
#else
    for (u64 from = HEAP_FROM, to = HEAP_TO; from < to; from = to) {
#endif
        for (u64 part = from; part < to; part += chunk.size() * 8) {
            const size_t words = static_cast<size_t>(std::min<u64>(chunk.size(), (to - part) / 8));
            if (ReadGuest(part, chunk.data(), words * 8)) {
                use(part, chunk.data(), words);
            }
        }
    }
}

std::atomic<u64> sync_tracker{0};

// True when the program holds the expected instructions there.
bool HasCode(u64 base, const Layout::Code& code) {
    u64 bytes = 0;
    return ReadGuest(base + code.offset, &bytes, sizeof(bytes)) && bytes == code.bytes;
}

// Value records of the game's variables, 0 where none is found yet. Several bindings
// may name the score; the live ones carry the flag word 1 << 32 and agree on one record. Each stat
// is taken from the variable set of that score: the object nearest to the score's own.
void FindStats(u64 base, const Layout& l, Records* records) {
    const u64 binding = base + l.binding, variable = base + l.variable;
    std::array<u32, VARS> hashes{};
    for (size_t i = 0; i < VARS; i++) {
        hashes[i] = Fnv1(VarName(i));
    }
    struct Candidate {
        u64 object, record;
    };
    std::array<std::vector<Candidate>, VARS> candidates;
    std::vector<u64> bound_scores;
    const bool find_sync = CrossCrease::Desync::armed.load() && HasCode(base, l.sync_send) &&
                           HasCode(base, l.sync_compare);
    ScanHeap([&](u64 part, const u64* chunk, size_t words) {
        for (size_t w = 1; w + 2 < words; w++) {
            if (find_sync && chunk[w] == base + l.sync_table) {
                sync_tracker.store(part + w * 8);
            }
            if (chunk[w] == binding && chunk[w + 2] == (1ull << 32) && chunk[w - 1] == hashes[0]) {
                bound_scores.push_back(chunk[w + 1]);
                continue;
            }
            if (chunk[w] != variable || w + VAR_RECORD >= words) {
                continue;
            }
            const u32 hash = static_cast<u32>(chunk[w + VAR_HASH]);
            for (size_t k = 0; k < hashes.size(); k++) {
                if (hash != hashes[k]) {
                    continue;
                }
                // The name itself, so another object that happens to hold the vtable and hash
                // never counts.
                const size_t length = std::strlen(VarName(k)) + 1;
                char name[64]{};
                if (ReadGuest(chunk[w + VAR_NAME], name, length) &&
                    std::memcmp(name, VarName(k), length) == 0) {
                    candidates[k].push_back({part + w * 8, chunk[w + VAR_RECORD] + 0x20});
                }
            }
        }
    });
    u64 score = 0;
    size_t best_count = 0;
    for (const u64 record : bound_scores) {
        const size_t n = std::count(bound_scores.begin(), bound_scores.end(), record);
        if (n > best_count) {
            score = record;
            best_count = n;
        }
    }
    if (score == 0) {
        return; // no scoreboard yet
    }
    u64 anchor = 0;
    for (const Candidate& c : candidates[0]) {
        if (c.record == score) {
            anchor = c.object;
        }
    }
    if (anchor == 0) {
        (*records)[0] = score;
        return;
    }
    for (size_t k = 0; k < VARS; k++) {
        u64 best = 0, distance = ~0ull;
        for (const Candidate& c : candidates[k]) {
            const u64 d = c.object > anchor ? c.object - anchor : anchor - c.object;
            if (d < distance) {
                best = c.record;
                distance = d;
            }
        }
        if (best != 0) {
            (*records)[k] = best;
        }
    }
}

// The current values of the found records; false when a record is gone (then look again).
bool ReadStats(u64 base, const Layout& l, const Records& records, Json* values) {
    *values = Json::object();
    for (size_t i = 0; i < STATS.size(); i++) {
        if (records[i] == 0) {
            continue;
        }
        u64 head = 0;
        s32 pair[2]{};
        if (!ReadGuest(records[i] - 0x20, &head, 8) || head != base + l.value ||
            !ReadGuest(records[i], pair, sizeof(pair)) || pair[0] < 0 || pair[1] < 0 ||
            pair[0] > 100000 || pair[1] > 100000) {
            return false;
        }
        (*values)[STATS[i].key] = Json::array({pair[0], pair[1]});
    }
    return !values->empty();
}

template <size_t N>
bool ReadPlayerValues(u64 base, const Layout& l, u64 record, std::array<s32, N>* values) {
    u64 head = 0;
    return record != 0 && ReadGuest(record - 0x20, &head, 8) && head == base + l.value &&
           ReadGuest(record, values->data(), sizeof(*values));
}

// One player's box score: [seconds played, penalty minutes, then for a skater shots, +/-, hits, blocked
// shots, giveaways, takeaways, faceoffs won and taken, passes completed and attempted; for a goalie
// shots and goals against]. Empty when a value cannot be right.
struct IndividualStats {
    PlayerValues skater{}, goalie{}, played{}, pim{};
    std::array<std::array<s32, 2 * SKATERS_PER_TEAM + 1>, SKATER_STATS> skaters{};
    std::array<std::array<s32, 2 * GOALIES_PER_TEAM + 1>, GOALIE_STATS> goalies{};
    bool has_skaters = false, has_goalies = false;

    void Read(u64 base, const Layout& l, const Records& records) {
        const auto read = [&](size_t key, auto& data) {
            return ReadPlayerValues(base, l, records[key], &data);
        };
        if (!read(PLAYED_SECONDS, played) || !read(PLAYER_PIM, pim)) {
            return;
        }
        has_skaters = read(SKATER_INDEX, skater);
        for (size_t j = 0; j < skaters.size(); ++j) {
            has_skaters = has_skaters && read(FIRST_SKATER_STAT + j, skaters[j]);
        }
        has_goalies = read(GOALIE_INDEX, goalie);
        for (size_t j = 0; j < goalies.size(); ++j) {
            has_goalies = has_goalies && read(FIRST_GOALIE_STAT + j, goalies[j]);
        }
    }

    Json Row(s32 i) const {
        if (played[i] < 0 || played[i] > 86400 || pim[i] < 0 || pim[i] > 999) {
            return {};
        }
        const s32 team = (i - 1) / PLAYERS_PER_TEAM;
        Json row = Json::array({played[i], pim[i]});
        if (has_skaters && skater[i] >= team * SKATERS_PER_TEAM &&
            skater[i] < (team + 1) * SKATERS_PER_TEAM) {
            const size_t j = skater[i] + 1;
            for (const auto& column : skaters) {
                const s32 v = column[j];
                if (v < (row.size() == 3 ? -99 : 0) || v > 9999) {
                    return {};
                }
                row.push_back(v);
            }
            if (row[8] > row[9] || row[10] > row[11] || row[3] > 99) {
                return {};
            }
        } else if (has_goalies && goalie[i] >= team * GOALIES_PER_TEAM &&
                   goalie[i] < (team + 1) * GOALIES_PER_TEAM) {
            const size_t j = goalie[i] + 1;
            const s32 shots = goalies[0][j], goals = goalies[1][j];
            if (shots > 9999 || goals < 0 || goals > shots || (!played[i] && !shots)) {
                return {};
            }
            row.push_back(shots);
            row.push_back(goals);
        } else {
            return {};
        }
        return row;
    }
};

// The players' last names, by their hash. The game keeps every text it hashed in nodes on its heap:
// [hash (its upper half may hold anything), char* text]. A text counts only if it gives the hash
// again.
using Names = std::unordered_map<u32, std::string>;

// Team_AbbrName stores a pair of FNV-1 hashes in score order. Restrict Discord
// to short uppercase codes, without copying arbitrary names from guest memory.
std::string TeamCode(u32 hash) {
    static const Names codes = [] {
        Names table;
        char code[4]{};
        for (code[0] = 'A'; code[0] <= 'Z'; ++code[0]) {
            for (code[1] = 'A'; code[1] <= 'Z'; ++code[1]) {
                code[2] = 0;
                table.emplace(Fnv1(code), code);
                for (code[2] = 'A'; code[2] <= 'Z'; ++code[2]) {
                    table.emplace(Fnv1(code), code);
                }
            }
        }
        return table;
    }();
    const auto it = codes.find(hash);
    return it == codes.end() ? std::string{} : it->second;
}

std::array<u32, 2> ReadTeams(u64 base, const Layout& l, u64 record) {
    u64 head = 0;
    std::array<u32, 2> pair{};
    if (record && ReadGuest(record - 0x20, &head, 8) && head == base + l.value &&
        ReadGuest(record, pair.data(), sizeof(pair))) {
        return pair;
    }
    return {};
}
void FindNames(const PlayerValues& hashes, Names* names) {
    std::vector<bool> wanted(1 << 16); // by the low half of the hash: most words fail here
    bool any = false;
    for (const s32 value : hashes) {
        const u32 hash = static_cast<u32>(value);
        if (hash != 0 && !names->contains(hash)) {
            wanted[hash & 0xffff] = any = true;
        }
    }
    if (!any) {
        return;
    }
    ScanHeap([&](u64, const u64* chunk, size_t words) {
        for (size_t w = 0; w + 1 < words; w++) {
            if (!wanted[chunk[w] & 0xffff] || chunk[w + 1] < HEAP_FROM >> 8 ||
                chunk[w + 1] >= HEAP_TO) {
                continue;
            }
            const u32 hash = static_cast<u32>(chunk[w]);
            if (hash == 0 || names->contains(hash) ||
                std::find(hashes.begin(), hashes.end(), static_cast<s32>(hash)) == hashes.end()) {
                continue;
            }
            char text[32]{};
            if (ReadGuest(chunk[w + 1], text, sizeof(text) - 1) && text[0] != 0 &&
                Fnv1(text) == hash) {
                names->emplace(hash, text);
            }
        }
    });
}

struct Penalty {
    s64 ms; // when this reader first saw it given
    s32 period, ticks, team, player, minutes;
    const char* reason;
};

// Every penalty given so far, from the event log; false when the log cannot be read.
bool ReadPenalties(u64 base, const Layout& l, s64 ms, std::vector<Penalty>* penalties) {
    u64 log = 0, head = 0, at = 0;
    if (l.events == 0 || !ReadGuest(base + l.events, &log, 8) || log == 0 ||
        !ReadGuest(log, &head, 8) || head != base + l.event_log ||
        !ReadGuest(log + LOG_FIRST, &at, 8)) {
        return false;
    }
    std::vector<Penalty> given, waiting; // waiting: called, not whistled yet
    for (size_t n = 0; at != 0 && n < MAX_EVENTS && given.size() < MAX_PENALTIES; n++) {
        std::array<u8, EVENT_SIZE> event{};
        if (!ReadGuest(at, event.data(), event.size())) {
            return false;
        }
        const auto get = [&]<typename T>(size_t offset, T) {
            T value;
            std::memcpy(&value, event.data() + offset, sizeof(T));
            return value;
        };
        at = get(EVENT_NEXT, u64{});
        const u16 type = get(EVENT_TYPE, u16{});
        if (type != PENALTY_CALLED && type != PENALTY_WHISTLE) {
            continue;
        }
        const s32 period = get(EVENT_PERIOD, s16{}), seconds = get(EVENT_CLOCK, EventClock{});
        if (period < 0 || period > 9 || seconds < 0 || seconds > 7200) {
            continue;
        }
        if (type == PENALTY_WHISTLE) {
            for (Penalty& penalty : waiting) {
                penalty.period = period;
                penalty.ticks = seconds * TICKS_PER_SECOND;
                given.push_back(penalty);
            }
            waiting.clear();
            continue;
        }
        const s32 player = get(PENALTY_PLAYER, u16{});
        const u32 infraction = get(PENALTY_INFRACTION, u16{});
        const u32 severity = get(PENALTY_SEVERITY, u16{});
        if (player >= 2 * EVENT_PLAYERS) {
            continue;
        }
        const s32 minutes = PenaltyMinutes(severity);
        const s32 team = player / EVENT_PLAYERS;
        (get(PENALTY_DELAYED, u16{}) != 0 ? waiting : given)
            .push_back({ms, period, seconds * TICKS_PER_SECOND, team,
                        1 + team * PLAYERS_PER_TEAM + player % EVENT_PLAYERS, minutes,
                        infraction < INFRACTIONS.size() ? INFRACTIONS[infraction] : nullptr});
    }
    for (Penalty& penalty : given) {
        for (const Penalty& old : *penalties) {
            // The log moves its entries in memory, so they are told apart by what they say.
            if (old.period == penalty.period && old.ticks == penalty.ticks &&
                old.player == penalty.player && old.reason == penalty.reason) {
                penalty.ms = old.ms;
            }
        }
    }
    *penalties = std::move(given);
    return true;
}

// A goal on the power play ends the minor penalty with the least time left, but the game's timer of
// that player keeps running to the end. Takes him out of the timers. Kept by StatsLoop for as long
// as it runs: the cutscene after the goal can look like the end of the match.
struct Freed {
    s32 goals[2]{-1, -1};                // power-play goals of home, away
    std::array<s32, PLAYERS> released{}; // the timer of a player who is out already, 0: none

    void Apply(const Json& values, const std::vector<Penalty>& penalties, PlayerValues* seconds) {
        const auto minor = [&](s32 player) {
            const auto last = std::find_if(penalties.rbegin(), penalties.rend(),
                                           [&](const Penalty& p) { return p.player == player; });
            return last == penalties.rend() || last->minutes == 2 || last->minutes == 4;
        };
        for (s32 player = 1; player < PLAYERS; player++) {
            const s32 left = (*seconds)[player];
            // Over, or a new penalty.
            released[player] = released[player] > 0 && left <= released[player] + 1 ? left : 0;
        }
        for (s32 team = 0; team < 2 && values.contains("ppGoals"); team++) {
            const s32 now = values["ppGoals"][1 - team].get<s32>();
            if (goals[1 - team] >= 0 && now > goals[1 - team]) {
                s32 first = 0;
                for (s32 i = 1; i <= PLAYERS_PER_TEAM; i++) {
                    const s32 player = team * PLAYERS_PER_TEAM + i, left = (*seconds)[player];
                    if (left > 0 && left <= 120 && released[player] == 0 && minor(player) &&
                        (first == 0 || left < (*seconds)[first])) {
                        first = player;
                    }
                }
                if (first != 0) {
                    released[first] = (*seconds)[first];
                }
            }
            goals[1 - team] = now;
        }
        for (s32 player = 1; player < PLAYERS; player++) {
            if (released[player] > 0) {
                (*seconds)[player] = 0;
            }
        }
    }
};

// Penalties and the penalty box, for StatsLoop.
struct PenaltyReader {
    std::vector<Penalty> penalties;
    Names names;
    PlayerValues looked_up{}; // the hashes FindNames has searched for
    Clock::time_point next_names{}, next_change{};
    std::vector<std::array<s32, 3>> box; // [team, number, seconds left] as last reported
    s32 box_period = -1, box_ticks = 0;
    bool box_known = false;

    void Read(u64 base, const Layout& l, const Records& records, const Json& values, Freed* freed,
              s64 ms) {
        PlayerValues seconds{}, numbers{}, hashes{};
        const bool have_numbers = ReadPlayerValues(base, l, records[JERSEY], &numbers);
        const bool have_names = ReadPlayerValues(base, l, records[LAST_NAME], &hashes);
        PlayerValues goals{}, assists{};
        const bool have_points = ReadPlayerValues(base, l, records[GOALS_SCORED], &goals) &&
                                 ReadPlayerValues(base, l, records[GOALS_ASSISTED], &assists);
        const bool loaded = // zeros until the match has its players
            std::any_of(hashes.begin(), hashes.end(), [](s32 hash) { return hash != 0; });
        // At the start of a match the variable can still hold the players of the match before.
        const bool changed = hashes != looked_up;
        if (have_names && loaded && Clock::now() >= (changed ? next_change : next_names)) {
            // The whole list whenever the players change, and again when none was found or the name of
            // a player with a penalty or a point is missing.
            const auto known = [&](s32 hash) { return names.contains(static_cast<u32>(hash)); };
            const bool none = std::none_of(hashes.begin(), hashes.end(), known);
            bool missing = std::any_of(penalties.begin(), penalties.end(),
                                       [&](const Penalty& p) { return !known(hashes[p.player]); });
            for (s32 i = 1; have_points && !missing && i < PLAYERS; i++) {
                missing = (goals[i] > 0 || assists[i] > 0) && !known(hashes[i]);
            }
            if (changed || none || missing) {
                looked_up = hashes;
                FindNames(hashes, &names);
                next_names = Clock::now() + STATS_MORE;
                next_change = Clock::now() + NAMES_AGAIN;
            }
        }
        const auto number = [&](s32 player) { return std::clamp(numbers[player], 0, 99); };
        Json list = Json::array();
        if (have_numbers && ReadPenalties(base, l, ms, &penalties)) {
            for (const Penalty& p : penalties) {
                Json name, reason;
                if (const auto found = names.find(static_cast<u32>(hashes[p.player]));
                    have_names && found != names.end()) {
                    name = found->second;
                }
                if (p.reason != nullptr) {
                    reason = p.reason;
                }
                list.push_back(Json::array(
                    {p.ms, p.period, p.ticks, p.team, number(p.player), name, reason, p.minutes}));
            }
        }
        std::vector<std::array<s32, 3>> now;
        const bool have_box =
            have_numbers && ReadPlayerValues(base, l, records[PENALTY_SECONDS], &seconds);
        if (have_box) {
            freed->Apply(values, penalties, &seconds);
        }
        for (int player = 1; have_box && player < PLAYERS; player++) {
            if (seconds[player] > 0 && seconds[player] <= 1800 && now.size() < 8) {
                now.push_back({player > PLAYERS_PER_TEAM ? 1 : 0, number(player), seconds[player]});
            }
        }
        // Every player with a point or a box score; nothing unless the goals add up to the score, and
        // nothing before somebody has played: while a match loads, the game holds other teams' players.
        Json scoring = Json::array();
        if (have_numbers && have_points && values.contains("score")) {
            IndividualStats individual;
            individual.Read(base, l, records);
            s32 totals[2]{}, helpers[2]{};
            bool played = false;
            for (s32 i = 1; i < PLAYERS; ++i) {
                if (goals[i] < 0 || goals[i] > 99 || assists[i] < 0 || assists[i] > 99) {
                    scoring.clear();
                    break;
                }
                Json detail = individual.Row(i);
                if (!goals[i] && !assists[i] && detail.empty()) {
                    continue;
                }
                played = played || goals[i] || (!detail.empty() && detail[0].get<s32>() > 0);
                const s32 team = (i - 1) / PLAYERS_PER_TEAM;
                totals[team] += goals[i];
                helpers[team] += assists[i];
                Json name;
                if (const auto found = names.find(static_cast<u32>(hashes[i]));
                    have_names && found != names.end()) {
                    name = found->second;
                }
                scoring.push_back(Json::array({team, i - team * PLAYERS_PER_TEAM, number(i), name,
                                               goals[i], assists[i]}));
                if (!detail.empty()) {
                    scoring.back().push_back(std::move(detail));
                }
            }
            for (int team = 0; team < 2; ++team) {
                if (!played || totals[team] != values["score"][team] ||
                    helpers[team] > 2 * totals[team]) {
                    scoring.clear();
                }
            }
        }
        std::lock_guard lock(g_mutex);
        g_scoring = std::move(scoring);
        if (list.size() > g_penalties.size()) {
            LOG_INFO(NpHandler, "CrossCrease live: {} penalties so far", list.size());
        }
        g_penalties = std::move(list);
        if (!have_box || g_batch.period < 0) {
            return;
        }
        // Between changes the viewer counts down with the game clock: a new entry only when
        // somebody comes or goes, in a new period, or when the game's timer is more than a second
        // off that.
        const s32 ran = (box_ticks - g_batch.ticks) / TICKS_PER_SECOND;
        bool same = box_known && box_period == g_batch.period && now.size() == box.size();
        for (size_t i = 0; same && i < now.size(); i++) {
            same = now[i][0] == box[i][0] && now[i][1] == box[i][1] &&
                   std::abs(now[i][2] - (box[i][2] - ran)) <= 1;
        }
        if (same) {
            return;
        }
        box_known = true;
        box = now;
        box_period = g_batch.period;
        box_ticks = g_batch.ticks;
        g_batch.box.push_back(Json::array({ms, box_ticks, Json(now)}));
        if (g_batch.box.size() > 20) {
            g_batch.box.erase(g_batch.box.begin());
        }
    }
};

void StatsLoop(u64 base, const Layout* layout, Clock::time_point start) {
    const Layout& l = *layout;
    Records records{};
    PenaltyReader penalties;
    Freed freed;
    u32 shown = 0;
    u32 found_for = 0;
    Clock::time_point next_scan = Clock::now();
    Json last;
    s32 score[2]{-1, -1};
    u32 score_for = 0;
    for (;;) {
        std::this_thread::sleep_for(STATS_EVERY);
        const u32 match = g_match.load();
        if (match == 0) {
            found_for = 0;
            records = {};
            last = Json();
            penalties = {};
            {
                std::lock_guard lock(g_mutex);
                g_scoring = Json::array();
                g_penalties = Json::array();
            }
            g_intermission.store(false);
            g_goalie_pulled.store(0);
            continue;
        }
        if (score_for != match) {
            score_for = match;
            score[0] = score[1] = -1;
        }
        Json values;
        const bool complete = std::all_of(records.begin(), records.end(), [](u64 r) { return r; });
        if (found_for != match || !ReadStats(base, l, records, &values) ||
            (!complete && Clock::now() >= next_scan)) {
            if (Clock::now() < next_scan) {
                continue;
            }
            if (found_for != match) {
                records = {};
            }
            FindStats(base, l, &records);
            const bool have = records[0] != 0; // the score at least
            next_scan = Clock::now() + (have ? STATS_MORE : STATS_RETRY);
            if (!have || !ReadStats(base, l, records, &values)) {
                found_for = 0;
                continue;
            }
            if (found_for != match) {
                penalties = {};
                LOG_INFO(NpHandler, "CrossCrease live: team stats found");
            }
            found_for = match;
        }
        bool between_periods = false;
        for (const char* key : {"periodOver", "intermission"}) {
            if (values.contains(key)) {
                between_periods = between_periods || values[key][0].get<s32>() != 0;
                values.erase(key);
            }
        }
        g_intermission.store(between_periods);
        int pulled = 0;
        if (values.contains("goaliePulled")) {
            const Json& v = values["goaliePulled"];
            pulled = (v[0].get<s32>() != 0 ? 1 : 0) | (v[1].get<s32>() != 0 ? 2 : 0);
        }
        g_goalie_pulled.store(pulled);
        const s64 ms =
            std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - start).count();
        if (const u32 now_shown = g_shown.load(); now_shown != shown) {
            // The server dropped what came before it showed this match: say everything again.
            shown = now_shown;
            last = Json();
            penalties.box_known = false;
        }
        penalties.Read(base, l, records, values, &freed, ms);
        if (values.empty() || values == last) {
            continue;
        }
        last = values;
        std::lock_guard lock(g_mutex);
        if (values.contains("score")) {
            const Json& now_score = values["score"];
            if (match == g_match.load()) {
                g_score.home = now_score[0].get<s32>();
                g_score.away = now_score[1].get<s32>();
                const auto teams = ReadTeams(base, l, records[TEAM_ABBR]);
                g_score.home_code = TeamCode(teams[0]);
                g_score.away_code = TeamCode(teams[1]);
            }
            for (int side = 0; side < 2; side++) {
                const s32 value = now_score[side].get<s32>();
                const std::string& home_defends = g_batch.home_defends;
                if (score[side] >= 0 && value > score[side] && !home_defends.empty() &&
                    g_batch.period >= 0) {
                    // Home scores into the net away defends (the other end), away into home's.
                    const bool home_end = side == 1;
                    const bool plus = (home_defends == "+z") == home_end;
                    g_batch.goals.push_back(
                        Json::array({ms, g_batch.period, g_batch.ticks, plus ? "+z" : "-z"}));
                    LOG_INFO(NpHandler, "CrossCrease live: goal for the {} team",
                             side == 0 ? "home" : "away");
                }
                score[side] = value;
            }
        }
        g_batch.stats.push_back(Json::array({ms, values}));
        if (g_batch.stats.size() > 20) {
            g_batch.stats.erase(g_batch.stats.begin());
        }
    }
}

std::string RunId() {
    std::random_device rd;
    std::mt19937_64 random((static_cast<u64>(rd()) << 32) ^ rd() ^
                           static_cast<u64>(Clock::now().time_since_epoch().count()));
    char text[17]{};
    std::snprintf(text, sizeof(text), "%016llx", static_cast<unsigned long long>(random()));
    return text;
}

void SendLoop(Clock::time_point start) {
    const std::string run = RunId();
    u64 seq = 0;
    auto wait = std::chrono::milliseconds(SEND_EVERY);
    // CROSSCREASE_LIVE_DUMP=<file>: also write each report there (offline tests).
    std::FILE* dump = nullptr;
    if (const char* path = std::getenv("CROSSCREASE_LIVE_DUMP"); path != nullptr && *path) {
        dump = std::fopen(path, "ab");
    }
    for (;;) {
        std::this_thread::sleep_for(wait);
        Batch batch;
        Json penalties, scoring;
        {
            std::lock_guard lock(g_mutex);
            if (g_batch.puck.empty()) {
                wait = SEND_EVERY;
                continue;
            }
            penalties = g_penalties;
            scoring = g_scoring;
            batch = std::move(g_batch);
            g_batch = Batch{};
            g_batch.period = batch.period;
            g_batch.ticks = batch.ticks;
            g_batch.home_defends = batch.home_defends;
        }
        if (batch.goals.size() > 4) {
            batch.goals.erase(batch.goals.begin(), batch.goals.end() - 4);
        }
        const s64 now =
            std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - start).count();
        const Json payload = {{"run", run},           {"seq", ++seq},
                              {"now", now},           {"period", batch.period},
                              {"ticks", batch.ticks}, {"homeDefends", batch.home_defends},
                              {"puck", batch.puck},   {"skaters", batch.skaters},
                              {"goals", batch.goals}, {"stats", batch.stats},
                              {"scoring", scoring},
                              {"goalieFirst", true},  {"penalties", penalties},
                              {"box", batch.box}};
        // Texts come from the game's memory: anything that is not UTF-8 is replaced, never thrown.
        const std::string text = payload.dump(-1, ' ', false, Json::error_handler_t::replace);
        if (dump != nullptr) { // test knob: every report as one JSON line, signed in or not
            const std::string line = text + "\n";
            std::fwrite(line.data(), 1, line.size(), dump);
            std::fflush(dump);
        }
        if (!Libraries::Np::NpHandler::GetInstance().SubmitCrossCreaseLive(text)) {
            wait = std::chrono::milliseconds(5000); // not signed in
            continue;
        }
        // The reply to the previous report decides the pace: twice a second while the server shows
        // this match, otherwise now and then (offline modes, an older server).
        switch (g_answer.load()) {
        case 2:
            wait = std::chrono::milliseconds(5000);
            break;
        case 3:
            wait = std::chrono::milliseconds(3000);
            break;
        case 4:
            wait = std::chrono::milliseconds(60000);
            break;
        default:
            wait = SEND_EVERY;
            break;
        }
    }
}

} // namespace

bool CopyGuestData(const void* data, char* destination, u64 size) {
    return ReadGuest(reinterpret_cast<u64>(data), destination, size);
}

Scoreboard CurrentScore() {
    std::lock_guard lock(g_mutex);
    return g_match.load() ? g_score : Scoreboard{};
}

void OnReply(u8 error, const std::vector<u8>& body) {
    int answer = 4;
    if (error == 0) {
        try {
            const auto reply = Json::parse(body.begin(), body.end());
            answer = reply.value("live", false) ? 1 : (reply.value("busy", false) ? 3 : 2);
        } catch (...) {
            answer = 4;
        }
    }
    g_answer.store(answer);
    const bool live = answer == 1;
    if (g_logged_live.exchange(live) != live) {
        if (live) {
            g_shown.fetch_add(1);
        }
        LOG_INFO(NpHandler, "CrossCrease live: {}",
                 live ? "reporting this match" : "not reporting (no online match)");
    }
}

void Start(u64 eboot_base) {
    if (eboot_base == 0 || g_started.exchange(true)) {
        return;
    }
    CrossCrease::Desync::base.store(eboot_base);
    const int version = CrossCrease::Nhl20::RunningVersion();
    if (version < 0) {
        LOG_WARNING(NpHandler,
                    "CrossCrease live: NHL 20 version {} is not known; the live rink and the F8 "
                    "match capture stay off",
                    Common::ElfInfo::Instance().AppVer());
        return;
    }
    const Layout* layout = &LAYOUTS[version];
    char text[11]{};
    if (!ReadGuest(eboot_base + layout->check, text, sizeof(text)) ||
        std::memcmp(text, "Game_Clock", sizeof(text)) != 0) {
        LOG_WARNING(NpHandler,
                    "CrossCrease live: this program is not the known NHL 20 {}; the live rink and "
                    "the F8 match capture stay off",
                    layout->version);
        return;
    }
    const auto start = Clock::now();
    capture_start = start;
    capture_layout.store(layout);
    std::thread(SampleLoop, eboot_base, layout, start).detach();
    std::thread(StatsLoop, eboot_base, layout, start).detach();
    std::thread(SendLoop, start).detach();
    LOG_INFO(NpHandler, "CrossCrease live: started (NHL 20 {})", layout->version);
}

} // namespace CrossCreaseLive

namespace CrossCrease::Desync {
using namespace CrossCreaseLive;

static std::atomic<u32> frame_number{0};

static s64 Micros() {
    return std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - capture_start).count();
}

void Datagram(char direction, const void* data, size_t size) {
    static std::atomic<u32> packets{0};
    const auto frame = frame_number.load(std::memory_order_relaxed);
    if (!frame || frame > 7200 || !clock_key.load() || !data || size < 8 || size > 65535 ||
        packets.fetch_add(1, std::memory_order_relaxed) >= 12288) {
        return;
    }
    LOG_WARNING(Core, "CCD2 N {} {} {} {} {:016x}", Micros(), frame, direction, size,
                XXH3_64bits(data, size));
}

struct SyncRecord {
    u8 packet;
    u8 reserved[3];
    u32 checksum;
    u32 timer;
};
static_assert(sizeof(SyncRecord) == 12);

struct SyncFailure {
    SyncRecord reference;
    SyncRecord peer;
    u32 reason;
};

struct SyncHistory {
    std::array<std::array<u32, 4>, 41> positions;
    u32 countdown;
    u32 timer;
    u32 checksum;
};
static_assert(sizeof(SyncHistory) == 0x29c);

template <typename T>
static bool ReadField(u64 object, u64 offset, T& value) {
    return object && ReadGuest(object + offset, &value, sizeof(value));
}

// Only the SimThread fallback path supplies numeric SIMD operands. Keep logging
// and formatting off that thread and bound the work on each display frame.
struct DropCall {
    u32 site, control, ticks;
    u32 in[4], out[4];
};
constexpr u32 DropCapacity = 32768;
struct Projection {
    u32 ordinal, slot;
    s32 multiplier;
    u32 target[3], origin[3], motion[3];
};

struct GoalSource {
    u32 index;
    std::array<u32, 3> position, motion;
    // Two orientation fields, movement heading (radians), speed.
    std::array<u32, 4> direction{};
    bool has_direction{};
    bool operator==(const GoalSource&) const = default;
};

struct GoalEvent {
    u32 ordinal, site, previous, previous_site, ticks, counter, countdown;
    std::array<GoalSource, 2> sources;
};

struct HeadingWrite {
    u32 counter;
    std::array<u32, 38> values;
};

struct DestinationTrace {
    u32 counter{}, mask{};
    std::array<u32, 87> values{};
};

struct DropWindow {
    std::array<DestinationTrace, 2> sources{};
    std::array<std::array<DestinationTrace, 16>, 2> targets{};
    std::array<u32, 2> target_count{};
    std::array<std::array<HeadingWrite, 16>, 2> writes;
    std::array<u32, 2> write_count{};
    bool writes_logged{};
    std::array<GoalEvent, 1024> changes;
    u32 change_count{}, changes_written{}, skipped{}, last_sample{}, last_site{};
    std::array<Projection, 8192> projections;
    u32 captured{}, written{};
    std::array<DropCall, DropCapacity> calls;
    u32 total{}, match{}, attempt{}, frame{}, emitted{};
};
static std::mutex drop_mutex;
static std::atomic<bool> recording{false};
static std::array<DropWindow, 2> drops{};
static u32 frozen{};

#if defined(_WIN32)
static std::atomic<u32> heading_attempt{};

static void SetHeadingWindow(u32 attempt) {
    if (heading_attempt.exchange(attempt) != attempt) {
        Core::SetHeadingCapture(attempt != 0);
    }
}

// The layout of the running version; set before any capture can start.
static const Layout& Known() {
    return *capture_layout.load(std::memory_order_relaxed);
}

static int DestinationSide(u64 image, u64 destination, u64 expected_player) {
    std::array<u64, 2> teams{};
    if (!destination || !ReadField(image, Known().teams, teams)) {
        return -1;
    }
    for (int i = 0; i < 2; ++i) {
        u64 player{}, data{}, target{};
        if (ReadField(teams[i], 0x288, player) && (!expected_player || expected_player == player) &&
            ReadField(player, 0x78, data) && ReadField(data, 0x58, target) && target == destination) {
            return i;
        }
    }
    return -1;
}

static void RecordDestination(const CONTEXT& c, u32 site, u32 attempt, u64 image) {
    struct Pending {
        u64 frame, target;
        u32 attempt;
        int side;
        DestinationTrace trace;
    };
    static thread_local Pending producer{}, consumer{};
    const bool upstream = site >= 0x410000;
    auto& p = upstream ? producer : consumer;
    auto& e = p.trace;
    auto& v = e.values;
    const auto take = [&](int index, int reg, int count = 3) {
        std::memcpy(&v[index], &c.FltSave.XmmRegisters[reg], sizeof(u32) * count);
    };
    if (site == 0x41fdcc || site == 0x3d1446) {
        p = {};
        const auto target = upstream ? c.R15 : c.R10;
        const int side = DestinationSide(image, target, upstream ? 0 : c.R15);
        if (side < 0 || !ReadField(image, Known().counter, e.counter)) {
            return;
        }
        p.frame = c.Rbp;
        p.target = target;
        p.side = side;
        p.attempt = attempt;
    }
    if (p.attempt != attempt || p.frame != c.Rbp) {
        return;
    }
    switch (site) {
    case 0x41fdcc:
        take(0, 3);
        take(3, 0);
        if (ReadGuest(c.Rbp - 0x180, &v[6], 12)) e.mask |= 1;
        break;
    case 0x420ab9:
        take(72, 0, 1);
        take(73, 1, 1);
        take(74, 2, 1);
        e.mask |= 1u << 16;
        break;
    case 0x420b01:
        take(75, 0, 1);
        take(76, 1, 1);
        e.mask |= 1u << 17;
        break;
    case 0x420b1a:
        take(77, 0, 1);
        e.mask |= 1u << 18;
        break;
    case 0x420b37:
        take(78, 0, 1);
        e.mask |= 1u << 19;
        break;
    case 0x420b47:
        take(79, 0, 1);
        e.mask |= 1u << 20;
        break;
    case 0x420b7a:
        take(80, 11, 1);
        take(81, 9, 1);
        e.mask |= 1u << 21;
        break;
    case 0x420bca:
        take(82, 0, 1);
        e.mask |= 1u << 22;
        break;
    case 0x420c02:
        // R13 indexes the table at +420beb. Only retain a small numeric selector.
        if (c.R13 <= 255) {
            v[85] = std::bit_cast<u32>(static_cast<float>(c.R13));
            take(86, 0, 1);
            e.mask |= 1u << 24;
        }
        break;
    case 0x423222:
        take(83, 1, 1);
        if (ReadGuest(c.Rbp - 0xf0, &v[84], 4)) e.mask |= 1u << 23;
        break;
    case 0x423253:
        take(9, 1, 1);
        take(10, 0, 1);
        e.mask |= 2;
        break;
    case 0x423fa6:
        take(11, 0);
        e.mask |= 4;
        break;
    case 0x4250f8:
        take(14, 1);
        take(17, 3);
        take(20, 9);
        e.mask |= 8;
        break;
    case 0x42512c:
        take(23, 1);
        e.mask |= 16;
        break;
    case 0x4259ee:
        take(26, 9);
        take(29, 11);
        take(32, 5, 1);
        take(33, 1, 1);
        e.mask |= 32;
        break;
    case 0x425ab8: {
        p.attempt = 0;
        if (c.R15 != p.target || !ReadGuest(c.Rbp - 0x140, &v[37], 12)) return;
        take(34, 9);
        e.mask |= 64;
        for (size_t i = 0; i < v.size(); ++i) {
            if ((v[i] & 0x7fffffffu) > 0x47800000u) return;
        }
        std::lock_guard lock{drop_mutex};
        if (frozen < drops.size() && heading_attempt.load() == attempt) {
            drops[frozen].sources[p.side] = e;
        }
        break;
    }
    case 0x3d1446: {
        take(40, 0);
        take(43, 1);
        take(46, 3);
        std::lock_guard lock{drop_mutex};
        if (frozen < drops.size() && heading_attempt.load() == attempt) {
            const auto& src = drops[frozen].sources[p.side];
            if (src.counter == e.counter && (src.mask & 64) &&
                std::equal(src.values.begin() + 34, src.values.begin() + 40, v.begin() + 40)) {
                std::copy_n(src.values.begin(), 40, v.begin());
                std::copy(src.values.begin() + 72, src.values.end(), v.begin() + 72);
                e.mask = src.mask;
            }
        }
        e.mask |= 128;
        break;
    }
    case 0x3d149d:
        take(49, 3);
        take(52, 0, 1);
        e.mask |= 256;
        break;
    case 0x3d29fc:
        take(53, 0, 1);
        if (ReadField(c.Rax, c.Rcx * 4, v[54])) e.mask |= 512;
        break;
    case 0x3d2a19:
        take(55, 0, 1);
        take(56, 1, 1);
        take(57, 3, 1);
        take(58, 10, 1);
        e.mask |= 1024;
        break;
    case 0x3d2a26:
        take(59, 4, 1);
        take(60, 2);
        e.mask |= 2048;
        break;
    case 0x3d2a30:
        take(63, 0);
        e.mask |= 4096;
        break;
    case 0x3d2ae0:
        take(66, 3, 1);
        take(67, 2, 1);
        e.mask |= 8192;
        break;
    case 0x3d32d1:
        take(68, 0, 1);
        e.mask |= 16384;
        break;
    case 0x3d4c6f: {
        p.attempt = 0;
        u32 counter{};
        if (c.Rcx != p.target || !ReadField(image, Known().counter, counter) ||
            counter != e.counter || DestinationSide(image, c.Rcx, c.R15) != p.side) return;
        take(69, 7);
        e.mask |= 32768;
        for (size_t i = 40; i < v.size(); ++i) {
            if ((v[i] & 0x7fffffffu) > 0x47800000u) return;
        }
        std::lock_guard lock{drop_mutex};
        if (frozen < drops.size() && heading_attempt.load() == attempt) {
            auto& w = drops[frozen];
            auto& count = w.target_count[p.side];
            if (count < w.targets[p.side].size()) w.targets[p.side][count++] = e;
        }
        break;
    }
    }
}

void RecordHeading(const void* context, u32 site) {
    const auto attempt = heading_attempt.load();
    if (!attempt || !capture_layout.load()) {
        return;
    }
    const auto& c = *static_cast<const CONTEXT*>(context);
    const auto image = base.load();
    if (site < 0x3d7179 || (site >= 0x410000 && site < 0x7bbb70)) {
        RecordDestination(c, site, attempt, image);
        return;
    }
    struct Pending {
        u64 state, frame;
        u32 attempt, side, stage;
        HeadingWrite event;
    };
    static thread_local Pending p{};
    auto& e = p.event;
    auto& v = e.values;
    const auto take = [&](int index, int reg, int count = 3) {
        std::memcpy(&v[index], &c.FltSave.XmmRegisters[reg], sizeof(u32) * count);
    };
    if (site == 0x3d7179) {
        p = {};
        if (c.Rax != c.R15) {
            return;
        }
        std::array<u64, 2> teams{};
        if (!ReadField(image, Known().teams, teams)) {
            return;
        }
        for (u32 side = 0; side < teams.size(); ++side) {
            u64 player{}, state{}, table{};
            if (!ReadField(teams[side], 0x288, player) || player != c.Rdi ||
                !ReadField(player, 0x30, state) || state != c.R15 ||
                !ReadField(state, 0, table) || table != image + Known().motion) {
                continue;
            }
            if (!ReadField(image, Known().counter, e.counter) ||
                !ReadGuest(state + 0x30, &v[3], 12) || !ReadGuest(state + 0x50, &v[6], 12)) {
                return;
            }
            take(0, 2);
            take(35, 0, 1);
            take(36, 1, 1);
            p.state = state;
            p.frame = c.Rbp;
            p.attempt = attempt;
            p.side = side;
            p.stage = 1;
            return;
        }
        return;
    }
    if (p.attempt != attempt || !p.stage || p.frame != c.Rbp || p.state != c.R15) {
        return;
    }
    // Require one ordered chain on one worker, through the verified virtual call.
    if (site == 0x3d71f0 && p.stage == 1) {
        take(9, 2);
        take(12, 5, 1);
        take(13, 3, 1);
    } else if (site == 0x3d7202 && p.stage == 2) {
        take(14, 2);
    } else if (site == 0x3d720b && p.stage == 3) {
        take(17, 5);
        take(37, 3, 1);
    } else if (site == 0x3d7321 && p.stage == 4) {
        take(20, 0);
    } else if (site == 0x3d7640 && p.stage == 5) {
        take(23, 1);
        take(26, 0, 1);
    } else if (site == 0x3d7684 && p.stage == 6) {
        if (!ReadGuest(c.Rbp - 0x50, &v[27], 12)) {
            p.stage = 0;
            return;
        }
    } else if (site == 0x7bbda1 || site == 0x7bc0bf) {
        u64 caller{};
        if (c.Rdi != p.state || !ReadField(c.Rsp, 0, caller) ||
            caller != image + Known().heading_return) {
            return;
        }
        if (site == 0x7bbda1 && p.stage == 7) {
            take(30, 0, 1);
        } else if (site == 0x7bc0bf) {
            const bool ratio = p.stage == 8;
            p.stage = 0;
            u32 counter{};
            take(32, 8);
            if (!ratio || !ReadField(p.state, 0x88, v[31]) ||
                !ReadField(image, Known().counter, counter) || counter != e.counter ||
                (v[31] & 0x7fffffffu) > 0x41000000u) {
                return;
            }
            for (size_t i = 0; i < v.size(); ++i) {
                if (i != 30 && (v[i] & 0x7fffffffu) > 0x47800000u) {
                    return;
                }
            }
            std::lock_guard lock{drop_mutex};
            if (recording.load() && frozen < drops.size() && frozen + 1 == attempt) {
                auto& w = drops[frozen];
                auto& count = w.write_count[p.side];
                if (count < w.writes[p.side].size()) {
                    w.writes[p.side][count++] = e;
                }
            }
            return;
        } else {
            return;
        }
    } else {
        return;
    }
    ++p.stage;
}

// Observe the objects copied into both projection loops (source_code). Require membership in the native sync array on every read.
static void CaptureGoalSources(DropWindow& window, const DropCall& call) {
    const auto image = base.load();
    static const bool supported = [image] {
        return std::ranges::all_of(Known().source_code,
                                   [&](const auto& code) { return HasCode(image, code); });
    }();
    if (!supported || call.ticks < 35910 || call.ticks > 36000) {
        return;
    }
    static const bool direction_supported = [image] {
        return std::ranges::all_of(Known().direction_code,
                                   [&](const auto& code) { return HasCode(image, code); });
    }();
    // Increase sampling before the first clock change. Movement starts at 20:00.
    const u32 stride = window.captured ? 16 : (call.ticks == 36000 ? 4 : 1);
    if ((window.total - 1) % stride != 0) {
        return;
    }
    GoalEvent e{};
    e.ordinal = window.total;
    e.site = call.site;
    e.previous = window.last_sample;
    e.previous_site = window.last_site;
    e.ticks = call.ticks;
    std::array<u64, 2> teams{};
    std::array<u64, 40> entities{};
    if (!ReadField(image, Known().teams, teams) || !ReadField(image, Known().entities, entities) ||
        !ReadField(image, Known().counter, e.counter) || !ReadField(image, Known().countdown, e.countdown)) {
        ++window.skipped;
        return;
    }
    for (size_t side = 0; side < teams.size(); ++side) {
        u64 player{}, state{};
        if (!ReadField(teams[side], 0x288, player) || !player) {
            ++window.skipped;
            return;
        }
        const auto it = std::find(entities.begin(), entities.end(), player);
        auto& source = e.sources[side];
        if (it == entities.end() || !ReadField(player, 0x30, state) ||
            !ReadField(state, 0x30, source.position) || !ReadField(state, 0x50, source.motion)) {
            ++window.skipped;
            return;
        }
        source.index = static_cast<u32>(it - entities.begin()) + 1;
        u64 table{};
        std::array<u32, 3> angles{};
        u32 speed{};
        if (direction_supported && ReadField(state, 0, table) && table == image + Known().motion &&
            ReadField(state, 0x80, angles) && ReadField(state, 0x90, speed) &&
            (speed & 0x7fffffffu) <= 0x42000000u &&
            std::all_of(angles.begin(), angles.end(),
                        [](u32 v) { return (v & 0x7fffffffu) <= 0x41800000u; })) {
            source.direction = {angles[0], angles[1], angles[2], speed};
            source.has_direction = true;
        }
        for (size_t i = 0; i < 3; ++i) {
            if ((source.position[i] & 0x7fffffffu) > 0x42000000u ||
                (source.motion[i] & 0x7fffffffu) > 0x42000000u) {
                ++window.skipped;
                return;
            }
        }
    }
    window.last_sample = e.ordinal;
    window.last_site = e.site;
    if (window.change_count) {
        const auto& last = window.changes[(window.change_count - 1) % window.changes.size()];
        if (last.sources == e.sources && last.ticks == e.ticks && last.counter == e.counter &&
            last.countdown == e.countdown) {
            return;
        }
    }
    window.changes[window.change_count++ % window.changes.size()] = e;
}

// The two distance loops advance RSI by 16 and leave their
// source addresses live at VRSQRTPS. Never serialize the addresses.
static void CaptureProjection(DropWindow& window, const CONTEXT& c, u32 site) {
    if (window.captured == window.projections.size()) {
        return;
    }
    const bool first = site == Known().distance_site[0];
    const auto slot = first ? c.Rax : c.Rdi;
    const auto target = first ? c.Rdi : c.Rax;
    const auto parameter = first ? c.Rcx : c.Rdx;
    if (slot >= 7 || !target || !parameter || !c.Rsi) {
        return;
    }
    const auto image = base.load();
    static const bool supported = [image] {
        return std::ranges::all_of(Known().distance_code,
                                   [&](const auto& code) { return HasCode(image, code); });
    }();
    if (!supported) {
        return;
    }
    auto& p = window.projections[window.captured];
    if (!ReadField(parameter, 0x34, p.multiplier) || !ReadField(target, 0, p.target) ||
        !ReadField(c.Rsi, 0, p.origin) || !ReadField(c.Rsi, 0x70, p.motion)) {
        return;
    }
    p.slot = static_cast<u32>(slot);
    p.ordinal = window.total;
    ++window.captured;
}
#endif

void RecordDrop(const void* context, u32 site, bool root, u32 control, const u32* in,
                const u32* out) {
    if (!recording.load(std::memory_order_relaxed) || site >= 0x80000000u) {
        return;
    }
    std::lock_guard lock{drop_mutex};
    if (!recording.load() || frozen >= drops.size()) {
        return;
    }
    auto& window = drops[frozen];
    auto& call = window.calls[window.total++ % DropCapacity];
    call.site = site | (root ? 0x80000000u : 0);
    call.control = control;
    const auto* layout = capture_layout.load();
    if (!layout || !ReadGuest(base.load() + layout->ticks, &call.ticks, sizeof(call.ticks)) ||
        call.ticks > 216000) {
        call.ticks = UINT32_MAX;
    }
#if defined(_WIN32)
    if (layout) {
        CaptureGoalSources(window, call);
    }
    if (layout && root && (site == layout->distance_site[0] || site == layout->distance_site[1]) &&
        (call.ticks == 35940 || call.ticks == 35910)) {
        CaptureProjection(window, *static_cast<const CONTEXT*>(context), site);
    }
#endif
    std::memcpy(call.in, in, sizeof(call.in));
    std::memcpy(call.out, out, sizeof(call.out));
}

static void UpdateDrops(u32 match, u32 frame, const Sample& sample) {
    static u32 attempt{};
    static bool moving{};
    if (frozen < drops.size()) {
        if (match == 1 && sample.period == 0 && sample.ticks == 36000 && !recording.load()) {
            std::lock_guard lock{drop_mutex};
            attempt = frozen + 1;
            auto& current = drops[frozen];
            current.total = current.captured = current.change_count = current.skipped = 0;
            current.last_sample = current.last_site = 0;
            moving = false;
            recording.store(true);
#if defined(_WIN32)
            SetHeadingWindow(attempt);
#endif
        }
        moving |= sample.ticks < 36000;
        if (recording.load() && (sample.ticks <= 35910 || (moving && sample.ticks == 36000) ||
                                 match != 1 || frame == 7200)) {
            std::lock_guard lock{drop_mutex};
            recording.store(false);
#if defined(_WIN32)
            SetHeadingWindow(0);
#endif
            auto& window = drops[frozen++];
            window.match = 1;
            window.attempt = attempt;
            window.frame = frame;
        }
    }
    for (u32 n = 0; n < frozen; ++n) {
        auto& window = drops[n];
        if (!window.writes_logged) {
            window.writes_logged = true;
            for (u32 side = 0; side < 2; ++side) {
                for (u32 i = 0; i < window.target_count[side]; ++i) {
                    const auto& e = window.targets[side][i];
                    std::string hex;
                    for (auto v : e.values) fmt::format_to(std::back_inserter(hex), "{:08x}", v);
                    LOG_WARNING(Core, "CCD8 T {} {} {} {} {} {:07x} {}", window.attempt, side,
                                window.target_count[side], i, e.counter, e.mask, hex);
                }
                for (u32 i = 0; i < window.write_count[side]; ++i) {
                    const auto& e = window.writes[side][i];
                    std::string hex;
                    for (auto v : e.values) fmt::format_to(std::back_inserter(hex), "{:08x}", v);
                    LOG_WARNING(Core, "CCD7 H {} {} {} {} {} {}", window.attempt, side,
                                window.write_count[side], i, e.counter, hex);
                }
            }
        }
        const u32 retained = std::min(window.change_count, static_cast<u32>(window.changes.size()));
        for (int batch = 0; batch < 16 && window.changes_written < retained; ++batch) {
            const auto idx = window.change_count - retained + window.changes_written++;
            const auto& e = window.changes[idx % window.changes.size()];
            std::string hex;
            auto it = std::back_inserter(hex);
            for (const auto& source : e.sources) {
                fmt::format_to(it, "{:08x}", source.index);
                for (u32 v : source.position) fmt::format_to(it, "{:08x}", v);
                for (u32 v : source.motion) fmt::format_to(it, "{:08x}", v);
            }
            if (e.sources[0].has_direction && e.sources[1].has_direction) {
                for (const auto& source : e.sources) {
                    for (u32 v : source.direction) fmt::format_to(it, "{:08x}", v);
                }
            }
            LOG_WARNING(Core, "CCD6 G {} {} {} {} {} {:08x} {} {:08x} {} {} {} {}",
                        window.attempt, window.change_count, idx, window.skipped, e.ordinal,
                        e.site, e.previous, e.previous_site, e.ticks, e.counter, e.countdown, hex);
        }
        for (int batch = 0; batch < 12 && window.written < window.captured; ++batch) {
            std::string hex;
            hex.reserve(960);
            for (int i = 0; i < 10 && window.written < window.captured; ++i) {
                const auto& p = window.projections[window.written++];
                auto it = std::back_inserter(hex);
                fmt::format_to(it, "{:08x}{:08x}{:08x}", p.ordinal, p.slot,
                               static_cast<u32>(p.multiplier));
                for (u32 v : p.target) fmt::format_to(it, "{:08x}", v);
                for (u32 v : p.origin) fmt::format_to(it, "{:08x}", v);
                for (u32 v : p.motion) fmt::format_to(it, "{:08x}", v);
            }
            LOG_WARNING(Core, "CCD5 P {} {} {}", window.attempt, window.captured, hex);
        }
        const u32 size = std::min(window.total, DropCapacity);
        for (int batch = 0; batch < 32 && window.emitted < size; ++batch) {
            const u32 start = window.emitted;
            std::string hex;
            hex.reserve(1056);
            while (window.emitted < size && window.emitted - start < 12) {
                const auto& c = window.calls[(window.total - size + window.emitted++) % DropCapacity];
                auto it = std::back_inserter(hex);
                fmt::format_to(it, "{:08x}{:08x}{:08x}", c.site, c.control, c.ticks);
                for (u32 v : c.in) fmt::format_to(it, "{:08x}", v);
                for (u32 v : c.out) fmt::format_to(it, "{:08x}", v);
            }
            LOG_WARNING(Core, "CCD4 D {} {} {} {} {} {}", window.match, window.attempt,
                        window.frame, window.total, start, hex);
        }
    }
}

static void CaptureSync(u64 origin, const Layout& l, u32 match, u32 frame, s32 ticks) {
    static u32 last_match{}, attempt{}, previous{}, failures{}, sent{}, events{};
    if (match != last_match) {
        last_match = match;
        attempt = 1;
        previous = failures = 0;
    }
    const auto tracker = sync_tracker.load();
    u64 table{}, manager{}, sender{}, receiver{};
    u32 count{}, index{};
    if (!ReadField(tracker, 0, table) || table != origin + l.sync_table ||
        !ReadField(tracker, 0x18, manager) || !ReadField(manager, 0x88, sender) ||
        !ReadField(manager, 0x90, receiver) || !ReadField(manager, 0x98, count) ||
        !ReadField(sender, 0x3c10, index) || index >= 1280) {
        return;
    }
    if (receiver && count > failures && events < 32) {
        SyncFailure failure{};
        u64 setting{};
        u32 limit{};
        if (ReadField(receiver, 0x2d0a0, failure) && failure.reason >= 2 &&
            failure.reason <= 4 && ReadField(origin, l.sync_limit, setting) &&
            ReadField(setting, 0x34, limit)) {
            const auto& a = failure.reference;
            const auto& b = failure.peer;
            LOG_WARNING(Core, "CCD3 E {} {} {} {} {} {} {} {:08x} {} {} {:08x} {}",
                        frame, match, count, limit, ticks, failure.reason, a.packet, a.checksum,
                        a.timer, b.packet, b.checksum, b.timer);
            failures = count;
            ++events;
        }
    }
    if (sent >= 512 || index == previous) {
        return;
    }
    if (index < previous) {
        ++attempt;
        previous = 0;
    }
    if (!index) {
        return;
    }
    SyncRecord record{};
    SyncHistory history{};
    u32 next{}, verify{};
    if (!ReadField(sender, l.sync_next, next) || next >= 3 ||
        !ReadField(sender, 0x10 + index * sizeof(record), record) ||
        !ReadField(sender, l.sync_history + ((next + 2) % 3) * 0x2a0, history) ||
        !ReadField(sender, 0x3c10, verify) || verify != index) {
        return;
    }
    // Never export padding, addresses or stale history from a skipped checksum.
    std::string hex;
    if (record.checksum == history.checksum && record.timer == history.timer) {
        hex.reserve(984);
        for (const auto& xyz : history.positions) {
            fmt::format_to(std::back_inserter(hex), "{:08x}{:08x}{:08x}", xyz[0], xyz[1], xyz[2]);
        }
    } else {
        hex = "-";
        history.countdown = 0;
    }
    LOG_WARNING(Core, "CCD3 S {} {} {} {} {} {} {:08x} {} {:08x} {}", frame, match, attempt,
                ticks, index, record.packet, record.checksum, record.timer, history.countdown, hex);
    previous = index;
    ++sent;
}

void Frame() {
    const auto* l = capture_layout.load();
    const u32 match = g_match.load();
    if (!l || !match || frame_number.load() >= 7201) {
        recording.store(false, std::memory_order_relaxed);
#if defined(_WIN32)
        SetHeadingWindow(0);
#endif
        return;
    }
    const auto frame = ++frame_number;
    if (frame > 7200) {
        return;
    }
    const auto us = Micros();
    const auto origin = base.load();
    Sample sample;
    if (!ReadSample(origin, *l, &sample)) {
        return;
    }
    UpdateDrops(match, frame, sample);
    CaptureSync(origin, *l, match, frame, sample.ticks);
    // Preserve float bits for exact comparisons and slot order even for absent players.
    std::array<u32, 45> values{};
    u32 mask = 0;
    const auto position = [&](int slot, u64 offset) {
        float pos[3]{};
        if (ReadGuest(origin + offset, pos, sizeof(pos)) && Plausible(pos[0], pos[2]) &&
            std::isfinite(pos[1]) && std::fabs(pos[1]) < 32.0f) {
            mask |= 1u << slot;
            for (int i = 0; i < 3; ++i) {
                values[slot * 3 + i] = std::bit_cast<u32>(pos[i]);
            }
        }
    };
    position(0, l->puck);
    position(1, l->home_goalie);
    position(2, l->away_goalie);
    for (int i = 0; i < SKATER_SLOTS; ++i) {
        const auto at = l->skaters + i * SKATER_SIZE;
        u8 active = 0;
        u64 head = 0;
        s32 side = -1;
        if (ReadGuest(origin + at, &head, 8) && head &&
            ReadGuest(origin + at + SKATER_ON_ICE, &active, 1) && active &&
            ReadGuest(origin + at + SKATER_TEAM, &side, 4) && side == i / 6) {
            position(3 + i, at + SKATER_POS);
        }
    }
    s32 end_ticks;
    if (!(mask & 1) || !ReadGuest(origin + l->ticks, &end_ticks, 4) ||
        end_ticks != sample.ticks || match != g_match.load()) {
        return;
    }
    std::string hex;
    hex.reserve(360);
    for (const auto value : values) {
        fmt::format_to(std::back_inserter(hex), "{:08x}", value);
    }
    LOG_WARNING(Core, "CCD2 F {} {} {} {} {} {} {} {} {:016x} {}", us, frame, match,
                sample.period, sample.ticks, random_calls.load(), last_math.load(), mask,
                XXH3_64bits(values.data(), sizeof(values)), hex);
}
} // namespace CrossCrease::Desync
