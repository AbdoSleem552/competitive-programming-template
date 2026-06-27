int n, m;
cin >> n >> m;
vector<vector<ll>> grid(n + 5, vector<ll>(m + 5));
for (int r = 1; r <= n; r++)
    for (int c = 1; c <= m; c++)
        cin >> grid[r][c];

auto pre = grid;
for (int r = 1; r <= n; r++) {
    for (int c = 1; c <= m; c++)
        pre[r][c] += pre[r][c - 1];
    for (int c = 1; c <= m; c++)
        pre[r][c] += pre[r - 1][c];
}

auto get = [&](int r1, int c1, int r2, int c2) {
    ll ans = pre[r2][c2];
    ans -= pre[r1 - 1][c2];
    ans -= pre[r2][c1 - 1];
    ans += pre[r1 - 1][c1 - 1];
    return ans;
};

vector<vector<ll>> partial(n + 5, vector<ll>(m + 5, 0));
auto apply = [&](int r1, int c1, int r2, int c2) {
    partial[r1][c1]++;
    partial[r1][c2 + 1]--;
    partial[r2 + 1][c1]--;
    partial[r2 + 1][c2 + 1]++;
};

for (int r = 1; r <= n; r++) {
    for (int c = 1; c <= m; c++)
        partial[r][c] += partial[r][c - 1];
    for (int c = 1; c <= m; c++)
        partial[r][c] += partial[r - 1][c];
}
