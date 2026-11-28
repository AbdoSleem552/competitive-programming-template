vector < int > prime_factorizations (ll n) {
    vector < int > factors;
    while(not(n & 1)) factors.push_back(2), n /= 2;
    for(int i = 3; i <= sqrt(n); i += 2)
        while(n % i == 0) factors.push_back(i), n /= i;
    if(n > 2) factors.push_back(n);
    return factors;
}
