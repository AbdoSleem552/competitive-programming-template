const int A = 26;        // alphabet size
const int N = 1e5 + 5;   // max total length of all patterns
int trie[N][A], link[N], out[N], term[N];
int node_cnt = 1;
void add(const string &s, int id) {
    int u = 0;
    for (char ch : s) {
        int c = ch - 'a';
        if (!trie[u][c]) trie[u][c] = node_cnt++;
        u = trie[u][c];
    }
    term[u] = id; // mark end with pattern ID (1-based)
}
void build() {
    queue<int> q;
    for (int c = 0; c < A; ++c) {
        if (trie[0][c]) q.push(trie[0][c]);
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int c = 0; c < A; ++c) {
            int v = trie[u][c];
            if (!v) continue;
            int f = link[u];
            while (f && !trie[f][c]) f = link[f];
            link[v] = trie[f][c];
            if (term[link[v]]) out[v] = link[v];
            else out[v] = out[link[v]];
            q.push(v);
        }
    }
}
vector<vector<int>> find_matches (const string &text, const vector<int> &pattern_lengths) {
    vector<vector<int>> res(pattern_lengths.size(), vector<int>());
    int u = 0;
    for (int i = 0; i < (int)text.size(); ++i) {
        int c = text[i] - 'a';
        while (u && !trie[u][c]) u = link[u];
        u = trie[u][c];
        int v = u;
        while (v) {
            if (term[v]) {
                int pattern_id = term[v]; // pattern index
                int len = pattern_lengths[pattern_id];
                res[pattern_id].emplace_back(i - len + 1); // starting position of match
            }
            v = out[v];
        }
    }
    return res;
}
