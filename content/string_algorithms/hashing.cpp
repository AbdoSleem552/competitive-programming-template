struct Hash {
    int MOD = 1e9 + 9;
    int P = 31;
    vector<int> pow, hash;

    int add(int a, int b) {
        return (1ll * a + b) % MOD;
    }

    int sub(int a, int b) {
        return (1ll * a - b + MOD) % MOD;
    }

    int mul(int a, int b) {
        return (1ll * a * b) % MOD;
    }

    Hash(string& s) {
        int n = s.size();
        pow.push_back(1);
        hash.push_back(0);

        for (int i = 1; i <= n; i++) {
            pow.push_back(mul(pow.back(), P));
            hash.push_back(add(mul(hash.back(), P), s[i - 1]));
        }
    }

    int get(int l, int r) {
        return sub(hash[r + 1], mul(hash[l], pow[r - l + 1]));
    }

    int merge(int left, int right, int right_sz) {
        return add(mul(left, pow[right_sz]), right);
    }
};
