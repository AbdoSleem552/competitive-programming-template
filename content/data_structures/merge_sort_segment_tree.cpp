const int N = 1e5 + 2;
vector<int> seg[4 * N];
int nums[N];

void build(int i, int low, int high) {
    if (low == high) {
        seg[i] = {nums[low]};
        return;
    }
    int mid = (low + high) / 2;
    build(2 * i, low, mid);
    build(2 * i + 1, mid + 1, high);
    merge(seg[2 * i].begin(), seg[2 * i].end(),
          seg[2 * i + 1].begin(), seg[2 * i + 1].end(),
          back_inserter(seg[i]));
}

int query_eq(int i, int low, int high, int l, int r, int val) {
    if (high < l || low > r) return 0;
    if (l <= low && high <= r) {
        return upper_bound(seg[i].begin(), seg[i].end(), val) -
               lower_bound(seg[i].begin(), seg[i].end(), val);
    }
    int mid = (low + high) / 2;
    return query_eq(2 * i, low, mid, l, r, val) +
           query_eq(2 * i + 1, mid + 1, high, l, r, val);
}

int query_lt(int i, int low, int high, int l, int r, int val) {
    if (high < l || low > r) return 0;
    if (l <= low && high <= r) {
        return lower_bound(seg[i].begin(), seg[i].end(), val) - seg[i].begin();
    }
    int mid = (low + high) / 2;
    return query_lt(2 * i, low, mid, l, r, val) +
           query_lt(2 * i + 1, mid + 1, high, l, r, val);
}

int query_gt(int i, int low, int high, int l, int r, int val) {
    if (high < l || low > r) return 0;
    if (l <= low && high <= r) {
        return seg[i].end() - upper_bound(seg[i].begin(), seg[i].end(), val);
    }
    int mid = (low + high) / 2;
    return query_gt(2 * i, low, mid, l, r, val) +
           query_gt(2 * i + 1, mid + 1, high, l, r, val);
}

int query_kth(int i, int low, int high, int l, int r, int k) {
    int lo = 0;
    int hi = 1e9;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        int cnt = (r - l + 1) - query_gt(i, low, high, l, r, mid);
        if (cnt < k)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo;
}
