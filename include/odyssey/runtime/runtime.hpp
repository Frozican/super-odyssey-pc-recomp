#pragma once
#include <cstdint>
#include <string_view>

namespace odyssey::runtime {
enum class RuntimeState { Empty, Ready, Running, Paused, Stopped, Faulted };
class Runtime {
public:
    virtual ~Runtime() = default;
    [[nodiscard]] virtual RuntimeState state() const noexcept = 0;
    virtual bool initialize() = 0;
    virtual bool run_frame() = 0;
    virtual void pause() noexcept = 0;
    virtual void stop() noexcept = 0;
    [[nodiscard]] virtual std::string_view last_error() const noexcept = 0;
};
}
