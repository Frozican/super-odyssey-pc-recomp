#include "odyssey/core/binary_image.hpp"
#include "odyssey/recompiler/aarch64_decoder.hpp"
#include "odyssey/recompiler/analyzer.hpp"
#include "odyssey/recompiler/control_flow_graph.hpp"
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
    require(decoder.decode(0x94000002, 0x1000).operation == recompiler::Operation::BranchLink, "BL decode");
    require(decoder.decode(0x54000040, 0x1000).operation == recompiler::Operation::ConditionalBranch, "B.cond decode");
    require(decoder.decode(0x34000020, 0x1000).operation == recompiler::Operation::CompareBranchZero, "CBZ decode");
    require(decoder.decode(0x91000420, 0).operation == recompiler::Operation::AddImmediate, "ADD immediate decode");
    require(decoder.decode(0xD1000420, 0).operation == recompiler::Operation::SubtractImmediate, "SUB immediate decode");
    require(decoder.decode(0xD2800020, 0).operation == recompiler::Operation::MoveWideZero, "MOVZ decode");
    require(decoder.decode(0xF9400420, 0).operation == recompiler::Operation::LoadUnsigned, "LDR decode");
    require(decoder.decode(0xF9000420, 0).operation == recompiler::Operation::StoreUnsigned, "STR decode");
    require(decoder.decode(0xD61F0000, 0).operation == recompiler::Operation::BranchRegister, "BR decode");
    core::BinaryImage image({0x1F, 0x20, 0x03, 0xD5, 0xC0, 0x03, 0x5F, 0xD6});
    require(image.read_u32_le(0) == 0xD503201F, "little-endian read");
    const auto decoded = recompiler::Analyzer{}.analyze(image, 0x1000);
    require(decoded.size() == 2, "analysis word count");
    require(decoded[1].address == 0x1004, "instruction address");

    const std::vector<recompiler::Instruction> flow{
        decoder.decode(0x54000040, 0x1000), // conditional branch to 0x1008
        decoder.decode(0xD503201F, 0x1004),
        decoder.decode(0xD65F03C0, 0x1008)
    };
    const auto graph = recompiler::ControlFlowBuilder{}.build(flow);
    require(graph.blocks.size() == 3, "CFG block count");
    require(graph.blocks[0].successors.size() == 2, "conditional branch successors");
    require(graph.find_block(0x1008) != nullptr, "CFG block lookup");
    std::cout << "All tests passed.\n";
}
