/*
 * Computes the sum of phi(i) from 1 to N in sublinear time O(N^(2/3)).
 * Requires the Linear Sieve to be run first up to MAX_N = N^(2/3).
 */
#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 5000000; // Size should be at least N^(2/3)
long long phi[MAX_N + 1];
long long phi_prefix[MAX_N + 1];
vector<int> primes;
vector<bool> is_prime(MAX_N + 1, true);

// Run this ONCE in main()
void precompute() {
    is_prime[0] = is_prime[1] = false;
    phi[1] = 1;
    for (int i = 2; i <= MAX_N; i++) {
        if (is_prime[i]) {
            primes.push_back(i);
            phi[i] = i - 1;
        }
        for (int p : primes) {
            if (i * p > MAX_N) break;
            is_prime[i * p] = false;
            if (i % p == 0) {
                phi[i * p] = phi[i] * p;
                break;
            }
            phi[i * p] = phi[i] * (p - 1);
        }
    }
    // Prefix sums of phi up to MAX_N
    phi_prefix[0] = 0;
    for (int i = 1; i <= MAX_N; i++) {
        phi_prefix[i] = phi_prefix[i - 1] + phi[i];
    }
}

// Memoization map for large values
unordered_map<long long, long long> memo;

// Calculates Sum_{i=1}^n phi(i)
long long get_phi_sum(long long n) {
    if (n <= MAX_N) return phi_prefix[n];
    if (memo.count(n)) return memo[n];

    // Total pairs (x, y) where x <= n
    // Use __int128_t to prevent overflow for huge n
    long long ans = (long long)((__int128_t)n * (n + 1) / 2);

    // Block trick to optimize the sum of floor(n / i)
    for (long long l = 2, r; l <= n; l = r + 1) {
        r = n / (n / l);
        ans -= (r - l + 1) * get_phi_sum(n / l);
    }

    return memo[n] = ans;
}
