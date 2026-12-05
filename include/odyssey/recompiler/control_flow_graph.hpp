#pragma once
#include "odyssey/recompiler/instruction.hpp"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace odyssey::recompiler {
struct BasicBlock {
    std::uint64_t start_address{};
    std::uint64_t end_address{};
    std::vector<std::size_t> instruction_indices;
    std::vector<std::uint64_t> successors;
};
struct ControlFlowGraph {
    std::vector<BasicBlock> blocks;
    [[nodiscard]] const BasicBlock* find_block(std::uint64_t address) const noexcept;
};
class ControlFlowBuilder {
public:
    [[nodiscard]] ControlFlowGraph build(const std::vector<Instruction>& instructions) const;
};
}
