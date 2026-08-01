// ═══════════════════════════════════════════════════════════
// Standard BSGS: Solves a^x ≡ b (mod m)
// Requirement: gcd(a, m) = 1.
// Returns smallest non-negative x, or -1 if no solution.
// Time: O(sqrt(m))  |  Space: O(sqrt(m))
// ═══════════════════════════════════════════════════════════
long long bsgs(long long a, long long b, long long m) {
    a %= m; b %= m;
    if (m == 1 || b == 1 % m) return 0;

    long long sq = (long long)sqrt((double)m);
    while (sq * sq < m) sq++;

    // Baby step: store b * a^j -> j for j = 0..sq-1
    // Write x = i*sq - j, then a^(i*sq) = b * a^j
    unordered_map<long long, long long> table;
    long long cur = b;
    for (long long j = 0; j < sq; j++) {
        table[cur] = j;
        cur = (__int128)cur * a % m;
    }

    // Giant step: giant = a^sq mod m
    long long giant = 1;
    for (long long i = 0; i < sq; i++)
        giant = (__int128)giant * a % m;

    // Check a^(i*sq) for i = 1..sq
    cur = giant;
    for (long long i = 1; i <= sq; i++) {
        if (table.count(cur))
            return i * sq - table[cur];
        cur = (__int128)cur * giant % m;
    }

    return -1;
}

// ═══════════════════════════════════════════════════════════
// Extended BSGS: no coprimality requirement.
// Handles ANY a, b, m >= 1 (even gcd(a, m) > 1).
// Extracts common factors until gcd(a, m') = 1,
// then applies standard BSGS on the reduced equation.
// Time: O(sqrt(m) * log(m))  |  Space: O(sqrt(m))
// ═══════════════════════════════════════════════════════════
long long ext_bsgs(long long a, long long b, long long m) {
    a %= m; b %= m;
    if (m == 1 || b == 1 % m) return 0;

    // Phase 1: extract common factors of a and m
    // After k extractions: extra * a^(x-k) ≡ b' (mod m')
    long long extra = 1 % m, k = 0;
    while (true) {
        long long g = __gcd(a, m);
        if (g == 1) break;
        if (b % g != 0) return -1; // b not reachable
        b /= g; m /= g;
        extra = (__int128)extra * (a / g) % m;
        k++;
        if (extra == b) return k;  // a^k already equals b
    }

    // Phase 2: standard BSGS on extra * a^y ≡ b (mod m)
    // where y = x - k and gcd(a, m) = 1
    long long sq = (long long)sqrt((double)m);
    while (sq * sq < m) sq++;

    // Baby step: store b * a^j -> j
    unordered_map<long long, long long> table;
    long long cur = b % m;
    for (long long j = 0; j < sq; j++) {
        table[cur] = j;
        cur = (__int128)cur * a % m;
    }

    // Giant = a^sq mod m
    long long giant = 1;
    for (long long i = 0; i < sq; i++)
        giant = (__int128)giant * a % m;

    // Giant step: check extra * giant^i for i = 1..sq
    cur = extra;
    for (long long i = 1; i <= sq; i++) {
        cur = (__int128)cur * giant % m;
        if (table.count(cur))
            return i * sq - table[cur] + k;
    }

    return -1;
}
