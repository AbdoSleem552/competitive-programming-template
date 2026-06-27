const int N = 1e6 + 5;
int mobius[N];
// O(n log log n)
void compute_mobius() {
    for (int i = 0; i < N; ++i) mobius[i] = 1;
 
    vector<int> primes;
    vector<bool> is_prime(N, true);
 
    for (int i = 2; i < N; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (int j = i; j < N; j += i) {
                is_prime[j] = false;
                mobius[j] *= -1;
            }
            for (ll j = 1LL * i * i; j < N; j += 1LL * i * i) {
                mobius[j] = 0; // square factor
            }
        }
    }
}
