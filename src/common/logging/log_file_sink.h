// SPDX-FileCopyrightText: Copyright 2025-2026 shadPS4 Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <memory>
#include <string_view>
#include <spdlog/common.h>
#include <spdlog/details/log_msg.h>
#include <spdlog/formatter.h>
#include <spdlog/sinks/base_sink.h>

namespace Common::Log {
static constexpr unsigned long long UNLIMITED_SIZE = 0;

class LogFileSink final : public spdlog::sinks::base_sink<std::mutex> {
public:
    LogFileSink(const spdlog::filename_t& filename, std::string_view header) {
        if (!header.empty()) {
            header_.append(header.data(), header.data() + header.size());
        }
        file_.open(filename, false);
        WriteHeader();
    }

    void OpenSession(unsigned long long limit, bool append) {
        std::lock_guard lock{this->mutex_};
        if (!append) {
            file_.reopen(true);
            WriteHeader();
        }
        limit_ = limit;
        size_ = 0;
    }

    void WriteDiagnostic(std::string_view text, bool essential) try {
        std::lock_guard lock{this->mutex_};
        if (!essential && limit_ != UNLIMITED_SIZE && size_ >= limit_) {
            return;
        }
        spdlog::memory_buf_t line;
        line.append(text.data(), text.data() + text.size());
        line.push_back('\n');
        file_.write(line);
        file_.flush();
        size_ += line.size();
    } catch (const spdlog::spdlog_ex&) {
        // A full disk must not turn a periodic status write into a runtime crash.
    }

protected:
    void sink_it_(const spdlog::details::log_msg& msg) override {
        if (limit_ == UNLIMITED_SIZE || size_ < limit_ ||
            msg.log_level == spdlog::level::critical) {
            spdlog::memory_buf_t formatted;
            this->formatter_->format(msg, formatted);
            file_.write(formatted);
            size_ += formatted.size();
            if (msg.log_level == spdlog::level::critical) {
                file_.flush();
            }
        }
    }

    void flush_() override {
        file_.flush();
    }

private:
    void WriteHeader() {
        file_.write(header_);
        file_.flush();
    }

    spdlog::details::file_helper file_;
    spdlog::memory_buf_t header_;
    unsigned long long limit_ = UNLIMITED_SIZE;
    unsigned long long size_ = 0;
};
} // namespace Common::Log
