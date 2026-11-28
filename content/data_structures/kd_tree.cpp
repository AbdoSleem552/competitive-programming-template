#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

template <size_t K>
struct Point {
    array<ll, K> coords;
    int id;
};

template <size_t K, typename Metric>
struct KDTree {
    struct KDNode {
        Point<K> pt;
        int left, right;
    };

    vector<KDNode> tree;
    int root;
    ll best_dist;
    Point<K> best_pt;

    int build(int l, int r, int depth, vector<Point<K>>& pts) {
        if (l > r) return -1;
        
        int mid = l + (r - l) / 2;
        int axis = depth % K; // GENERALIZED: Cycle through all K dimensions
        
        // Use a lambda to dynamically compare the correct axis
        nth_element(pts.begin() + l, pts.begin() + mid, pts.begin() + r + 1,
            [axis](const Point<K>& a, const Point<K>& b) {
                return a.coords[axis] < b.coords[axis];
            }
        );
        
        int node_idx = tree.size();
        tree.push_back({pts[mid], -1, -1});
        
        tree[node_idx].left = build(l, mid - 1, depth + 1, pts);
        tree[node_idx].right = build(mid + 1, r, depth + 1, pts);
        
        return node_idx;
    }

    KDTree(vector<Point<K>>& pts) {
        if (pts.empty()) {
            root = -1;
            return;
        }
        tree.reserve(pts.size());
        root = build(0, pts.size() - 1, 0, pts);
    }

    void search(int node, int depth, const Point<K>& target) {
        if (node == -1) return;

        Point<K> curr = tree[node].pt;
        ll d = Metric::dist(curr, target);

        if (d > 0 && d < best_dist) {
            best_dist = d;
            best_pt = curr;
        }

        int axis = depth % K;
        ll axis_diff = target.coords[axis] - curr.coords[axis];
        bool go_left = target.coords[axis] < curr.coords[axis];

        int first = go_left ? tree[node].left : tree[node].right;
        int second = go_left ? tree[node].right : tree[node].left;

        search(first, depth + 1, target);

        // PRUNING
        if (Metric::plane_dist(axis_diff) < best_dist) {
            search(second, depth + 1, target);
        }
    }

    Point<K> get_nearest(const Point<K>& target) {
        best_dist = 4e18; // INF
        search(root, 0, target);
        return best_pt;
    }
};
