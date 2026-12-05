#include "odyssey/ir/lowering.hpp"
#include <algorithm>

namespace odyssey::ir {
namespace {
std::uint8_t width_of(const recompiler::Instruction& instruction) {
    if (instruction.operation == recompiler::Operation::LoadUnsigned ||
        instruction.operation == recompiler::Operation::StoreUnsigned)
        return static_cast<std::uint8_t>(8U << instruction.shift);
    if (instruction.operation == recompiler::Operation::Adr ||
        instruction.operation == recompiler::Operation::Adrp)
        return 64;
    return instruction.is_64_bit ? 64 : 32;
}
Operation lower_instruction(const recompiler::Instruction& instruction) {
    using R = recompiler::Operation;
    Operation out{};
    out.guest_address = instruction.address;
    out.immediate = instruction.immediate;
    out.condition = instruction.condition;
    out.width_bits = width_of(instruction);
    out.shift = instruction.shift;
    switch (instruction.operation) {
        case R::Nop: out.opcode = Opcode::Nop; break;
        case R::AddImmediate:
            out.opcode = Opcode::Add;
            out.destination_register = instruction.rd;
            out.source_register = instruction.rn;
            out.immediate <<= instruction.shift;
            break;
        case R::SubtractImmediate:
            out.opcode = Opcode::Subtract;
            out.destination_register = instruction.rd;
            out.source_register = instruction.rn;
            out.immediate <<= instruction.shift;
            break;
        case R::Adr:
            out.opcode = Opcode::Address;
            out.destination_register = instruction.rd;
            out.immediate += static_cast<std::int64_t>(instruction.address);
            break;
        case R::Adrp:
            out.opcode = Opcode::Address;
            out.destination_register = instruction.rd;
            out.immediate += static_cast<std::int64_t>(instruction.address & ~std::uint64_t{0xFFF});
            break;
        case R::MoveWideZero:
            out.opcode = Opcode::MoveWideZero;
            out.destination_register = instruction.rd;
            out.immediate <<= instruction.shift;
            break;
        case R::MoveWideKeep:
            out.opcode = Opcode::MoveWideKeep;
            out.destination_register = instruction.rd;
            // Keep the 16-bit value unshifted; the IR carries the halfword position separately.
            break;
        case R::LoadUnsigned:
            out.opcode = Opcode::Load;
            out.destination_register = instruction.rd;
            out.source_register = instruction.rn;
            break;
        case R::StoreUnsigned:
            out.opcode = Opcode::Store;
            out.destination_register = instruction.rd;
            out.source_register = instruction.rn;
            break;
        case R::Branch:
            out.opcode = Opcode::Branch;
            out.immediate += static_cast<std::int64_t>(instruction.address);
            break;
        case R::ConditionalBranch:
            out.opcode = Opcode::BranchConditional;
            out.branch_test = BranchTest::Flags;
            out.immediate += static_cast<std::int64_t>(instruction.address);
            break;
        case R::CompareBranchZero:
        case R::CompareBranchNonZero:
            out.opcode = Opcode::BranchConditional;
            out.branch_test = instruction.operation == R::CompareBranchZero
                ? BranchTest::Zero : BranchTest::NonZero;
            out.destination_register = instruction.rd;
            out.immediate += static_cast<std::int64_t>(instruction.address);
            break;
        case R::BranchLink:
            out.opcode = Opcode::Call;
            out.immediate += static_cast<std::int64_t>(instruction.address);
            break;
        case R::CallRegister:
            out.opcode = Opcode::CallRegister;
            out.source_register = static_cast<std::uint8_t>((instruction.encoding >> 5) & 0x1F);
            break;
        case R::Return: out.opcode = Opcode::Return; break;
        case R::BranchRegister:
            out.opcode = Opcode::Branch;
            out.source_register = static_cast<std::uint8_t>((instruction.encoding >> 5) & 0x1F);
            break;
        default: out.opcode = Opcode::Unknown; break;
    }
    return out;
}
}
const char* opcode_name(Opcode opcode) noexcept {
    switch (opcode) {
        case Opcode::Nop: return "nop";
        case Opcode::Constant: return "const";
        case Opcode::Move: return "move";
        case Opcode::Add: return "add";
        case Opcode::Subtract: return "sub";
        case Opcode::Address: return "address";
        case Opcode::MoveWideZero: return "movz";
        case Opcode::MoveWideKeep: return "movk";
        case Opcode::Load: return "load";
        case Opcode::Store: return "store";
        case Opcode::Branch: return "branch";
        case Opcode::BranchConditional: return "branch.cond";
        case Opcode::Call: return "call";
        case Opcode::CallRegister: return "call.reg";
        case Opcode::Return: return "return";
        default: return "unknown";
    }
}
Function LoweringPass::lower(
    const std::vector<recompiler::Instruction>& instructions,
    const recompiler::ControlFlowGraph& graph) const {
    Function function;
    if (!instructions.empty()) function.guest_address = instructions.front().address;
    function.blocks.reserve(graph.blocks.size());
    for (const auto& source_block : graph.blocks) {
        BasicBlock block;
        block.guest_address = source_block.start_address;
        block.successors = source_block.successors;
        block.operations.reserve(source_block.instruction_indices.size());
        for (const auto index : source_block.instruction_indices) {
            if (index >= instructions.size()) continue;
            auto operation = lower_instruction(instructions[index]);
            if (operation.opcode == Opcode::Unknown)
                ++function.unsupported_instruction_count;
            block.operations.push_back(std::move(operation));
        }
        function.blocks.push_back(std::move(block));
    }
    return function;
}
}
