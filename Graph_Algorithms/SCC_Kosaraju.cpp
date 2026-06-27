const int N = 2e5 + 1;
vector<int> adj[N], radj[N], adj2[N], order, vis;
int id[N], sum[N], n, m, comp = 0;

void dfs1(int node) {
    vis[node] = 1;
    for (auto& next : adj[node])
        if (!vis[next]) dfs1(next);
    order.push_back(node);
}

void dfs2(int node) {
    vis[node] = 1;
    id[node] = comp;
    for (auto& next : radj[node])
        if (!vis[next]) dfs2(next);
}

void kosaraju() {
    vis.assign(n + 1, 0);
    order.clear();

    for (int node = 1; node <= n; node++)
        if (!vis[node]) dfs1(node);

    vis.assign(n + 1, 0);
    reverse(all(order));
    for (auto& node : order) {
        if (vis[node]) continue;
        ++comp;
        dfs2(node);
    }

    for (int node = 1; node <= n; node++) {
        sum[id[node]]++;
        for (auto& next : adj[node])
            if (id[node] != id[next])
                adj2[id[node]].push_back(id[next]);
    }

    for (int i = 1; i <= comp; i++) {
        sort(all(adj2[i]));
        adj2[i].erase(unique(all(adj2[i])), adj2[i].end());
    }
}
