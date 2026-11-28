const int N = 5e5 + 1;
vector<int> adj[N];
int in[N], low[N], n, timer = 0, c = 0;
bool inStack[N];
stack<int> st;
map<int, int> comp;

void dfs(int node) {
    low[node] = in[node] = ++timer;
    inStack[node] = true;
    st.push(node);

    for (auto next : adj[node]) {
        if (in[next] == 0) {
            dfs(next);
            low[node] = min(low[node], low[next]);
        } else if (inStack[next])
            low[node] = min(low[node], in[next]);
    }

    if (low[node] == in[node]) {
        ++c;
        while (true) {
            int cur = st.top();
            st.pop();
            inStack[cur] = false;
            comp[cur] = c;
            if (cur == node) break;
        }
    }
}

void tarjan() {
    for (int node = 1; node <= n; node++)
        if (in[node] == 0) dfs(node);
}
