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

    // Returns how many numbers in the Trie satisfy (num ^ val) > M
    int countGreaterXOR(int val, int M) {
        Node* node = root;
        int ans = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            if (!node) break;
            
            int b_val = (val >> bit) & 1;
            int b_M = (M >> bit) & 1;

            if (b_M == 0) {
                if (node->child[1 - b_val]) {
                    ans += node->child[1 - b_val]->count;
                }
                node = node->child[b_val];
            } else {
                node = node->child[1 - b_val];
            }
        }
        return ans;
    }

    // Find the k-th smallest element in the Trie (1-indexed)
    ll kthSmallest(int k) {
        Node* node = root;
        ll res = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            if (!node) break;
            int left_count = node->child[0] ? node->child[0]->count : 0;
            
            if (k <= left_count) {
                node = node->child[0];
            } else {
                k -= left_count;
                res |= (1LL << bit);
                node = node->child[1];
            }
        }
        return res;
    }

    // Find the k-th smallest XOR result with val (1-indexed)
    ll kthSmallestXOR(ll val, int k) {
        Node* node = root;
        ll res = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            if (!node) break;
            int b_val = (val >> bit) & 1;
            
            // Preferred path is to make XOR bit 0 (which means traversing b_val)
            int pref_count = node->child[b_val] ? node->child[b_val]->count : 0;
            
            if (k <= pref_count) {
                node = node->child[b_val];
            } else {
                k -= pref_count;
                res |= (1LL << bit);
                node = node->child[1 - b_val];
            }
        }
        return res;
    }

    // Count numbers in the Trie that are <= val
    ll countLessOrEqual(ll val) {
        Node* node = root;
        ll ans = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            if (!node) break;
            int b = (val >> bit) & 1;
            
            if (b == 1) {
                if (node->child[0]) ans += node->child[0]->count;
                node = node->child[1];
            } else {
                node = node->child[0];
            }
        }
        if (node) ans += node->count; // Add elements exactly equal to val
        return ans;
    }

    // Count how many numbers are in the range [L, R]
    ll countInRange(ll L, ll R) {
        return countLessOrEqual(R) - countLessOrEqual(L - 1);
    }
};
