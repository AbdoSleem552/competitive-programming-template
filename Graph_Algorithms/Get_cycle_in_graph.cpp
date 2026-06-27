const int N = 2e5 + 1;
vector<int> adj[N], cycle;
int vis[N], parent[N];

void dfs_cycle(int node, int par) {
    if (vis[node] == 2) return;

    if (vis[node] == 1) {
        cycle.push_back(node);
        int cur = par;
        while (cur != node) {
            cycle.push_back(cur);
            cur = parent[cur];
        }
        return;
    }

    vis[node] = 1;
    parent[node] = par;
    for (auto next : adj[node]) {
        if (par != next)
            dfs_cycle(next, node);
    }

    vis[node] = 2;
    return;
}
