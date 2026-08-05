const int N = 1e5 + 5;
const int M = 1e9 + 7;
const int P = 31;
int pw[N];

int add(int a, int b) {
    return (1ll * a + b) % M;
}

int mul(int a, int b) {
    return (1ll * a * b) % M;
}

int sub(int a, int b) {
    return (1ll * a - b + M) % M;
}

// Struct to encapsulate the Segment Tree logic
struct HashSegTree {
    int n;
    vector<int> seg, lazy;

    // Constructor initializes vectors based on the string size
    HashSegTree(int n) : n(n) {
        seg.assign(4 * n + 5, 0);
        lazy.assign(4 * n + 5, -1);
    }

    int merge(int left, int right, int rsize) {
        return add(right, mul(left, pw[rsize]));
    }

    int getHash(int d, int len) {
        if (len == 0) return 0;

        int ret = getHash(d, len >> 1);
        ret = merge(ret, ret, len >> 1);
        if (len & 1) ret = merge(ret, d, 1);

        return ret;
    }

    void push(int i, int low, int high) {
        if (lazy[i] == -1) return;
        if (low < high) {
            lazy[2 * i] = lazy[i];
            lazy[2 * i + 1] = lazy[i];
        }
        seg[i] = getHash(lazy[i], high - low + 1);
        lazy[i] = -1;
    }

    pair<int, int> get(int i, int low, int high, int l, int r) {
        push(i, low, high);
        if (high < l || r < low) return {0, 0};
        if (l <= low && r >= high) return {seg[i], high - low + 1};
        int mid = (low + high) >> 1;

        pair<int, int> left = get(2 * i, low, mid, l, r);
        pair<int, int> right = get(2 * i + 1, mid + 1, high, l, r);

        return {merge(left.first, right.first, right.second), left.second + right.second};
    }

    int get(int l, int r) {
        return get(1, 1, n, l, r).first;
    }

    void update(int i, int low, int high, int l, int r, int d) {
        push(i, low, high);
        if (high < l || r < low) return;
        if (l <= low && r >= high) {
            lazy[i] = d;
            push(i, low, high);
            return;
        }

        int mid = (low + high) >> 1;
        update(2 * i, low, mid, l, r, d);
        update(2 * i + 1, mid + 1, high, l, r, d);
        seg[i] = merge(seg[2 * i], seg[2 * i + 1], high - mid);
    }

    void update(int l, int r, int d) {
        update(1, 1, n, l, r, d);
    }
};