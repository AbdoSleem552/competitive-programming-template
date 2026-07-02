const int N = 1e5 + 5;

struct Node {
    int val;
    Node *left, *right;

    Node(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

class PersistentSegmentTree {
   private:
    int n;
    vector<Node*> versions;

    Node* build(int l, int r, const vector<int>& arr) {
        Node* node = new Node();
        if (l == r) {
            node->val = arr[l];
            return node;
        }
        int m = (l + r) / 2;
        node->left = build(l, m, arr);
        node->right = build(m + 1, r, arr);
        node->val = node->left->val + node->right->val;
        return node;
    }

    Node* update(Node* prev, int l, int r, int idx, int val) {
        Node* node = new Node();
        if (l == r) {
            node->val = val;
            return node;
        }
        int m = (l + r) / 2;
        if (idx <= m) {
            node->left = update(prev->left, l, m, idx, val);
            node->right = prev->right;
        } else {
            node->left = prev->left;
            node->right = update(prev->right, m + 1, r, idx, val);
        }
        node->val = node->left->val + node->right->val;
        return node;
    }

    int query(Node* node, int l, int r, int ql, int qr) {
        if (qr < l || ql > r) return 0;
        if (ql <= l && r <= qr) return node->val;
        int m = (l + r) / 2;
        return query(node->left, l, m, ql, qr) +
               query(node->right, m + 1, r, ql, qr);
    }

   public:
    PersistentSegmentTree(const vector<int>& arr) {
        n = arr.size() - 1;  // assuming 1-based indexing
        versions.push_back(build(1, n, arr));
    }

    void updateVersion(int versionIndex, int pos, int newVal) {
        Node* newRoot = update(versions[versionIndex], 1, n, pos, newVal);
        versions.push_back(newRoot);
    }

    int queryVersion(int versionIndex, int l, int r) {
        return query(versions[versionIndex], 1, n, l, r);
    }

    int versionCount() const {
        return versions.size();
    }
};

int main() {
    vector<int> arr = {0, 1, 2, 3, 4, 5};  // 1-based indexing

    PersistentSegmentTree pst(arr);

    // Version 0: original
    cout << "v0 sum[2,4] = " << pst.queryVersion(0, 2, 4) << "\n";  // 2+3+4 = 9

    // Create version 1 with arr[3] = 10
    pst.updateVersion(0, 3, 10);
    cout << "v1 sum[2,4] = " << pst.queryVersion(1, 2, 4) << "\n";  // 2+10+4 = 16

    // Version 0 remains unchanged
    cout << "v0 sum[2,4] = " << pst.queryVersion(0, 2, 4) << "\n";  // still 9
}
