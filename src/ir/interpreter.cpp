#include "odyssey/ir/interpreter.hpp"
#include <algorithm>
#include <limits>

namespace odyssey::ir {
namespace {
std::uint64_t mask_for(std::uint8_t width) {
    return width >= 64 ? std::numeric_limits<std::uint64_t>::max()
                       : ((std::uint64_t{1} << width) - 1);
}
std::uint64_t read_register(const MachineState& state, std::uint8_t index) {
    return index == 31 ? 0 : state.registers[index];
}
void write_register(MachineState& state, std::uint8_t index, std::uint64_t value,
                    std::uint8_t width, bool register_31_is_sp = false) {
    value &= mask_for(width);
    if (index == 31) {
        if (register_31_is_sp) state.stack_pointer = value;
        return;
    }
    state.registers[index] = value;
}
const BasicBlock* find_block(const Function& function, std::uint64_t address) {
    const auto it = std::find_if(function.blocks.begin(), function.blocks.end(),
        [address](const BasicBlock& block) { return block.guest_address == address; });
    return it == function.blocks.end() ? nullptr : &*it;
}
std::uint64_t read_memory(const runtime::GuestMemory& memory, std::uint64_t address,
                          std::uint8_t width) {
    const auto bytes = memory.view(static_cast<std::size_t>(address), width / 8);
    std::uint64_t value{};
    for (std::size_t i = 0; i < bytes.size(); ++i)
        value |= static_cast<std::uint64_t>(bytes[i]) << (i * 8);
    return value;
}
void write_memory(runtime::GuestMemory& memory, std::uint64_t address,
                 std::uint8_t width, std::uint64_t value) {
    auto bytes = memory.view(static_cast<std::size_t>(address), width / 8);
    for (std::size_t i = 0; i < bytes.size(); ++i)
        bytes[i] = static_cast<std::uint8_t>(value >> (i * 8));
}
}
ExecutionResult Interpreter::run(const Function& function, runtime::GuestMemory& memory,
                                  MachineState initial, std::size_t instruction_budget) const {
    ExecutionResult result{std::move(initial), false, {}};
    if (function.blocks.empty()) {
        result.error = "Cannot execute an empty IR function";
        return result;
    }
    if (result.state.program_counter == 0)
        result.state.program_counter = function.guest_address;
    const auto fail = [&](const std::string& message) {
        result.error = message;
        return result;
    };
    while (!result.state.halted) {
        if (result.state.instructions_executed >= instruction_budget)
            return fail("Instruction budget exhausted (possible infinite loop)");
        const auto* block = find_block(function, result.state.program_counter);
        if (!block) return fail("Program counter does not identify an IR basic block");
        bool transferred = false;
        for (const auto& op : block->operations) {
            if (result.state.instructions_executed >= instruction_budget)
                return fail("Instruction budget exhausted (possible infinite loop)");
            ++result.state.instructions_executed;
            result.state.program_counter = op.guest_address + 4;
            const auto rd = op.destination_register.value_or(31);
            const auto rn = op.source_register.value_or(31);
            const auto width = op.width_bits == 0 ? 64 : op.width_bits;
            switch (op.opcode) {
                case Opcode::Nop: break;
                case Opcode::Add: {
                    const auto lhs = rn == 31 ? result.state.stack_pointer
                                               : read_register(result.state, rn);
                    write_register(result.state, rd, lhs + static_cast<std::uint64_t>(op.immediate),
                                   width, true);
                    break;
                }
                case Opcode::Subtract: {
                    const auto lhs = rn == 31 ? result.state.stack_pointer
                                               : read_register(result.state, rn);
                    write_register(result.state, rd, lhs - static_cast<std::uint64_t>(op.immediate),
                                   width, true);
                    break;
                }
                case Opcode::Address:
                case Opcode::MoveWideZero:
                    write_register(result.state, rd, static_cast<std::uint64_t>(op.immediate),
                                   width);
                    break;
                case Opcode::MoveWideKeep: {
                    const auto old = read_register(result.state, rd);
                    const auto shift = static_cast<unsigned>((op.immediate >> 16) & 0x3);
                    (void)shift;
                    const auto field_mask = std::uint64_t{0xFFFF} << (op.width_bits == 32 ? 0 : 0);
                    const auto immediate = static_cast<std::uint64_t>(op.immediate);
                    const auto position = static_cast<unsigned>((op.guest_address >> 56) & 0);
                    (void)field_mask;
                    (void)position;
                    // Lowering stores the already shifted immediate; preserve all other bits.
                    const auto encoded_shift = static_cast<unsigned>((op.immediate >> 48) & 0xFF);
                    (void)encoded_shift;
                    return fail("MOVK requires shift metadata; IR operation is incomplete");
                }
                case Opcode::Load:
                    if (width != 8 && width != 16 && width != 32 && width != 64)
                        return fail("Invalid load width in IR");
                    write_register(result.state, rd,
                        read_memory(memory, read_register(result.state, rn) +
                                    static_cast<std::uint64_t>(op.immediate), width), 64);
                    break;
                case Opcode::Store:
                    if (width != 8 && width != 16 && width != 32 && width != 64)
                        return fail("Invalid store width in IR");
                    write_memory(memory, read_register(result.state, rn) +
                                 static_cast<std::uint64_t>(op.immediate), width,
                                 read_register(result.state, rd));
                    break;
                case Opcode::Branch:
                    if (op.source_register) {
                        result.state.program_counter = read_register(result.state, rn);
                    } else {
                        result.state.program_counter = static_cast<std::uint64_t>(op.immediate);
                    }
                    transferred = true;
                    break;
                case Opcode::BranchConditional: {
                    bool take = false;
                    if (op.branch_test == BranchTest::Zero)
                        take = read_register(result.state, rd) == 0;
                    else if (op.branch_test == BranchTest::NonZero)
                        take = read_register(result.state, rd) != 0;
                    else
                        return fail("B.cond execution requires modeled NZCV flags");
                    if (take) {
                        result.state.program_counter = static_cast<std::uint64_t>(op.immediate);
                        transferred = true;
                    }
                    break;
                }
                case Opcode::Return:
                    result.state.halted = true;
                    transferred = true;
                    break;
                case Opcode::Call:
                case Opcode::CallRegister:
                    return fail("Call execution is not implemented yet");
                case Opcode::Constant:
                case Opcode::Move:
                case Opcode::Unknown:
                    return fail("Encountered an unsupported IR operation");
            }
            if (transferred) break;
        }
        if (result.state.halted) break;
        if (!transferred) {
            if (block->successors.empty()) {
                result.state.halted = true;
                break;
            }
            if (block->successors.size() != 1)
                return fail("Ambiguous fallthrough: block has multiple successors without a branch");
            result.state.program_counter = block->successors.front();
        }
    }
    result.success = true;
    return result;
}
}
