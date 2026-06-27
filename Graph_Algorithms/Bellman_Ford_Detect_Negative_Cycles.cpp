// O(V.E)
vector<ll> bellman(int n, int src, vector<tuple<int,int,int>>& edges) {
    vector<ll> dist(n, 1e18);
    dist[src] = 0;
    for (int i = 0; i < n - 1; ++i)
        for (auto [u, v, w] : edges)
            if (dist[u] + w < dist[v])
                dist[v] = dist[u] + w;
 
    // Negative cycle check
    for (auto [u, v, w] : edges)
        if (dist[u] + w < dist[v])
            throw runtime_error("Negative Cycle");
 
    return dist;
}
