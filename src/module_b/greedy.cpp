#include "module_b/greedy.hpp"
#include <limits.h>
#include <math.h>
#include <algorithm>

FractionalKnapsackResult fractional_knapsack(const std::vector<Customer>& customers,double capacity){
    
    std::vector<Customer> sorted_customers = customers;
    
    std::sort(sorted_customers.begin(),sorted_customers.end(),[](const Customer& a, const Customer& b) {
    double ratioA = static_cast<double>(a.value) / a.weight;
    double ratioB = static_cast<double>(b.value) / b.weight;
    return ratioA > ratioB; });
    FractionalKnapsackResult res;
    int i =0 ;
    while (capacity > 0 && i < sorted_customers.size() ){
        if (capacity - sorted_customers[i].weight >= 0){
            capacity= capacity - sorted_customers[i].weight;
            res.total_value += sorted_customers[i].value;
            res.total_weight += sorted_customers[i].weight;
            res.items.push_back(FractionalSelection {sorted_customers[i].id, 1, sorted_customers[i].weight,sorted_customers[i].value}); 
        }else{
            double fraction = capacity/ sorted_customers[i].weight;
            capacity = 0;
            res.total_value += sorted_customers[i].value * fraction;
            res.total_weight+= sorted_customers[i].weight * fraction;
            res.items.push_back(FractionalSelection {sorted_customers[i].id, fraction, sorted_customers[i].weight * fraction,sorted_customers[i].value * fraction}); 
        }
        i++;
    }
    return res;
}