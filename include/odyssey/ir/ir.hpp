#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace odyssey::ir {
enum class Opcode { Constant, Move, Add, Subtract, Load, Store, Branch, Call, Return, Unknown };
struct Value { std::uint32_t id{}; };
struct Operation {
    Opcode opcode{Opcode::Unknown};
    std::vector<Value> inputs;
    Value output{};
    std::int64_t immediate{};
};
struct BasicBlock {
    std::uint64_t guest_address{};
    std::vector<Operation> operations;
    std::vector<std::uint64_t> successors;
};
struct Function {
    std::uint64_t guest_address{};
    std::vector<BasicBlock> blocks;
};
}
