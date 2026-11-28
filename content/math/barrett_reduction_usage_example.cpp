#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// 1. Declare globally using the default constructor
barret bt; 

inline ll mul(ll a, ll b) {
    return bt.multiply(a, b);
}

ll fpow(ll a, ll b) {
    ll res = 1;
    a = bt.reduce(a);
    while (b > 0) {
        if (b & 1) res = mul(res, a);
        a = mul(a, a);
        b >>= 1;
    }
    return res;
}

ll divide(ll a, ll b) {
    // Note: n is stored inside bt, so we use bt.n - 2 for Fermat's Little Theorem
    return mul(a, fpow(b, bt.n - 2)); 
}

void solve() {
    uint32_t mod;
    cin >> mod;

    // 2. Initialize the struct with the runtime modulo!
    // This calculates `f` once.
    bt = barret(mod); 

    
    // Now other logic can run...
    // Every call to mul() will now use the fast Barrett reduction for the new mod.
}