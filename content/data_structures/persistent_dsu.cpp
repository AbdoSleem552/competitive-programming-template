const int MAX_NODES = 5e5 + 5; // Roughly N + Q * log(N) * 2

struct Node {
    int l, r;       // Left and right child in the segment tree
    int p, rank;    // DSU parent and rank
};

struct PersistentDSU {
    int N;
    vector<Node>tree;
    int node_cnt = 0;
    
    // Stores the segment tree root index for each version
    vector<int> versions; 

    PersistentDSU(int n) : N(n) {
        tree.resize(MAX_NODES);
        versions.push_back(build(1, N)); // Version 0
    }

    int new_node(int l, int r, int p, int rank) {
        tree[++node_cnt] = {l, r, p, rank};
        return node_cnt;
    }

    int copy_node(int id) {
        tree[++node_cnt] = tree[id];
        return node_cnt;
    }

    // Initialize the segment tree where every node is its own parent
    int build(int l, int r) {
        if (l == r) {
            return new_node(0, 0, l, 0); // parent = l, rank = 0
        }
        int mid = l + (r - l) / 2;
        int left_child = build(l, mid);
        int right_child = build(mid + 1, r);
        return new_node(left_child, right_child, 0, 0);
    }

    // Update the parent and rank of a specific DSU node in the segment tree
    int update(int root, int l, int r, int target, int new_p, int new_rank) {
        int res = copy_node(root);
        if (l == r) {
            tree[res].p = new_p;
            tree[res].rank = new_rank;
            return res;
        }
        int mid = l + (r - l) / 2;
        if (target <= mid) {
            tree[res].l = update(tree[root].l, l, mid, target, new_p, new_rank);
        } else {
            tree[res].r = update(tree[root].r, mid + 1, r, target, new_p, new_rank);
        }
        return res;
    }

    // Fetch the {parent, rank} of a specific DSU node from the segment tree
    pair<int, int> query(int root, int l, int r, int target) {
        if (l == r) {
            return {tree[root].p, tree[root].rank};
        }
        int mid = l + (r - l) / 2;
        if (target <= mid) {
            return query(tree[root].l, l, mid, target);
        } else {
            return query(tree[root].r, mid + 1, r, target);
        }
    }

    // DSU Find: O(log^2 N) because of segment tree queries. NO PATH COMPRESSION.
    int find_set(int version_root, int u) {
        while (true) {
            pair<int, int> info = query(version_root, 1, N, u);
            if (info.first == u) return u;
            u = info.first;
        }
    }

    // DSU Union: Returns the root of the NEW segment tree version
    int union_sets(int version_root, int u, int v) {
        int root_u = find_set(version_root, u);
        int root_v = find_set(version_root, v);

        // Already in the same set, return the same version
        if (root_u == root_v) return version_root;

        pair<int, int> info_u = query(version_root, 1, N, root_u);
        pair<int, int> info_v = query(version_root, 1, N, root_v);

        // Union by rank
        if (info_u.second < info_v.second) {
            swap(root_u, root_v);
            swap(info_u, info_v);
        }

        // Attach root_v to root_u
        int new_version = update(version_root, 1, N, root_v, root_u, info_v.second);

        // If ranks were equal, increase the rank of root_u
        if (info_u.second == info_v.second) {
            new_version = update(new_version, 1, N, root_u, root_u, info_u.second + 1);
        }

        return new_version;
    }

    // Helper to perform a union and save the new version
    void do_union(int u, int v) {
        int latest_version = versions.back();
        versions.push_back(union_sets(latest_version, u, v));
    }
    
    // Helper to check connectivity in a specific historical version
    bool is_connected(int version_id, int u, int v) {
        int root = versions[version_id];
        return find_set(root, u) == find_set(root, v);
    }
};
