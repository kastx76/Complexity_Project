#include "module_c/dp.hpp"
#include <algorithm>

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

    return res;
}


KnapsackDPResult knapsack_01_top_down(const std::vector<Customer>& customers, int capacity){
    
}