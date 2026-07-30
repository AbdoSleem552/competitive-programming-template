typedef long long ll;

struct FenwickTree {
    int n;
    int log_n;
    vector<int> tree;

    FenwickTree(int n) : n(n) {
        tree.assign(n + 1, 0);
        log_n = 0;
        while ((1 << (log_n + 1)) <= n) {
            log_n++;
        }
    }
    void add(int i, int delta) {
        for (; i <= n; i += i & -i) {
            tree[i] += delta;
        }
    }

    // O(log N) Binary Lifting: Finds the index of the k-th available number (1-based)
    int find_kth(int k) {
        int idx = 0;
        for (int i = log_n; i >= 0; i--) {
            int next_idx = idx + (1 << i);
            if (next_idx <= n && tree[next_idx] < k) {
                idx = next_idx;
                k -= tree[idx];
            }
        }
        return idx + 1;
    }
};

// get k-th permutation
// O(n log n) using Fenwick Tree (BIT) with Binary Lifting
vector<int> getPermutation(int n, ll k) {
    vector<ll> fact(n, 1);
    
    for (int i = 1; i < n; i++) {
        if (fact[i - 1] > LLONG_MAX / i) {
            fact[i] = LLONG_MAX; // Treat as infinity
        } else {
            fact[i] = fact[i - 1] * i;
        }
    }
    
    FenwickTree bit(n);
    for (int i = 1; i <= n; i++) {
        bit.add(i, 1); // Mark all numbers 1 to N as available
    }
    
    vector<int> ans;
    ans.reserve(n);
    k = k - 1;
    
    for (int i = n - 1; i >= 0; i--) {
        int target_idx = (k / fact[i]) + 1;
        
        int num = bit.find_kth(target_idx);
        
        ans.push_back(num);
        
        bit.add(num, -1);
        
        k %= fact[i];
    }

    return ans;
}