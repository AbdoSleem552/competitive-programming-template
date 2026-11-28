// dp_cur[i] = min_{k < i} (dp_prev[k] + C(k, i))
// cost(l, r) is the cost function, must satisfy quadrangle inequality
// C(a, c) + C(b, d) <= C(a, d) + C(b, c) for a <= b <= c <= d
// Time O(N * M * log M)
class DP_DAC {
private:
    vector<vector<int64_t>> dp;
    vector<int> vec;

    int64_t res = 0, l = 1, r = 0;
    void addL(int idx) {
    }

    void removeL(int idx) {
    }

    void addR(int idx) {
    }

    void removeR(int idx) {
    }

    int64_t cost(int L, int R) {
        while (r < R)
            addR(++r);
        while (l > L)
            addL(--l);
        while (r > R)
            removeR(r--);
        while (l < L)
            removeL(l++);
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
    DP_DAC(int n, int m, vector<int>vec) : vec(vec) {
        dp.assign(n, vector<int64_t>(m, 0));
        for (int j = 0; j < m; ++j) dp[0][j] = cost(0, j);        
        for (int i = 1; i < n; i++) compute(i, 0, m - 1, 0, m - 1);
    }
    int64_t solve(int i, int j) {
        return dp[i][j];
    }
};
