// Fast Matrix Multiplication modulo m
void multiply(ll F[2][2], ll M[2][2], ll mod) {
    // Using __int128_t prevents overflow when mod is up to 10^12
    ll x = ((__int128_t)F[0][0] * M[0][0] + (__int128_t)F[0][1] * M[1][0]) % mod;
    ll y = ((__int128_t)F[0][0] * M[0][1] + (__int128_t)F[0][1] * M[1][1]) % mod;
    ll z = ((__int128_t)F[1][0] * M[0][0] + (__int128_t)F[1][1] * M[1][0]) % mod;
    ll w = ((__int128_t)F[1][0] * M[0][1] + (__int128_t)F[1][1] * M[1][1]) % mod;
    F[0][0] = x; F[0][1] = y; F[1][0] = z; F[1][1] = w;
}

// Fast Matrix Exponentiation
void power(ll F[2][2], ll n, ll mod) {
    if (n == 0 || n == 1) return;
    ll M[2][2] = {{1, 1}, {1, 0}};
    power(F, n / 2, mod);
    multiply(F, F, mod);
    if (n % 2 != 0) multiply(F, M, mod);
}

// Checks if 'd' is a valid period (i.e., F_d % m == 0 and F_{d+1} % m == 1)
bool is_period(ll d, ll mod) {
    if (d == 0) return false;
    ll F[2][2] = {{1, 1}, {1, 0}};
    power(F, d, mod);
    return (F[0][1] == 0 && F[0][0] == 1);
}

// Calculates Pisano period for a single prime p
ll get_pisano_prime(ll p) {
    if (p == 2) return 3;
    if (p == 5) return 20;

    ll target;
    if (p % 10 == 1 || p % 10 == 9) target = p - 1;
    else target = 2 * (p + 1);

    // Find all divisors of the target upper bound
    vector<ll> divisors;
    for (ll i = 1; i * i <= target; i++) {
        if (target % i == 0) {
            divisors.push_back(i);
            if (i * i != target) divisors.push_back(target / i);
        }
    }
    sort(divisors.begin(), divisors.end());

    // The smallest divisor that satisfies the period condition is the Pisano period
    for (ll d : divisors) {
        if (is_period(d, p)) return d;
    }
    return target;
}

void solve() {
    cout << get_pisano_prime(1e9 + 7) << '\n';   // Output: 2000000016
    cout << get_pisano_prime(998244353) << '\n'; // Output: 1996488708
    cout << get_pisano_prime(1e9 + 9) << '\n';   // Output: 333333336
}