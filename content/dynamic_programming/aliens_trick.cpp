/*
 * ============================================================================
 * ALIEN'S TRICK (WQS BINARY SEARCH) TEMPLATE
 * ============================================================================
 * 
 * [WHEN TO USE]
 * You have a DP problem where you must pick EXACTLY K items (or perform
 * exactly K operations), and the normal O(N * K) DP gives Time Limit Exceeded.
 * 
 * [PREREQUISITE]
 * The function of max score for K items must be concave (for maximization) or 
 * convex (for minimization). Meaning: The first few items give the biggest 
 * benefits, and the marginal benefit decreases as you pick more.
 * 
 * [HOW IT WORKS]
 * 1. We drop the K dimension entirely from our DP state.
 * 2. We introduce a global 'penalty' that is subtracted every time we pick an item.
 * 3. We binary search the exact penalty that naturally forces the unconstrained
 *    DP to optimally pick exactly K items.
 * 4. Time Complexity drops from O(N * K) to O(T(N) * log(Range)).
 * 
 * [CRITICAL DETAILS]
 * - Tie-breaking: If two DP paths give the same penalized score, we strictly 
 *   prefer the path that picks MORE items. The overloaded `<` operator handles 
 *   this automatically.
 * - Minimization Problems: If a problem asks for minimum cost, NEGATE all values 
 *   in your DP, run this maximization template, and NEGATE the final answer.
 * ============================================================================
 */

#include <bits/stdc++.h>
using namespace std;
#define ll long long

// Tracks {penalized_score, items_picked} for DP states
struct WQS_State {
    ll val;
    int cnt;

    // Tie-breaker: If values are equal, strictly prefer picking MORE items.
    // This is mathematically required to handle collinear points on the convex hull.
    bool operator<(const WQS_State& other) const {
        if (val != other.val) return val < other.val;
        return cnt < other.cnt; 
    }

    WQS_State operator+(const WQS_State& other) const {
        return {val + other.val, cnt + other.cnt};
    }

    WQS_State operator-(const WQS_State& other) const {
        return {val - other.val, cnt - other.cnt};
    }
};

// Generic WQS Binary Search Engine
// Func should be a lambda: [](ll penalty) -> WQS_State
template<typename Func>
ll maximize_exactly_k(int K, ll low_pen, ll high_pen, Func solve_dp) {
    ll best_ans = 0;
    
    while (low_pen <= high_pen) {
        ll penalty = low_pen + (high_pen - low_pen) / 2;
        
        // Run the unconstrained DP with the current penalty
        WQS_State res = solve_dp(penalty);
        
        // If we picked >= K items, the penalty was small enough (or exactly right).
        if (res.cnt >= K) {
            // Restore the true score for EXACTLY K items:
            // Since the DP subtracted the penalty K times, we add it back.
            best_ans = res.val + (penalty * K);
            
            // Try a harsher penalty to force picking fewer items
            low_pen = penalty + 1;
        } else {
            // Picked too few items, penalty was too harsh.
            high_pen = penalty - 1; 
        }
    }
    return best_ans;
}