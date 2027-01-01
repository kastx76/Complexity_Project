#include <iostream>
#include <limits>
#include <vector>
#include "test_runner.hpp"
#include "module_d/backtracking.hpp"

int main() {
    // 1. D1: Empty and n=1 edge cases
    {
        auto res0 = tsp_backtracking({});
        ASSERT_TRUE(!res0.feasible);

        auto res1 = tsp_backtracking({{0.0}});
        ASSERT_TRUE(res1.feasible);
        ASSERT_NEAR(res1.best_cost, 0.0, 1e-9);
        ASSERT_EQ(res1.best_tour.size(), 2u);
    }

    // 2. D1: Known 4-city symmetric TSP (optimal = 80: 0->1->3->2->0)
    {
        std::vector<std::vector<double>> dist = {
            {0, 10, 15, 20},
            {10, 0, 35, 25},
            {15, 35, 0, 30},
            {20, 25, 30, 0}
        };
        auto res = tsp_backtracking(dist);
        ASSERT_TRUE(res.feasible);
        ASSERT_NEAR(res.best_cost, 80.0, 1e-9);
        ASSERT_EQ(res.best_tour.size(), 5u);
        ASSERT_EQ(res.best_tour.front(), 0);
        ASSERT_EQ(res.best_tour.back(), 0);
        ASSERT_TRUE(res.nodes_explored > 0);
    }

    // 3. D2: Feasible driver-to-zone assignment with forbidden pair
    {
        DriverZoneConstraints prob;
        prob.num_drivers = 2;
        prob.num_zones = 3;
        prob.zone_hours = {3.0, 4.0, 2.0};
        prob.zone_load = {10.0, 15.0, 5.0};
        prob.driver_max_hours = {6.0, 6.0};
        prob.driver_capacity = {20.0, 20.0};
        prob.forbidden_pairs = {{0, 1}};

        auto res = assign_drivers_to_zones(prob);
        ASSERT_TRUE(res.feasible);
        ASSERT_EQ(res.zone_to_driver.size(), 3u);
        ASSERT_TRUE(res.zone_to_driver[0] != res.zone_to_driver[1]);
    }

    // 4. D2: Infeasible driver-to-zone assignment (all pairs forbidden with 2 drivers)
    {
        DriverZoneConstraints prob;
        prob.num_drivers = 2;
        prob.num_zones = 3;
        prob.zone_hours = {1.0, 1.0, 1.0};
        prob.zone_load = {1.0, 1.0, 1.0};
        prob.driver_max_hours = {10.0, 10.0};
        prob.driver_capacity = {10.0, 10.0};
        prob.forbidden_pairs = {{0, 1}, {1, 2}, {0, 2}};

        auto res = assign_drivers_to_zones(prob);
        ASSERT_TRUE(!res.feasible);
    }

    // 5. D3: TSPTW feasible and infeasible instances
    {
        Instance inst;
        inst.depot = {0, 0.0, 0.0};
        inst.customers = {
            {0, 0.0, 0.0, "Depot", 0.0, 100.0, 0, 0},
            {1, 1.0, 0.0, "C1",   5.0, 15.0,  1, 10},
            {2, 2.0, 0.0, "C2",   20.0, 30.0, 1, 10}
        };
        std::vector<std::vector<double>> tt = {
            {0, 10, 25},
            {10, 0, 10},
            {25, 10, 0}
        };
        // Only 0->1->2->0 works: arrive C1 at 10 (ok), arrive C2 at 20 (ok), return at 45 (<=100)
        auto res = tsptw_backtracking(inst, tt);
        ASSERT_TRUE(res.feasible);
        ASSERT_NEAR(res.best_cost, 45.0, 1e-9);

        // Tighten C2 close_time so both routes are infeasible
        inst.customers[2].close_time = 15.0;
        auto inf_res = tsptw_backtracking(inst, tt);
        ASSERT_TRUE(!inf_res.feasible);
    }

    std::cout << "[PASS] Module D tests passed!\n";
    return 0;
}
