int modpow(int a, int b, int mod) {
    int res = 1;
    while (b > 0) {
        if (b & 1) res = 1LL * res * a % mod;
        a = 1LL * a * a % mod;
        b >>= 1;
    }
    return res;
}
// Find prime factors of n
vector<int> factor(int n) {
    vector<int> res;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            res.push_back(i);
            while (n % i == 0)
                n /= i;
        }
    }
    if (n > 1)
        res.push_back(n);
    return res;
}
 
int find_primitive_root(int mod) {
    int phi = mod - 1;
    vector<int> factors = factor(phi);
    for (int g = 2; g < mod; g++) {
        bool ok = true;
        for (int p : factors) {
            if (modpow(g, phi / p, mod) == 1) {
                ok = false;
                break;
            }
        }
        if (ok) return g;
    }
    return -1; // Should never happen if mod is prime
}
 
int main() {
    int mod = 998244353;
    int root = find_primitive_root(mod);
    cout << "Primitive root of " << mod << " is " << root << '\n';   
}
