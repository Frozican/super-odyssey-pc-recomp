#pragma once
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <span>
#include <string>
#include <vector>

namespace odyssey::core {
class BinaryImage {
public:
    static BinaryImage load(const std::filesystem::path& path);
    explicit BinaryImage(std::vector<std::uint8_t> bytes);
    [[nodiscard]] std::size_t size() const noexcept;
    [[nodiscard]] std::span<const std::uint8_t> bytes() const noexcept;
    [[nodiscard]] std::uint32_t read_u32_le(std::size_t offset) const;
private:
    std::vector<std::uint8_t> bytes_;
};
}
