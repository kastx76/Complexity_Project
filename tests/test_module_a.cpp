#include <iostream>
#include <vector>
#include "test_runner.hpp"
#include "module_a/divide_conquer.hpp"

int main() {
    std::vector<double> empty_list = {};
    ASSERT_EQ(count_inversions(empty_list), 0);

    std::cout << "[PASS] Module A starter test passed!\n";
    return 0;
}
