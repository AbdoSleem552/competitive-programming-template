struct MosOnTrees {
    static int BLOCK_SIZE;

    struct Query {
        int l, r, lca, id;
        bool operator<(const Query& other) const {
            int l_block = l / BLOCK_SIZE;
            int other_l_block = other.l / BLOCK_SIZE;
            if (l_block != other_l_block) return l_block < other_l_block;
            return (l_block % 2 == 1) ? r < other.r : r > other.r; // Even-odd sorting optimization
        }
    };

    int n;
    vector<int> val;           // val[i] is the value of node i
    vector<vector<int>> adj;
    
    // Euler Tour and LCA data
    int timer;
    vector<int> in, out, euler_tour, depth;
    vector<vector<int>> up;
    int LOG;

    // Mo's State
    vector<Query> queries;
    vector<bool> active;
    
    // =========================================================
    // 1. DEFINE YOUR PROBLEM'S STATE VARIABLES HERE
    // =========================================================
    int current_ans;
    vector<int> freq;

    MosOnTrees(int _n, const vector<int>& node_values) {
        n = _n;
        val = node_values;
        adj.resize(n + 1);
        
        // 2N size because every node appears twice
        BLOCK_SIZE = max(1, (int)(2 * n / sqrt(100000))); // roughly 2N / sqrt(Q)
        
        timer = 0;
        in.resize(n + 1);
        out.resize(n + 1);
        euler_tour.resize(2 * n + 1);
        depth.resize(n + 1);
        
        LOG = ceil(log2(n)) + 1;
        up.assign(n + 1, vector<int>(LOG, 0));
        active.assign(n + 1, false);

        current_ans = 0;
        freq.assign(1000005, 0); // Adjust max value as needed
    }

    // =========================================================
    // 2. ONLY CHANGE THESE TWO FUNCTIONS
    // =========================================================
    inline void add(int node) {
        int v = val[node];
        if (freq[v] == 0) current_ans++;
        freq[v]++;
    }

    inline void remove(int node) {
        int v = val[node];
        freq[v]--;
        if (freq[v] == 0) current_ans--;
    }
    // =========================================================

    // The toggle function uses active[] to decide whether to add or remove
    inline void toggle(int node) {
        if (active[node]) {
            remove(node);
            active[node] = false;
        } else {
            add(node);
            active[node] = true;
        }
    }

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs(int u, int p, int d) {
        in[u] = ++timer;
        euler_tour[timer] = u;
        depth[u] = d;
        up[u][0] = p;

        for (int i = 1; i < LOG; i++) {
            up[u][i] = up[up[u][i - 1]][i - 1];
        }

        for (int v : adj[u]) {
            if (v != p) dfs(v, u, d + 1);
        }

        out[u] = ++timer;
        euler_tour[timer] = u;
    }

    void build(int root = 1) {
        dfs(root, root, 0);
    }

    int get_lca(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        int diff = depth[u] - depth[v];
        
        for (int i = 0; i < LOG; i++) {
            if ((diff >> i) & 1) u = up[u][i];
        }
        if (u == v) return u;
        
        for (int i = LOG - 1; i >= 0; i--) {
            if (up[u][i] != up[v][i]) {
                u = up[u][i];
                v = up[v][i];
            }
        }
        return up[u][0];
    }

    void add_query(int u, int v) {
        if (in[u] > in[v]) swap(u, v);
        int lca = get_lca(u, v);
        
        if (lca == u) {
            // Case 1: u is ancestor of v
            queries.push_back({in[u], in[v], -1, (int)queries.size()});
        } else {
            // Case 2: u and v on different branches
            queries.push_back({out[u], in[v], lca, (int)queries.size()});
        }
    }

    vector<int> solve() {
        sort(queries.begin(), queries.end());
        vector<int> answers(queries.size());

        int L = 1, R = 0;

        for (const auto& q : queries) {
            while (L > q.l) toggle(euler_tour[--L]);
            while (R < q.r) toggle(euler_tour[++R]);
            while (L < q.l) toggle(euler_tour[L++]);
            while (R > q.r) toggle(euler_tour[R--]);

            // If Case 2, we must temporarily add the LCA
            if (q.lca != -1) toggle(q.lca);
            
            answers[q.id] = current_ans;
            
            // Remove the LCA to restore state
            if (q.lca != -1) toggle(q.lca);
        }

        return answers;
    }
};

int MosOnTrees::BLOCK_SIZE = 400; // n^(1/2)
