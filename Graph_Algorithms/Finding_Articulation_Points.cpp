const int N = 1e5 + 5;
vector<int> g[N];
bool vis[N];
int tin[N], low[N], timer;
set<int> articulation_points;
 
void dfs(int u, int parent = -1) {
    vis[u] = true;
    tin[u] = low[u] = timer++;
    int children = 0;
 
    for (int v : g[u]) {
        if (v == parent) continue;
        if (vis[v]) {
            low[u] = min(low[u], tin[v]);  // back edge
        } else {
            dfs(v, u);
            low[u] = min(low[u], low[v]);
            if (low[v] >= tin[u] && parent != -1)
                articulation_points.insert(u);
            children++;
        }
    }
 
    if (parent == -1 && children > 1)
        articulation_points.insert(u);
}
 
void find_articulation_points(int n) {
    timer = 0;
    articulation_points.clear();
    fill(vis, vis + n + 1, false);
    for (int i = 1; i <= n; i++) {
        if (!vis[i])
            dfs(i);
    }
}
