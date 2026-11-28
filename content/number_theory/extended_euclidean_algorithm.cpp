// Standard 2-variable Extended Euclidean Algorithm
ll extGCD(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll x1, y1;
    ll d = extGCD(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}

// Generalized Extended Euclidean Algorithm for N variables
// Returns the overall GCD of the array and populates 'coeffs' 
// such that sum(A[i] * coeffs[i]) = GCD
ll fastGeneralizedGCD(const vector<ll>& A, vector<ll>& coeffs) {
    int n = A.size();
    coeffs.assign(n, 0);
    if (n == 0) return 0;
    if (n == 1) {
        coeffs[0] = 1;
        return A[0];
    }
    vector<ll> prefix_gcd(n);
    prefix_gcd[0] = A[0];
    for (int i = 1; i < n; i++) {
        prefix_gcd[i] = __gcd(prefix_gcd[i - 1], A[i]);
    }
    ll current_multiplier = 1;
    for (int i = n - 1; i > 0; i--) {
        ll x, y;
        extGCD(prefix_gcd[i - 1], A[i], x, y);
        coeffs[i] = y * current_multiplier;
        current_multiplier *= x;
    }
    coeffs[0] = current_multiplier;
    return prefix_gcd[n - 1];
}
