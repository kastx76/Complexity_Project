#pragma once
#include <string>
#include <vector>
#include "core/models.hpp"

// Generates a reproducible synthetic delivery instance using std::mt19937.
// - Depot is placed near the center of a [0, 100] x [0, 100] grid (id = 0).
// - Customers receive IDs 1..num_customers with coordinates, addresses,
//   time windows (minutes), weights, and values.
// - Vehicles receive IDs 1..num_vehicles.
// - Road edges form a complete directed graph for small instances (n <= 30)
//   and a connected sparse graph (cycle + k-nearest/random edges) for larger n.
Instance generate_instance(int num_customers,
                           unsigned int seed = 42,
                           int num_vehicles = 3);

// Saves an Instance to a section-based CSV file (# DEPOT, # CUSTOMERS, # VEHICLES, # EDGES).
// Returns true on success, false if the file cannot be opened for writing.
bool save_instance(const Instance& instance, const std::string& filepath);

// Loads an Instance from a section-based CSV file written by save_instance.
// Throws std::runtime_error if the file cannot be opened or is malformed.
Instance load_instance(const std::string& filepath);

// Builds an Euclidean distance matrix from the instance coordinates.
// If include_depot is true, index 0 is the depot and indices 1..n are customers.
// Otherwise, indices 0..n-1 are customers.
std::vector<std::vector<double>> build_distance_matrix(const Instance& instance,
                                                       bool include_depot = true);
