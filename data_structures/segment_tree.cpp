struct segTree {
    vector<int>tree;
    int sz;
    void update(int p, int s, int e, int idx, int val) {
        if (s==e) {
            tree[p] = val;
            return;
        }
        int mid = s + e >> 1;
        if (idx <= mid) update(2*p, s, mid, idx, val);
        else update(2*p+1, mid+1, e, idx, val);
        tree[p] = tree[2*p] + tree[2*p+1];
    }
    int query(int p, int s, int e, int l, int r) {
        if (s>r || l>e) return 0;
        if (s>=l && e<=r) return tree[p];
        int mid = s + e >> 1;
        return query(2*p, s, mid, l, r) + query(2*p+1, mid+1, e, l, r);
    }
    segTree(int n) {
        sz = n;
        tree.resize(4*n);
    }
    void update(int idx, int val) {
        update(1, 1, sz, idx, val);
    }
    int query(int l, int r) {
        return query(1, 1, sz, l, r);
    }
};