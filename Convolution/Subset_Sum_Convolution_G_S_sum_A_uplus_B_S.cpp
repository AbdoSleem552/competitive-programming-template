const int B = 20; // Every input vector must need to be of size 1<<B

// f*g(s)=sum_{s' $ s} {F(s')*G(s\s')}
// O(B * B * 2 ^ B)
vector<int> subset_sum_convolution(vector<int> F, vector<int> G) {
    vector<vector<int>> f(B + 1, vector<int> (1 << B, 0));
    vector<vector<int>> g(B + 1, vector<int> (1 << B, 0));

    for (int mask = 0; mask < (1 << B); mask++) {
        f[__builtin_popcount(mask)][mask] = F[mask];
        g[__builtin_popcount(mask)][mask] = G[mask];
    }

    for (int k = 0; k <= B; k++) {
        // do SOS -> f[k][mask] will be = number of submasks of mask such that |submask| = k 
        // same for g[k][mask]
        for (int i = 0; i <= B; i++) {
            for (int mask = 0; mask < (1 << B); mask++) {
                if (mask >> i & 1) {
                    f[k][mask] += f[k][mask ^ (1 << i)];
                    if (f[k][mask] >= mod) f[k][mask] -= mod;
                    g[k][mask] += g[k][mask ^ (1 << i)];
                    if (g[k][mask] >= mod) g[k][mask] -= mod;
                }
            }
        }
    }

    vector<vector<int>> h(B + 1, vector<int> (1 << B, 0));
    // h[k][mask] = number of pairs (u, v) such that u belongs to F
    // and v belongs to G and (u | v) is a submask of mask and |u| + |v| = k
    for (int mask = 0; mask < (1 << B); mask++) {
        for (int k = 0; k <= B; k++) {
            for (int i = 0; i <= k; i++) {
                h[k][mask] += 1LL * f[i][mask] * g[k - i][mask] % mod;
                if (h[k][mask] >= mod) h[k][mask] -= mod;
            }
        }
    }

    for (int k = 0; k <= B; k++) {
        // do inverse SOS -> h[k][mask] will be = same as above but now (u | v) = mask
        for (int i = 0; i <= B; i++) {
            for (int mask = 0; mask < (1 << B); mask++) {
                if (mask >> i & 1) {
                    h[k][mask] -= h[k][mask ^ (1 << i)];
                    if (h[k][mask] < 0) h[k][mask] += mod;
                }
            }
        }
    }

    // and, when u | v = mask and |u| + |v| = |mask|, that means u & v = 0 and we are done!
    vector<int> ans(1 << B, 0);
    for (int mask = 0; mask < (1 << B); mask++)  ans[mask] = h[__builtin_popcount(mask)][mask];
    return ans;
}
