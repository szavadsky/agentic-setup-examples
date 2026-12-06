#pragma once

#include <vector>
#include <unordered_map>
#include <string>
#include <functional>
#include <memory>

struct RefStringHash {
    std::size_t operator()(const std::reference_wrapper<const std::string>& ref) const {
        return std::hash<const std::string*>()(&ref.get());
    }
};

struct RefStringEq {
    bool operator()(const std::reference_wrapper<const std::string>& lhs,
                    const std::reference_wrapper<const std::string>& rhs) const {
        return &lhs.get() == &rhs.get();
    }
};

using ComponentMap = std::unordered_map<
    std::reference_wrapper<const std::string>,
    std::reference_wrapper<const std::string>,
    RefStringHash,
    RefStringEq
>;

struct UpdateNode {
    bool isSkippable;
    ComponentMap mapFromComponentNameToUpdatedVersion;
};
// CRITICAL: as optimization, we assume that all strings in the input are stored in a single global pool, 
// so that reference equality can be used to compare them. Before calling, place string to a structure with stable
// addresses, std::map (IMPORTANT: unordered_map is not guaranteed to be stable across insertions and need 2 passes) 
// and use references to those strings in the nodes and target.
// Returns the index of the highest reachable node, or -1 if unreachable.
int find_highest_reachable_node(const std::vector<UpdateNode>& nodes, const ComponentMap& target);
