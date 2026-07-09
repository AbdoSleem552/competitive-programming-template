/*
 * Digit DP Template
 * 
 * General structure for problems asking for the number of integers in [L, R]
 * that satisfy a certain property based on their digits.
 * 
 * 1. Convert R and L-1 to strings.
 * 2. Define memoization table (initialize with -1).
 *    Dimensions usually: [index][tight][is_leading_zero][other_properties...]
 * 3. solve(idx, tight, is_leading_zero, ...) recursively builds the number.
 */

string s;
long long memo[20][2][2]; // adjust dimensions as needed

long long solve(int idx, bool tight, bool is_leading_zero /*, other states */) {
    if (idx == s.size()) {
        // Base case: Return 1 if property is satisfied, else 0
        return 1;
    }
    
    if (memo[idx][tight][is_leading_zero] != -1) {
        return memo[idx][tight][is_leading_zero];
    }
    
    int limit = tight ? (s[idx] - '0') : 9;
    long long ans = 0;
    
    for (int digit = 0; digit <= limit; digit++) {
        bool new_tight = tight && (digit == limit);
        bool new_is_leading_zero = is_leading_zero && (digit == 0);
        
        // Example: If we only care about non-leading zeros
        // if (new_is_leading_zero) { ... } else { ... }
        
        ans += solve(idx + 1, new_tight, new_is_leading_zero);
    }
    
    return memo[idx][tight][is_leading_zero] = ans;
}

long long get_ans(long long R) {
    if (R < 0) return 0;
    s = to_string(R);
    memset(memo, -1, sizeof(memo));
    return solve(0, true, true);
}

long long query(long long L, long long R) {
    return get_ans(R) - get_ans(L - 1);
}
