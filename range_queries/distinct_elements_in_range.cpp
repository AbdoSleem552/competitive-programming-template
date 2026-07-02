vector<int> build_index(const vector<int>& input) {
    int n = input.size();
    unordered_map<int, int> last;
    vector<int> next(n, n);

    for (int i = n - 1; i >= 0; --i) {
        if (last.find(input[i]) != last.end()) {
            next[i] = last[input[i]];
        }
        last[input[i]] = i;
    }

    return next;
}

vector<int> merge(const vector<int>& left, const vector<int>& right) {
    vector<int> result;
    size_t p = 0, q = 0;

    while (p < left.size() && q < right.size()) {
        if (left[p] < right[q]) {
            result.push_back(left[p++]);
        } else {
            result.push_back(right[q++]);
        }
    }

    while (p < left.size()) {
        result.push_back(left[p++]);
    }

    while (q < right.size()) {
        result.push_back(right[q++]);
    }

    return result;
}

struct SegmentTree {
    vector<int> merged;
    SegmentTree* left = nullptr;
    SegmentTree* right = nullptr;

    SegmentTree(const vector<int>& input, int l, int r) {
        if (r - l == 1) {
            merged = { input[l] };
        } else {
            int mid = (l + r) / 2;
            left = new SegmentTree(input, l, mid);
            right = new SegmentTree(input, mid, r);
            merged = merge(left->merged, right->merged);
        }
    }

    ~SegmentTree() {
        delete left;
        delete right;
    }

    int query(int tree_left, int tree_right, int query_l, int query_r) {
        if (tree_right - tree_left == 1) {
            return merged[0] >= query_r ? 1 : 0;
        }

        int mid = (tree_left + tree_right) / 2;
        if (query_r <= mid) {
            return left->query(tree_left, mid, query_l, query_r);
        } else if (query_l >= mid) {
            return right->query(mid, tree_right, query_l, query_r);
        } else if (query_l <= tree_left && query_r >= tree_right) {
            return merged.size() - (lower_bound(merged.begin(), merged.end(), query_r) - merged.begin());
        } else {
            return left->query(tree_left, mid, query_l, query_r) +
                   right->query(mid, tree_right, query_l, query_r);
        }
    }
};
