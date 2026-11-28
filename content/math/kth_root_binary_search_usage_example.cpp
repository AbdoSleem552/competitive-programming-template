int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ll N = 1e18; // 10^18
    ll x = 3; // Cube root

    cout << "Calculating " << x << "-th root of " << N << "\n\n";

    // 1. Integer Root
    ll int_ans = integer_root(N, x);
    cout << "Exact Integer Floor: " << int_ans << "\n";
    // Check if it's a perfect root
    cout << int_ans << "^" << x << " <= " << N << "\n\n";

    // 2. Real Root
    double real_ans = real_root((double)N, x);
    cout << fixed << setprecision(9);
    cout << "Real Precision Root: " << real_ans << "\n";

    return 0;
}
