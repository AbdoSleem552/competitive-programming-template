ll fpow(ll base, ll exp) {
    ll res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

vector<ll> berlekampMassey(const vector<ll>& s) {
    int n = (int)s.size();
    int L = 0, m = 0;
    vector<ll> C(n), B(n), T;
    C[0] = 1;
    B[0] = 1;
    ll b = 1;
    for (int i = 0; i < n; ++i) {
        ++m;
        ll d = s[i] % MOD;
        for (int j = 1; j <= L; ++j) {
            d = (d + C[j] * s[i - j]) % MOD;
        }
        if (d == 0) continue;
        T = C;
        ll coef = (d * fpow(b, MOD - 2)) % MOD;
        for (int j = m; j < n; ++j) {
            C[j] = (C[j] - (coef * B[j - m]) % MOD + MOD) % MOD;
        }
        if (2 * L > i) continue;
        L = i + 1 - L;
        B = T;
        b = d;
        m = 0;
    }
    C.resize(L + 1);
    C.erase(C.begin());
    
    for (ll& x : C) x = (MOD - x) % MOD;
    return C;
}