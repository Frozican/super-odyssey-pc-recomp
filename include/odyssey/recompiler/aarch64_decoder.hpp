#pragma once
#include "odyssey/recompiler/instruction.hpp"
namespace odyssey::recompiler {
class AArch64Decoder {
public:
    [[nodiscard]] Instruction decode(std::uint32_t word, std::uint64_t address) const;
};
}
