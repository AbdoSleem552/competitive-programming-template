struct TreeIsomorphism {
    int n;
    vector<vector<int>> adj;

    TreeIsomorphism(int _n) : n(_n), adj(_n) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // A non-linear shift to prevent collisions (similar to xorshift)
    // This scrambles the bits so that H(child 1) + H(child 2) is unique
    uint64_t shift(uint64_t x) {
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        return x;
    }

    // DFS to compute the hash of the tree rooted at 'u'
    uint64_t compute_hash(int u, int p = -1) {
        uint64_t h = 1; // Base value for a leaf node
        for (int v : adj[u]) {
            if (v == p) continue;
            // Addition is commutative, so child order doesn't matter
            h += shift(compute_hash(v, u)); 
        }
        return h;
    }

    // Finds the 1 or 2 absolute centers of the tree
    vector<int> get_centroids() {
        vector<int> sz(n, 0);
        vector<int> centroids;
        
        function<void(int, int)> dfs = [&](int u, int p) {
            sz[u] = 1;
            bool is_centroid = true;
            for (int v : adj[u]) {
                if (v == p) continue;
                dfs(v, u);
                sz[u] += sz[v];
                if (sz[v] > n / 2) is_centroid = false;
            }
            if (n - sz[u] > n / 2) is_centroid = false;
            if (is_centroid) centroids.push_back(u);
        };
        
        dfs(0, -1);
        return centroids;
    }
};

// Checks if two unrooted trees are isomorphic in O(N)
bool are_isomorphic(TreeIsomorphism& t1, TreeIsomorphism& t2) {
    // If they have different number of nodes, they can't be isomorphic
    if (t1.n != t2.n) return false;
    
    vector<int> c1 = t1.get_centroids();
    vector<int> c2 = t2.get_centroids();
    
    // Hash Tree 1 rooted at its first centroid
    uint64_t hash_t1 = t1.compute_hash(c1[0]);
    
    // Check if it matches Tree 2 rooted at any of its centroids
    for (int c : c2) {
        if (t2.compute_hash(c) == hash_t1) {
            return true;
        }
    }
    return false;
}
