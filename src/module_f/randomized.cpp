#include "module_f/randomized.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <random>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

// 3-way randomized quicksort by Customer::get_deadline() (close_time).
// Handles duplicate deadlines without degrading to O(n^2).
void quicksort_3way(std::vector<Customer>& orders, int left, int right, std::mt19937& rng) {
    if (left >= right) return;

    std::uniform_int_distribution<int> pivot_dist(left, right);
    int pivot_idx = pivot_dist(rng);
    std::swap(orders[left], orders[pivot_idx]);
    double pivot = orders[left].get_deadline();

    int lt = left;      // orders[left..lt-1] < pivot
    int gt = right;     // orders[gt+1..right] > pivot
    int i = left + 1;   // orders[lt..i-1] == pivot

    while (i <= gt) {
        double val = orders[i].get_deadline();
        if (val < pivot) {
            std::swap(orders[lt], orders[i]);
            ++lt;
            ++i;
        } else if (val > pivot) {
            std::swap(orders[i], orders[gt]);
            --gt;
        } else {
            ++i;
        }
    }

    quicksort_3way(orders, left, lt - 1, rng);
    quicksort_3way(orders, gt + 1, right, rng);
}

struct CellKey {
    int64_t gx;
    int64_t gy;
    bool operator==(const CellKey& other) const {
        return gx == other.gx && gy == other.gy;
    }
};

struct CellKeyHash {
    size_t operator()(const CellKey& k) const {
        uint64_t h1 = static_cast<uint64_t>(k.gx) * 0x9e3779b97f4a7c15ULL;
        uint64_t h2 = static_cast<uint64_t>(k.gy) * 0xbf58476d1ce4e5b9ULL;
        uint64_t h = h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
        return static_cast<size_t>(h);
    }
};

double dist_between(const Customer& a, const Customer& b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

ClosestPairResult make_pair_result(const Customer& a, const Customer& b, double d) {
    ClosestPairResult res{};
    res.id1 = a.id;
    res.x1 = static_cast<int>(a.x);
    res.y1 = static_cast<int>(a.y);
    res.id2 = b.id;
    res.x2 = static_cast<int>(b.x);
    res.y2 = static_cast<int>(b.y);
    res.distance = d;
    return res;
}

} // namespace

// F1: Las Vegas Randomized Quicksort (always exact, O(n log n) expected time)
void randomized_quicksort(std::vector<Customer>& orders, unsigned int seed) {
    if (orders.size() <= 1) return;
    std::mt19937 rng(seed);
    quicksort_3way(orders, 0, static_cast<int>(orders.size()) - 1, rng);
}

// F1: Las Vegas Randomized Closest Pair via incremental spatial hashing
// (Rabin / Khuller-Matias algorithm: always exact, O(n) expected time)
ClosestPairResult randomized_closest_pair(const std::vector<Customer>& customers, unsigned int seed) {
    const size_t n = customers.size();
    if (n < 2) {
        return ClosestPairResult{};
    }

    std::vector<Customer> pts = customers;
    std::mt19937 rng(seed);
    std::shuffle(pts.begin(), pts.end(), rng);

    double best_dist = dist_between(pts[0], pts[1]);
    ClosestPairResult best = make_pair_result(pts[0], pts[1], best_dist);
    if (best_dist == 0.0) {
        return best;
    }

    auto cell_of = [&](const Customer& c, double cell_size) -> CellKey {
        return {
            static_cast<int64_t>(std::floor(c.x / cell_size)),
            static_cast<int64_t>(std::floor(c.y / cell_size))
        };
    };

    std::unordered_map<CellKey, std::vector<size_t>, CellKeyHash> grid;
    auto rebuild_grid = [&](size_t count, double cell_size) {
        grid.clear();
        grid.reserve(count);
        for (size_t k = 0; k < count; ++k) {
            grid[cell_of(pts[k], cell_size)].push_back(k);
        }
    };

    rebuild_grid(2, best_dist);

    for (size_t i = 2; i < n; ++i) {
        CellKey ck = cell_of(pts[i], best_dist);
        bool improved = false;

        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                CellKey neighbor{ck.gx + dx, ck.gy + dy};
                auto it = grid.find(neighbor);
                if (it == grid.end()) continue;

                for (size_t j : it->second) {
                    double d = dist_between(pts[i], pts[j]);
                    if (d < best_dist) {
                        best_dist = d;
                        best = make_pair_result(pts[i], pts[j], best_dist);
                        improved = true;
                        if (best_dist == 0.0) {
                            return best;
                        }
                    }
                }
            }
        }

        if (improved) {
            rebuild_grid(i + 1, best_dist);
        } else {
            grid[ck].push_back(i);
        }
    }

    return best;
}
