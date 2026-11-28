struct RootedTreeIsomorphism {
    int n;
    vector<vector<int>> adj;

    RootedTreeIsomorphism(int _n) : n(_n), adj(_n) {}

    // Assuming directed edges from parent to child aren't explicitly given.
    // If your input is strictly parent-to-child directed, you only need adj[u].push_back(v).
    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // A non-linear shift to prevent collisions 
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
};

// Checks if two rooted trees are isomorphic in O(N)
bool are_isomorphic_rooted(RootedTreeIsomorphism& t1, int root1, RootedTreeIsomorphism& t2, int root2) {
    // If they have a different number of nodes, they can't be isomorphic
    if (t1.n != t2.n) return false;
    
    // Simply hash both trees from their respective roots and compare
    return t1.compute_hash(root1) == t2.compute_hash(root2);
}
