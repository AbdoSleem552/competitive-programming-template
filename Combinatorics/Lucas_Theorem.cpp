typedef long long ll;
const int MAX_P = 100005;
ll fact[MAX_P], invFact[MAX_P];
 
ll modpow(ll a, ll b, ll mod) {
    ll res = 1;
    a %= mod;
    while (b) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}
 
void precompute_fact(ll p) {
    fact[0] = invFact[0] = 1;
    for (ll i = 1; i < p; ++i)
        fact[i] = fact[i - 1] * i % p;
    invFact[p - 1] = modpow(fact[p - 1], p - 2, p);
    for (ll i = p - 2; i >= 1; --i)
        invFact[i] = invFact[i + 1] * (i + 1) % p;
}
 
// Now O(1) nCr mod p (for small p)
ll small_nCr(ll n, ll r, ll p) {
    if (r > n) return 0;
    return fact[n] * invFact[r] % p * invFact[n - r] % p;
}
 
// Lucas Theorem (recursive)
ll lucas_nCr(ll n, ll r, ll p) {
    if (r == 0) return 1;
    return lucas_nCr(n / p, r / p, p) * small_nCr(n % p, r % p, p) % p;
}
 
// Lucas-based nPr using nCr * r!
ll lucas_nPr(ll n, ll r, ll p) {
    if (r > n) return 0;
    ll comb = lucas_nCr(n, r, p);
    ll r_fact = 1;
    for (ll i = 1; i <= r; ++i)
        r_fact = r_fact * i % p;
    return comb * r_fact % p;
}
