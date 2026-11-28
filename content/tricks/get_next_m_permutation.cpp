struct FenwickTree {
    int n, log_n;
    vector<int> tree;

    FenwickTree(int n) : n(n) {
        tree.assign(n + 1, 0);
        log_n = 0;
        while ((1 << (log_n + 1)) <= n) log_n++;
    }

    void add(int i, int delta) {
        for (; i <= n; i += i & -i) tree[i] += delta;
    }

    int query(int i) {
        int sum = 0;
        for (; i > 0; i -= i & -i) sum += tree[i];
        return sum;
    }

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

// 1. Converts a Permutation array to a Lehmer Code (Inversion Array)
vector<int> getLehmerFromPermutation(int n, const vector<int>& p) {
    vector<int> lehmer(n, 0);
    FenwickTree bit(n);
    for (int i = 1; i <= n; i++) bit.add(i, 1);
    for (int i = 0; i < n; i++) {
        lehmer[i] = bit.query(p[i] - 1);
        bit.add(p[i], -1); // Mark as used
    }
    return lehmer;
}

// 2. Shifts a Lehmer code forward by M steps (Factorial Base Ripple Carry)
void shiftLehmerCode(int n, vector<int>& lehmer, ll m) {
    lehmer.back() += m;
    
    for (int i = n - 1; i > 0; i--) {
        int base = n - i; // Base for position i
        if (lehmer[i] >= base) {
            lehmer[i - 1] += lehmer[i] / base;
            lehmer[i] %= base;
        }
    }
}

// 3. Converts a Lehmer Code back into a Permutation array
vector<int> getPermutationFromLehmer(int n, const vector<int>& lehmer) {
    vector<int> ans(n);
    FenwickTree bit(n);
    
    for (int i = 1; i <= n; i++) bit.add(i, 1);
    
    for (int i = 0; i < n; i++) {
        int target_idx = lehmer[i] + 1; // BIT find_kth is 1-indexed
        ans[i] = bit.find_kth(target_idx);
        bit.add(ans[i], -1);
    }
    return ans;
}

// Wrapper function: Combines the above 3 steps
// O(n log n)
vector<int> getNextMPermutation(const vector<int>& p, ll m) {
    int n = p.size();
    vector<int> lehmer = getLehmerFromPermutation(n, p);
    shiftLehmerCode(n, lehmer, m);
    return getPermutationFromLehmer(n, lehmer);
}


