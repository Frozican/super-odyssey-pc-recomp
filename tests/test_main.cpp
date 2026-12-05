#include "odyssey/core/binary_image.hpp"
#include "odyssey/ir/interpreter.hpp"
#include "odyssey/ir/lowering.hpp"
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
        decoder.decode(0x54000040, 0x1000),
        decoder.decode(0x91000420, 0x1004),
        decoder.decode(0xD65F03C0, 0x1008)
    };
    const auto graph = recompiler::ControlFlowBuilder{}.build(flow);
    require(graph.blocks.size() == 3, "CFG block count");
    require(graph.blocks[0].successors.size() == 2, "conditional branch successors");
    require(graph.find_block(0x1008) != nullptr, "CFG block lookup");

    const auto function = ir::LoweringPass{}.lower(flow, graph);
    require(function.guest_address == 0x1000, "IR function entry");
    require(function.blocks.size() == 3, "IR block count");
    require(function.blocks[0].operations[0].opcode == ir::Opcode::BranchConditional, "conditional branch lowering");
    require(function.blocks[1].operations[0].opcode == ir::Opcode::Add, "ADD lowering");
    require(function.blocks[1].operations[0].destination_register == 0, "ADD destination register");
    require(function.blocks[1].operations[0].source_register == 1, "ADD source register");
    require(function.blocks[1].operations[0].immediate == 1, "ADD immediate");
    require(function.blocks[2].operations[0].opcode == ir::Opcode::Return, "RET lowering");

    // Execute a synthetic function: x0 = 5; x1 = x0 + 7; return.
    ir::Function executable;
    executable.guest_address = 0x2000;
    ir::BasicBlock entry;
    entry.guest_address = 0x2000;
    entry.operations = {
        {ir::Opcode::MoveWideZero, 0x2000, 0, std::nullopt, 5, 0, 64},
        {ir::Opcode::Add, 0x2004, 1, 0, 7, 0, 64},
        {ir::Opcode::Return, 0x2008}
    };
    executable.blocks.push_back(entry);
    runtime::GuestMemory guest_memory(256);
    const auto execution = ir::Interpreter{}.run(executable, guest_memory);
    require(execution.success, "interpreter execution");
    require(execution.state.registers[0] == 5, "interpreter MOVZ");
    require(execution.state.registers[1] == 12, "interpreter ADD");
    require(execution.state.halted, "interpreter return");

    // A branch loop must stop at the caller-provided instruction budget.
    ir::Function loop;
    loop.guest_address = 0x3000;
    ir::BasicBlock loop_block;
    loop_block.guest_address = 0x3000;
    loop_block.operations = {{ir::Opcode::Branch, 0x3000, std::nullopt, std::nullopt, 0x3000}};
    loop.blocks.push_back(loop_block);
    const auto bounded = ir::Interpreter{}.run(loop, guest_memory, {}, 4);
    require(!bounded.success && bounded.error.find("budget") != std::string::npos,
            "interpreter instruction budget");

    std::cout << "All tests passed.\n";
}
