#pragma once
#include <utility>
#include <vector>
#include "core/models.hpp"

struct BacktrackTSPResult {
    bool feasible;
    double best_cost;
    std::vector<int> best_tour;
    long long nodes_explored;
};

struct DriverZoneConstraints {
    int num_drivers;
    int num_zones;
    std::vector<double> zone_hours;               // Hours required per zone
    std::vector<double> zone_load;                // Parcel weight per zone
    std::vector<double> driver_max_hours;         // Max working hours per driver
    std::vector<double> driver_capacity;          // Capacity per driver
    std::vector<std::pair<int, int>> forbidden_pairs; // Zones that cannot share a driver
};

struct AssignmentResult {
    bool feasible;
    std::vector<int> zone_to_driver; // zone_to_driver[z] = assigned driver index
    long long nodes_explored;
};

// D1: Exact TSP via backtracking with branch-length pruning (n <= 12)
BacktrackTSPResult tsp_backtracking(const std::vector<std::vector<double>>& dist_matrix);

// D2: Driver-to-zone assignment with constraint propagation & MRV (most-constrained-first) heuristic
AssignmentResult assign_drivers_to_zones(const DriverZoneConstraints& problem);

// D3: TSP with Time Windows (TSPTW) — prunes branches that arrive after close_time
BacktrackTSPResult tsptw_backtracking(const Instance& instance,
                                      const std::vector<std::vector<double>>& travel_time);