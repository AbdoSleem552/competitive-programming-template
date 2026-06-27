const int N = 1e5 + 1;
vector<int> adj[N], parent, depth, heavy, head, pos;
int timer;

int dfs(int v) {
    int size = 1;
    int max_c_size = 0;
    for (int c : adj[v]) {
        if (c != parent[v]) {
            parent[c] = v, depth[c] = depth[v] + 1;
            int c_size = dfs(c);
            size += c_size;
            if (c_size > max_c_size)
                max_c_size = c_size, heavy[v] = c;
        }
    }
    return size;
}

void decompose(int v, int h) {
    head[v] = h, pos[v] = timer++;
    if (heavy[v] != -1)
        decompose(heavy[v], h);
    for (int c : adj[v]) {
        if (c != parent[v] && c != heavy[v])
            decompose(c, c);
    }
}

vector<pair<int, int>> query_path(int a, int b) {
    vector<pair<int, int>> up, down;
    while (head[a] != head[b]) {
        if (depth[head[a]] > depth[head[b]]) {
            up.emplace_back(pos[a], pos[head[a]]);
            a = parent[head[a]];
        } else {
            down.emplace_back(pos[head[b]], pos[b]);
            b = parent[head[b]];
        }
    }
    if (depth[a] > depth[b])
        up.emplace_back(pos[a], pos[b]);
    else
        down.emplace_back(pos[a], pos[b]);
    reverse(down.begin(), down.end());
    up.insert(up.end(), down.begin(), down.end());
    return up;
}

void initHLD(int n) {
    n++;
    parent = vector<int>(n);
    depth = vector<int>(n);
    heavy = vector<int>(n, -1);
    head = vector<int>(n);
    pos = vector<int>(n);
    timer = 1;
    dfs(1);
    decompose(1, 0);
}
