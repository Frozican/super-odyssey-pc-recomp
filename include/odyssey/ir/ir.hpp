#pragma once
#include "odyssey/recompiler/control_flow_graph.hpp"
#include <cstdint>
#include <optional>
#include <vector>

namespace odyssey::ir {
enum class Opcode {
    Nop, Constant, Move, Add, Subtract, Address, MoveWideZero, MoveWideKeep,
    Load, Store, Branch, BranchConditional, Call, CallRegister, Return, Unknown
};
enum class BranchTest : std::uint8_t { Flags, Zero, NonZero };
struct Operation {
    Opcode opcode{Opcode::Unknown};
    std::uint64_t guest_address{};
    std::optional<std::uint8_t> destination_register;
    std::optional<std::uint8_t> source_register;
    std::int64_t immediate{};
    std::uint8_t condition{};
    std::uint8_t width_bits{};
    std::uint8_t shift{};
    BranchTest branch_test{BranchTest::Flags};
};
struct BasicBlock {
    std::uint64_t guest_address{};
    std::vector<Operation> operations;
    std::vector<std::uint64_t> successors;
};
struct Function {
    std::uint64_t guest_address{};
    std::vector<BasicBlock> blocks;
    std::size_t unsupported_instruction_count{};
};
}
