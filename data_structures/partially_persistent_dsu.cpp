struct DSU {
    vector<int> parent, versions, sz;
    vector<vector<pair<int, int>>> sz_history;
    int n, cur;

    DSU(int n) : n(n), cur(0) {
        parent.resize(n);
        versions.resize(n, 2e9);
        sz.resize(n, 1);
        sz_history.resize(n, {{0, 1}});
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int a, int ver) const {
        while (parent[a] != a && versions[a] <= ver) {
            a = parent[a];
        }
        return a;
    }

    bool join(int a, int b) {
        a = find(a, cur);
        b = find(b, cur);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        
        parent[b] = a;
        versions[b] = ++cur;
        sz[a] += sz[b];
        sz_history[a].push_back({cur, sz[a]});
        return true;
    }

    int size(int u, int ver) const {
        int root = find(u, ver);
        auto it = upper_bound(
            sz_history[root].begin(),
            sz_history[root].end(),
            make_pair(ver, INT_MAX)
        );
        return prev(it)->second;
    }

    int version() const {
        return cur;
    }
};
