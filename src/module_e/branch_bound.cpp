
#include "branch_bound.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <limits>
#include <numeric>
#include <queue>
#include <stdexcept>
#include <vector>

namespace {

const double INF = std::numeric_limits<double>::infinity();

struct TSPNode {
    std::vector<std::vector<double>> matrix;
    std::vector<int> path;
    std::vector<bool> visited;
    double lower_bound;
};

// Reduce every row and column.
// The total reduction is added to the lower bound.
double reduce_matrix(std::vector<std::vector<double>>& matrix) {
    int n = static_cast<int>(matrix.size());
    double reduction = 0.0;

    // Row reduction
    for (int i = 0; i < n; i++) {
        double minimum = INF;

        for (int j = 0; j < n; j++)
            minimum = std::min(minimum, matrix[i][j]);

        if (std::isfinite(minimum) && minimum > 0) {
            for (int j = 0; j < n; j++) {
                if (std::isfinite(matrix[i][j]))
                    matrix[i][j] -= minimum;
            }

            reduction += minimum;
        }
    }

    // Column reduction
    for (int j = 0; j < n; j++) {
        double minimum = INF;

        for (int i = 0; i < n; i++)
            minimum = std::min(minimum, matrix[i][j]);

        if (std::isfinite(minimum) && minimum > 0) {
            for (int i = 0; i < n; i++) {
                if (std::isfinite(matrix[i][j]))
                    matrix[i][j] -= minimum;
            }

            reduction += minimum;
        }
    }

    return reduction;
}

// Calculate the actual cost of a complete tour.
double calculate_tour_cost(
    const std::vector<int>& tour,
    const std::vector<std::vector<double>>& dist
) {
    double cost = 0.0;

    for (size_t i = 0; i + 1 < tour.size(); i++) {
        double edge = dist[tour[i]][tour[i + 1]];

        if (!std::isfinite(edge))
            return INF;

        cost += edge;
    }

    return cost;
}

// Construct an initial greedy tour.
std::vector<int> greedy_tour(
    const std::vector<std::vector<double>>& dist
) {
    int n = static_cast<int>(dist.size());

    std::vector<int> tour = {0};
    std::vector<bool> visited(n, false);

    visited[0] = true;

    int current = 0;

    while (static_cast<int>(tour.size()) < n) {
        int next = -1;
        double best = INF;

        for (int j = 0; j < n; j++) {
            if (!visited[j] && dist[current][j] < best) {
                best = dist[current][j];
                next = j;
            }
        }

        if (next == -1)
            return {};

        tour.push_back(next);
        visited[next] = true;
        current = next;
    }

    if (!std::isfinite(dist[current][0]))
        return {};

    tour.push_back(0);

    return tour;
}

// Improve a tour using 2-opt.
void improve_two_opt(
    std::vector<int>& tour,
    const std::vector<std::vector<double>>& dist
) {
    if (tour.empty())
        return;

    int n = static_cast<int>(tour.size()) - 1;

    bool improved = true;

    while (improved) {
        improved = false;

        for (int i = 1; i < n - 1; i++) {
            for (int k = i + 1; k < n; k++) {

                std::vector<int> candidate = tour;

                std::reverse(
                    candidate.begin() + i,
                    candidate.begin() + k + 1
                );

                double old_cost = calculate_tour_cost(tour, dist);
                double new_cost = calculate_tour_cost(candidate, dist);

                if (new_cost < old_cost) {
                    tour = candidate;
                    improved = true;
                }
            }
        }
    }
}

} // anonymous namespace


BranchBoundTSPResult tsp_bb_reduced_matrix(
    const std::vector<std::vector<double>>& dist_matrix,
    SearchStrategy strategy,
    InitialBoundMode init_mode
) {
    int n = static_cast<int>(dist_matrix.size());

    if (n == 0)
        throw std::invalid_argument("Distance matrix cannot be empty.");

    for (const auto& row : dist_matrix) {
        if (static_cast<int>(row.size()) != n)
            throw std::invalid_argument("Distance matrix must be square.");
    }

    BranchBoundTSPResult result;

    result.best_cost = INF;
    result.root_lower_bound = 0.0;
    result.nodes_explored = 0;
    result.nodes_pruned = 0;
    result.max_frontier_size = 0;

    if (n == 1) {
        result.best_cost = 0.0;
        result.root_lower_bound = 0.0;
        result.best_tour = {0, 0};
        return result;
    }

    // ----------------------------------------
    // 1. Generate initial upper bound
    // ----------------------------------------

    if (init_mode != InitialBoundMode::NONE) {

        std::vector<int> initial = greedy_tour(dist_matrix);

        if (!initial.empty()) {

            if (init_mode == InitialBoundMode::TWO_OPT)
                improve_two_opt(initial, dist_matrix);

            result.best_cost =
                calculate_tour_cost(initial, dist_matrix);

            result.best_tour = initial;
        }
    }

    // ----------------------------------------
    // 2. Initialize root node
    // ----------------------------------------

    TSPNode root;

    root.matrix = dist_matrix;
    root.path = {0};
    root.visited.assign(n, false);
    root.visited[0] = true;
    root.lower_bound = 0.0;

    // Diagonal entries are forbidden.
    for (int i = 0; i < n; i++)
        root.matrix[i][i] = INF;

    // Reduce the root matrix.
    root.lower_bound += reduce_matrix(root.matrix);

    result.root_lower_bound = root.lower_bound;

    // ----------------------------------------
    // 3. Frontier initialization
    // ----------------------------------------

    std::deque<TSPNode> frontier;

    frontier.push_back(root);

    // Used only for BEST_FIRST.
    auto compare = [](const TSPNode& a, const TSPNode& b) {
        return a.lower_bound > b.lower_bound;
    };

    std::priority_queue<
        TSPNode,
        std::vector<TSPNode>,
        decltype(compare)
    > priority_frontier(compare);

    if (strategy == SearchStrategy::BEST_FIRST) {
        priority_frontier.push(root);
        frontier.clear();
    }

    // ----------------------------------------
    // 4. Branch and Bound search
    // ----------------------------------------

    while (
        strategy == SearchStrategy::BEST_FIRST
            ? !priority_frontier.empty()
            : !frontier.empty()
    ) {

        TSPNode current;

        // Select next node according to strategy.
        if (strategy == SearchStrategy::BEST_FIRST) {

            current = priority_frontier.top();
            priority_frontier.pop();

        } else if (strategy == SearchStrategy::DFS) {

            current = frontier.back();
            frontier.pop_back();

        } else {

            current = frontier.front();
            frontier.pop_front();
        }

        // ------------------------------------
        // Pruning using lower bound
        // ------------------------------------

        if (current.lower_bound >= result.best_cost) {
            result.nodes_pruned++;
            continue;
        }

        result.nodes_explored++;

        int last = current.path.back();

        // ------------------------------------
        // Complete tour
        // ------------------------------------

        if (static_cast<int>(current.path.size()) == n) {

            double return_cost = current.matrix[last][0];

            if (!std::isfinite(return_cost)) {
                result.nodes_pruned++;
                continue;
            }

            double total_bound =
                current.lower_bound + return_cost;

            if (total_bound < result.best_cost) {

                result.best_cost = total_bound;

                result.best_tour = current.path;
                result.best_tour.push_back(0);
            }

            continue;
        }

        // ------------------------------------
        // Generate children
        // ------------------------------------

        for (int next = 0; next < n; next++) {

            if (current.visited[next])
                continue;

            double edge_cost = current.matrix[last][next];

            if (!std::isfinite(edge_cost)) {
                result.nodes_pruned++;
                continue;
            }

            TSPNode child = current;

            child.path.push_back(next);
            child.visited[next] = true;

            // Assign edge last -> next.
            // Remove its row and column.
            for (int j = 0; j < n; j++)
                child.matrix[last][j] = INF;

            for (int i = 0; i < n; i++)
                child.matrix[i][next] = INF;

            // Prevent returning to the depot prematurely.
            if (static_cast<int>(child.path.size()) < n)
                child.matrix[next][0] = INF;

            // Update lower bound.
            child.lower_bound += edge_cost;

            child.lower_bound += reduce_matrix(child.matrix);

            // --------------------------------
            // Bound-based pruning
            // --------------------------------

            if (child.lower_bound >= result.best_cost) {
                result.nodes_pruned++;
                continue;
            }

            // Insert into the appropriate frontier.
            if (strategy == SearchStrategy::BEST_FIRST) {

                priority_frontier.push(child);

                result.max_frontier_size = std::max(
                    result.max_frontier_size,
                    priority_frontier.size()
                );

            } else {

                frontier.push_back(child);

                result.max_frontier_size = std::max(
                    result.max_frontier_size,
                    frontier.size()
                );
            }
        }
    }

    return result;
}

// ============================================================================
// E2: TSP Branch & Bound with 1-Tree Lower Bound
// ============================================================================
namespace {

double mst_cost_subset(
    const std::vector<int>& nodes,
    const std::vector<std::vector<double>>& dist
) {
    int m = static_cast<int>(nodes.size());
    if (m <= 1)
        return 0.0;

    std::vector<double> min_edge(m, INF);
    std::vector<bool> in_mst(m, false);
    min_edge[0] = 0.0;

    double total = 0.0;
    for (int iter = 0; iter < m; iter++) {
        int u = -1;
        for (int i = 0; i < m; i++) {
            if (!in_mst[i] && (u == -1 || min_edge[i] < min_edge[u]))
                u = i;
        }
        if (u == -1 || !std::isfinite(min_edge[u]))
            return INF;

        in_mst[u] = true;
        total += min_edge[u];

        for (int v = 0; v < m; v++) {
            if (!in_mst[v]) {
                double w = std::min(dist[nodes[u]][nodes[v]], dist[nodes[v]][nodes[u]]);
                if (w < min_edge[v])
                    min_edge[v] = w;
            }
        }
    }
    return total;
}

double one_tree_lower_bound(
    const std::vector<int>& path,
    const std::vector<bool>& visited,
    double path_cost,
    const std::vector<std::vector<double>>& dist
) {
    int n = static_cast<int>(dist.size());
    std::vector<int> unvisited;
    unvisited.reserve(n - static_cast<int>(path.size()));
    for (int i = 0; i < n; i++) {
        if (!visited[i])
            unvisited.push_back(i);
    }

    int last = path.back();
    if (unvisited.empty()) {
        return std::isfinite(dist[last][0]) ? (path_cost + dist[last][0]) : INF;
    }

    double mst = mst_cost_subset(unvisited, dist);
    if (!std::isfinite(mst))
        return INF;

    // Root node: 1-tree = MST on {1..n-1} + two cheapest edges incident to depot 0
    if (path.size() == 1) {
        if (unvisited.size() == 1) {
            int u = unvisited[0];
            return (std::isfinite(dist[0][u]) && std::isfinite(dist[u][0]))
                       ? (dist[0][u] + dist[u][0])
                       : INF;
        }
        double e1 = INF, e2 = INF;
        for (int u : unvisited) {
            double w = std::min(dist[0][u], dist[u][0]);
            if (w < e1) {
                e2 = e1;
                e1 = w;
            } else if (w < e2) {
                e2 = w;
            }
        }
        if (!std::isfinite(e1) || !std::isfinite(e2))
            return INF;
        return mst + e1 + e2;
    }

    // Partial tour: path_cost + MST(unvisited) + min(last -> U) + min(U -> 0)
    double min_out = INF;
    double min_back = INF;
    for (int u : unvisited) {
        min_out = std::min(min_out, dist[last][u]);
        min_back = std::min(min_back, dist[u][0]);
    }
    if (!std::isfinite(min_out) || !std::isfinite(min_back))
        return INF;

    return path_cost + mst + min_out + min_back;
}

} // anonymous namespace

BranchBoundTSPResult tsp_bb_one_tree(
    const std::vector<std::vector<double>>& dist_matrix,
    SearchStrategy strategy,
    InitialBoundMode init_mode
) {
    int n = static_cast<int>(dist_matrix.size());

    if (n == 0)
        throw std::invalid_argument("Distance matrix cannot be empty.");

    for (const auto& row : dist_matrix) {
        if (static_cast<int>(row.size()) != n)
            throw std::invalid_argument("Distance matrix must be square.");
    }

    BranchBoundTSPResult result;
    result.best_cost = INF;
    result.root_lower_bound = 0.0;
    result.nodes_explored = 0;
    result.nodes_pruned = 0;
    result.max_frontier_size = 0;

    if (n == 1) {
        result.best_cost = 0.0;
        result.best_tour = {0, 0};
        return result;
    }

    if (init_mode != InitialBoundMode::NONE) {
        std::vector<int> initial = greedy_tour(dist_matrix);
        if (!initial.empty()) {
            if (init_mode == InitialBoundMode::TWO_OPT)
                improve_two_opt(initial, dist_matrix);
            result.best_cost = calculate_tour_cost(initial, dist_matrix);
            result.best_tour = initial;
        }
    }

    struct OneTreeNode {
        std::vector<int> path;
        std::vector<bool> visited;
        double path_cost;
        double lower_bound;
    };

    OneTreeNode root;
    root.path = {0};
    root.visited.assign(n, false);
    root.visited[0] = true;
    root.path_cost = 0.0;
    root.lower_bound = one_tree_lower_bound(root.path, root.visited, 0.0, dist_matrix);
    result.root_lower_bound = root.lower_bound;

    std::deque<OneTreeNode> frontier;
    auto compare = [](const OneTreeNode& a, const OneTreeNode& b) {
        return a.lower_bound > b.lower_bound;
    };
    std::priority_queue<OneTreeNode, std::vector<OneTreeNode>, decltype(compare)> pq(compare);

    if (strategy == SearchStrategy::BEST_FIRST) {
        pq.push(root);
        result.max_frontier_size = 1;
    } else {
        frontier.push_back(root);
        result.max_frontier_size = 1;
    }

    while (strategy == SearchStrategy::BEST_FIRST ? !pq.empty() : !frontier.empty()) {
        OneTreeNode current;
        if (strategy == SearchStrategy::BEST_FIRST) {
            current = pq.top();
            pq.pop();
        } else if (strategy == SearchStrategy::DFS) {
            current = frontier.back();
            frontier.pop_back();
        } else {
            current = frontier.front();
            frontier.pop_front();
        }

        if (current.lower_bound >= result.best_cost) {
            result.nodes_pruned++;
            continue;
        }

        result.nodes_explored++;
        int last = current.path.back();

        if (static_cast<int>(current.path.size()) == n) {
            double return_cost = dist_matrix[last][0];
            if (!std::isfinite(return_cost)) {
                result.nodes_pruned++;
                continue;
            }
            double total_cost = current.path_cost + return_cost;
            if (total_cost < result.best_cost) {
                result.best_cost = total_cost;
                result.best_tour = current.path;
                result.best_tour.push_back(0);
            }
            continue;
        }

        for (int next = 1; next < n; next++) {
            if (current.visited[next])
                continue;
            double edge_cost = dist_matrix[last][next];
            if (!std::isfinite(edge_cost)) {
                result.nodes_pruned++;
                continue;
            }

            OneTreeNode child;
            child.path = current.path;
            child.path.push_back(next);
            child.visited = current.visited;
            child.visited[next] = true;
            child.path_cost = current.path_cost + edge_cost;
            child.lower_bound = one_tree_lower_bound(
                child.path, child.visited, child.path_cost, dist_matrix);

            if (child.lower_bound >= result.best_cost) {
                result.nodes_pruned++;
                continue;
            }

            if (strategy == SearchStrategy::BEST_FIRST) {
                pq.push(child);
                result.max_frontier_size = std::max(result.max_frontier_size, pq.size());
            } else {
                frontier.push_back(child);
                result.max_frontier_size = std::max(result.max_frontier_size, frontier.size());
            }
        }
    }

    return result;
}
