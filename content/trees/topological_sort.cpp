const int N = 2e5 + 1;
vector<int> adj[N];
int degree[N], n;

bool topSort() {
    queue<int> Q;
    for (int node = 1; node <= n; node++)
        if (degree[node] == 0)
            Q.push(node);

    int vis = 0;
    while (!Q.empty()) {
        int node = Q.front();
        Q.pop();
        ++vis;

        for (auto next : adj[node])
            if (--degree[next] == 0)
                Q.push(next);
    }

    bool cycle = (vis < n);
    return cycle;
}
