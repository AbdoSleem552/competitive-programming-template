int main() {
    ll n = 1e18, r = 1e6;
    ll mod = 9941; // small prime
    precompute_fact(mod); // O(mod)
 
    // time is O(log base mod for n)
    // consider O(1)
    cout << lucas_nCr(n, r, mod) << "\n";
}
