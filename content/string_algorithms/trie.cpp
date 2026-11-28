struct Trie {
    struct Node {
        int child[26]{}; // 0 means null (safe because nothing ever points back to root 0)
        bool end = false;
    };

    vector<Node> t;

    Trie(int max_nodes = 1) {
        t.reserve(max_nodes);
        t.emplace_back(); // root at index 0
    }

    void add(const string& s) {
        int cur = 0;
        for (char c : s) {
            int idx = c - 'a';
            if (!t[cur].child[idx]) {
                t[cur].child[idx] = t.size();
                t.emplace_back();
            }
            cur = t[cur].child[idx];
        }
        t[cur].end = true;
    }

    bool find(const string& s) const {
        int cur = 0;
        for (char c : s) {
            int idx = c - 'a';
            if (!t[cur].child[idx]) return false;
            cur = t[cur].child[idx];
        }
        return t[cur].end;
    }
};