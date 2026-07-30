#include <bits/stdc++.h>
using namespace std;

// Divide and Conquer DP with Sliding Window Cost
class DP_DAC {
private:
    vector<vector<int64_t>> dp;
    vector<int> vec;
    vector<int> cnt; // ADDED: Tracks the frequency of elements in the current window

    int64_t res = 0, l = 1, r = 0;
    
    // --- FILLED IN SLIDING WINDOW LOGIC ---
    void addL(int idx) {
        res += cnt[vec[idx]];
        cnt[vec[idx]]++;
    }

    void removeL(int idx) {
        cnt[vec[idx]]--;
        res -= cnt[vec[idx]];
    }

    void addR(int idx) {
        res += cnt[vec[idx]];
        cnt[vec[idx]]++;
    }

    void removeR(int idx) {
        cnt[vec[idx]]--;
        res -= cnt[vec[idx]];
    }
    // --------------------------------------

    int64_t cost(int L, int R) {
        while (r < R) addR(++r);
        while (l > L) addL(--l);
        while (r > R) removeR(r--);
        while (l < L) removeL(l++);
        return res;
    }

    // compute dp[i][l..r]
    void compute(int i, int l, int r, int optl, int optr) {
        if (l > r) return;

        int mid = (l + r) >> 1;
        pair<int64_t, int> best = {LLONG_MAX, -1};

        for (int k = optl; k <= min(mid, optr); k++) {
            best = min(best, {(k ? dp[i - 1][k - 1] : 0) + cost(k, mid), k});
        }

        dp[i][mid] = best.first;
        int opt = best.second;

        compute(i, l, mid - 1, optl, opt);
        compute(i, mid + 1, r, opt, optr);
    }

public:
    DP_DAC(int n, int m, vector<int> vec, int max_val) : vec(vec) {
        // n = number of partitions (K)
        // m = size of array (N)
        dp.assign(n, vector<int64_t>(m, 0));
        cnt.assign(max_val + 1, 0); // Initialize frequency array
        
        for (int j = 0; j < m; ++j) dp[0][j] = cost(0, j);        
        for (int i = 1; i < n; i++) compute(i, 0, m - 1, 0, m - 1);
    }
    
    int64_t solve(int i, int j) {
        return dp[i][j];
    }
};

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int m, n;
    // m = array length, n = number of subarrays (segments)
    cin >> m >> n;

    vector<int> a(m);
    int max_val = 0;
    
    for (int i = 0; i < m; i++) {
        cin >> a[i];
        max_val = max(max_val, a[i]);
    }

    // Initialize our DP solver. 
    // n is the number of partitions, m is the array size
    DP_DAC dp_solver(n, m, a, max_val);

    // We want the answer for dividing the prefix of length M into N partitions.
    // Because it's 0-indexed, we query row (n-1) and column (m-1).
    cout << dp_solver.solve(n - 1, m - 1) << "\n";

    return 0;
}
