#pragma once
#include <string>
#include <vector>

struct Customer {
    int id;
    double x;
    double y;
    std::string address;
    double open_time;
    double close_time;
    double weight;
    double value;
    
    double  get_deadline() const {
        return close_time ;
    }
};

struct Depot {
    int id;
    double x;
    double y;
};

struct Vehicle {
    int id;
    double capacity;
    double max_hours;
};

struct RoadEdge {
    int from;
    int to;
    double mean_time;
    double std_dev;
};

struct Instance {
    Depot depot;
    std::vector<Customer> customers;
    std::vector<Vehicle> vehicles;
    std::vector<RoadEdge> edges;
};
