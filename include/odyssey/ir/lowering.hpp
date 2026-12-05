#pragma once
#include "odyssey/ir/ir.hpp"
#include <vector>

namespace odyssey::ir {
class LoweringPass {
public:
    [[nodiscard]] Function lower(
        const std::vector<recompiler::Instruction>& instructions,
        const recompiler::ControlFlowGraph& graph) const;
};
[[nodiscard]] const char* opcode_name(Opcode opcode) noexcept;
}
