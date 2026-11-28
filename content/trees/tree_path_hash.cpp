using ll = long long;
const ll MOD = 1e9 + 7;
const ll BASE = 313; // Use a prime strictly larger than your alphabet

struct TreePathHash {
    int n, LOG;
    vector<vector<int>> adj;
    vector<vector<int>> up;
    vector<vector<ll>> h_up, h_down;
    vector<int> depth;
    vector<ll> P; // Powers of BASE
    string vals;  // Values at each node (0-indexed)

    TreePathHash(int n, string vals) : n(n), vals(vals), adj(n), depth(n) {
        LOG = 32 - __builtin_clz(n);
        up.assign(n, vector<int>(LOG, 0));
        h_up.assign(n, vector<ll>(LOG, 0));
        h_down.assign(n, vector<ll>(LOG, 0));
        
        P.assign(n + 1, 1);
        for (int i = 1; i <= n; i++) {
            P[i] = (P[i - 1] * BASE) % MOD;
        }
    }

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs(int u, int p) {
        up[u][0] = p;
        // Base case: path of length 1 (just the node itself)
        h_up[u][0] = vals[u];
        h_down[u][0] = vals[u];

        for (int i = 1; i < LOG; i++) {
            int anc = up[u][i - 1];
            up[u][i] = up[anc][i - 1];
            
            // Merge lower half (u -> anc) with upper half (anc -> anc_up)
            h_up[u][i] = (h_up[u][i - 1] + h_up[anc][i - 1] * P[1 << (i - 1)]) % MOD;
            
            // Merge upper half (anc_up -> anc) with lower half (anc -> u)
            h_down[u][i] = (h_down[anc][i - 1] + h_down[u][i - 1] * P[1 << (i - 1)]) % MOD;
        }

        for (int v : adj[u]) {
            if (v != p) {
                depth[v] = depth[u] + 1;
                dfs(v, u);
            }
        }
    }

    void build(int root = 0) {
        depth[root] = 0;
        dfs(root, root);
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

    // Gets the hash of the path going strictly UP from 'u' spanning 'steps' nodes
    ll get_hash_up(int u, int steps) {
        ll hash = 0;
        int current_len = 0;
        for (int i = 0; i < LOG; i++) {
            if ((steps >> i) & 1) {
                hash = (hash + h_up[u][i] * P[current_len]) % MOD;
                current_len += (1 << i);
                u = up[u][i];
            }
        }
        return hash;
    }

    // Gets the hash of the path going strictly DOWN from 'u's ancestor to 'u'
    ll get_hash_down(int u, int steps) {
        ll hash = 0;
        for (int i = LOG - 1; i >= 0; i--) {
            if ((steps >> i) & 1) {
                // Prepend the upper chunk to the accumulated lower chunk
                hash = (hash + h_down[u][i] * P[steps - (1 << i)]) % MOD;
                steps -= (1 << i);
                u = up[u][i];
            }
        }
        return hash;
    }

    // Get the exact string hash from node U to node V
    ll get_path_hash(int u, int v) {
        int lca = get_lca(u, v);
        int steps_up = depth[u] - depth[lca] + 1; // +1 to include LCA
        int steps_down = depth[v] - depth[lca];   // Exclude LCA to avoid double counting

        ll left_hash = get_hash_up(u, steps_up);
        
        if (steps_down == 0) return left_hash;

        ll right_hash = get_hash_down(v, steps_down);
        
        // Merge the ascending path and the descending path
        return (left_hash + right_hash * P[steps_up]) % MOD;
    }
};
