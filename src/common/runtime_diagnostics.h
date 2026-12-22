// SPDX-FileCopyrightText: Copyright 2026 CrossCrease
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <atomic>
#include <cstdint>
#include <string>
#include <string_view>

namespace Common::Log {

struct RuntimeCounters {
    std::atomic_uint64_t ticks{}, texture_bytes{}, pressure_ticks{}, downloads{};
    std::atomic_uint64_t mounts{}, unmounts{}, budget{}, pressure_threshold{};
};
inline RuntimeCounters runtime_counters;

void RecordGame(std::string_view id, std::string_view version);
void RecordDevice(std::string_view model, std::string_view driver, std::string_view api);
void RecordGuestStart();
std::string RuntimeSnapshot(bool crash);

} // namespace Common::Log
