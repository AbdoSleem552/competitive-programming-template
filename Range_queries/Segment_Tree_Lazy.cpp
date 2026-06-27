const int N = 2e5 + 1;
ll nums[N];
Node seg[N * 4];

struct Node {
    ll val, lazy;

    Node(ll _val = 0, ll _lazy = 0) {
        val = _val;
        lazy = _lazy;
    }
};

Node merge(Node a, Node b) {
    return Node(a.val + b.val);
}

void build(int i, int low, int high) {
    if (low == high) {
        seg[i] = Node(nums[low]);
        return;
    }
    int mid = (low + high) >> 1;
    build(2 * i, low, mid);
    build(2 * i + 1, mid + 1, high);
    seg[i] = merge(seg[2 * i], seg[2 * i + 1]);
}

void push(int i, int low, int high) {
    ll lazy = seg[i].lazy;
    if (lazy == 0) return;

    seg[i].val += lazy;
    if (low < high) {
        seg[2 * i].lazy += lazy;
        seg[2 * i + 1].lazy += lazy;
    }
    seg[i].lazy = 0;
}

ll get(int i, int low, int high, int l, int r) {
    push(i, low, high);
    if (high < l || r < low) return 0;
    if (l <= low && r >= high)
        return seg[i].val;

    int mid = (low + high) >> 1;
    return get(2 * i, low, mid, l, r) +
           get(2 * i + 1, mid + 1, high, l, r);
}

void update(int i, int low, int high, int l, int r, ll val) {
    push(i, low, high);
    if (high < l || r < low) return;
    if (l <= low && r >= high) {
        seg[i].lazy = val;
        push(i, low, high);
        return;
    }
    int mid = (low + high) >> 1;
    update(2 * i, low, mid, l, r, val);
    update(2 * i + 1, mid + 1, high, l, r, val);
    seg[i] = merge(seg[2 * i], seg[2 * i + 1]);
}
