// Standard fast modular exponentiation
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

// Returns one of the two square roots of n modulo p. 
// Returns -1 if no square root exists.
ll tonelli_shanks(ll n, ll p) {
    if (n == 0) return 0;
    
    // Euler's criterion: check if n is a quadratic residue
    if (power(n, (p - 1) / 2, p) != 1) return -1;

    // Fast path for p = 3 (mod 4)
    if (p % 4 == 3) {
        return power(n, (p + 1) / 4, p);
    }

    // Factor p-1 as Q * 2^S
    ll S = 0, Q = p - 1;
    while (Q % 2 == 0) {
        S++;
        Q /= 2;
    }

    // Find a quadratic non-residue z
    ll z = 2;
    while (power(z, (p - 1) / 2, p) != p - 1) {
        z++;
    }

    ll M = S;
    ll c = power(z, Q, p);
    ll t = power(n, Q, p);
    ll R = power(n, (Q + 1) / 2, p);

    // Loop invariant: R^2 = t * n (mod p)
    while (t != 0 && t != 1) {
        ll t2i = t;
        ll i = 0;
        for (i = 1; i < M; i++) {
            t2i = (t2i * t2i) % p;
            if (t2i == 1) break;
        }

        ll b = c;
        for (int j = 0; j < M - i - 1; j++) {
            b = (b * b) % p;
        }

        M = i;
        c = (b * b) % p;
        t = (t * c) % p;
        R = (R * b) % p;
    }
    
    return R; 
}
