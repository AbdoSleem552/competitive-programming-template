typedef long long ll;

// 1. Floor Division Blocks (Quotient Blocks)
// Useful for calculating sums like \sum_{i=1}^{n} f(floor(N / i)) in O(sqrt N)
// floor(N / i) takes at most 2*sqrt(N) distinct values.
ll floor_division_blocks(ll n) {
    ll ans = 0;
    for (ll l = 1, r; l <= n; l = r + 1) {
        ll val = n / l;
        r = n / val; // The rightmost index where floor(n / i) == val
        
        // All i in [l, r] have the same value for floor(n / i).
        ll count = r - l + 1;
        
        // Example: Summing floor(N / i)
        ans += count * val;
    }
    return ans;
}

// 2. AtCoder Library's floor_sum (Like Euclidean Algorithm)
// Calculates \sum_{i=0}^{n-1} floor((a * i + b) / m) in O(log m)
ll floor_sum(ll n, ll m, ll a, ll b) {
    ll ans = 0;
    if (a >= m) {
        ans += (n - 1) * n / 2 * (a / m);
        a %= m;
    }
    if (b >= m) {
        ans += n * (b / m);
        b %= m;
    }
    ll y_max = (a * n + b) / m;
    if (y_max == 0) return ans;
    
    ll x_max = (y_max * m - b);
    ans += (n - (x_max + a - 1) / a) * y_max;
    ans += floor_sum(y_max, a, m, (a - x_max % a) % a);
    return ans;
}
