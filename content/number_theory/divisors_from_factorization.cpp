const int N = 32000;
vector<int> primes;
bool is_prime[N + 1];

void precompute() {
    fill(is_prime, is_prime + N + 1, true);
    is_prime[0] = is_prime[1] = false;
    
    for (int i = 2; i * i <= N; i++) {
        if (is_prime[i]) {
            for (int j = i * i; j <= N; j += i)
                is_prime[j] = false;
        }
    }
    
    for (int i = 2; i <= N; i++) {
        if (is_prime[i]) {
            primes.push_back(i);
        }
    }
}

vector<pair<int, int>> factorization(int n) {
    vector<pair<int, int>> factors;
    
    for (int p : primes) {
        if (p * p > n) break; 
        
        if (n % p == 0) {
            int cnt = 0;
            while (n % p == 0) {
                cnt++;
                n /= p;
            }
            factors.push_back({p, cnt});
        }
    }
    
    if (n > 1) {
        factors.push_back({n, 1});
    }
    
    return factors;
}

vector<int> get_divisors(int n) {
    auto factors = factorization(n);
    
    vector<int> divs;
    divs.push_back(1); 
    
    for (auto [p, cnt] : factors) {
        int sz = divs.size(); 
        int p_power = 1;
        
        for (int i = 1; i <= cnt; i++) {
            p_power *= p; 
            for (int j = 0; j < sz; j++) {
                divs.push_back(divs[j] * p_power);
            }
        }
    }
    
    return divs; 
}
