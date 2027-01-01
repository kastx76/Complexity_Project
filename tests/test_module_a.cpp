#include <iostream>
#include <vector>
#include "test_runner.hpp"
#include "module_a/divide_conquer.hpp"

int main() {
    // A1: Empty and n=1
    auto empty_cp = closest_pair_divide_conquer({});
    ASSERT_NEAR(empty_cp.distance, 0.0, 1e-9);

    std::vector<Customer> single = {{1, 3.0, 4.0, "A", 0, 10, 1, 1}};
    auto single_cp = closest_pair_divide_conquer(single);
    ASSERT_NEAR(single_cp.distance, 0.0, 1e-9);

    // A1: Known points
    std::vector<Customer> pts = {
        {1, 2.0, 3.0, "A", 0, 10, 1, 1},
        {2, 12.0, 30.0, "B", 0, 10, 1, 1},
        {3, 40.0, 50.0, "C", 0, 10, 1, 1},
        {4, 5.0, 1.0, "D", 0, 10, 1, 1},
        {5, 12.0, 10.0, "E", 0, 10, 1, 1},
        {6, 3.0, 4.0, "F", 0, 10, 1, 1}
    };
    auto res = closest_pair_divide_conquer(pts);
    // Closest pair is (2,3) and (3,4) => sqrt(2)
    ASSERT_NEAR(res.distance, 1.41421356237, 1e-6);

    std::cout << "[PASS] Module A tests passed!\n";
    return 0;
}
