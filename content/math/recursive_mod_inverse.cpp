// Time Complexity: O(N)
// Computes inverse of 1..N modulo 'mod'
const int N = 1e6; // Max value
vector<ll> inv(N + 1);
inv[1] = 1;
for (int i = 2; i <= N; i++) {
    inv[i] = (mod - mod / i) * inv[mod % i] % mod;
}
