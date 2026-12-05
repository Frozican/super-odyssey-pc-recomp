#pragma once
#include <cstdint>
#include <string>

namespace odyssey::recompiler {
enum class Operation {
    Unknown, Nop, Return, Branch, BranchLink, ConditionalBranch,
    CompareBranchZero, CompareBranchNonZero, BranchRegister, CallRegister,
    AddImmediate, SubtractImmediate, Adr, Adrp, MoveWideZero, MoveWideKeep,
    LoadUnsigned, StoreUnsigned
};

struct Instruction {
    std::uint64_t address{};
    std::uint32_t encoding{};
    Operation operation{Operation::Unknown};
    std::int64_t immediate{};
    std::uint8_t rd{};
    std::uint8_t rn{};
    std::uint8_t condition{};
    std::uint8_t shift{};
    bool is_64_bit{};
    [[nodiscard]] std::string name() const;
    [[nodiscard]] bool ends_block() const noexcept;
    [[nodiscard]] bool has_fallthrough() const noexcept;
};
}
