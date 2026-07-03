using ll = long long;
const int MOD = 1e9 + 7; // Change to 998244353 if required

inline ll power(ll base, ll exp) {
    ll res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

inline ll modInverse(ll n) {
    return power(n, MOD - 2);
}

namespace LinearRecurrence {
    // 1. Berlekamp-Massey: Finds the shortest linear recurrence of a sequence
    // Time Complexity: O(N^2) where N is the length of the given sequence S.
    // Returns: C, where S[i] = sum_{j=0}^{|C|-1} C[j] * S[i-1-j]
    vector<ll> berlekamp_massey(const vector<ll>& s) {
        vector<ll> C = {1}, B = {1};
        int L = 0, m = 1;
        ll b = 1;
        
        for (int i = 0; i < s.size(); i++) {
            ll d = 0;
            for (int j = 0; j <= L; j++) {
                d = (d + C[j] * s[i - j]) % MOD;
            }
            if (d == 0) {
                m++;
            } else {
                vector<ll> T = C;
                ll c = (MOD - d) * modInverse(b) % MOD;
                while (C.size() <= B.size() + m) C.push_back(0);
                for (int j = 0; j < B.size(); j++) {
                    C[j + m] = (C[j + m] + c * B[j]) % MOD;
                }
                if (2 * L <= i) {
                    L = i + 1 - L;
                    B = T;
                    b = d;
                    m = 1;
                } else {
                    m++;
                }
            }
        }
        
        vector<ll> res;
        for (int i = 1; i <= L; i++) res.push_back((MOD - C[i]) % MOD);
        return res;
    }

    // 2. Evaluator: Finds the k-th term of the sequence
    // Time Complexity: O(L^2 log K) where L is the size of the recurrence array
    ll get_kth(const vector<ll>& S, const vector<ll>& tr, ll k) {
        int n = tr.size();
        if (n == 0) return 0;
        if (k < S.size()) return S[k];
        
        // Polynomial multiplication modulo the characteristic polynomial
        auto combine = [&](vector<ll> a, vector<ll> b) {
            vector<ll> res(2 * n + 1, 0);
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    res[i + j] = (res[i + j] + a[i] * b[j]) % MOD;
                }
            }
            for (int i = 2 * n - 1; i >= n; i--) {
                for (int j = 1; j <= n; j++) {
                    res[i - j] = (res[i - j] + res[i] * tr[j - 1]) % MOD;
                }
            }
            res.resize(n);
            return res;
        };

        vector<ll> pol(n + 1, 0), e(n + 1, 0);
        pol[0] = 1; 
        e[1] = 1;
        
        while (k > 0) {
            if (k % 2 == 1) pol = combine(pol, e);
            e = combine(e, e);
            k /= 2;
        }
        
        ll res = 0;
        for (int i = 0; i < n; i++) res = (res + pol[i] * S[i]) % MOD;
        return res;
    }

    // 3. Black Box Solver: Pass the first few terms, get the K-th term
    ll solve(const vector<ll>& S, ll k) {
        vector<ll> recurrence = berlekamp_massey(S);
        return get_kth(S, recurrence, k);
    }
}
