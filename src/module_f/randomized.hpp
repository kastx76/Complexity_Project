#pragma once
#include <vector>
#include "core/models.hpp"
#include "module_a/divide_conquer.hpp"

struct MonteCarloLateResult {
    double late_probability; // p_hat
    double ci_lower;         // 95% confidence interval lower bound
    double ci_upper;         // 95% confidence interval upper bound
    double ci_half_width;    // 1.96 * sqrt(p_hat * (1 - p_hat) / N)
};

struct HeuristicTSPResult {
    double tour_cost;
    std::vector<int> tour;
};

struct ProbabilisticPathResult {
    std::vector<int> path;
    double expected_time;
    double time_variance;
};

// F1: Las Vegas algorithms (always exact, randomized runtime/pivots)
void randomized_quicksort(std::vector<Customer>& orders, unsigned int seed);
ClosestPairResult randomized_closest_pair(const std::vector<Customer>& customers, unsigned int seed);

// F2: Monte Carlo simulation of P(route finishes after max_deadline) over N trials
MonteCarloLateResult estimate_late_delivery_prob(
    const std::vector<int>& route,
    const std::vector<std::vector<double>>& mean_time,
    const std::vector<std::vector<double>>& std_dev,
    double deadline,
    int num_simulations,
    unsigned int seed);

// F3: TSP Heuristics — Nearest Neighbor, 2-Opt local search, Random Restarts & Simulated Annealing
HeuristicTSPResult tsp_nearest_neighbor(const std::vector<std::vector<double>>& dist_matrix,
                                        int start_node = 0);
HeuristicTSPResult tsp_two_opt(const std::vector<std::vector<double>>& dist_matrix,
                               std::vector<int> initial_tour);
HeuristicTSPResult tsp_random_restarts_two_opt(const std::vector<std::vector<double>>& dist_matrix,
                                               int num_restarts,
                                               unsigned int seed);
HeuristicTSPResult tsp_simulated_annealing(const std::vector<std::vector<double>>& dist_matrix,
                                           double initial_temp,
                                           double alpha,
                                           int max_iterations,
                                           unsigned int seed);

// F4: Probabilistic road network — deterministic Dijkstra on mean weights vs. Monte Carlo expected shortest path
ProbabilisticPathResult deterministic_shortest_path(int num_nodes,
                                                    const std::vector<RoadEdge>& edges,
                                                    int source,
                                                    int target);
ProbabilisticPathResult expected_shortest_path_mc(int num_nodes,
                                                  const std::vector<RoadEdge>& edges,
                                                  int source,
                                                  int target,
                                                  int num_simulations,
                                                  unsigned int seed);

// Optional Tasks (F5 - F7) for bonus credit
// F5: 3-state traffic Markov chain (0 = Light, 1 = Moderate, 2 = Heavy)
std::vector<double> markov_stationary_distribution(const std::vector<std::vector<double>>& transition_matrix,
                                                   int steps = 1000);

// F7: 2-Approximation for Metric TSP via MST doubling + preorder shortcutting
HeuristicTSPResult tsp_mst_two_approx(const std::vector<std::vector<double>>& dist_matrix,
                                      int start_node = 0);