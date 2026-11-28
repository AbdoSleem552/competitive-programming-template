const int mod = 1e9 + 7;

ll add(ll a, ll b) { return (a + b) % mod; }
ll mul(ll a, ll b) { return ((a % mod) * (b % mod)) % mod; }

struct segTree {
    struct Node {
        int lc = 0, rc = 0; // Indices for left and right children (0 means null)
        int val = 0;
        int lazy = 0;
    };

    vector<Node> tree;
    ll root_start, root_end;

    segTree(ll l, ll r) : root_start(l), root_end(r) {
        // Pre-allocate some memory to avoid frequent reallocations
        tree.reserve(4000000); 
        // Initialize index 0 (dummy/null) and index 1 (root)
        tree.assign(2, Node());
    }

    // 2. We pass boundaries (L, R) dynamically instead of storing them!
    void push(int u, ll L, ll R, int val) {
        tree[u].lazy = add(tree[u].lazy, val);
        tree[u].val = add(tree[u].val, mul(val, (R - L + 1) % mod)); 
    }

    void extend(int u) {
        if (!tree[u].lc) {
            // Safe index creation immune to vector reallocations
            int next_idx = tree.size();
            tree.emplace_back(); // Create left child
            tree.emplace_back(); // Create right child
            tree[u].lc = next_idx;
            tree[u].rc = next_idx + 1;
        }
    }

    void propagate(int u, ll L, ll R) {
        if (tree[u].lazy == 0) return;
        if (L != R) {
            extend(u);
            ll mid = L + (R - L) / 2;
            push(tree[u].lc, L, mid, tree[u].lazy);
            push(tree[u].rc, mid + 1, R, tree[u].lazy);
        }
        tree[u].lazy = 0;
    }

    void update(int u, ll L, ll R, ll ql, ll qr, int val) {
        if (ql <= L && R <= qr) {
            push(u, L, R, val);
            return; 
        }

        propagate(u, L, R);
        extend(u);
        
        ll mid = L + (R - L) / 2;
        if (ql <= mid) update(tree[u].lc, L, mid, ql, qr, val);
        if (qr > mid) update(tree[u].rc, mid + 1, R, ql, qr, val);
        
        tree[u].val = add(tree[tree[u].lc].val, tree[tree[u].rc].val);
    }

    int query(int u, ll L, ll R, ll ql, ll qr) {
        if (u == 0) return 0; // Empty node
        if (ql <= L && R <= qr) return tree[u].val;
        
        /*
        3. YOUR BRILLIANT OPTIMIZATION: 
        If a node has no children, its lazy tag exactly represents 
        the uniform value of all elements inside it!
        
        if (!tree[u].lc) {
            ll overlap = min(R, qr) - max(L, ql) + 1;
            if (overlap <= 0) return 0;
            return mul(tree[u].lazy, overlap % mod);
        }
        
        */

        propagate(u, L, R);
        ll mid = L + (R - L) / 2;
        int res = 0;
        if (ql <= mid) res = add(res, query(tree[u].lc, L, mid, ql, qr));
        if (qr > mid) res = add(res, query(tree[u].rc, mid + 1, R, ql, qr));
        
        return res;
    }

    // Clean wrapper functions to use in main()
    void update(ll l, ll r, int val) {
        if (l > r) return;
        update(1, root_start, root_end, l, r, val);
    }

    int query(ll l, ll r) {
        if (l > r) return 0;
        return query(1, root_start, root_end, l, r);
    }
};
