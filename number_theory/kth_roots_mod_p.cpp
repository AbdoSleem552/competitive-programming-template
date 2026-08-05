// Fast modular exponentiation
ll power(ll base, ll exp, ll mod) {
    ll res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return res;
}

// Extended Euclidean Algorithm: ax + by = gcd(a, b)
ll extgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll x1, y1;
    ll d = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}

// Finds a primitive root modulo p
ll generator(ll p) {
    vector<ll> fact;
    ll phi = p - 1, n = phi;
    
    for (ll i = 2; i * i <= n; ++i) {
        if (n % i == 0) {
            fact.push_back(i);
            while (n % i == 0) n /= i;
        }
    }
    if (n > 1) fact.push_back(n);

    for (ll res = 2; res <= p; ++res) {
        bool ok = true;
        for (ll factor : fact) {
            if (power(res, phi / factor, p) == 1) {
                ok = false;
                break;
            }
        }
        if (ok) return res;
    }
    return -1;
}

// Baby-step Giant-step algorithm to solve a^x = b (mod m)
ll discrete_log(ll a, ll b, ll m) {
    a %= m; b %= m;
    if (a == 0) return b == 0 ? 1 : -1;
    
    ll n = sqrt(m) + 1;
    unordered_map<ll, ll> vals;
    
    // Baby steps
    ll cur = b;
    for (ll j = 0; j <= n; ++j) {
        vals[cur] = j;
        cur = (cur * a) % m;
    }
    
    // Giant steps
    ll an = power(a, n, m);
    cur = 1;
    ll ans = -1;
    
    for (ll i = 1; i <= n; ++i) {
        cur = (cur * an) % m;
        if (vals.count(cur)) {
            ll val = i * n - vals[cur];
            if (ans == -1 || val < ans) {
                ans = val;
            }
        }
    }
    return ans;
}

// Finds all solutions to x^k = n (mod p)
// Returns an empty vector if no solutions exist.
vector<ll> kth_roots(ll k, ll n, ll p) {
    if (n == 0) return {0};
    
    // 1. Find a primitive root generator
    ll g = generator(p);
    
    // 2. Find discrete logarithm b such that g^b = n (mod p)
    ll b = discrete_log(g, n, p);
    if (b == -1) return {}; 
    
    // 3. Solve k * a = b (mod p - 1)
    ll m = p - 1;
    ll x, y;
    ll g_gcd = extgcd(k, m, x, y);
    
    // By Bezout's identity, a solution exists iff gcd(k, m) divides b
    if (b % g_gcd != 0) return {}; 
    
    // Calculate base solution a0
    x = (x % m + m) % m;
    // Using __int128 to prevent overflow on large modulus multiplication
    ll a0 = (ll)(((__int128_t)x * (b / g_gcd)) % m + m) % m;
    
    // 4. Generate all valid roots
    vector<ll> roots;
    ll step = m / g_gcd;
    
    for (ll i = 0; i < g_gcd; ++i) {
        ll a = (a0 + i * step) % m;
        roots.push_back(power(g, a, p));
    }
    
    // Format output (unique and sorted)
    sort(roots.begin(), roots.end());
    roots.erase(unique(roots.begin(), roots.end()), roots.end());
    
    return roots;
}

int main() {
    // Example: Solve x^3 = 8 (mod 13)
    ll k = 3, n = 8, p = 13;
    
    vector<ll> roots = kth_roots(k, n, p);
    
    cout << "Roots for x^" << k << " = " << n << " (mod " << p << "): ";
    if (roots.empty()) cout << "None";
    for (ll r : roots) {
        cout << r << " ";
    }
    cout << "\n";
    
    return 0;
}
