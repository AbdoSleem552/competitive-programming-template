const int N = 2e5 + 1;
const int LOG = 30;
vector<int> tree[N];
int in[N], out[N], timer = 0;
int up[N][LOG], depth[N];

//Initialize by calling dfs(root, root) where root's parent is itself
void dfs(int node, int parent) {
    depth[node] = 1 + depth[parent];
    up[node][0] = parent;
    in[node] = ++timer;

    for (int log = 1; log < LOG; log++)
        up[node][log] = up[up[node][log - 1]][log - 1];
    for (auto& child : tree[node])
        if (child != parent) dfs(child, node);
    out[node] = ++timer;
}

bool ancestor(int u, int v) {
    return in[u] <= in[v] && out[u] >= out[v];
}

int lca(int u, int v) {
    if (ancestor(u, v)) return u;
    if (ancestor(v, u)) return v;
    for (int log = LOG - 1; log >= 0; log--)
        if (!ancestor(up[u][log], v)) u = up[u][log];
    return up[u][0];
}

int dist(int u, int v) {
    return depth[u] + depth[v] - 2 * depth[lca(u, v)];
} 

int kth(int node, int k) {
    for (int bit = LOG - 1; bit >= 0; bit--)
        if (k & (1 << bit))
            node = up[node][bit];
    return node;
}
