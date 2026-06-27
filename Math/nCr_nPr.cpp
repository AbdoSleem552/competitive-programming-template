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
