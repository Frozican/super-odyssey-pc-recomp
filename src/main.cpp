#include "odyssey/core/binary_image.hpp"
#include "odyssey/recompiler/analyzer.hpp"
#include <iomanip>
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: odyssey-recomp <aarch64-binary>\n";
        return 2;
    }
    try {
        const auto image = odyssey::core::BinaryImage::load(argv[1]);
        const auto instructions = odyssey::recompiler::Analyzer{}.analyze(image);
        std::cout << "Input bytes: " << image.size() << "\nDecoded words: "
                  << instructions.size() << "\n";
        for (const auto& instruction : instructions) {
            std::cout << "0x" << std::hex << instruction.address << "  "
                      << std::setw(8) << std::setfill('0') << instruction.encoding
                      << "  " << instruction.name();
            if (instruction.operation == odyssey::recompiler::Operation::Branch ||
                instruction.operation == odyssey::recompiler::Operation::BranchLink)
                std::cout << "  offset " << std::showpos << std::dec
                          << instruction.immediate << std::noshowpos;
            std::cout << "\n";
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
