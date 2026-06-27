using ll = long long;
 
const int MOD = 998244353; // Must be prime of the form c*2^k + 1
const int G = 3;           // Primitive root modulo MOD
 
int modpow(int base, int exp, int mod) {
    int res = 1;
    while (exp > 0) {
        if (exp % 2) res = 1LL * res * base % mod;
        base = 1LL * base * base % mod;
        exp /= 2;
    }
    return res;
}
 
void ntt(vector<int> &a, bool invert) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = modpow(G, (MOD - 1) / len, MOD);
        if (invert)
            wlen = modpow(wlen, MOD - 2, MOD);
 
        for (int i = 0; i < n; i += len) {
            int w = 1;
            for (int j = 0; j < len / 2; ++j) {
                int u = a[i + j];
                int v = 1LL * a[i + j + len / 2] * w % MOD;
                a[i + j] = (u + v < MOD ? u + v : u + v - MOD);
                a[i + j + len / 2] = (u - v >= 0 ? u - v : u - v + MOD);
                w = 1LL * w * wlen % MOD;
            }
        }
    }
 
    if (invert) {
        int inv_n = modpow(n, MOD - 2, MOD);
        for (int &x : a)
            x = 1LL * x * inv_n % MOD;
    }
}
 
vector<int> multiply(vector<int> const &a, vector<int> const &b) {
    vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    int n = 1;
    while (n < (int)(a.size() + b.size()))
        n <<= 1;
    fa.resize(n);
    fb.resize(n);

    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < n; ++i)
        fa[i] = 1LL * fa[i] * fb[i] % MOD;
    ntt(fa, true);

    return fa;
}
