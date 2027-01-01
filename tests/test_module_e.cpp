#include <iostream>
#include <limits>
#include <vector>
#include "test_runner.hpp"
#include "module_d/backtracking.hpp"
#include "module_e/branch_bound.hpp"

int main() {
    // 1. E1 & E2: n=1 edge case and 4-city TSP cross-check with Module D (D1)
    {
        auto r1 = tsp_bb_reduced_matrix({{0.0}});
        ASSERT_NEAR(r1.best_cost, 0.0, 1e-9);
        ASSERT_EQ(r1.best_tour.size(), 2u);

        auto t1 = tsp_bb_one_tree({{0.0}});
        ASSERT_NEAR(t1.best_cost, 0.0, 1e-9);
        ASSERT_EQ(t1.best_tour.size(), 2u);

        std::vector<std::vector<double>> dist = {
            {0, 10, 15, 20},
            {10, 0, 35, 25},
            {15, 35, 0, 30},
            {20, 25, 30, 0}
        };
        auto d_res = tsp_backtracking(dist);
        auto e1_res = tsp_bb_reduced_matrix(dist, SearchStrategy::BEST_FIRST, InitialBoundMode::GREEDY);
        auto e2_res = tsp_bb_one_tree(dist, SearchStrategy::BEST_FIRST, InitialBoundMode::GREEDY);

        ASSERT_NEAR(e1_res.best_cost, d_res.best_cost, 1e-9);
        ASSERT_NEAR(e2_res.best_cost, d_res.best_cost, 1e-9);
        ASSERT_TRUE(e1_res.root_lower_bound <= e1_res.best_cost + 1e-9);
        ASSERT_TRUE(e2_res.root_lower_bound <= e2_res.best_cost + 1e-9);
    }

    // 2. E5: All search strategies & initial bound modes yield same optimum
    {
        std::vector<std::vector<double>> dist = {
            {0, 12, 10, 19, 8},
            {12, 0, 3, 7, 6},
            {10, 3, 0, 2, 20},
            {19, 7, 2, 0, 4},
            {8, 6, 20, 4, 0}
        };
        auto ref = tsp_backtracking(dist);
        for (auto strat : {SearchStrategy::DFS, SearchStrategy::BFS, SearchStrategy::BEST_FIRST}) {
            for (auto init : {InitialBoundMode::NONE, InitialBoundMode::GREEDY, InitialBoundMode::TWO_OPT}) {
                auto r_mat = tsp_bb_reduced_matrix(dist, strat, init);
                auto r_1t  = tsp_bb_one_tree(dist, strat, init);
                ASSERT_NEAR(r_mat.best_cost, ref.best_cost, 1e-9);
                ASSERT_NEAR(r_1t.best_cost, ref.best_cost, 1e-9);
            }
        }
    }

    // 3. E1 & E2: Asymmetric TSP with ties
    {
        std::vector<std::vector<double>> asym = {
            {0, 5, 5, 9},
            {5, 0, 5, 5},
            {9, 5, 0, 5},
            {5, 9, 5, 0}
        };
        auto d_res = tsp_backtracking(asym);
        auto e1_res = tsp_bb_reduced_matrix(asym);
        auto e2_res = tsp_bb_one_tree(asym);
        ASSERT_NEAR(e1_res.best_cost, d_res.best_cost, 1e-9);
        ASSERT_NEAR(e2_res.best_cost, d_res.best_cost, 1e-9);
    }

    std::cout << "[PASS] Module E tests passed!\n";
    return 0;
}
