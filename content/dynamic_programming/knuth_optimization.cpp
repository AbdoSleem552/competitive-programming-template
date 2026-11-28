/*
 * ============================================================================
 * KNUTH OPTIMIZATION TEMPLATE
 * ============================================================================
 * Optimizes O(N^3) Interval DP to O(N^2).
 * 
 * [WHEN TO USE]
 * Solves recurrences strictly of the form:
 *    DP[i][j] = min_{i <= k < j} (DP[i][k] + DP[k+1][j]) + cost(i, j)
 * 
 * [PREREQUISITES]
 * 1. The cost function MUST satisfy the Quadrangle Inequality:
 *    cost(a, c) + cost(b, d) <= cost(a, d) + cost(b, c) for a <= b <= c <= d
 * 2. Monotonicity: cost(b, c) <= cost(a, d)
 * (Generally true for sum-based merging problems like Optimal Stone Merge or
 * Optimal Binary Search Trees).
 * 
 * [INDEXING]
 * This template uses 1-BASED INDEXING. The array should be from 1 to N.
 * ============================================================================
 */

namespace Knuth {
    const ll INF = 1e18; // Use a sufficiently large infinity

    /*
     * @param n         : Size of the array (1-based)
     * @param cost_func : A lambda [](int i, int j) -> ll 
     *                    that returns the cost of merging interval [i, j].
     * @return          : Minimum cost to merge the entire range [1, n].
     */
    template<typename CostFunc>
    ll solve(int n, CostFunc cost_func) {
        // dp[i][j] = min cost to merge interval [i, j]
        vector<vector<ll>> dp(n + 1, vector<ll>(n + 1, 0));
        
        // opt[i][j] = optimal split point 'k' for interval [i, j]
        vector<vector<int>> opt(n + 1, vector<int>(n + 1, 0));

        // Base cases: intervals of length 1 require 0 merges
        for (int i = 1; i <= n; i++) {
            dp[i][i] = 0; 
            opt[i][i] = i; 
        }

        // DP over interval lengths from 2 to N
        for (int len = 2; len <= n; len++) {
            for (int i = 1; i <= n - len + 1; i++) {
                int j = i + len - 1;
                
                dp[i][j] = INF;
                ll cost = cost_func(i, j);

                // The Knuth Trick: restrict the k-loop bounds
                int left_bound = opt[i][j - 1];
                int right_bound = min(opt[i + 1][j], j - 1); // Cannot exceed j-1

                for (int k = left_bound; k <= right_bound; k++) {
                    ll current_val = dp[i][k] + dp[k + 1][j] + cost;
                    
                    if (current_val < dp[i][j]) {
                        dp[i][j] = current_val;
                        opt[i][j] = k;
                    }
                }
            }
        }
        
        return dp[1][n];
    }
}
