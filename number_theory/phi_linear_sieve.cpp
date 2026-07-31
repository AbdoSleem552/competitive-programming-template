/*
 * Computes phi from 1 to MAX_N in strict O(N) time.
 */
const int MAX_N = 10000000; // 10^7
vector<int> phi(MAX_N + 1);
vector<int> primes;
vector<bool> is_prime(MAX_N + 1, true);

void build_phi_linear() {
    is_prime[0] = is_prime[1] = false;
    phi[1] = 1;
    
    for (int i = 2; i <= MAX_N; i++) {
        if (is_prime[i]) {
            primes.push_back(i);
            phi[i] = i - 1; // phi of a prime P is P - 1
        }
        
        for (int p : primes) {
            if (i * p > MAX_N) break;
            
            is_prime[i * p] = false;
            
            if (i % p == 0) {
                // i and p are NOT coprime. 
                // Formula: phi(i * p) = phi(i) * p
                phi[i * p] = phi[i] * p;
                break; // This break guarantees strict O(N)
            } else {
                // i and p ARE coprime. 
                // Formula: phi(i * p) = phi(i) * phi(p)
                phi[i * p] = phi[i] * (p - 1);
            }
        }
    }
}
