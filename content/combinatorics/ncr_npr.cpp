ll nCr (ll n, ll r) {
    if(r > n) return 0;
    ll p = 1, k = 1;
    if (n - r < r) r = n - r;
    if(n < 1) return 0;
    while (r > 0){
        p *= n, k *= r;
        ll m = __gcd(p, k);
        p /= m, k /= m, n--, r--;        
    }
    return p;
}
ll nPr(ll n, ll r){
    if(r > n) return 0;
    ll npr = 1;
    while(r-- > 0)
        npr *= n--;
    return npr;
}

// handle overflow
const ll OO = 2e18;

ll nCr(ll n, ll r) {
    if (n - r < r) r = n - r;
    ll p = 1;
    for (ll i = 1; i <= r; i++) {
        ll num = n - i + 1, d = gcd(p, i);
        p /= d; num /= i / d; 
        if (p >= (OO + num - 1) / num) return OO;
        p *= num;
    }
    return p;
}

ll nPr(ll n, ll r) {
    if (r > n) return 0;
    ll npr = 1;
    while (r-- > 0) {
        if (npr >= (OO + n - 1) / n) {
            return OO;
        }
        npr *= n--;
    }
    return npr;
}