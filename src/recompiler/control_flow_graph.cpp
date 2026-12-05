#include "odyssey/recompiler/control_flow_graph.hpp"
#include <algorithm>
#include <set>
#include <unordered_map>

namespace odyssey::recompiler {
const BasicBlock* ControlFlowGraph::find_block(std::uint64_t address) const noexcept {
    const auto it = std::lower_bound(blocks.begin(), blocks.end(), address,
        [](const BasicBlock& block, std::uint64_t value) {
            return block.start_address < value;
        });
    return it != blocks.end() && it->start_address == address ? &*it : nullptr;
}
ControlFlowGraph ControlFlowBuilder::build(const std::vector<Instruction>& instructions) const {
    ControlFlowGraph graph;
    if (instructions.empty()) return graph;

    std::unordered_map<std::uint64_t, std::size_t> index_by_address;
    index_by_address.reserve(instructions.size());
    for (std::size_t i = 0; i < instructions.size(); ++i)
        index_by_address.emplace(instructions[i].address, i);

    std::set<std::size_t> leaders{0};
    for (std::size_t i = 0; i < instructions.size(); ++i) {
        const auto& ins = instructions[i];
        const bool direct_target = ins.operation == Operation::Branch ||
            ins.operation == Operation::BranchLink ||
            ins.operation == Operation::ConditionalBranch ||
            ins.operation == Operation::CompareBranchZero ||
            ins.operation == Operation::CompareBranchNonZero;
        if (direct_target) {
            const auto target = static_cast<std::uint64_t>(
                static_cast<std::int64_t>(ins.address) + ins.immediate);
            if (const auto found = index_by_address.find(target); found != index_by_address.end())
                leaders.insert(found->second);
        }
        if (ins.ends_block() && i + 1 < instructions.size()) leaders.insert(i + 1);
    }

    std::vector<std::size_t> starts(leaders.begin(), leaders.end());
    graph.blocks.reserve(starts.size());
    std::vector<std::size_t> block_for_instruction(instructions.size());
    for (std::size_t b = 0; b < starts.size(); ++b) {
        const auto end = b + 1 < starts.size() ? starts[b + 1] : instructions.size();
        BasicBlock block;
        block.start_address = instructions[starts[b]].address;
        block.end_address = instructions[end - 1].address;
        for (std::size_t i = starts[b]; i < end; ++i) {
            block.instruction_indices.push_back(i);
            block_for_instruction[i] = b;
        }
        graph.blocks.push_back(std::move(block));
    }

    for (std::size_t b = 0; b < graph.blocks.size(); ++b) {
        auto& block = graph.blocks[b];
        const auto& last = instructions[block.instruction_indices.back()];
        const auto add_successor = [&](std::uint64_t address) {
            if (const auto it = index_by_address.find(address); it != index_by_address.end()) {
                const auto target_block = block_for_instruction[it->second];
                const auto target_address = graph.blocks[target_block].start_address;
                if (std::find(block.successors.begin(), block.successors.end(), target_address)
                    == block.successors.end()) block.successors.push_back(target_address);
            }
        };
        const bool direct_branch = last.operation == Operation::Branch ||
            last.operation == Operation::BranchLink ||
            last.operation == Operation::ConditionalBranch ||
            last.operation == Operation::CompareBranchZero ||
            last.operation == Operation::CompareBranchNonZero;
        if (direct_branch) {
            const auto target = static_cast<std::uint64_t>(
                static_cast<std::int64_t>(last.address) + last.immediate);
            add_successor(target);
        }
        if (last.has_fallthrough() && b + 1 < graph.blocks.size())
            block.successors.push_back(graph.blocks[b + 1].start_address);
    }
    return graph;
}
}
