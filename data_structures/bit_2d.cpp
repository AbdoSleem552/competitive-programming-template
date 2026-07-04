const int N = 1e3 + 1, M = 1e3 + 1;
ll tree[N][M], grid[N][M], n, m, q;

void add(int r, int c, ll v) {
    for (int i = r; i <= n; i += (i & -i))
        for (int j = c; j <= m; j += (j & -j))
            tree[i][j] += v;
}

ll get(int r, int c) {
    ll sum = 0;
    for (int i = r; i; i -= (i & -i))
        for (int j = c; j; j -= (j & -j))
            sum += tree[i][j];
    return sum;
}

ll get(int r1, int c1, int r2, int c2) {
    return get(r2, c2) - get(r2, c1 - 1) - get(r1 - 1, c2) + get(r1 - 1, c1 - 1);
}
