#pragma once
#include <vector>
#include "core/models.hpp"


struct MSTResult {
    double total_weight;
    std::vector<RoadEdge> edges; // Selected tree edges
};

// One selected item (or fractional slice) returned by B3 (Fractional Knapsack)
struct FractionalSelection {
    int customer_id;
    double fraction; // in (0.0, 1.0]
    double weight_taken;
    double value_taken;
};

struct FractionalKnapsackResult {
    double total_value;
    double total_weight;
    std::vector<FractionalSelection> items;
};


std::vector<Customer> schedule_intervals_greedy(const std::vector<Customer>& customers);
FractionalKnapsackResult fractional_knapsack(const std::vector<Customer>& customers,double capacity);
MSTResult mst_kruskal(int num_nodes, const std::vector<RoadEdge>& edges);
MSTResult mst_prim(int num_nodes, const std::vector<RoadEdge>& edges, int start_node = 0);
