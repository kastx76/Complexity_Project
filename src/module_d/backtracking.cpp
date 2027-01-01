#include "backtracking.hpp"
#include <functional>
#include <algorithm>
#include <limits>

using namespace std;

BacktrackTSPResult tsp_backtracking(
    const vector<vector<double>>& dist_matrix
) {
    int n = dist_matrix.size();

    BacktrackTSPResult result;
    result.feasible = false;
    result.best_cost = numeric_limits<double>::infinity();
    result.nodes_explored = 0;

    if (n == 0)
        return result;

    if (n == 1) {
        result.feasible = true;
        result.best_cost = 0;
        result.best_tour = {0, 0};
        result.nodes_explored = 1;
        return result;
    }

    vector<bool> visited(n, false);
    vector<int> path;

    visited[0] = true;
    path.push_back(0);

    function<void(int, int, double)> backtrack =
        [&](int current_city, int count, double current_cost) {

        result.nodes_explored++;

        // BASE CASE
        if (count == n) {

            double total_cost =
                current_cost + dist_matrix[current_city][0];

            if (total_cost < result.best_cost) {
                result.best_cost = total_cost;
                result.best_tour = path;
                result.best_tour.push_back(0);
                result.feasible = true;
            }

            return;
        }

        // PRUNING
        if (current_cost >= result.best_cost)
            return;

        // EXPLORE
        for (int i = 1; i < n; i++) {

            if (!visited[i]) {

                // CHOOSE
                visited[i] = true;
                path.push_back(i);

                // RECURSE
                backtrack(
                    i,
                    count + 1,
                    current_cost + dist_matrix[current_city][i]
                );

                // UNDO
                path.pop_back();
                visited[i] = false;
            }
        }
    };

    backtrack(0, 1, 0);

    return result;
}

//D2 : drivers to zones function (drivers may visit many zones if hours allow , dirvers can be blacklisted from certain zones)


AssignmentResult assign_drivers_to_zones(
    const DriverZoneConstraints& problem
) {
    int n = problem.num_zones;
    int m = problem.num_drivers;

    AssignmentResult result;
    result.feasible = false;
    result.nodes_explored = 0;

    vector<int> assignment(n, -1);
    vector<double> current_hours(m, 0.0);
    vector<double> current_load(m, 0.0);

    // Check forbidden zone pairs
    auto is_forbidden = [&](int z1, int z2) {
        for (const auto& p : problem.forbidden_pairs) {
            if ((p.first == z1 && p.second == z2) ||
                (p.first == z2 && p.second == z1)) {
                return true;
            }
        }
        return false;
    };

    // Check whether a driver can take a zone
    auto can_assign = [&](int zone, int driver) {

        if (current_hours[driver] + problem.zone_hours[zone]
            > problem.driver_max_hours[driver])
            return false;

        if (current_load[driver] + problem.zone_load[zone]
            > problem.driver_capacity[driver])
            return false;

        for (int z = 0; z < n; z++) {
            if (assignment[z] == driver &&
                is_forbidden(zone, z))
                return false;
        }

        return true;
    };

    // MRV: Select the unassigned zone with fewest valid drivers
    auto select_zone = [&]() {

        int best_zone = -1;
        int min_options = m + 1;

        for (int z = 0; z < n; z++) {

            if (assignment[z] != -1)
                continue;

            int options = 0;

            for (int d = 0; d < m; d++) {
                if (can_assign(z, d))
                    options++;
            }

            if (options < min_options) {
                min_options = options;
                best_zone = z;
            }
        }

        return best_zone;
    };

    // Backtracking with forward checking
    function<bool(int)> backtrack = [&](int assigned) {

        result.nodes_explored++;

        if (assigned == n)
            return true;

        int zone = select_zone();

        if (zone == -1)
            return false;

        for (int d = 0; d < m; d++) {

            if (!can_assign(zone, d))
                continue;

            // CHOOSE
            assignment[zone] = d;
            current_hours[d] += problem.zone_hours[zone];
            current_load[d] += problem.zone_load[zone];

            // FORWARD CHECKING
            bool valid = true;

            for (int z = 0; z < n; z++) {

                if (assignment[z] != -1)
                    continue;

                bool has_valid_driver = false;

                for (int driver = 0; driver < m; driver++) {
                    if (can_assign(z, driver)) {
                        has_valid_driver = true;
                        break;
                    }
                }

                if (!has_valid_driver) {
                    valid = false;
                    break;
                }
            }

            // RECURSE
            if (valid && backtrack(assigned + 1))
                return true;

            // UNDO
            assignment[zone] = -1;
            current_hours[d] -= problem.zone_hours[zone];
            current_load[d] -= problem.zone_load[zone];
        }

        return false;
    };

    result.feasible = backtrack(0);
    result.zone_to_driver = assignment;

    return result;
}



// D3: TSP with Time Windows using Backtracking
// Prune a branch when a customer cannot be reached
// within its closing time.

BacktrackTSPResult tsptw_backtracking(
    const Instance& instance,
    const vector<vector<double>>& travel_time
) {
    int n = instance.customers.size();

    BacktrackTSPResult result;
    result.feasible = false;
    result.best_cost = numeric_limits<double>::infinity();
    result.nodes_explored = 0;

    if (n == 0 || static_cast<int>(travel_time.size()) != n)
        return result;

    for (const auto& row : travel_time) {
        if (static_cast<int>(row.size()) != n)
            return result;
    }

    if (n == 1) {
        result.feasible = true;
        result.best_cost = 0;
        result.best_tour = {0, 0};
        result.nodes_explored = 1;
        return result;
    }

    vector<bool> visited(n, false);
    vector<int> path;

    visited[0] = true;
    path.push_back(0);

    function<void(int, double, double)> backtrack =
        [&](int current, double current_time, double current_cost) {

        result.nodes_explored++;

        // BASE CASE: all customers visited
        if (static_cast<int>(path.size()) == n) {

            double return_time =
                current_time + travel_time[current][0];

            double total_cost =
                current_cost + travel_time[current][0];

            // Check whether the depot can be reached
            // within its closing time.
            if (return_time > instance.customers[0].close_time)
                return;

            if (total_cost < result.best_cost) {
                result.best_cost = total_cost;
                result.best_tour = path;
                result.best_tour.push_back(0);
                result.feasible = true;
            }

            return;
        }

        // COST PRUNING
        if (current_cost >= result.best_cost)
            return;

        // EXPLORE UNVISITED CUSTOMERS
        for (int next = 1; next < n; next++) {

            if (visited[next])
                continue;

            double arrival =
                current_time + travel_time[current][next];

            // If early, wait until opening time.
            double service_start =
                max(arrival, instance.customers[next].open_time);

            // TIME WINDOW PRUNING
            if (service_start > instance.customers[next].close_time)
                continue;

            // CHOOSE
            visited[next] = true;
            path.push_back(next);

            // RECURSE
            backtrack(
                next,
                service_start,
                current_cost + travel_time[current][next]
            );

            // UNDO
            path.pop_back();
            visited[next] = false;
        }
    };

    // Start at depot at its opening time.
    backtrack(
        0,
        instance.customers[0].open_time,
        0.0
    );

    return result;
}
