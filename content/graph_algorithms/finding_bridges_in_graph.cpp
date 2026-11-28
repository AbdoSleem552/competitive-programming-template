const int N = 2e5 + 1;
vector<int> adj[N];
set<pair<int, int>> bridges;
vector<pair<int, int>> edges;
int in[N], low[N], timer = 0, n, m;

void dfs(int node, int parent) {
    in[node] = low[node] = ++timer;

    for (auto next : adj[node]) {
        if (next == parent) continue;
        if (in[next] == 0) {
            dfs(next, node);
            low[node] = min(low[node], low[next]);
        } else
            low[node] = min(low[node], in[next]);
    }

    if (in[node] == low[node] && parent)
        bridges.insert({parent, node});
}

void getBridges() {
    for (int i = 1; i <= n; i++)
        if (in[i] == 0)
            dfs(i, 0);
}
