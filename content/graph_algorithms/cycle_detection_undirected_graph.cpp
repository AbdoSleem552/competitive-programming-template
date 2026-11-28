// O(N+M)
bool dfs_cycle(int u, int parent, vector<vector<int>>& adj, vector<bool>& visited) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            if (dfs_cycle(v, u, adj, visited))
                return true;
        } else if (v != parent) {
            return true; // Found a back edge (cycle)
        }
    }
    return false;
}
bool has_cycle_undirected(int n, vector<vector<int>>& adj) {
    vector<bool> visited(n, false);
    for (int i = 0; i < n; ++i) {
        if (!visited[i] && dfs_cycle(i, -1, adj, visited))
            return true;
    }
    return false;
}
