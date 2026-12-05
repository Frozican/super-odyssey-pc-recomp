#include "odyssey/recompiler/analyzer.hpp"
#include "odyssey/recompiler/aarch64_decoder.hpp"
namespace odyssey::recompiler {
std::vector<Instruction> Analyzer::analyze(const core::BinaryImage& image,
                                           std::uint64_t base_address) const {
    AArch64Decoder decoder;
    std::vector<Instruction> result;
    result.reserve(image.size() / 4);
    for (std::size_t offset = 0; offset + 4 <= image.size(); offset += 4)
        result.push_back(decoder.decode(image.read_u32_le(offset), base_address + offset));
    return result;
}
}
