#include "odyssey/recompiler/aarch64_decoder.hpp"
#include <cstdint>

namespace odyssey::recompiler {
namespace {
std::int64_t sign_extend(std::uint64_t value, unsigned bits) {
    const auto sign = std::uint64_t{1} << (bits - 1);
    return static_cast<std::int64_t>((value ^ sign) - sign);
}
}
std::string Instruction::name() const {
    switch (operation) {
        case Operation::Nop: return "NOP";
        case Operation::Return: return "RET";
        case Operation::Branch: return "B";
        case Operation::BranchLink: return "BL";
        case Operation::ConditionalBranch: return "B.cond";
        case Operation::CompareBranchZero: return "CBZ";
        case Operation::CompareBranchNonZero: return "CBNZ";
        case Operation::BranchRegister: return "BR";
        case Operation::CallRegister: return "BLR";
        case Operation::AddImmediate: return "ADD (immediate)";
        case Operation::SubtractImmediate: return "SUB (immediate)";
        case Operation::Adr: return "ADR";
        case Operation::Adrp: return "ADRP";
        case Operation::MoveWideZero: return "MOVZ";
        case Operation::MoveWideKeep: return "MOVK";
        case Operation::LoadUnsigned: return "LDR (unsigned)";
        case Operation::StoreUnsigned: return "STR (unsigned)";
        default: return "UNKNOWN";
    }
}
bool Instruction::ends_block() const noexcept {
    return operation == Operation::Return || operation == Operation::Branch ||
           operation == Operation::ConditionalBranch ||
           operation == Operation::CompareBranchZero ||
           operation == Operation::CompareBranchNonZero ||
           operation == Operation::BranchRegister;
}
bool Instruction::has_fallthrough() const noexcept {
    return operation != Operation::Return && operation != Operation::Branch &&
           operation != Operation::BranchRegister;
}
Instruction AArch64Decoder::decode(std::uint32_t word, std::uint64_t address) const {
    Instruction out{};
    out.address = address;
    out.encoding = word;
    if (word == 0xD503201F) out.operation = Operation::Nop;
    else if ((word & 0xFFFFFC1F) == 0xD65F0000) out.operation = Operation::Return;
    else if ((word & 0xFFFFFC1F) == 0xD61F0000) out.operation = Operation::BranchRegister;
    else if ((word & 0xFFFFFC1F) == 0xD63F0000) out.operation = Operation::CallRegister;
    else if ((word & 0xFC000000) == 0x14000000 ||
             (word & 0xFC000000) == 0x94000000) {
        out.operation = ((word & 0xFC000000) == 0x94000000)
            ? Operation::BranchLink : Operation::Branch;
        out.immediate = sign_extend(word & 0x03FFFFFF, 26) * 4;
    } else if ((word & 0xFF000010) == 0x54000000) {
        out.operation = Operation::ConditionalBranch;
        out.immediate = sign_extend((word >> 5) & 0x7FFFF, 19) * 4;
        out.condition = static_cast<std::uint8_t>(word & 0xF);
    } else if ((word & 0x7E000000) == 0x34000000) {
        out.operation = (word & 0x01000000) ? Operation::CompareBranchNonZero
                                            : Operation::CompareBranchZero;
        out.immediate = sign_extend((word >> 5) & 0x7FFFF, 19) * 4;
        out.rd = static_cast<std::uint8_t>(word & 0x1F);
        out.is_64_bit = (word >> 31) != 0;
    } else if ((word & 0x1F000000) == 0x11000000) {
        out.operation = (word & 0x40000000) ? Operation::SubtractImmediate
                                            : Operation::AddImmediate;
        out.rd = static_cast<std::uint8_t>(word & 0x1F);
        out.rn = static_cast<std::uint8_t>((word >> 5) & 0x1F);
        out.immediate = (word >> 10) & 0xFFF;
        out.shift = (word & (1U << 22)) ? 12 : 0;
        out.is_64_bit = (word >> 31) != 0;
    } else if ((word & 0x9F000000) == 0x10000000 ||
               (word & 0x9F000000) == 0x90000000) {
        out.operation = (word & 0x80000000) ? Operation::Adrp : Operation::Adr;
        const auto imm = (((word >> 5) & 0x7FFFF) << 2) | ((word >> 29) & 0x3);
        out.immediate = sign_extend(imm, 21);
        if (out.operation == Operation::Adrp) out.immediate *= 4096;
        out.rd = static_cast<std::uint8_t>(word & 0x1F);
    } else if ((word & 0x7F800000) == 0x52800000 ||
               (word & 0x7F800000) == 0x72800000) {
        out.operation = (word & 0x20000000) ? Operation::MoveWideKeep
                                            : Operation::MoveWideZero;
        out.rd = static_cast<std::uint8_t>(word & 0x1F);
        out.immediate = (word >> 5) & 0xFFFF;
        out.shift = static_cast<std::uint8_t>((word >> 21) & 0x3) * 16;
        out.is_64_bit = (word >> 31) != 0;
    } else if ((word & 0x3B000000) == 0x39000000) {
        const auto opc = (word >> 22) & 0x3;
        if (opc <= 1) {
            out.operation = opc == 0 ? Operation::StoreUnsigned : Operation::LoadUnsigned;
            out.rd = static_cast<std::uint8_t>(word & 0x1F);
            out.rn = static_cast<std::uint8_t>((word >> 5) & 0x1F);
            const auto size = (word >> 30) & 0x3;
            out.immediate = static_cast<std::int64_t>((word >> 10) & 0xFFF) << size;
            out.shift = static_cast<std::uint8_t>(size);
            out.is_64_bit = size == 3;
        }
    }
    return out;
}
}
