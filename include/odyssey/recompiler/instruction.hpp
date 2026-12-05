#pragma once
#include <cstdint>
#include <string>

namespace odyssey::recompiler {
enum class Operation { Unknown, Nop, Return, Branch, BranchLink };
struct Instruction {
    std::uint64_t address{};
    std::uint32_t encoding{};
    Operation operation{Operation::Unknown};
    std::int64_t immediate{};
    [[nodiscard]] std::string name() const;
};
}
