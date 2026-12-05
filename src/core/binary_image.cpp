#include "odyssey/core/binary_image.hpp"
#include <fstream>
#include <stdexcept>

namespace odyssey::core {
BinaryImage BinaryImage::load(const std::filesystem::path& path) {
    std::ifstream stream(path, std::ios::binary);
    if (!stream) throw std::runtime_error("Could not open input file: " + path.string());
    std::vector<std::uint8_t> data((std::istreambuf_iterator<char>(stream)), {});
    return BinaryImage(std::move(data));
}
BinaryImage::BinaryImage(std::vector<std::uint8_t> bytes) : bytes_(std::move(bytes)) {}
std::size_t BinaryImage::size() const noexcept { return bytes_.size(); }
std::span<const std::uint8_t> BinaryImage::bytes() const noexcept { return bytes_; }
std::uint32_t BinaryImage::read_u32_le(std::size_t offset) const {
    if (offset > bytes_.size() || bytes_.size() - offset < 4)
        throw std::out_of_range("32-bit read exceeds image bounds");
    return static_cast<std::uint32_t>(bytes_[offset])
        | (static_cast<std::uint32_t>(bytes_[offset + 1]) << 8)
        | (static_cast<std::uint32_t>(bytes_[offset + 2]) << 16)
        | (static_cast<std::uint32_t>(bytes_[offset + 3]) << 24);
}
}
