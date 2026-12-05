#pragma once
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

namespace odyssey::audio {
struct AudioFormat { std::uint32_t sample_rate{48000}; std::uint16_t channels{2}; };
class AudioOutput {
public:
    virtual ~AudioOutput() = default;
    [[nodiscard]] virtual std::string_view name() const noexcept = 0;
    virtual bool initialize(AudioFormat format) = 0;
    virtual void submit(std::span<const float> interleaved_samples) = 0;
    virtual void flush() noexcept = 0;
    virtual void shutdown() noexcept = 0;
};
}
