const int mod = 1e9 + 7;

ll add(ll a, ll b) {
    return (a + b) % mod;
}

ll sub(ll a, ll b) {
    return (a - b + mod) % mod;
}

ll mul(ll a, ll b) {
    return a * b % mod;
}

ll fpow(ll a, ll b) {
    if (!b) return 1;
    ll x = fpow(a, b >> 1);
    x = mul(x, x);
    if (b & 1) x = mul(x, a);
    return x;
}

ll divide(ll a, ll b) {
    return mul(a, fpow(b, mod - 2));
}
