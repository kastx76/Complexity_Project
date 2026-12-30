#pragma once
#include <vector>
#include "core/models.hpp"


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


FractionalKnapsackResult fractional_knapsack(const std::vector<Customer>& customers,double capacity);