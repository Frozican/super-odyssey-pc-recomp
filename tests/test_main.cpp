#include "odyssey/core/binary_image.hpp"
#include "odyssey/recompiler/aarch64_decoder.hpp"
#include "odyssey/recompiler/analyzer.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>

static void require(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}
int main() {
    using namespace odyssey;
    const recompiler::AArch64Decoder decoder;
    require(decoder.decode(0xD503201F, 0).operation == recompiler::Operation::Nop, "NOP decode");
    require(decoder.decode(0xD65F03C0, 4).operation == recompiler::Operation::Return, "RET decode");
    require(decoder.decode(0x14000001, 8).immediate == 4, "B immediate decode");
    core::BinaryImage image({0x1F, 0x20, 0x03, 0xD5, 0xC0, 0x03, 0x5F, 0xD6});
    require(image.read_u32_le(0) == 0xD503201F, "little-endian read");
    const auto decoded = recompiler::Analyzer{}.analyze(image, 0x1000);
    require(decoded.size() == 2, "analysis word count");
    require(decoded[1].address == 0x1004, "instruction address");
    std::cout << "All tests passed.\n";
}
