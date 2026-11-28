int main() {
    int n;
    cin >> n;

    // 1-based indexing for ease of use with the template
    vector<ll> a(n + 1);
    vector<ll> pref(n + 1, 0);
    
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pref[i] = pref[i - 1] + a[i];
    }

    // 1. Define the cost function as a lambda
    auto cost_func = [&](int i, int j) -> ll {
        return pref[j] - pref[i - 1];
    };

    // 2. Pass N and the lambda to the template
    ll min_total_cost = Knuth::solve(n, cost_func);

    cout << min_total_cost << "\n";

    return 0;
}
