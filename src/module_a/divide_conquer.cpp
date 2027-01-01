#include "module_a/divide_conquer.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <limits.h>
#include <math.h>



ClosestPairResult closest_pair_bruteforce(const std::vector<Customer>& customers){
    int min_dist = INT_MAX;
    int length = customers.size();
    ClosestPairResult res= {};

    for (int i = 0 ;i <length-2 ; i++){
        for(int j =i+1;j<length-1;j++){
            double distance = sqrt(pow((customers[i].x - customers[j].x),2) + pow(customers[i].y - customers[j].y,2)) ;
            if (distance < min_dist){
                min_dist = distance;
                res.distance = distance;
                res.id1= customers[i].id;
                res.x1= customers[i].x;
                res.y1= customers[i].y;
                res.id2= customers[j].id;
                res.x2= customers[j].x;
                res.y2= customers[j].y;
            }
        }
    }
    return res;
}


void _insertion_sort(std::vector<Customer>& orders, int start, int end) {
    for (int i = start + 1; i < end; i++) {
    
        Customer tmp = orders[i];
        int j = i - 1;
        while (j >= start && tmp.get_deadline() < orders[j].get_deadline()) {
            orders[j + 1] = orders[j];
            j--;
        }
        orders[j + 1] = tmp;
    }
}



void _merge(std::vector<Customer>& orders,int start1, int end1,int start2, int end2) {

    std::vector<Customer> temp;

    int i = start1;
    int j = start2;

    while (i <= end1 && j <= end2) {

        if (orders[i].get_deadline() <= orders[j].get_deadline()) {
            temp.push_back(orders[i]);
            i++;
        }
        else {
            temp.push_back(orders[j]);
            j++;
        }
    }

    // Copy remaining elements from the first subarray
    while (i <= end1) {
        temp.push_back(orders[i]);
        i++;
    }

    // Copy remaining elements from the second subarray
    while (j <= end2) {
        temp.push_back(orders[j]);
        j++;
    }

    // Copy merged elements back into orders
    for (int k = 0; k < temp.size(); k++) {
        orders[start1 + k] = temp[k];
    }
}

void hybrid_merge_sort(std::vector<Customer>& orders,int start, int end ,int threshold){
    if (end-start <= threshold){
    _insertion_sort(orders,start,end);
    return;
    }

    int mid = (end-start)/2;
    
    hybrid_merge_sort(orders,start,mid,threshold);
    hybrid_merge_sort(orders,mid,end,threshold);

    _merge(orders, start, mid, mid, end);
}



int _partition(std::vector<Customer>& orders, int start, int end) {
    Customer p = orders[end - 1];
    int i = start - 1;

    for (int j = start; j < end - 1; j++) {
        if (orders[j].get_deadline() <= p.get_deadline()) {
            i++;
            std::swap(orders[i], orders[j]);
        }
    }
    std::swap(orders[i + 1], orders[end - 1]);
    return i + 1;
}

void hybrid_quicksort(std::vector<Customer>& orders,int start, int end ,int threshold){
    
    if (end - start <= 1)
        return;

    if (end - start <= threshold) {
        _insertion_sort(orders, start, end);
        return;
    }

    int p = _partition(orders, start, end);

    hybrid_quicksort(orders, start, p, threshold);

    hybrid_quicksort(orders, p + 1, end, threshold);
}



long long count_inversions(std::vector<Customer> route, int start , int end){
    if (end - start <= 1)
        return 0;
    
    int mid = (end -start) /2 ;

    int left_count = count_inversions(route,0,mid) ;
    int right_count =  count_inversions(route,mid,end);

    long long count = 0;
    std::vector<Customer> temp;
    int i = start;
    int j =mid ;

    while( i < mid && j <end ){
        if (route[i].get_deadline() <= route[j].get_deadline()){
            temp.push_back(route[i]);
            i++;
        }else{
            temp.push_back(route[j]);
            count += mid -i;
            j++;
        }
    }

    while(i<mid){
        temp.push_back(route[i]);
        i++;
    }
    while(j<end){
        temp.push_back(route[j]);
        j++;
    }


    for (int k = 0; k < temp.size(); k++)
        route[start + k] = temp[k];
    
    return left_count + right_count + count;
    }

namespace {

double euclid_dist(const Customer& a, const Customer& b) {
    return std::hypot(a.x - b.x, a.y - b.y);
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

ClosestPairResult closest_pair_dc_rec(
    const std::vector<Customer>& px,
    const std::vector<Customer>& py,
    int left,
    int right
) {
    int count = right - left;
    if (count <= 3) {
        ClosestPairResult best{};
        best.distance = std::numeric_limits<double>::infinity();
        for (int i = left; i < right; i++) {
            for (int j = i + 1; j < right; j++) {
                double d = euclid_dist(px[i], px[j]);
                if (d < best.distance) {
                    best = make_pair_result(px[i], px[j], d);
                }
            }
        }
        return best;
    }

    int mid = left + count / 2;
    double mid_x = px[mid].x;

    // Partition py into left and right halves preserving y-order (O(n))
    std::vector<Customer> py_left, py_right;
    py_left.reserve(mid - left);
    py_right.reserve(right - mid);
    int left_needed = mid - left;
    for (const auto& c : py) {
        if (c.x < mid_x && static_cast<int>(py_left.size()) < left_needed) {
            py_left.push_back(c);
        } else if (c.x > mid_x) {
            py_right.push_back(c);
        } else {
            // Tie on x == mid_x: fill left up to left_needed, rest to right
            if (static_cast<int>(py_left.size()) < left_needed &&
                (c.y < px[mid].y || (c.y == px[mid].y && c.id < px[mid].id))) {
                py_left.push_back(c);
            } else if (static_cast<int>(py_right.size()) < (right - mid)) {
                py_right.push_back(c);
            } else {
                py_left.push_back(c);
            }
        }
    }

    ClosestPairResult dl = closest_pair_dc_rec(px, py_left, left, mid);
    ClosestPairResult dr = closest_pair_dc_rec(px, py_right, mid, right);
    ClosestPairResult best = (dl.distance <= dr.distance) ? dl : dr;

    std::vector<Customer> strip;
    strip.reserve(py.size());
    for (const auto& c : py) {
        if (std::abs(c.x - mid_x) < best.distance) {
            strip.push_back(c);
        }
    }

    int s_size = static_cast<int>(strip.size());
    for (int i = 0; i < s_size; i++) {
        // At most 7 subsequent points in the strip can be within best.distance
        for (int j = i + 1; j < s_size && (strip[j].y - strip[i].y) < best.distance; j++) {
            double d = euclid_dist(strip[i], strip[j]);
            if (d < best.distance) {
                best = make_pair_result(strip[i], strip[j], d);
            }
        }
    }

    return best;
}

} // namespace

ClosestPairResult closest_pair_divide_conquer(const std::vector<Customer>& customers) {
    if (customers.size() < 2) {
        return ClosestPairResult{};
    }

    std::vector<Customer> px = customers;
    std::sort(px.begin(), px.end(), [](const Customer& a, const Customer& b) {
        if (a.x != b.x) return a.x < b.x;
        if (a.y != b.y) return a.y < b.y;
        return a.id < b.id;
    });

    std::vector<Customer> py = px;
    std::sort(py.begin(), py.end(), [](const Customer& a, const Customer& b) {
        if (a.y != b.y) return a.y < b.y;
        if (a.x != b.x) return a.x < b.x;
        return a.id < b.id;
    });

    return closest_pair_dc_rec(px, py, 0, static_cast<int>(px.size()));
}


