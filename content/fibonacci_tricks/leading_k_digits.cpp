ll leadingFibK(ll n, int k) {
    if (n <= 10) {
        vector<ll> small = {0,1,1,2,3,5,8,13,21,34,55};
        return small[n];
    }

    long double phi = (1 + sqrt(5.0L)) / 2;
    long double x = n * log10(phi) - log10(sqrt(5.0L));
    long double f = x - floor(x);

    return (ll)round(pow(10, f + k)) / 10;
}
