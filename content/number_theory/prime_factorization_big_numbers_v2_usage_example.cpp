int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    PollardRho::init();
    int t; cin >> t;
    while (t--) {
        ll n; cin >> n;
        auto f = PollardRho::factorize(n);
        sort(f.begin(), f.end());
        cout << f.size() << ' '; 
        for (auto x: f) cout << x << ' '; cout << '\n';
    }
    return 0;
}
