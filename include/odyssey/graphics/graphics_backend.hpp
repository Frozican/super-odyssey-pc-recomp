#pragma once
#include <cstdint>
#include <string_view>

namespace odyssey::graphics {
struct Extent { std::uint32_t width{}, height{}; };
enum class PixelFormat { Rgba8, Bgra8, Rgba16Float };
class GraphicsBackend {
public:
    virtual ~GraphicsBackend() = default;
    [[nodiscard]] virtual std::string_view name() const noexcept = 0;
    virtual bool initialize(void* native_window, Extent initial_extent) = 0;
    virtual bool begin_frame() = 0;
    virtual bool present() = 0;
    virtual void resize(Extent extent) = 0;
    virtual void shutdown() noexcept = 0;
};
}
