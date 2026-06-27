const int N = 1e5 + 1;
ll bit[N], n;

ll get(int i) {
    ll ans = 0;
    for (; i > 0; i -= i & -i)
        ans += bit[i];
    return ans;
}

ll get(int l, int r) {
    return get(r) - get(l - 1);
}

void add(int i, ll k = 1) {
    for (; i <= n; i += i & -i)
        bit[i] += k;
}

