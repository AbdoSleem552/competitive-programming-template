typedef long long ll;
const int MAX = 1e6 + 1;
vector<ll> get_base_primes(int limit) {
    vector<bool> is_prime(limit + 1, true);
    vector<ll> primes;
    is_prime[0] = is_prime[1] = false;
 
    for (int i = 2; i <= limit; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (int j = i * 2; j <= limit; j += i)
                is_prime[j] = false;
        }
    }
    return primes;
}
vector<ll> segmented_sieve(ll L, ll R) {
    int limit = sqrt(R) + 1;
    vector<ll> base = get_base_primes(limit);
 
    int size = R - L + 1;
    vector<bool> is_prime(size, true);
 
    for (ll p : base) {
        ll start = max(p * p, (L + p - 1) / p * p);
        for (ll j = start; j <= R; j += p) {
            is_prime[j - L] = false;
        }
    }
 
    if (L == 1) is_prime[0] = false;
 
    vector<ll> primes;
    for (int i = 0; i < size; ++i) {
        if (is_prime[i])
            primes.push_back(L + i);
    }
    return primes;
}
