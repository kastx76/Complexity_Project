#pragma once
#include <string>
#include <utility>
#include <vector>
#include "core/models.hpp"

struct KnapsackDPResult {
    double max_value;
    double total_weight;
    std::vector<Customer> chosen_items; // Empty for space-optimized 1D version
};

struct AllPairsShortestPaths {
    std::vector<std::vector<double>> dist;
    std::vector<std::vector<int>> next_node; // For path reconstruction
};

struct EditDistanceResult {
    int distance;
    std::string aligned_s1;
    std::string aligned_s2;
};

struct WeightedScheduleResult {
    double max_value;
    std::vector<Customer> selected_customers;
};

struct TSPResult {
    double total_cost;
    std::vector<int> tour; // Sequence of node IDs starting and ending at depot (0)
};

// C1: 0/1 Knapsack (integer capacity W) — bottom-up 2D with reconstruction, top-down memoized, and 1D space-optimized
KnapsackDPResult knapsack_01_bottom_up(const std::vector<Customer>& customers, int capacity);
KnapsackDPResult knapsack_01_top_down(const std::vector<Customer>& customers, int capacity);
double knapsack_01_1d(const std::vector<Customer>& customers, int capacity);

// C2: All-pairs shortest paths — Floyd-Warshall vs. n runs of Dijkstra
AllPairsShortestPaths floyd_warshall(int num_nodes, const std::vector<RoadEdge>& edges);
std::vector<int> reconstruct_fw_path(int u, int v, const std::vector<std::vector<int>>& next_node);
std::vector<std::vector<double>> all_pairs_dijkstra(int num_nodes, const std::vector<RoadEdge>& edges);

// C3: Levenshtein edit distance with alignment recovery + duplicate address detector
EditDistanceResult edit_distance_aligned(const std::string& s1, const std::string& s2);
std::vector<std::pair<int, int>> flag_duplicate_customers(const std::vector<Customer>& customers,
                                                          int max_edit_distance = 3);

// C4: Weighted interval scheduling in O(n log n) (DP + binary search)
WeightedScheduleResult weighted_interval_scheduling(const std::vector<Customer>& customers);

// C5: Held-Karp exact TSP in O(n^2 * 2^n) (reference optimum for Modules D, E, and F)
TSPResult held_karp_tsp(const std::vector<std::vector<double>>& dist_matrix);