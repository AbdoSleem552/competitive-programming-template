struct BinaryTrie {
    static constexpr int MAX_BIT = 61; // 61 for 64-bit integers, 30 for 32-bit

    struct Node {
        int child[2]{}; // 0 means null (root is 0, and t[0].count stays 0)
        int count = 0;
    };

    vector<Node> t;

    BinaryTrie(int max_nodes = 1) {
        t.reserve(max_nodes);
        t.emplace_back(); // root at index 0
    }

    // Insert number into the trie
    void insert(ll num) {
        int cur = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int b = (num >> bit) & 1;
            if (!t[cur].child[b]) {
                t[cur].child[b] = t.size();
                t.emplace_back();
            }
            cur = t[cur].child[b];
            t[cur].count++;
        }
    }

    // Check if number exists in trie
    bool exists(ll num) const {
        int cur = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int b = (num >> bit) & 1;
            cur = t[cur].child[b];
            if (!t[cur].count) return false;
        }
        return true;
    }

    // Remove one instance of number from the trie
    void erase(ll num) {
        if (!exists(num)) return;
        int cur = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int b = (num >> bit) & 1;
            cur = t[cur].child[b];
            t[cur].count--;
        }
    }

    // Find max XOR of num with any element in the trie
    ll maxXOR(ll num) const {
        int cur = 0;
        ll res = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int b = (num >> bit) & 1;
            int desired = b ^ 1;
            if (t[t[cur].child[desired]].count > 0) {
                res |= (1LL << bit);
                cur = t[cur].child[desired];
            } else if (t[t[cur].child[b]].count > 0) {
                cur = t[cur].child[b];
            } else {
                break;
            }
        }
        return res;
    }

    // Find min XOR of num with any element in the trie
    ll minXOR(ll num) const {
        int cur = 0;
        ll res = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int b = (num >> bit) & 1;
            if (t[t[cur].child[b]].count > 0) {
                cur = t[cur].child[b];
            } else if (t[t[cur].child[b ^ 1]].count > 0) {
                res |= (1LL << bit);
                cur = t[cur].child[b ^ 1];
            } else {
                break;
            }
        }
        return res;
    }

    // Returns how many numbers in the Trie satisfy (num ^ val) > M
    ll countGreaterXOR(ll val, ll M) const {
        int cur = 0;
        ll ans = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int b_val = (val >> bit) & 1;
            int b_M = (M >> bit) & 1;
            if (b_M == 0) {
                ans += t[t[cur].child[b_val ^ 1]].count;
                cur = t[cur].child[b_val];
            } else {
                cur = t[cur].child[b_val ^ 1];
            }
            if (!cur) break;
        }
        return ans;
    }

    // Find the k-th smallest element in the Trie (1-indexed)
    ll kthSmallest(ll k) const {
        int cur = 0;
        ll res = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int left_count = t[t[cur].child[0]].count;
            if (k <= left_count) {
                cur = t[cur].child[0];
            } else {
                k -= left_count;
                res |= (1LL << bit);
                cur = t[cur].child[1];
            }
            if (!cur) break;
        }
        return res;
    }

    // Find the k-th smallest XOR result with val (1-indexed)
    ll kthSmallestXOR(ll val, ll k) const {
        int cur = 0;
        ll res = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int b_val = (val >> bit) & 1;
            int pref_count = t[t[cur].child[b_val]].count;
            if (k <= pref_count) {
                cur = t[cur].child[b_val];
            } else {
                k -= pref_count;
                res |= (1LL << bit);
                cur = t[cur].child[b_val ^ 1];
            }
            if (!cur) break;
        }
        return res;
    }

    // Count numbers in the Trie that are <= val
    ll countLessOrEqual(ll val) const {
        if (val < 0) return 0;
        int cur = 0;
        ll ans = 0;
        for (int bit = MAX_BIT; bit >= 0; --bit) {
            int b = (val >> bit) & 1;
            if (b == 1) {
                ans += t[t[cur].child[0]].count;
                cur = t[cur].child[1];
            } else {
                cur = t[cur].child[0];
            }
            if (!cur) break;
        }
        if (cur) ans += t[cur].count;
        return ans;
    }

    // Count how many numbers are in the range [L, R]
    ll countInRange(ll L, ll R) const {
        return countLessOrEqual(R) - countLessOrEqual(L - 1);
    }
};
