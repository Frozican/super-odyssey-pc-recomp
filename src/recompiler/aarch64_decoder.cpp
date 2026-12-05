#include "odyssey/recompiler/aarch64_decoder.hpp"
namespace odyssey::recompiler {
std::string Instruction::name() const {
    switch (operation) {
        case Operation::Nop: return "NOP";
        case Operation::Return: return "RET";
        case Operation::Branch: return "B";
        case Operation::BranchLink: return "BL";
        default: return "UNKNOWN";
    }
}
Instruction AArch64Decoder::decode(std::uint32_t word, std::uint64_t address) const {
    Instruction out{address, word, Operation::Unknown, 0};
    if (word == 0xD503201F) out.operation = Operation::Nop;
    else if ((word & 0xFFFFFC1F) == 0xD65F0000) out.operation = Operation::Return;
    else if ((word & 0xFC000000) == 0x14000000 || (word & 0xFC000000) == 0x94000000) {
        out.operation = ((word & 0xFC000000) == 0x94000000)
            ? Operation::BranchLink : Operation::Branch;
        std::int64_t imm26 = static_cast<std::int64_t>(word & 0x03FFFFFF);
        if ((imm26 & (1LL << 25)) != 0) imm26 |= ~((1LL << 26) - 1);
        out.immediate = imm26 << 2;
    }
    return out;
}
}
