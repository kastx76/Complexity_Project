#pragma once
#include <vector>
#include "core/models.hpp"

struct ClosestPairResult {
    int id1;
    int x1;
    int y1;
    int id2;
    int x2;
    int y2;
    double distance;
};



ClosestPairResult closest_pair_bruteforce(const std::vector<Customer>& customers);
ClosestPairResult closest_pair_divide_conquer(const std::vector<Customer>& customers);
void hybrid_merge_sort(std::vector<Customer>& orders,int start, int end ,int threshold = 16);
void hybrid_quicksort(std::vector<Customer>& orders,int start, int end ,int threshold = 16);
long long count_inversions(std::vector<Customer> route);