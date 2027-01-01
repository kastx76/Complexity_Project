#include "module_c/dp.hpp"
#include <algorithm>
#include <bits/stdc++.h>

KnapsackDPResult knapsack_01_bottom_up(const std::vector<Customer>& customers, int capacity){
    
    int items = customers.size(); 
    //    dp[capacity][until item i]
    std::vector<std::vector<int>> dp(capacity+1,std::vector<int>(items+1,0));
    
    for (int i = 1 ; i < capacity+1 ;i++){
        for (int j = 1 ; j < items+1 ; j++){
            if(i >= customers[j-1].weight ){
                dp[i][j] = std::max(customers[j-1].value + dp[i - customers[j-1].weight][j-1], dp[i][j-1]);
            }else{
                dp[i][j] =  dp[i][j-1];
            }
        }
    }

    KnapsackDPResult res;

    res.max_value = dp[capacity][items];
    res.total_weight = 0;

    int i = capacity;
    int j = items;

    while (i > 0 && j > 0) {

        if (dp[i][j] != dp[i][j-1]) {

            // Customer was selected
            res.chosen_items.push_back(customers[j-1]);

            res.total_weight += customers[j-1].weight;

            i -= customers[j-1].weight;
        }

        j--;
    }
    std::reverse(res.chosen_items.begin(), res.chosen_items.end());
    return res;
}


int top_down(int capacity, int item,const std::vector<Customer>& customers,std::vector<std::vector<int>>& dp){
        if (capacity==0 || item < 0){
            return 0;
        }
        if (dp[capacity][item]!=-1){
            return dp[capacity][item];
        }

        int execlude = top_down(capacity,item-1,customers,dp);
        int include = 0;

        if(capacity >= customers[item].weight){
            include = customers[item].value + top_down(capacity-customers[item].weight,item-1,customers,dp);
        }
        dp[capacity][item]= std::max(include,execlude);
        return dp[capacity][item];
};

KnapsackDPResult knapsack_01_top_down(const std::vector<Customer>& customers, int capacity){
    
    int items = customers.size(); 
    std::vector<std::vector<int>> dp(capacity+1,std::vector<int>(items,-1));

    KnapsackDPResult res ;
    res.max_value = top_down(capacity,items-1,customers,dp);
    res.total_weight = 0;

    int remaining_capacity = capacity;

    for (int j = items-1; j >= 0; j--) {
        if (remaining_capacity == 0)
            break;
        
        int exclude = top_down(remaining_capacity,j-1,customers,dp);

        int include = 0;

        if (remaining_capacity >= customers[j].weight) {
            include = customers[j].value +
                top_down(remaining_capacity-customers[j].weight,j-1,customers,dp);
        }

        if (include > exclude) {
            res.chosen_items.push_back(customers[j]);
            res.total_weight += customers[j].weight;
            remaining_capacity -= customers[j].weight;
        }
    }
    std::reverse(res.chosen_items.begin(), res.chosen_items.end());
    return res;
}


int knapsack_01_1d(const std::vector<Customer>& customers, int capacity){    
    int items = customers.size();
    std::vector<int> dp(capacity + 1, 0);
    for (int j = 0; j < items; j++) {
        for (int i = capacity; i >= customers[j].weight; i--) {
            dp[i] = std::max(dp[i],customers[j].value + dp[i - customers[j].weight]);
        }
    }
    return dp[capacity];
}


EditDistanceResult edit_distance_aligned(const std::string& s1, const std::string& s2) {
    int l1 = s1.size();
    int l2 = s2.size();

    std::vector<std::vector<int>> dp(l1 + 1, std::vector<int>(l2 + 1, 0));

    for (int i = 1; i < l1 + 1; i++) {
        dp[i][0] = i;
    }
    for (int j = 1; j < l2 + 1; j++) {
        dp[0][j] = j;
    }

    for (int i = 1; i < l1 + 1; i++) {
        for (int j = 1; j < l2 + 1; j++) {
            if (s1[i-1] == s2[j-1]) {
                dp[i][j] = dp[i-1][j-1];
            } else {
                dp[i][j] = 1 + std::min({dp[i][j-1], dp[i-1][j-1], dp[i-1][j]}); 
            }
        }
    }
    EditDistanceResult res ;
    res.distance= dp[l1][l2];

    int i = l1, j = l2;
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && dp[i][j] == dp[i-1][j-1] + (s1[i-1] != s2[j-1])) {
            res.aligned_s1 += s1[i-1];
            res.aligned_s2 += s2[j-1];
            i--;
            j--;
        } else if (i > 0 && dp[i][j] == dp[i-1][j] + 1) {
            res.aligned_s1 += s1[i-1];
            res.aligned_s2 += '-';
            i--;            // delete
        } else {
            res.aligned_s1 += '-';
            res.aligned_s2 += s2[j-1];
            j--;            // insert
        }
    }
    std::reverse(res.aligned_s1.begin(), res.aligned_s1.end());
    std::reverse(res.aligned_s2.begin(), res.aligned_s2.end());

    return res;                       
}

std::vector<std::pair<int, int>> flag_duplicate_customers(const std::vector<Customer>& customers,int max_edit_distance=3) {
    
    std::vector<std::pair<int, int>> duplicates;
    int n = customers.size();
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {

            EditDistanceResult result = edit_distance_aligned(
                customers[i].address,
                customers[j].address
            );
            if (result.distance <= max_edit_distance) {
                duplicates.push_back({
                    customers[i].id,
                    customers[j].id
                });
            }
        }
    }

    return duplicates;
}


WeightedScheduleResult weighted_interval_scheduling(const std::vector<Customer>& customers){
    
    int n = customers.size();
    std::vector<Customer> sorted = customers;


    std::sort(sorted.begin(), sorted.end(),
        [](const Customer& a, const Customer& b) {
            return a.close_time < b.close_time;
        }
    );

        // find previous compatible interval
    std::vector<int> p(n, -1);

    for (int i = 0; i < n; i++) {
        int left = 0;
        int right = i - 1;
        int best = -1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (sorted[mid].close_time <= sorted[i].open_time) {
                best = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        p[i] = best;
    }

    std::vector<double> dp(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        double include = sorted[i-1].value + dp[p[i-1] + 1];
        double exclude = dp[i-1];

        dp[i] = std::max(include, exclude);
    }

    // 4. Reconstruct selected customers
    WeightedScheduleResult res;

    res.max_value = dp[n];

    int i = n;

    while (i > 0) {
        double include = sorted[i-1].value + dp[p[i-1] + 1];
        double exclude = dp[i-1];

        if (include > exclude) {
            res.selected_customers.push_back(sorted[i-1]);
            i = p[i-1] + 1;
        } else {
            i--;
        }
    }

    std::reverse(res.selected_customers.begin(),res.selected_customers.end());

    return res;
}


TSPResult held_karp_tsp(const std::vector<std::vector<double>>& dist_matrix){

}

TSPResult held_karp_tsp(const std::vector<std::vector<double>>& dist_matrix) {
    
    int n = dist_matrix.size();
    if (n == 0)
        return {0.0, {}};

    if (n == 1)
        return {0.0, {0, 0}};

    const int total_masks = 1 << n;
    const double INF = std::numeric_limits<double>::infinity();

    std::vector<std::vector<double>> dp(total_masks,std::vector<double>(n, INF));

    std::vector<std::vector<int>> parent(total_masks,std::vector<int>(n, -1));

    // Base case: start at depot (city 0)
    dp[1][0] = 0.0;

    for (int mask = 1; mask < total_masks; mask++) {

        for (int j = 1; j < n; j++) {

            if (!(mask & (1 << j))) 
                continue;

            int prev_mask = mask ^ (1 << j);

            for (int i = 0; i < n; i++) {
                if (!(prev_mask & (1 << i)))
                    continue;

                if (dp[prev_mask][i] == INF)
                    continue;

                double new_cost =
                    dp[prev_mask][i] + dist_matrix[i][j];

                if (new_cost < dp[mask][j]) {
                    dp[mask][j] = new_cost;
                    parent[mask][j] = i;
                }
            }
        }
    }

    // Find the optimal final city
    int full_mask = total_masks - 1;

    double min_cost = INF;
    int last_city = -1;

    for (int j = 1; j < n; j++) {

        double total =
            dp[full_mask][j] + dist_matrix[j][0];

        if (total < min_cost) {
            min_cost = total;
            last_city = j;
        }
    }

    if (last_city == -1)
        return {INF, {}};

    std::vector<int> tour;

    int mask = full_mask;
    int current = last_city;

    while (current != 0) {

        tour.push_back(current);

        int previous = parent[mask][current];

        mask ^= (1 << current);
        current = previous;
    }

    tour.push_back(0);

    std::reverse(tour.begin(), tour.end());

    // Return to depot
    tour.push_back(0);

    return {min_cost, tour};
}