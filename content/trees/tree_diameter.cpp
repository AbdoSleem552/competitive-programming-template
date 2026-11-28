const int N = 2e5 + 1;
vector<int> tree[N];
int down[N][2], diameter;

void dfs(int node, int parent) {
    for (auto next : tree[node]) {
        if (next == parent) continue;

        dfs(next, node);
        int h = 1 + down[next][0];

        if (h >= down[node][0]) {
            swap(down[node][0], down[node][1]);
            down[node][0] = h;
        } else
            down[node][1] = max(down[node][1], h);
    }
    diameter = max(diameter, down[node][0] + down[node][1]);
}
