/*
 * ============================================================================
 * POWER TOWER / EXTENDED EULER'S THEOREM TEMPLATE
 * ============================================================================
 * Computes A_1 ^ A_2 ^ A_3 ... ^ A_n (mod M) in O(log M * log(Max_Exp)) time.
 * Handles cases where bases and modulos are NOT coprime.
 * ============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// 1. Standard O(sqrt(N)) Euler's Totient Function
long long get_phi(long long n) {
    long long res = n;
    for (long long i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            while (n % i == 0) n /= i;
            res -= res / i;
        }
    }
    if (n > 1) res -= res / n;
    return res;
}

// 2. The Secret Sauce: Extended Modulo
// Keeps exact values if x < m. If x >= m, it wraps it and adds 'm'.
long long ext_mod(long long x, long long m) {
    return x >= m ? (x % m) + m : x;
}

// 3. Extended Modular Exponentiation
// Uses ext_mod instead of standard % to preserve the >= m state
long long ext_pow(long long a, long long b, long long m) {
    long long res = 1;
    a = ext_mod(a, m);
    while (b > 0) {
        if (b % 2 == 1) res = ext_mod(res * a, m);
        a = ext_mod(a * a, m);
        b /= 2;
    }
    return res;
}

// 4. Recursive Power Tower Solver
long long solve_tower(const vector<long long>& a, int idx, long long m) {
    // Base Case 1: We reached the top of the tower
    if (idx == (int)a.size() - 1) {
        return ext_mod(a[idx], m);
    }
    // Base Case 2: The modulo dropped to 1.
    // Anything >= 1 mod 1 becomes 0 + 1 = 1 (which perfectly flags it for ext_pow)
    if (m == 1) {
        return 1; 
    }

    // Step 1: Find the new modulo for the exponent
    long long next_m = get_phi(m);
    
    // Step 2: Recursively evaluate the exponent tower modulo phi(m)
    long long exponent = solve_tower(a, idx + 1, next_m);
    
    // Step 3: Combine them
    return ext_pow(a[idx], exponent, m);
}

// Wrapper function to enforce strict standard modulo at the very end
long long power_tower(const vector<long long>& a, long long m) {
    if (a.empty()) return 1 % m;
    
    // The recursion returns an extended mod, so we do one final normal % m
    return solve_tower(a, 0, m) % m;
}
