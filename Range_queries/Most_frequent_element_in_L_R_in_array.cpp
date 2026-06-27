const int MAXN = 1e5 + 5;
int a[MAXN], compressed[MAXN], n, q;
vector<int> vals;

map<int, int> val_to_idx;
map<int, int> idx_to_val;

struct Node {
    Node *left, *right;
    int freq, val;
    Node(int f = 0, int v = 0) : left(nullptr), right(nullptr), freq(f), val(v) {}
};

Node* update(Node* prev, int l, int r, int pos) {
    if (pos < l || pos > r) return prev;
    Node* cur = new Node();
    if (l == r) {
        cur->freq = (prev ? prev->freq : 0) + 1;
        cur->val = l;
        return cur;
    }
    int mid = (l + r) / 2;
    cur->left = update(prev ? prev->left : nullptr, l, mid, pos);
    cur->right = update(prev ? prev->right : nullptr, mid + 1, r, pos);
    if (cur->left && cur->right) {
        if (cur->left->freq >=Comptitive cur->right->freq) {
            cur->freq = cur->left->freq;
            cur->val = cur->left->val;
        } else {
            cur->freq = cur->right->freq;
            cur->val = cur->right->val;
        }
    } else {
        cur->freq = cur->left ? cur->left->freq : cur->right->freq;
        cur->val = cur->left ? cur->left->val : cur->right->val;
    }
    return cur;
}

pair<int, int> query(Node* rNode, Node* lNode, int l, int r) {
    if (l == r) {
        int freq = (rNode ? rNode->freq : 0) - (lNode ? lNode->freq : 0);
        return {freq, l};
    }
    int mid = (l + r) / 2;

    int leftR = rNode && rNode->left ? rNode->left->freq : 0;
    int leftL = lNode && lNode->left ? lNode->left->freq : 0;
    
    int rightR = rNode && rNode->right ? rNode->right->freq : 0;
    int rightL = lNode && lNode->right ? lNode->right->freq : 0;

    if (leftR - leftL >= rightR - rightL)
        return query(rNode ? rNode->left : nullptr, lNode ? lNode->left : nullptr, l, mid);
    else
        return query(rNode ? rNode->right : nullptr, lNode ? lNode->right : nullptr, mid+1, r);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    
    cin >> n >> q;
    
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        vals.push_back(a[i]);
    }

    // Coordinate compression
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    for (int i = 0; i < vals.size(); ++i) {
        val_to_idx[vals[i]] = i + 1;
        idx_to_val[i + 1] = vals[i];
    }

    int maxVal = vals.size(); // compressed domain size
    vector<Node*> roots(n + 1);
    roots[0] = new Node();

    for (int i = 1; i <= n; i++) {
        compressed[i] = val_to_idx[a[i]];
        roots[i] = update(roots[i - 1], 1, maxVal, compressed[i]);
    }

    while (q--) {
        int l, r; cin >> l >> r;
        auto [freq, comp_val] = query(roots[r], roots[l - 1], 1, maxVal);
        cout << idx_to_val[comp_val] << " appears " << freq << " times\n";
    }

    return 0;
}
