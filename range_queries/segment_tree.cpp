const int N = 2e5 + 1;
int nums[N], seg[N * 4], n;

void build(int i, int low, int high) {
    if (low == high) {
        seg[i] = nums[low];
        return;
    }
    int mid = (low + high) >> 1;
    build(2 * i, low, mid);
    build(2 * i + 1, mid + 1, high);
    seg[i] = seg[2 * i] + seg[2 * i + 1];
}

int get(int i, int low, int high, int l, int r) {
    if (r < low || high < l) return 0;
    if (l <= low && r >= high) return seg[i];
    int mid = (low + high) >> 1;
    return get(2 * i, low, mid, l, r) +
           get(2 * i + 1, mid + 1, high, l, r);
}

void update(int i, int low, int high, int idx, int val) {
    if (idx < low || idx > high) return;
    if (low == high) {
        seg[i] = val;
        return;
    }
    int mid = (low + high) >> 1;
    update(2 * i, low, mid, idx, val);
    update(2 * i + 1, mid + 1, high, idx, val);
    seg[i] = seg[2 * i] + seg[2 * i + 1];
}
