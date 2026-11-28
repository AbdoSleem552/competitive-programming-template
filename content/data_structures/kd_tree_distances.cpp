#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

template <size_t K>
struct EuclideanSquared {
    static ll dist(const Point<K>& a, const Point<K>& b) {
        ll total = 0;
        for (size_t i = 0; i < K; ++i) {
            ll diff = a.coords[i] - b.coords[i];
            total += diff * diff;
        }
        return total;
    }
    static ll plane_dist(ll axis_diff) {
        return axis_diff * axis_diff;
    }
};

template <size_t K>
struct Manhattan {
    static ll dist(const Point<K>& a, const Point<K>& b) {
        ll total = 0;
        for (size_t i = 0; i < K; ++i) {
            total += abs(a.coords[i] - b.coords[i]);
        }
        return total;
    }
    static ll plane_dist(ll axis_diff) {
        return abs(axis_diff);
    }
};

template <size_t K>
struct Chebyshev {
    static ll dist(const Point<K>& a, const Point<K>& b) {
        ll max_diff = 0;
        for (size_t i = 0; i < K; ++i) {
            max_diff = max(max_diff, abs(a.coords[i] - b.coords[i]));
        }
        return max_diff;
    }
    
    static ll plane_dist(ll axis_diff) {
        return abs(axis_diff);
    }
};

template <size_t K, int P>
struct MinkowskiPower {
    // Helper to calculate base^P at compile/run time
    static ll power(ll base, int exp) {
        ll res = 1;
        for (int i = 0; i < exp; ++i) {
            res *= base;
        }
        return res;
    }

    static ll dist(const Point<K>& a, const Point<K>& b) {
        ll total = 0;
        for (size_t i = 0; i < K; ++i) {
            total += power(abs(a.coords[i] - b.coords[i]), P);
        }
        return total;
    }
    
    static ll plane_dist(ll axis_diff) {
        return power(abs(axis_diff), P);
    }
};
