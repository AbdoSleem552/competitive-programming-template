vector<ll> dijkstra(int start) {
    vector<ll> dist(n + 1, 1e18);
    priority_queue<pair<ll, int>, deque<pair<ll, int>>, greater<pair<ll, int>>> Q;
    Q.push({0, start});
    dist[start] = 0;

    while (!Q.empty()) {
        pair<ll, int> cur = Q.top();
        Q.pop();

        ll cost = cur.first;
        int node = cur.second;

        if (dist[node] < cost) continue;

        for (auto edge : adj[node]) {
            int nextNode = edge.first;
            ll nextCost = cost + edge.second;

            if (nextCost < dist[nextNode]) {
                dist[nextNode] = nextCost;
                Q.push({nextCost, nextNode});
            }
        }
    }
    return dist;
}
