#pragma once
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>
#include <stdexcept>

namespace odyssey::runtime {
class GuestMemory {
public:
    explicit GuestMemory(std::size_t size) : bytes_(size) {}
    [[nodiscard]] std::size_t size() const noexcept { return bytes_.size(); }
    [[nodiscard]] std::span<std::uint8_t> view(std::size_t address, std::size_t length) {
        if (address > bytes_.size() || length > bytes_.size() - address)
            throw std::out_of_range("Guest memory access out of range");
        return {bytes_.data() + address, length};
    }
    [[nodiscard]] std::span<const std::uint8_t> view(std::size_t address, std::size_t length) const {
        if (address > bytes_.size() || length > bytes_.size() - address)
            throw std::out_of_range("Guest memory access out of range");
        return {bytes_.data() + address, length};
    }
private:
    std::vector<std::uint8_t> bytes_;
};
}
