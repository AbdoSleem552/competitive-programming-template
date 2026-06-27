ll fibDigits(ll n){
    long double phi = (1 + sqrt(5.0L)) / 2;
    return floor(n * log10(phi) - log10(sqrt(5.0L))) + 1;
}
