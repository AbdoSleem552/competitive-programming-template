struct Edge {
    char type;
    int u, v;
};

struct Result {
    int comps;
};

/**
 * USAGE REQUIREMENTS:
 * The injected Data Structure (DS) must implement the following interface:
 * 
 *   void init(n)
 *   void add(Edge)          // Applies an operation/edge to the current state
 *   int snapshot()          // Returns the current state identifier (size/ID)
 *   void rollback(int snap) // Restores the structure to the given snapshot ID
 *   Result result()         // Returns the computed answer at the current state
 */

/* Example
struct DSU_Rollback {
    void init(int n)
    void add(Edge e) 
    int snapshot() { return history.size(); }
    void rollback(int until) 
    Result result() 
};
*/

template <typename DS>
struct DynamicConnectivity {
    int q_max;
    vector<vector<Edge>> tree;
    vector<Result>ans;
    DS ds; // The generic data structure

    void init(int n, int q) {
        q_max = q;
        ds.init(n);
        tree.assign(4 * (q + 1), vector<Edge>());
        ans.resize(q);
    }

    void add_edge(int p, int s, int e, int l, int r, Edge qu) {
        if (s > r || l > e) return;
        if (s >= l && e <= r) {
            tree[p].push_back(qu);
            return;
        }
        int mid = (s + e) / 2;
        add_edge(2 * p, s, mid, l, r, qu);
        add_edge(2 * p + 1, mid + 1, e, l, r, qu);
    }

    void add_query(int l, int r, Edge qu) {
        if (l > r) return;
        add_edge(1, 0, q_max, l, r, qu);
    }

    
    void build(int p, int s, int e) {
        int snap = ds.snapshot();
        for (auto &edge : tree[p]) ds.add(edge);

        if (s == e) {
            ans[s] = ds.result();
        } else {
            int mid = (s + e) / 2;
            build(2 * p, s, mid);
            build(2 * p + 1, mid + 1, e);
        }
        
        ds.rollback(snap);
    }

    void process_all() {
        if (q_max) build(1, 0, q_max);
    }
};
