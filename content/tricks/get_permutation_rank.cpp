const int MOD = 1e9 + 7;

// Fenwick Tree (Binary Indexed Tree)
struct FenwickTree {
    int n;
    vector<int> tree;

    FenwickTree(int n) : n(n) {
        tree.assign(n + 1, 0);
    }

    // Add 'delta' to element at index 'i'
    void add(int i, int delta) {
        for (; i <= n; i += i & -i) {
            tree[i] += delta;
        }
    }

    // Returns sum of elements from index 1 to 'i'
    int query(int i) {
        int sum = 0;
        for (; i > 0; i -= i & -i) {
            sum += tree[i];
        }
        return sum;
    }
};

// Returns the 1-based rank (index) of the permutation modulo 1e9+7
ll getPermutationRank(int n, const vector<int>& perm) {
    vector<ll> fact(n, 1);
    for (int i = 1; i < n; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }

    FenwickTree bit(n);    
    for (int i = 1; i <= n; i++) {
        bit.add(i, 1);
    }

    ll rank = 0;

    for (int i = 0; i < n; i++) {
        int current_val = perm[i];
        
        ll smaller_available = bit.query(current_val - 1);
        
        ll current_term = (smaller_available * fact[n - 1 - i]) % MOD;
        rank = (rank + current_term) % MOD;
        
        bit.add(current_val, -1);
    }

    // Return 1-based index
    return (rank + 1) % MOD;
}


