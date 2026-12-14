// SPDX-FileCopyrightText: Copyright 2026 shadPS4 Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#include <algorithm>
#include <chrono>
#include <cstring>
#include <SDL3/SDL.h>
#include <common/logging/log.h>
#include <core/emulator_settings.h>
#include "audioin.h"
#include "audioin_backend.h"

namespace Libraries::AudioIn {

class SDLInPortBackend : public PortInBackend {
public:
    explicit SDLInPortBackend(const PortIn& port) : port(port) {
        SDL_AudioFormat sampleFormat = SDL_AUDIO_S16; // PS4 uses S16 format

        SDL_AudioSpec fmt;
        SDL_zero(fmt);
        fmt.format = sampleFormat;
        fmt.channels = static_cast<Uint8>(port.channels_num);
        fmt.freq = static_cast<int>(port.freq);

        std::string micDevStr = EmulatorSettings.GetSDLMicDevice();
        uint32_t devId = 0;
        if (micDevStr == "None") {
            nullDevice = true;
            LOG_INFO(Lib_AudioIn, "Audio input disabled by configuration");
        } else if (micDevStr == "Default Device") {
            devId = SDL_AUDIO_DEVICE_DEFAULT_RECORDING;
            LOG_INFO(Lib_AudioIn, "Using default audio input device");
        } else {
            try {
                devId = static_cast<uint32_t>(std::stoul(micDevStr));
                LOG_INFO(Lib_AudioIn, "Using audio input device ID: {}", devId);
            } catch (const std::exception& e) {
                nullDevice = true;
                LOG_WARNING(Lib_AudioIn, "Invalid device ID '{}', disabling input", micDevStr);
            }
        }

        if (!nullDevice) {
            stream = SDL_OpenAudioDeviceStream(devId, &fmt, nullptr, nullptr);
            if (stream) {
                if (SDL_ResumeAudioStreamDevice(stream)) {
                    LOG_INFO(Lib_AudioIn, "Audio input opened: {} Hz, {} channels, format {}",
                             port.freq, port.channels_num, static_cast<u32>(port.format));
                } else {
                    SDL_DestroyAudioStream(stream);
                    stream = nullptr;
                    LOG_ERROR(Lib_AudioIn, "Failed to resume audio input stream");
                }
            } else {
                LOG_ERROR(Lib_AudioIn, "Failed to open audio input device: {}", SDL_GetError());
            }
        }

        // Allocate internal buffer for null device simulation
        if (!stream) {
            const size_t bufferSize = port.samples_num * port.sample_size * port.channels_num;
            internal_buffer = std::malloc(bufferSize);
            if (internal_buffer) {
                // Fill with silence
                std::memset(internal_buffer, 0, bufferSize);
                LOG_INFO(Lib_AudioIn, "Created null audio input buffer of {} bytes", bufferSize);
            }
        }
    }

    ~SDLInPortBackend() override {
        if (stream) {
            SDL_DestroyAudioStream(stream);
        }
        if (internal_buffer) {
            std::free(internal_buffer);
            internal_buffer = nullptr;
        }
    }

    int Read(void* out_buffer) override {
        const int frameBytes = port.sample_size * port.channels_num;
        const int bytesToRead = port.samples_num * frameBytes;

        if (stream) {
            // A PS4 delivers one grain per call, paced by the device. Wait at most about one
            // grain (plus a little) for it; whatever the microphone has not delivered by then is
            // silence. Without the limit a silent or sleeping microphone (a wireless headset that
            // is switched off) kept the caller here for a second at a time while it held the
            // port, and the game's voice chat thread queued behind it.
            const auto grain = std::chrono::microseconds(
                port.freq ? (1000000ull * port.samples_num) / port.freq : 16000);
            const auto deadline = std::chrono::steady_clock::now() + grain + grain / 2;
            while (SDL_GetAudioStreamAvailable(stream) < bytesToRead &&
                   std::chrono::steady_clock::now() < deadline) {
                SDL_Delay(1);
            }

            const int available = SDL_GetAudioStreamAvailable(stream);
            const int wanted = std::min(bytesToRead, std::max(available, 0) / frameBytes * frameBytes);
            int bytesRead = 0;
            if (wanted > 0) {
                bytesRead = SDL_GetAudioStreamData(stream, out_buffer, wanted);
                if (bytesRead < 0) {
                    LOG_ERROR(Lib_AudioIn, "Audio input read error: {}", SDL_GetError());
                    bytesRead = 0;
                }
            }
            if (bytesRead < bytesToRead) {
                std::memset(static_cast<u8*>(out_buffer) + bytesRead, 0, bytesToRead - bytesRead);
            }
            return port.samples_num;
        } else if (internal_buffer) {
            // Return silence from null device buffer
            std::memcpy(out_buffer, internal_buffer, bytesToRead);
            return port.samples_num;
        } else {
            // No device available
            return 0;
        }
    }

    void Clear() override {
        if (stream) {
            SDL_ClearAudioStream(stream);
        }
    }
    bool IsAvailable() override {
        if (nullDevice) {
            return false;
        } else {
            return true;
        }
    }

private:
    const PortIn& port;
    SDL_AudioStream* stream = nullptr;
    void* internal_buffer = nullptr;
    bool nullDevice = false;
};

std::unique_ptr<PortInBackend> SDLAudioIn::Open(PortIn& port) {
    return std::make_unique<SDLInPortBackend>(port);
}

} // namespace Libraries::AudioIn