#include "odyssey/core/binary_image.hpp"
#include "odyssey/ir/lowering.hpp"
#include "odyssey/recompiler/analyzer.hpp"
#include "odyssey/recompiler/control_flow_graph.hpp"
#include <iomanip>
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: odyssey-recomp <aarch64-binary>\n";
        return 2;
    }
    try {
        const auto image = odyssey::core::BinaryImage::load(argv[1]);
        const auto instructions = odyssey::recompiler::Analyzer{}.analyze(image);
        const auto graph = odyssey::recompiler::ControlFlowBuilder{}.build(instructions);
        const auto function = odyssey::ir::LoweringPass{}.lower(instructions, graph);
        std::cout << "Input bytes: " << image.size()
                  << "\nDecoded words: " << instructions.size()
                  << "\nBasic blocks: " << graph.blocks.size()
                  << "\nIR operations: " << instructions.size()
                  << "\nUnsupported IR operations: " << function.unsupported_instruction_count
                  << "\n\n";
        for (const auto& block : function.blocks) {
            std::cout << "block 0x" << std::hex << block.guest_address << ":\n";
            for (const auto& operation : block.operations) {
                std::cout << "  0x" << std::hex << operation.guest_address
                          << "  " << odyssey::ir::opcode_name(operation.opcode);
                if (operation.destination_register)
                    std::cout << " r" << std::dec << static_cast<unsigned>(*operation.destination_register);
                if (operation.source_register)
                    std::cout << ", r" << std::dec << static_cast<unsigned>(*operation.source_register);
                if (operation.opcode == odyssey::ir::Opcode::Add ||
                    operation.opcode == odyssey::ir::Opcode::Subtract ||
                    operation.opcode == odyssey::ir::Opcode::Address ||
                    operation.opcode == odyssey::ir::Opcode::MoveWideZero ||
                    operation.opcode == odyssey::ir::Opcode::MoveWideKeep ||
                    operation.opcode == odyssey::ir::Opcode::Branch ||
                    operation.opcode == odyssey::ir::Opcode::BranchConditional ||
                    operation.opcode == odyssey::ir::Opcode::Call)
                    std::cout << ", #" << std::showpos << std::dec << operation.immediate << std::noshowpos;
                std::cout << "\n";
            }
            if (!block.successors.empty()) {
                std::cout << "  successors:";
                for (const auto successor : block.successors)
                    std::cout << " 0x" << std::hex << successor;
                std::cout << "\n";
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
