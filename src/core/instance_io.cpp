#include "core/instance_io.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <numeric>
#include <random>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Parses a single CSV line, supporting double-quoted fields and escaped "".
std::vector<std::string> parse_csv_line(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    bool in_quotes = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (in_quotes) {
            if (c == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current.push_back('"');
                    ++i;
                } else {
                    in_quotes = false;
                }
            } else {
                current.push_back(c);
            }
        } else {
            if (c == '"') {
                in_quotes = true;
            } else if (c == ',') {
                fields.push_back(current);
                current.clear();
            } else if (c != '\r') {
                current.push_back(c);
            }
        }
    }
    fields.push_back(current);
    return fields;
}

std::string escape_csv_field(const std::string& field) {
    if (field.find_first_of(",\"\r\n") == std::string::npos) {
        return field;
    }
    std::string out = "\"";
    for (char c : field) {
        if (c == '"') out += "\"\"";
        else out.push_back(c);
    }
    out.push_back('"');
    return out;
}

double euclidean_dist(double x1, double y1, double x2, double y2) {
    double dx = x1 - x2;
    double dy = y1 - y2;
    return std::sqrt(dx * dx + dy * dy);
}

void add_edge(std::vector<RoadEdge>& edges,
              int from,
              int to,
              double dist,
              std::mt19937& rng) {
    std::uniform_real_distribution<double> traffic_dist(1.0, 1.4);
    std::uniform_real_distribution<double> noise_dist(0.10, 0.25);
    double mean_t = std::max(0.1, dist * traffic_dist(rng));
    double std_d = mean_t * noise_dist(rng);
    edges.push_back({from, to, mean_t, std_d});
}

} // namespace

Instance generate_instance(int num_customers,
                           unsigned int seed,
                           int num_vehicles) {
    if (num_customers < 0) {
        throw std::invalid_argument("num_customers must be non-negative");
    }
    if (num_vehicles < 1) {
        throw std::invalid_argument("num_vehicles must be at least 1");
    }

    std::mt19937 rng(seed);

    Instance inst;
    inst.depot = {0, 50.0, 50.0};

    static const char* street_names[] = {
        "Oak Street", "Maple Avenue", "Pine Boulevard", "Cedar Lane",
        "Elm Drive", "Birch Court", "Willow Way", "Spruce Road",
        "Chestnut Place", "Walnut Terrace"
    };
    constexpr int num_streets = sizeof(street_names) / sizeof(street_names[0]);

    std::uniform_real_distribution<double> coord_dist(0.0, 100.0);
    std::uniform_int_distribution<int> house_dist(10, 999);
    std::uniform_int_distribution<int> street_dist(0, num_streets - 1);
    std::uniform_int_distribution<int> open_slot_dist(0, 8);   // 480..720 in 30-min steps
    std::uniform_int_distribution<int> window_slot_dist(4, 12); // 120..360 min duration
    std::uniform_int_distribution<int> weight_dist(1, 50);
    std::uniform_int_distribution<int> value_dist(10, 500);

    inst.customers.reserve(static_cast<size_t>(num_customers));
    for (int i = 1; i <= num_customers; ++i) {
        Customer c;
        c.id = i;
        c.x = coord_dist(rng);
        c.y = coord_dist(rng);
        c.address = std::to_string(house_dist(rng)) + " " + street_names[street_dist(rng)];
        c.open_time = 480.0 + 30.0 * open_slot_dist(rng);
        c.close_time = c.open_time + 30.0 * window_slot_dist(rng);
        c.weight = weight_dist(rng);
        c.value = value_dist(rng);
        inst.customers.push_back(c);
    }

    inst.vehicles.reserve(static_cast<size_t>(num_vehicles));
    for (int v = 1; v <= num_vehicles; ++v) {
        Vehicle veh;
        veh.id = v;
        veh.capacity = 150.0;
        veh.max_hours = 8.0;
        inst.vehicles.push_back(veh);
    }

    // Node 0 = depot, nodes 1..num_customers = customers
    const int total_nodes = num_customers + 1;
    std::vector<std::pair<double, double>> coords(static_cast<size_t>(total_nodes));
    coords[0] = {inst.depot.x, inst.depot.y};
    for (int i = 0; i < num_customers; ++i) {
        coords[static_cast<size_t>(i + 1)] = {inst.customers[i].x, inst.customers[i].y};
    }

    if (num_customers <= 30) {
        inst.edges.reserve(static_cast<size_t>(total_nodes * (total_nodes - 1)));
        for (int u = 0; u < total_nodes; ++u) {
            for (int v = 0; v < total_nodes; ++v) {
                if (u == v) continue;
                double d = euclidean_dist(coords[u].first, coords[u].second,
                                          coords[v].first, coords[v].second);
                add_edge(inst.edges, u, v, d, rng);
            }
        }
    } else {
        // Connected sparse graph: bidirectional Hamiltonian cycle + random shortcuts
        const int extra_per_node = 3;
        inst.edges.reserve(static_cast<size_t>(total_nodes * (2 + extra_per_node)));
        std::uniform_int_distribution<int> node_dist(0, total_nodes - 1);

        for (int u = 0; u < total_nodes; ++u) {
            int next_u = (u + 1) % total_nodes;
            double d_next = euclidean_dist(coords[u].first, coords[u].second,
                                           coords[next_u].first, coords[next_u].second);
            add_edge(inst.edges, u, next_u, d_next, rng);
            add_edge(inst.edges, next_u, u, d_next, rng);

            for (int k = 0; k < extra_per_node; ++k) {
                int v = node_dist(rng);
                if (v == u || v == next_u) continue;
                double d = euclidean_dist(coords[u].first, coords[u].second,
                                          coords[v].first, coords[v].second);
                add_edge(inst.edges, u, v, d, rng);
            }
        }
    }

    return inst;
}

bool save_instance(const Instance& instance, const std::string& filepath) {
    std::ofstream out(filepath);
    if (!out.is_open()) {
        return false;
    }

    out << std::fixed << std::setprecision(4);

    out << "# DEPOT\n";
    out << "id,x,y\n";
    out << instance.depot.id << "," << instance.depot.x << "," << instance.depot.y << "\n\n";

    out << "# CUSTOMERS\n";
    out << "id,x,y,address,open_time,close_time,weight,value\n";
    for (const auto& c : instance.customers) {
        out << c.id << ","
            << c.x << ","
            << c.y << ","
            << escape_csv_field(c.address) << ","
            << c.open_time << ","
            << c.close_time << ","
            << c.weight << ","
            << c.value << "\n";
    }
    out << "\n";

    out << "# VEHICLES\n";
    out << "id,capacity,max_hours\n";
    for (const auto& v : instance.vehicles) {
        out << v.id << "," << v.capacity << "," << v.max_hours << "\n";
    }
    out << "\n";

    out << "# EDGES\n";
    out << "from,to,mean_time,std_dev\n";
    for (const auto& e : instance.edges) {
        out << e.from << "," << e.to << "," << e.mean_time << "," << e.std_dev << "\n";
    }

    return out.good();
}

Instance load_instance(const std::string& filepath) {
    std::ifstream in(filepath);
    if (!in.is_open()) {
        throw std::runtime_error("Failed to open instance file: " + filepath);
    }

    enum class Section { NONE, DEPOT, CUSTOMERS, VEHICLES, EDGES };
    Section section = Section::NONE;
    bool expect_header = false;

    Instance inst{};
    std::string line;
    int line_no = 0;

    while (std::getline(in, line)) {
        ++line_no;
        std::string trimmed = trim(line);
        if (trimmed.empty()) continue;

        if (trimmed[0] == '#') {
            if (trimmed.find("DEPOT") != std::string::npos) {
                section = Section::DEPOT;
                expect_header = true;
            } else if (trimmed.find("CUSTOMERS") != std::string::npos) {
                section = Section::CUSTOMERS;
                expect_header = true;
            } else if (trimmed.find("VEHICLES") != std::string::npos) {
                section = Section::VEHICLES;
                expect_header = true;
            } else if (trimmed.find("EDGES") != std::string::npos) {
                section = Section::EDGES;
                expect_header = true;
            }
            continue;
        }

        if (expect_header) {
            expect_header = false;
            continue;
        }

        std::vector<std::string> fields = parse_csv_line(trimmed);
        try {
            switch (section) {
                case Section::DEPOT:
                    if (fields.size() != 3) {
                        throw std::runtime_error("Expected 3 fields for DEPOT");
                    }
                    inst.depot.id = std::stoi(fields[0]);
                    inst.depot.x = std::stod(fields[1]);
                    inst.depot.y = std::stod(fields[2]);
                    break;

                case Section::CUSTOMERS:
                    if (fields.size() != 8) {
                        throw std::runtime_error("Expected 8 fields for CUSTOMER");
                    }
                    inst.customers.push_back({
                        std::stoi(fields[0]),
                        std::stod(fields[1]),
                        std::stod(fields[2]),
                        fields[3],
                        std::stod(fields[4]),
                        std::stod(fields[5]),
                        std::stoi(fields[6]),
                        std::stoi(fields[7])
                    });
                    break;

                case Section::VEHICLES:
                    if (fields.size() != 3) {
                        throw std::runtime_error("Expected 3 fields for VEHICLE");
                    }
                    inst.vehicles.push_back({
                        std::stoi(fields[0]),
                        std::stod(fields[1]),
                        std::stod(fields[2])
                    });
                    break;

                case Section::EDGES:
                    if (fields.size() != 4) {
                        throw std::runtime_error("Expected 4 fields for EDGE");
                    }
                    inst.edges.push_back({
                        std::stoi(fields[0]),
                        std::stoi(fields[1]),
                        std::stod(fields[2]),
                        std::stod(fields[3])
                    });
                    break;

                case Section::NONE:
                    throw std::runtime_error("Data row outside of any section");
            }
        } catch (const std::exception& ex) {
            throw std::runtime_error("Parse error at line " + std::to_string(line_no) +
                                     ": " + ex.what());
        }
    }

    return inst;
}

std::vector<std::vector<double>> build_distance_matrix(const Instance& instance,
                                                       bool include_depot) {
    std::vector<std::pair<double, double>> pts;
    pts.reserve(instance.customers.size() + (include_depot ? 1 : 0));
    if (include_depot) {
        pts.push_back({instance.depot.x, instance.depot.y});
    }
    for (const auto& c : instance.customers) {
        pts.push_back({c.x, c.y});
    }

    const size_t n = pts.size();
    std::vector<std::vector<double>> matrix(n, std::vector<double>(n, 0.0));
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = i + 1; j < n; ++j) {
            double d = euclidean_dist(pts[i].first, pts[i].second,
                                      pts[j].first, pts[j].second);
            matrix[i][j] = d;
            matrix[j][i] = d;
        }
    }
    return matrix;
}
