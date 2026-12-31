#pragma once
#include <vector>
#include "core/models.hpp"

enum class SearchStrategy {
    DFS,
    BFS,
    BEST_FIRST
};

enum class InitialBoundMode {
    NONE,
    GREEDY,
    TWO_OPT
};

struct BranchBoundTSPResult {
    double best_cost;
    double root_lower_bound; // For bound gap = optimum / root_bound
    std::vector<int> best_tour;
    long long nodes_explored;
    long long nodes_pruned;
    size_t max_frontier_size; // Tracks peak memory usage (Section 5 / E5)
};

struct BranchBoundAssignmentResult {
    double min_cost;
    std::vector<int> assignment; // assignment[worker] = task
    long long nodes_explored;
    long long nodes_pruned;
};

struct BranchBoundKnapsackResult {
    double max_value;
    std::vector<int> chosen_customer_ids;
    long long nodes_explored;
    long long nodes_pruned;
};

// E1 & E5: TSP Branch & Bound with Reduced Cost Matrix lower bound
BranchBoundTSPResult tsp_bb_reduced_matrix(
    const std::vector<std::vector<double>>& dist_matrix,
    SearchStrategy strategy = SearchStrategy::BEST_FIRST,
    InitialBoundMode init_mode = InitialBoundMode::GREEDY);

// E2: TSP Branch & Bound with 1-Tree lower bound (MST on remaining nodes + 2 cheapest depot edges)
BranchBoundTSPResult tsp_bb_one_tree(
    const std::vector<std::vector<double>>& dist_matrix,
    SearchStrategy strategy = SearchStrategy::BEST_FIRST,
    InitialBoundMode init_mode = InitialBoundMode::GREEDY);

// E3: Assignment problem Branch & Bound (row-minimum lower bound)
BranchBoundAssignmentResult assignment_branch_bound(
    const std::vector<std::vector<double>>& cost_matrix);

// E4: 0/1 Knapsack Branch & Bound (reuses Module B3 fractional knapsack as upper bound)
BranchBoundKnapsackResult knapsack_01_branch_bound(const std::vector<Customer>& customers,
                                                   double capacity);