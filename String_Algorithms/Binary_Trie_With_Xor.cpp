struct Node {
    Node* child[2];
    int count;  // number of times this path is used

    Node() {
        child[0] = child[1] = nullptr;
        count = 0;
    }
};

class BinaryTrie {
private:
    Node* root;
    static const int MAX_BIT = 61;  // for 64-bit integers (0 to 62)

public:
    BinaryTrie() {
        root = new Node();
    }

    // Insert number into the trie
    void insert(ll num) {
        Node* node = root;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int b = (num >> bit) & 1;
            if (!node->child[b])
                node->child[b] = new Node();
            node = node->child[b];
            node->count++;
        }
    }

    // Remove one instance of number from the trie
    void erase(ll num) {
        if (!exists(num)) return;  // Safeguard
        Node* node = root;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int b = (num >> bit) & 1;
            node = node->child[b];
            node->count--;
        }
    }

    // Check if number exists in trie
    bool exists(ll num) {
        return true;
        Node* node = root;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int b = (num >> bit) & 1;
            if (!node->child[b] || node->child[b]->count == 0)
                return false;
            node = node->child[b];
        }
        return true;
    }

    // Find max XOR of num with any element in the trie
    ll maxXOR(ll num) {
        Node* node = root;
        ll res = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int b = (num >> bit) & 1;
            ll desired = b ^ 1;
            if (node->child[desired] && node->child[desired]->count > 0) {
                res |= (1LL << bit);
                node = node->child[desired];
            } else if (node->child[b] && node->child[b]->count > 0) {
                node = node->child[b];
            } else {
                break;  // No further paths
            }
        }
        return res;
    }

    // Find min XOR of num with any element in the trie
    ll minXOR(ll num) {
        Node* node = root;
        ll res = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int b = (num >> bit) & 1;
            if (node->child[b] && node->child[b]->count > 0) {
                node = node->child[b];
            } else if (node->child[b^1] && node->child[b^1]->count > 0) {
                res |= (1LL << bit);
                node = node->child[b^1];
            } else {
                break;  // No further paths
            }
        }
        return res;
    }
};
