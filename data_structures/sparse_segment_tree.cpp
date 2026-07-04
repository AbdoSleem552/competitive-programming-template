struct Node {
    ll val = -1e16;
} neutral;

struct segTree {
    segTree *left = nullptr, *right = nullptr;
    Node node = {};
    int start, end;

    segTree(int l = 0, int r = 0) : start(l), end(r) {}

    void extend() {
        if (left == nullptr) {
            int mid = start + end >> 1;
            left = new segTree(start, mid);
            right = new segTree(mid + 1, end);
        }
    }

    Node pushup(Node a, Node b) {
        Node ret;
        ret.val = max(a.val, b.val);
        return ret;
    }

    void build() {
        if (start == end) {
            node.val = -1e16;
            return;
        }
        extend();
        left->build();
        right->build();
        node = pushup(left->node, right->node);
    }

    void update(int idx, ll val) {
        if (start > idx || end < idx)
            return;
        if (start == end) {
            node.val = val;
            return;
        }
        extend();
        left->update(idx, val);
        right->update(idx, val);
        node = pushup(left->node, right->node);
    }

    Node query(int l, int r) {
        if (r < start || end < l)
            return neutral;
        extend();
        if (l <= start && end <= r)
            return node;
        Node ret = pushup(left->query(l, r), right->query(l, r));
        return ret;
    }

    ~segTree() {
        if (left == nullptr) return;
        delete left;
        delete right;
    }
};
