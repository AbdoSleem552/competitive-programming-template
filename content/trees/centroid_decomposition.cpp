struct CentroidDecomposition {
    int N;
    vector<vector<int>> adj;
    vector<int> sz;
    vector<bool> removed;
    
    vector<int> par; 

    CentroidDecomposition(int n) : N(n) {
        adj.resize(N + 1);
        sz.resize(N + 1);
        removed.assign(N + 1, false);
        par.assign(N + 1, -1);
    }

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int get_sizes(int u, int p = -1) {
        sz[u] = 1;
        for (int v : adj[u]) {
            if (v != p && !removed[v]) {
                sz[u] += get_sizes(v, u);
            }
        }
        return sz[u];
    }

    int get_centroid(int u, int p, int total_sz) {
        for (int v : adj[u]) {
            if (v != p && !removed[v] && sz[v] > total_sz / 2) {
                return get_centroid(v, u, total_sz);
            }
        }
        return u;
    }

    void decompose(int u, int p = -1) {
        int total_sz = get_sizes(u);
        int centroid = get_centroid(u, -1, total_sz);

        if (p != -1) par[centroid] = p;
        
        removed[centroid] = true;

        for (int v : adj[centroid]) {
            if (!removed[v]) {
                decompose(v, centroid);
            }
        }
    }

    void build(int root = 1) {
        decompose(root, -1);
    }
};
