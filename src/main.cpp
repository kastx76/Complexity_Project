#include <iostream>
#include "core/models.hpp"
#include "module_a/divide_conquer.hpp"


int main(){
std::vector<Customer> customers = {
        {1, 12.5, 45.2, "101 Oak Street",   480.0,  720.0, 15.0, 250.0},
        {2, 34.0, 18.7, "245 Maple Avenue", 540.0,  900.0, 42.5, 610.0},
        {3, 67.8, 82.1, "88 Pine Boulevard",600.0, 1020.0,  8.2, 120.0},
        {4, 21.3, 64.9, "512 Cedar Lane",   480.0,  660.0, 30.0, 450.0},
        {5, 89.4, 11.0, "730 Elm Drive",    720.0, 1080.0, 19.5, 310.0},
        {6, 45.6, 53.3, "94 Birch Court",   510.0,  840.0, 55.0, 890.0}
    };
ClosestPairResult res = closest_pair_bruteforce(customers);

std::cout << "Point 1 [ID: " << res.id1 << " (" << res.x1 << ", " << res.y1 << ")] <-> "
          << "Point 2 [ID: " << res.id2 << " (" << res.x2 << ", " << res.y2 << ")] | "
          << "Distance: " << res.distance << '\n';
}