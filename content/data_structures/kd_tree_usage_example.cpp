#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main() {
    // 3-dimensional points
    vector<Point<3>> points = {
        {{{2, 3, 1}}, 1}, 
        {{{5, 4, 2}}, 2}, 
        {{{9, 6, 3}}, 3}
    };

    // 1. A 3D KD-Tree using Euclidean Squared distance
    KDTree<3, EuclideanSquared<3>> kd_euclid(points);
    
    // Find nearest point to (8, 5, 2)
    Point<3> target = {{{8, 5, 2}}, 0};
    Point<3> nearest_euclid = kd_euclid.get_nearest(target);
    cout << "Nearest (Euclidean): ID " << nearest_euclid.id << "\n"; // Outputs ID 3
    
    // 2. A 3D KD-Tree using Manhattan distance
    KDTree<3, Manhattan<3>> kd_manhattan(points);

    // Find nearest point to (8, 5, 2)
    Point<3> nearest_manhattan = kd_manhattan.get_nearest(target);
    cout << "Nearest (Manhattan): ID " << nearest_manhattan.id << "\n"; // Outputs ID 3
    
    return 0;
}
