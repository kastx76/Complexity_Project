#include "module_b/greedy.hpp"
#include <limits.h>
#include <math.h>
#include <queue>
#include <algorithm>

std::vector<Customer> schedule_intervals_greedy(const std::vector<Customer>& customers
) {
    std::vector<Customer> sorted_customers = customers;

    std::sort(
        sorted_customers.begin(),
        sorted_customers.end(),
        [](const Customer& a, const Customer& b) {
            return a.close_time < b.close_time;
        }
    );

    std::vector<Customer> selected;
    double last_close_time = -std::numeric_limits<double>::infinity();
    for (const auto& customer : sorted_customers) {
        if (customer.open_time >= last_close_time) {
            selected.push_back(customer);
            last_close_time = customer.close_time;
        }
    }
    return selected;
}





MSTResult mst_kruskal(int num_nodes, const std::vector<RoadEdge>& edges){

    struct DSU {
        std::vector<int> parent;
        std::vector<int> rank;

        DSU(int n){
            parent.resize(n);
            rank.resize(n, 0);
            for (int i = 0; i < n; i++) {
                parent[i] = i;
            }
        } 

        int find(int x){
            if (x==parent[x]){
                return x;
            }
            return  parent[x] = find(parent[x]);
        }
        void unite(int x, int y){
            int rootA = find(x);
            int rootB = find(y);
            
            if(rootA == rootB){
                return ;
            }else{
                if (rank[rootA] < rank[rootB]){
                    parent[rootA] = rootB;
                }else if (rank[rootA] > rank[rootB]){
                    parent[rootB] = rootA;
                }else{
                    rank[rootA]++;
                    parent[rootB]=rootA;
                }
            }
        }

    };
    std::vector<RoadEdge> sorted_edges = edges ;
    std::sort(sorted_edges.begin(),sorted_edges.end(),[](const RoadEdge& a, const RoadEdge& b ){
        return a.mean_time < b.mean_time;
    });

    MSTResult res ;
    DSU dsu(num_nodes);

    for(const auto& edge : sorted_edges){
        int a = dsu.find(edge.from);
        int b = dsu.find(edge.to);
        if (a!=b){
            dsu.unite(a,b);
            res.total_weight += edge.mean_time;
            res.edges.push_back(edge);
        }    
    }
    return res;
}



MSTResult mst_prim(int num_nodes,const std::vector<RoadEdge>& edges,int start_node = 0) {
    // {neighbor, edge_index}
    std::vector<std::vector<std::pair<int, int>>> adj(num_nodes);

    for (int i = 0; i < edges.size(); i++) {
        const auto& edge = edges[i];
        adj[edge.from].push_back({edge.to, i});
        adj[edge.to].push_back({edge.from, i});
    }

    std::vector<bool> visited(num_nodes, false);

    //  Min-priority queue: {mean_time, {node, edge_index}}
    std::priority_queue<
        std::tuple<double, int, int>,
        std::vector<std::tuple<double, int, int>>,
        std::greater<std::tuple<double, int, int>>
    > pq;

    MSTResult res;
    res.total_weight = 0;

    //  Start from selected node
    pq.push({0, start_node, -1});

    while (!pq.empty()) {

        auto [weight, node, edge_index] = pq.top();
        pq.pop();

        if (visited[node])
            continue;

        visited[node] = true;

        if (edge_index != -1) {
            res.edges.push_back(edges[edge_index]);
            res.total_weight += weight;
        }

        for (const auto& [next_node, idx] : adj[node]) {

            if (!visited[next_node]) {
                pq.push({
                    edges[idx].mean_time,
                    next_node,
                    idx
                });
            }
        }
    }

    return res;
}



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
            res.items.push_back(FractionalSelection {sorted_customers[i].id, 1, static_cast<double>(sorted_customers[i].weight),static_cast<double>(sorted_customers[i].value)}); 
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