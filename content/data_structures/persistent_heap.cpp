#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

struct PersistentHeap {
    struct Node {
        ll val;
        int l;
        int r;
    };

    vector<Node> tree;

    PersistentHeap(int expected_operations = 100000) {
        tree.reserve(expected_operations * 30); 
        tree.push_back({0, 0, 0}); 
    }

    int new_node(ll val) {
        tree.push_back({val, 0, 0});
        return tree.size() - 1;
    }

    int copy_node(int id) {
        tree.push_back(tree[id]);
        return tree.size() - 1;
    }

    // Merges two heaps and returns the new root ID
    int merge(int a, int b) {
        if (!a || !b) return a ? a : b;
        
        if (tree[a].val > tree[b].val) swap(a, b);
        
        int res = copy_node(a);
        
        if (rand() & 1) {
            tree[res].l = merge(tree[res].l, b);
        } else {
            tree[res].r = merge(tree[res].r, b);
        }
        
        return res;
    }

    int push(int root, ll val) {
        return merge(root, new_node(val));
    }

    int pop(int root) {
        if (!root) return 0;
        return merge(tree[root].l, tree[root].r);
    }

    ll top(int root) {
        return tree[root].val;
    }
    
    bool empty(int root) {
        return root == 0;
    }
};
