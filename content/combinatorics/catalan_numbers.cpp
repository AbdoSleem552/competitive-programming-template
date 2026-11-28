const int MOD = 1e9 + 7;
const int MAXN = 2e6 + 5; // 2*N is needed for Catalan (2n C n)

ll fac[MAXN];
ll inv[MAXN];

// ---------------------------------------------------------
// 1. COMBINATORICS SETUP (Required for O(1) Catalan)
// ---------------------------------------------------------

// Fast modular exponentiation: (x^n) % m
ll power(ll x, ll n, ll m = MOD) {
    x %= m;
    ll res = 1;
    while (n > 0) {
        if (n % 2 == 1) res = res * x % m;
        x = x * x % m;
        n /= 2;
    }
    return res;
}

// Precompute factorials and their modular inverses
void init_ncr(ll p = MOD) {
    fac[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        fac[i] = fac[i - 1] * i % p;
    }
    inv[MAXN - 1] = power(fac[MAXN - 1], p - 2, p);
    for (int i = MAXN - 1; i >= 1; i--) {
        inv[i - 1] = inv[i] * i % p;
    }
}

// Binomial Coefficient (nCr)
ll nCr(ll n, ll r, ll p = MOD) {
    if (r < 0 || r > n) return 0;
    return fac[n] * inv[r] % p * inv[n - r] % p;
}

// ---------------------------------------------------------
// 2. CATALAN NUMBER IMPLEMENTATIONS
// ---------------------------------------------------------

/* 
 * Method A: O(1) Query Time (Requires init_ncr() to be called first)
 * Best for: Multiple queries, large N (up to 10^6), prime modulo
 * Formula: C_n = (1 / (n + 1)) * nCr(2n, n)
 */
ll catalan_O1(ll n, ll p = MOD) {
    if (n < 0) return 0;
    ll num = fac[2 * n];
    ll den = inv[n] * inv[n + 1] % p;
    return num * den % p;
}

/* 
 * Method B: O(N) Iterative 
 * Best for: Single query to save memory, large N, prime modulo
 * Formula: C_i = C_{i-1} * 2 * (2i - 1) / (i + 1)
 */
ll catalan_ON(int n, ll p = MOD) {
    if (n == 0 || n == 1) return 1;
    ll c = 1;
    for (int i = 1; i <= n; i++) {
        ll num = c * 2 % p * (2 * i - 1) % p;
        ll den = power(i + 1, p - 2, p); 
        c = num * den % p;
    }
    return c;
}

/* 
 * Method C: O(N^2) Dynamic Programming (Convolution)
 * Best for: Modulo is NOT prime (can't use inverse), or N is very small (N <= 2000)
 * Formula: C_n = Sum(C_i * C_{n-1-i}) for i from 0 to n-1
 */
vector<ll> catalan_DP(int n, ll m = MOD) {
    vector<ll> dp(n + 1, 0);
    dp[0] = 1;
    if (n >= 1) dp[1] = 1;
    for (int i = 2; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            dp[i] = (dp[i] + (dp[j] * dp[i - 1 - j]) % m) % m;
        }
    }
    return dp; // dp[n] contains the n-th Catalan number
}