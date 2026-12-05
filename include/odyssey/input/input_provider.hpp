#pragma once
#include <array>
#include <cstdint>
#include <string_view>

namespace odyssey::input {
enum class Button : std::uint8_t { A, B, X, Y, L, R, ZL, ZR, Plus, Minus, Up, Down, Left, Right, Count };
struct ControllerState {
    std::array<bool, static_cast<std::size_t>(Button::Count)> buttons{};
    float left_x{}, left_y{}, right_x{}, right_y{};
};
class InputProvider {
public:
    virtual ~InputProvider() = default;
    [[nodiscard]] virtual std::string_view name() const noexcept = 0;
    virtual bool initialize() = 0;
    [[nodiscard]] virtual ControllerState poll() = 0;
    virtual void shutdown() noexcept = 0;
};
}
