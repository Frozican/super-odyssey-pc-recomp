#pragma once
#include "odyssey/ir/ir.hpp"
#include "odyssey/runtime/guest_memory.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace odyssey::ir {
struct MachineState {
    std::array<std::uint64_t, 31> registers{};
    std::uint64_t stack_pointer{};
    std::uint64_t program_counter{};
    std::size_t instructions_executed{};
    bool halted{};
};
struct ExecutionResult {
    MachineState state;
    bool success{};
    std::string error;
};
class Interpreter {
public:
    [[nodiscard]] ExecutionResult run(
        const Function& function,
        runtime::GuestMemory& memory,
        MachineState initial = {},
        std::size_t instruction_budget = 100000) const;
};
}
