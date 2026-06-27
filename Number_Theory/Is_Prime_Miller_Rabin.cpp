typedef unsigned long long ull;
ull mulmod(ull a, ull b, ull mod) {
    ull res = 0;
    a %= mod;
    while (b) {
        if (b & 1) res = (res + a) % mod;
        a = (2 * a) % mod;
        b >>= 1;
    }
    return res;
}
ull powmod(ull a, ull b, ull mod) {
    ull res = 1;
    a %= mod;
    while (b) {
        if (b & 1) res = mulmod(res, a, mod);
        a = mulmod(a, a, mod);
        b >>= 1;
    }
    return res;
}
 
bool millerRabin(ull n, ull a) {
    if (n % a == 0) return false;
    ull d = n - 1;
    while (d % 2 == 0) d /= 2;
    ull x = powmod(a, d, n);
    if (x == 1 || x == n - 1) return true;
    while (d != n - 1) {
        x = mulmod(x, x, n);
        d *= 2;
        if (x == 1) return false;
        if (x == n - 1) return true;
    }
    return false;
}
 
bool isPrime(ull n) {
    if (n < 2) return false;
    if (n < 4) return true;
    if (n % 2 == 0) return false;
    ull test_bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (ull a : test_bases) {
        if (a >= n) break;
        if (!millerRabin(n, a)) return false;
    }
    return true;
}
