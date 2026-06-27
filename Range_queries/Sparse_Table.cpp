const int N = 1e5 + 1, LOG = 23;
int nums[N], table[N][LOG], lg[N], n;

void init() {
    for (int i = 2; i <= n; i++)
        lg[i] = 1 + lg[i / 2];
}

void build() {
    for (int i = 0; i < n; ++i) table[i][0] = nums[i];
    for (int log = 1; log < LOG; log++)
        for (int i = 0; i + (1 << log) - 1 < n; i++)
            table[i][log] = merge(table[i][log - 1], table[i + (1 << (log - 1))][log - 1]);
}

int query(int l, int r) {
    int log = lg[r - l + 1];
    return merge(table[l][log], table[r - (1 << log) + 1][log]);
}

int merge(int val1, int val2) {
    return max(val1, val2);
}
