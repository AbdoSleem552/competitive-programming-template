const ll INF = 2e18; // Standard CP infinity

struct Line {
    ll m, c;
    ll get(ll x) const {
        return m * x + c;
    }
};

// Template flag: false for Min-Tree, true for Max-Tree
template <bool MAX_MODE = false>
struct LiChaoTree {
    int n;
    vector<Line> tree;
    Line dummy;

    LiChaoTree(int domain_size) {
        n = domain_size;
        // Min tree uses +INF, Max tree uses -INF
        dummy = {0, MAX_MODE ? -INF : INF};
        tree.assign(4 * n, dummy);
    }

    // Custom comparator that adapts based on the tree mode
    bool is_better(ll v1, ll v2) {
        if (MAX_MODE) return v1 > v2;
        return v1 < v2;
    }

    void insert(int node, int l, int r, Line new_line) {
        int mid = l + (r - l) / 2;

        bool better_at_mid = is_better(new_line.get(mid), tree[node].get(mid));
        bool better_at_left = is_better(new_line.get(l), tree[node].get(l));

        // If the new line is better at the midpoint, swap them.
        if (better_at_mid) {
            swap(tree[node], new_line);
        }

        if (l == r) return;

        // Push the loser down to the side where it might still win
        if (better_at_left != better_at_mid) {
            insert(2 * node, l, mid, new_line);
        } else {
            insert(2 * node + 1, mid + 1, r, new_line);
        }
    }

    void add_line(ll m, ll c) {
        insert(1, 0, n - 1, {m, c});
    }

    ll query(int node, int l, int r, ll x) {
        if (l == r) return tree[node].get(x);

        int mid = l + (r - l) / 2;
        ll current_val = tree[node].get(x);
        ll child_val;

        if (x <= mid) {
            child_val = query(2 * node, l, mid, x);
        } else {
            child_val = query(2 * node + 1, mid + 1, r, x);
        }

        // Return whichever is better based on the mode
        return is_better(child_val, current_val) ? child_val : current_val;
    }

    ll get_best(ll x) {
        return query(1, 0, n - 1, x);
    }
};

