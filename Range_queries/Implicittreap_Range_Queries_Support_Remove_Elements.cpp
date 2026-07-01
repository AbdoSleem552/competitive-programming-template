struct ImplicitTreap {
    using T = long long;
    static const T NEUTRAL = 0; // neutral for XOR (change it!)
    static T combine(T a, T b) {
        return a ^ b;
    }

    struct Node {
        T val, agg;
        int pr, sz;
        Node *l, *r;
        Node(T v)
            : val(v), agg(v),
              pr((rand() << 16) ^ rand()),
              sz(1), l(NULL), r(NULL) {}
    };

    Node *root = NULL;

    int getSize(Node *t) { return t ? t->sz : 0; }
    T getAgg(Node *t) { return t ? t->agg : NEUTRAL; }

    void upd(Node *t) {
        if (!t) return;
        t->sz = 1 + getSize(t->l) + getSize(t->r);
        t->agg = combine(t->val, combine(getAgg(t->l), getAgg(t->r)));
    }

    // -------- Split --------
    void split(Node *t, int k, Node *&l, Node *&r) {
        if (!t) {
            l = r = NULL;
            return;
        }
        if (getSize(t->l) >= k) {
            split(t->l, k, l, t->l);
            r = t;
            upd(r);
        } else {
            split(t->r, k - getSize(t->l) - 1, t->r, r);
            l = t;
            upd(l);
        }
    }

    // -------- Merge --------
    Node* merge(Node *l, Node *r) {
        if (!l || !r) return l ? l : r;
        if (l->pr > r->pr) {
            l->r = merge(l->r, r);
            upd(l);
            return l;
        } else {
            r->l = merge(l, r->l);
            upd(r);
            return r;
        }
    }
    // Insert 1-indexed
    void insert(int idx, T val) {
        Node *L, *R;
        split(root, idx - 1, L, R);
        root = merge(L, merge(new Node(val), R));
    }
    // Remove 1-indexed
    void remove(int idx) {
        Node *L, *R, *mid;
        split(root, idx - 1, L, R);
        split(R, 1, mid, R);
        root = merge(L, R);
    }
    // Query range [l, r]
    T query(int l, int r) {
        Node *L, *R, *mid;
        split(root, l - 1, L, R);
        split(R, r - l + 1, mid, R);
        T ans = getAgg(mid);
        root = merge(L, merge(mid, R));
        return ans;
    }
    void update(int idx, T val) {
        Node *L, *R, *mid;
        split(root, idx - 1, L, R);
        split(R, 1, mid, R);
        if (mid) {
            mid->val = val;
            upd(mid);
        }
        root = merge(L, merge(mid, R));
    }
};
