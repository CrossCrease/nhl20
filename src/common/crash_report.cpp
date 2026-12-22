// SPDX-FileCopyrightText: Copyright 2026 shadPS4 Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#ifdef _WIN32
#include <windows.h>
#endif
#include <atomic>
#include <chrono>
#include <fstream>
#include <fmt/chrono.h>
#include <fmt/format.h>
#include "common/crash_report.h"
#include "common/path_util.h"
#include "common/runtime_diagnostics.h"
#include "common/scm_rev.h"

namespace Common {

void WriteCrashReport(std::string_view kind, std::string_view code, std::string_view where) {
    static std::atomic_flag written;
    if (written.test_and_set()) {
        return;
    }
    try {
        const auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
        std::ofstream file(FS::GetUserPath(FS::PathType::LogDir) / "crash.txt",
                           std::ios::binary | std::ios::trunc);
        file << fmt::format("format=1\nkind={}\ncode={}\naddress={}\ntime={:%Y-%m-%dT%H:%M:%SZ}\n"
                            "version={} {}\nlog={}\n",
                            kind, code, where, now, g_version, g_scm_desc, FS::LOG_FILE);
        file.flush();
        file << "snapshot=" << Log::RuntimeSnapshot(true) << '\n';
#ifdef _WIN32
        file << "thread_id=" << GetCurrentThreadId() << '\n';
        file.flush();
        if (kind == "assert") {
            void* frames[32]{};
            const auto count = CaptureStackBackTrace(1, 32, frames, nullptr);
            const auto base = GetModuleHandleW(nullptr);
            file << "runtime_rvas=";
            for (unsigned i = 0; i < count; ++i) {
                MEMORY_BASIC_INFORMATION info{};
                if (VirtualQuery(frames[i], &info, sizeof(info)) && info.AllocationBase == base) {
                    file << fmt::format(" {:#x}", reinterpret_cast<uintptr_t>(frames[i]) -
                                                      reinterpret_cast<uintptr_t>(base));
                }
            }
            file << '\n';
        }
#endif
    } catch (...) {
    }
}

} // namespace Common
