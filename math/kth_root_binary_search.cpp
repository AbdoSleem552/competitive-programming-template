#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;
typedef long long ll;

// Safely computes (base^exp) and checks if it exceeds limit N.
// Returns true if base^exp <= N. Uses __int128_t to prevent overflow.
bool check_pow(__int128_t base, ll exp, ll N) {
    __int128_t res = 1;
    for (ll i = 0; i < exp; ++i) {
        res *= base;
        if (res > N) return false;
    }
    return true;
}

// 1. EXACT INTEGER ROOT (Binary Search)
// Calculates the exact floor of the x-th root of N: floor(N^(1/x))
ll integer_root(ll N, ll x) {
    if (N == 0 || N == 1) return N;
    if (x == 1) return N;
    
    // Any x-th root of N where x >= 60 for N <= 10^18 is exactly 1.
    if (x >= 60) return 1;

    ll low = 1, high = N;
    ll ans = 1;

    // Optimization: Shrink the initial upper bound to prevent unnecessary steps
    // high can be roughly min(N, 10^(18/x) + 1)
    
    while (low <= high) {
        ll mid = low + (high - low) / 2;

        if (check_pow(mid, x, N)) {
            ans = mid;        // mid^x <= N, so it's a valid candidate
            low = mid + 1;    // try to find a larger one
        } else {
            high = mid - 1;   // mid^x > N, need a smaller root
        }
    }

    return ans;
}

// 2. HIGH-PRECISION REAL ROOT (Binary Search)
// Calculates the exact floating-point real x-th root of N
double real_root(double N, ll x) {
    if (N == 0.0 || N == 1.0) return N;
    if (x == 1) return N;

    double low = 0.0, high = max(1.0, N);
    
    // 100 iterations of binary search guarantee extremely high precision 
    // for standard double types without relying on epsilon thresholds.
    for (int iter = 0; iter < 100; ++iter) {
        double mid = low + (high - low) / 2.0;
        
        // Compute mid^x
        double res = 1.0;
        for (ll i = 0; i < x; ++i) {
            res *= mid;
        }

        if (res <= N) {
            low = mid;
        } else {
            high = mid;
        }
    }
    
    return low;
}
