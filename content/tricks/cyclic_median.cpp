using ll = long long;

struct CyclicMedian {
    int n;
    ll m;
    vector<ll> a, pref;

    // Constructor unrolls the cyclic array and builds prefix sums
    CyclicMedian(const vector<ll>& arr, ll modulo) {
        n = arr.size();
        m = modulo;
        a.resize(2 * n);
        
        // Unroll the array
        for (int i = 0; i < n; ++i) {
            a[i] = arr[i];
            a[i + n] = arr[i] + m;
        }

        // Build 1-indexed prefix sum
        pref.assign(2 * n + 1, 0);
        for (int i = 0; i < 2 * n; ++i) {
            pref[i + 1] = pref[i] + a[i];
        }
    }

    // O(1) query to get the cost to make all elements in [L, R] equal to their median
    ll get_cost(int L, int R) { // 0 indexed
        int mid = L + (R - L) / 2;
        ll M_val = a[mid];

        // Left side computations
        ll L_cnt = mid - L + 1;
        ll L_sum = pref[mid + 1] - pref[L];
        ll L_cost = L_cnt * M_val - L_sum;

        // Right side computations
        ll R_cnt = (R - L + 1) - L_cnt;
        ll R_sum = pref[R + 1] - pref[mid + 1];
        ll R_cost = R_sum - R_cnt * M_val;

        return L_cost + R_cost;
    }
};

void solve() {
    int n;
    ll m;
    cin >> n >> m;

    vector<ll> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    sort(all(a));

    // Initialize our generalized struct
    CyclicMedian solver(a, m);

    ll ans = 1e18;

    // We can now slide a window of size N effortlessly
    for (int i = 0; i < n; ++i) {
        ans = min(ans, solver.get_cost(i, i + n - 1));
    }

    cout << ans << endl;
}
