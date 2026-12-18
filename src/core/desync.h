// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <atomic>
#include "common/types.h"

namespace CrossCrease::Desync {
inline std::atomic<bool> armed{false};
inline std::atomic<u64> base{0};
inline std::atomic<u64> clock_key{0};
} // namespace CrossCrease::Desync
