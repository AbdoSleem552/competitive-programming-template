/*
 * Stars and Bars (Combinations with Repetition)
 * 
 * 1. Number of ways to put N indistinguishable items into K distinguishable bins (x_i >= 0):
 *    Number of ways = nCr(N + K - 1, K - 1)
 * 
 * 2. Number of ways to put N indistinguishable items into K distinguishable bins,
 *    where each bin must contain at least one item (x_i >= 1):
 *    Number of ways = nCr(N - 1, K - 1)
 */

ll stars_and_bars_non_negative(int n, int k) {
    if (n < 0 || k < 0) return 0;
    if (n == 0 && k == 0) return 1;
    if (k == 0) return 0;
    return nCr(n + k - 1, k - 1);
}

ll stars_and_bars_positive(int n, int k) {
    if (n < k) return 0;
    if (k == 0) return 0;
    return nCr(n - 1, k - 1);
}
