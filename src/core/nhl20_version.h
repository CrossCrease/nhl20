// SPDX-FileCopyrightText: Copyright 2026 CrossCrease
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <array>
#include <string_view>

#include "common/elf_info.h"

// The NHL 20 versions whose program addresses this runtime knows. Every update moves code and data,
// so each feature that reads or patches the game keeps one row (or column) per version, in this
// order. An unknown version gets none of them: the feature stays off and says so in the log.
namespace CrossCrease::Nhl20 {

constexpr std::array<std::string_view, 2> VERSIONS{"01.00", "01.20"};

constexpr int VersionIndex(std::string_view app_ver) {
    for (size_t i = 0; i < VERSIONS.size(); i++) {
        if (VERSIONS[i] == app_ver) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Row of the running game's version (its APP_VER), -1 when the version is unknown.
inline int RunningVersion() {
    return VersionIndex(Common::ElfInfo::Instance().AppVer());
}

} // namespace CrossCrease::Nhl20
