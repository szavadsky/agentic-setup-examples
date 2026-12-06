#include <gtest/gtest.h>
#include "solver.hpp"
#include <string>
#include <vector>

class SolverTest : public ::testing::Test {
protected:
    std::string A = "A", B = "B", C = "C", D = "D", E = "E";
    std::string A1 = "A1", A2 = "A2";
    std::string B1 = "B1", B2 = "B2";
    std::string C1 = "C1";
    std::string D1 = "D1", D2 = "D2";
    std::string E1 = "E1", E2 = "E2";

    ComponentMap create_map(const std::vector<std::pair<const std::string*, const std::string*>>& items) {
        ComponentMap m;
        for (const auto& item : items) {
            m.emplace(std::cref(*item.first), std::cref(*item.second));
        }
        return m;
    }
};

TEST_F(SolverTest, BasicReachability) {
    std::vector<UpdateNode> nodes;
    
    // Node 0 (mandatory): A1, B1, C1, D1, E1
    nodes.push_back({false, create_map({{&A, &A1}, {&B, &B1}, {&C, &C1}, {&D, &D1}, {&E, &E1}})});
    
    // Node 1 (skippable): A2, E2
    nodes.push_back({true, create_map({{&A, &A2}, {&E, &E2}})});
    
    // Node 2 (skippable): B2
    nodes.push_back({true, create_map({{&B, &B2}})});
    
    // Node 3 (mandatory): D2
    nodes.push_back({false, create_map({{&D, &D2}})});

    // Target: A2, B1, C1, D2, E1
    // This is the impossible state from the problem description!
    // A2 and E2 are introduced together in Node 1.
    // If we want A2, we must apply Node 1, which also gives E2.
    // But target wants E1. So we must skip Node 1 to keep E1, but then we lose A2.
    // Thus, unreachable.
    ComponentMap target1 = create_map({{&A, &A2}, {&B, &B1}, {&C, &C1}, {&D, &D2}, {&E, &E1}});
    EXPECT_EQ(find_highest_reachable_node(nodes, target1), -1);

    // Target: A2, B1, C1, D2, E2
    // This should be reachable at Node 3.
    // Apply Node 0, Apply Node 1, Skip Node 2, Apply Node 3.
    ComponentMap target2 = create_map({{&A, &A2}, {&B, &B1}, {&C, &C1}, {&D, &D2}, {&E, &E2}});
    EXPECT_EQ(find_highest_reachable_node(nodes, target2), 3);

    // Target: A1, B2, C1, D2, E1
    // Reachable at Node 3.
    // Apply Node 0, Skip Node 1, Apply Node 2, Apply Node 3.
    ComponentMap target3 = create_map({{&A, &A1}, {&B, &B2}, {&C, &C1}, {&D, &D2}, {&E, &E1}});
    EXPECT_EQ(find_highest_reachable_node(nodes, target3), 3);
}

TEST_F(SolverTest, MandatoryNodeViolation) {
    std::vector<UpdateNode> nodes;
    nodes.push_back({false, create_map({{&A, &A1}})});
    nodes.push_back({false, create_map({{&A, &A2}})}); // Mandatory, overwrites A1

    // Target wants A1. But Node 1 is mandatory and provides A2.
    // So A1 is unreachable at Node 1.
    // It is reachable at Node 0.
    ComponentMap target = create_map({{&A, &A1}});
    EXPECT_EQ(find_highest_reachable_node(nodes, target), 0);
}

TEST_F(SolverTest, ComponentNeverUpdated) {
    std::vector<UpdateNode> nodes;
    nodes.push_back({false, create_map({{&A, &A1}})});

    // Target wants B1, but B is never updated.
    ComponentMap target = create_map({{&B, &B1}});
    EXPECT_EQ(find_highest_reachable_node(nodes, target), -1);
}

TEST_F(SolverTest, EmptyTarget) {
    std::vector<UpdateNode> nodes;
    nodes.push_back({false, create_map({{&A, &A1}})});

    ComponentMap target;
    // Empty target is always reachable at the highest node
    EXPECT_EQ(find_highest_reachable_node(nodes, target), 0);
}
