#pragma once
#include "odyssey/core/binary_image.hpp"
#include "odyssey/recompiler/instruction.hpp"
#include <vector>
namespace odyssey::recompiler {
class Analyzer {
public:
    [[nodiscard]] std::vector<Instruction> analyze(const core::BinaryImage& image,
                                                   std::uint64_t base_address = 0) const;
};
}
