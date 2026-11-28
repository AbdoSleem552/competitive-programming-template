struct NodeVal {
    int len;
    int start;
    int end;
    NodeVal() : len(0), start(-1), end(-1) {}
    NodeVal(int l, int s, int e) : len(l), start(s), end(e) {}
};

class SegmentTree {
private:
    vector<NodeVal> tree;
    int n;

    NodeVal combine(NodeVal a, NodeVal b) {
        if (a.len >= b.len) {
            return a;
        }
        return b;
    }

    void update(int idx, NodeVal val, int node, int l, int r) {
        if (l == r) {
            if (val.len > tree[node].len) {
                tree[node] = val;
            }
            return;
        }
        int mid = (l + r) / 2;
        if (idx <= mid) {
            update(idx, val, 2*node+1, l, mid);
        } else {
            update(idx, val, 2*node+2, mid+1, r);
        }
        tree[node] = combine(tree[2*node+1], tree[2*node+2]);
    }

    NodeVal query(int ql, int qr, int node, int l, int r) {
        if (ql > r || qr < l) return NodeVal(0, -1, -1);
        if (ql <= l && r <= qr) {
            return tree[node];
        }
        int mid = (l + r) / 2;
        NodeVal left_val = query(ql, qr, 2*node+1, l, mid);
        NodeVal right_val = query(ql, qr, 2*node+2, mid+1, r);
        return combine(left_val, right_val);
    }

public:
    SegmentTree(int size) {
        n = size;
        tree.assign(4 * n, NodeVal(0, -1, -1));
    }

    void update(int idx, NodeVal val) {
        if (idx < 0 || idx >= n) return;
        update(idx, val, 0, 0, n-1);
    }

    NodeVal query(int ql, int qr) {
        if (ql > qr) return NodeVal(0, -1, -1);
        return query(ql, qr, 0, 0, n-1);
    }
};

int main() {
    string s;
    cin >> s;
    int n = s.size();
    vector<int> d1(n, 0), d2(n, 0);

    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) {
            k++;
        }
        d1[i] = k;
        if (i + k - 1 > r) {
            l = i - k + 1;
            r = i + k - 1;
        }
    }

    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) {
            k++;
        }
        d2[i] = k;
        if (i + k - 1 > r) {
            l = i - k;
            r = i + k - 1;
        }
    }

    vector<tuple<int, int, int>> segs;
    for (int i = 0; i < n; i++) {
        if (d1[i] >= 1) {
            int l1 = i - d1[i] + 1;
            int r1 = i + d1[i] - 1;
            int len1 = 2 * d1[i] - 1;
            segs.push_back({r1, l1, len1});
        }
        if (d2[i] >= 1) {
            int l2 = i - d2[i];
            int r2 = i + d2[i] - 1;
            int len2 = 2 * d2[i];
            segs.push_back({r2, l2, len2});
        }
    }

    sort(segs.begin(), segs.end());

    int q;
    cin >> q;
    vector<tuple<int, int, int>> queries;
    for (int i = 0; i < q; i++) {
        int L, R;
        cin >> L >> R;
        L--; R--;
        queries.push_back({R, L, i});
    }
    sort(queries.begin(), queries.end());

    vector<pair<int, int>> ans_segment(q);
    SegmentTree seg_tree(n);

    int j = 0;
    int q_ptr = 0;
    for (int R = 0; R < n; R++) {
        while (j < segs.size() && get<0>(segs[j]) <= R) {
            int r_end = get<0>(segs[j]);
            int l_start = get<1>(segs[j]);
            int len_val = get<2>(segs[j]);
            NodeVal node_val(len_val, l_start, r_end);
            seg_tree.update(l_start, node_val);
            j++;
        }
        while (q_ptr < queries.size() && get<0>(queries[q_ptr]) == R) {
            int Lq = get<1>(queries[q_ptr]);
            int idx = get<2>(querieComptitives[q_ptr]);
            NodeVal res = seg_tree.query(Lq, R);
            ans_segment[idx] = {res.start, res.end};
            q_ptr++;
        }
    }

    for (int i = 0; i < q; i++) {
        cout << ans_segment[i].first+1 << " " << ans_segment[i].second+1 << '\n';
    }

    return 0;
}
