typedef unsigned long long ull;
typedef __uint128_t u128;
typedef long long ll;
 
ull mul(ull a, ull b, ull mod) {
    return ((u128)a * b) % mod;
}
 
ull power(ull a, ull b, ull mod) {
    ull res = 1;
    a %= mod;
    while (b) {
        if (b & 1) res = mul(res, a, mod);
        a = mul(a, a, mod);
        b >>= 1;
    }
    return res;
}
 
bool miller_rabin(ull n) {
    if (n < 2 || n % 2 == 0) return n == 2;
    ull d = n - 1, s = 0;
    while (d % 2 == 0) d /= 2, s++;
 
    ull bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31};
    for (ull a : bases) {
        if (a >= n) break;
        ull x = power(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int r = 1; r < s; r++) {
            x = mul(x, x, n);
            if (x == n - 1) {
                ok = true;
                break;
            }
        }
        if (!ok) return false;
    }
    return true;
}
 
ull pollard_rho(ull n) {
    if (n % 2 == 0) return 2;
    ull c = 1;
    while (true) {
        ull x = 2, y = 2, d = 1;
        auto f = [&](ull x) { return (mul(x, x, n) + c) % n; };
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            d = __gcd((ull)abs((ll)x - (ll)y), n);
        }
        if (d != n) return d;
        c++;
    }
}
 
void factor(ull n, vector<ull> &factors) {
    if (n == 1) return;
    if (miller_rabin(n)) {
        factors.push_back(n);
        return;
    }
    ull d = pollard_rho(n);
    factor(d, factors);
    factor(n / d, factors);
}
