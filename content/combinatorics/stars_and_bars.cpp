// 1. Core Fundamentals (x_i >= 0)
long long stars_and_bars(long long n, long long k) {
    if (n < 0 || k < 0) return 0;
    if (n == 0 && k == 0) return 1;
    return nCr(n + k - 1, k - 1);
}

// 2. Core Fundamentals (x_i >= 1)
long long stars_and_bars_positive(long long n, long long k) {
    if (n < k) return 0;
    return nCr(n - 1, k - 1);
}

// 3. Inequalities: Sum <= N (x_i >= 0)
long long distribute_at_most(long long n, long long k) {
    return stars_and_bars(n, k + 1); 
}

// 4. Inequalities: Sum <= N (x_i >= 1)
long long distribute_at_most_positive(long long n, long long k) {
    if (n < k) return 0;
    return stars_and_bars(n - k, k + 1);
}

// 5. Strict Inequalities: Sum < N (x_i >= 0)
long long distribute_strictly_less(long long n, long long k) {
    if (n <= 0) return 0;
    return distribute_at_most(n - 1, k);
}

// 6. Range Bound: L <= Sum <= R (x_i >= 0)
long long distribute_range_sum(long long L, long long R, long long k) {
    if (L > R) return 0;
    long long ans_R = distribute_at_most(R, k);
    long long ans_L_minus_1 = (L > 0) ? distribute_at_most(L - 1, k) : 0;
    return (ans_R - ans_L_minus_1 + MOD) % MOD;
}

// 7. General Lower Bounds (x_i >= a_i)
long long distribute_general_lower_bounds(long long n, int k, const vector<long long>& a) {
    long long required_items = 0;
    for (int i = 0; i < k; i++) required_items += a[i];
    if (n < required_items) return 0;
    return stars_and_bars(n - required_items, k);
}

// 8. General Upper Bounds (0 <= x_i <= b_i) - O(k * 2^k)
long long distribute_general_upper_bounds(long long n, int k, const vector<long long>& b) {
    long long ans = 0;
    for (int mask = 0; mask < (1 << k); mask++) {
        long long items_left = n;
        int violations = 0;
        for (int i = 0; i < k; i++) {
            if ((mask >> i) & 1) {
                items_left -= (b[i] + 1);
                violations++;
            }
        }
        long long ways = stars_and_bars(items_left, k);
        if (violations % 2 == 1) ans = (ans - ways + MOD) % MOD;
        else ans = (ans + ways) % MOD;
    }
    return ans;
}

// 9. Full Bounds (a_i <= x_i <= b_i) - O(k * 2^k)
long long distribute_full_bounds(long long n, int k, const vector<long long>& a, const vector<long long>& b) {
    long long required = 0;
    vector<long long> new_upper_bounds(k);
    for (int i = 0; i < k; i++) {
        required += a[i];
        new_upper_bounds[i] = b[i] - a[i]; 
        if (new_upper_bounds[i] < 0) return 0; 
    }
    if (n < required) return 0;
    return distribute_general_upper_bounds(n - required, k, new_upper_bounds);
}
