bool dfs_cycle(int u, vector<vector<int>>& adj, vector<bool>& visited, vector<bool>& recStack) {
    visited[u] = true;
    recStack[u] = true;
 
    for (int v : adj[u]) {
        if (!visited[v]) {
            if (dfs_cycle(v, adj, visited, recStack))
                return true;
        } else if (recStack[v]) {
            return true; // Back edge -> cycle
        }
    }
 
    recStack[u] = false;
    return false;
}
bool has_cycle_directed(int n, vector<vector<int>>& adj) {
    vector<bool> visited(n, false), recStack(n, false);
    for (int i = 0; i < n; ++i) {
        if (!visited[i] && dfs_cycle(i, adj, visited, recStack))
            return true;
    }
    return false;
}
