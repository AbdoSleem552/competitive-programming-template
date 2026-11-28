struct LinkCutTree {
    int n;
    vector<vector<int>> ch; // ch[x][0] = left child, ch[x][1] = right child
    vector<int> p;          // Parent pointer
    vector<int> val;        // Node value
    vector<int> sum;        // Path XOR sum aggregate
    vector<int> rev;        // Lazy tag for lazy path reversal

    LinkCutTree(int n) : n(n) {
        ch.assign(n + 1, vector<int>(2, 0));
        p.assign(n + 1, 0);
        val.assign(n + 1, 0);
        sum.assign(n + 1, 0);
        rev.assign(n + 1, 0);
    }

    // Is x the root of its Splay Tree?
    // (A node is a Splay root if its parent doesn't point back to it as a child)
    bool is_root(int x) {
        return ch[p[x]][0] != x && ch[p[x]][1] != x;
    }

    // Push down lazy reversal tags
    void push_down(int x) {
        if (rev[x]) {
            swap(ch[x][0], ch[x][1]);
            if (ch[x][0]) rev[ch[x][0]] ^= 1;
            if (ch[x][1]) rev[ch[x][1]] ^= 1;
            rev[x] = 0;
        }
    }

    // Maintain aggregate path properties
    void push_up(int x) {
        sum[x] = val[x] ^ sum[ch[x][0]] ^ sum[ch[x][1]];
    }

    // Rotate node x up in its Splay tree
    void rotate(int x) {
        int y = p[x], z = p[y];
        int k = (ch[y][1] == x);
        if (!is_root(y)) ch[z][ch[z][1] == y] = x;
        p[x] = z;
        ch[y][k] = ch[x][k ^ 1];
        if (ch[x][k ^ 1]) p[ch[x][k ^ 1]] = y;
        ch[x][k ^ 1] = y;
        p[y] = x;
        push_up(y);
        push_up(x);
    }

    // Recursively push lazy tags from Splay root down to x before splaying
    void push_all(int x) {
        if (!is_root(x)) push_all(p[x]);
        push_down(x);
    }

    // Splay x to the root of its Splay tree
    void splay(int x) {
        push_all(x);
        while (!is_root(x)) {
            int y = p[x], z = p[y];
            if (!is_root(y)) {
                if ((ch[y][1] == x) ^ (ch[z][1] == y)) rotate(x);
                else rotate(y);
            }
            rotate(x);
        }
    }

    // Makes path from the LCT root to x a single preferred path
    void access(int x) {
        for (int t = 0; x; t = x, x = p[x]) {
            splay(x);
            ch[x][1] = t; // Swap right child to preferred path t
            push_up(x);
        }
    }

    // Makes x the root of the entire LCT tree
    void make_root(int x) {
        access(x);
        splay(x);
        rev[x] ^= 1; // Reverse path direction
    }

    // Finds the root of the tree containing x
    int find_root(int x) {
        access(x);
        splay(x);
        while (ch[x][0]) {
            push_down(x);
            x = ch[x][0];
        }
        splay(x); // Splay root to maintain O(log N) amortized complexity
        return x;
    }

    // Checks if u and v are connected in the forest
    bool connected(int u, int v) {
        return find_root(u) == find_root(v);
    }

    // Add undirected edge (u, v)
    void link(int u, int v) {
        make_root(u);
        if (find_root(v) != u) {
            p[u] = v; // Make u a child of v
        }
    }

    // Remove undirected edge (u, v)
    void cut(int u, int v) {
        make_root(u);
        if (find_root(v) == u && p[v] == u && !ch[v][0]) {
            p[v] = ch[u][1] = 0;
            push_up(u);
        }
    }

    // Returns the Lowest Common Ancestor of u and v
    int lca(int u, int v) {
        if (find_root(u) != find_root(v)) return 0; // Not connected
        
        access(u);
        // The return value of access(v)'s last splice is the LCA
        int lca_node = 0;
        for (int x = v; x; x = p[x]) {
            splay(x);
            ch[x][1] = lca_node;
            push_up(x);
            lca_node = x;
        }
        return lca_node;
    }

    // Query Path XOR between u and v
    int query(int u, int v) {
        make_root(u);
        access(v);
        splay(v);
        return sum[v];
    }

    // Point update: Set val[u] = w
    void update(int u, int w) {
        splay(u);
        val[u] = w;
        push_up(u);
    }
};
