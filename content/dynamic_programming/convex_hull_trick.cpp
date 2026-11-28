/*
 * ============================================================================
 * DEQUE-BASED CONVEX HULL TRICK (CHT)
 * ============================================================================
 * WARNING: This standard Deque CHT ONLY works under strict conditions:
 * 1. ADD RULE: Slopes (m) MUST be added in strictly decreasing order.
 * 2. QUERY RULE: Queries (x) MUST be strictly increasing.
 * 
 * IF YOUR PROBLEM BREAKS THESE RULES:
 * - If slopes are random (inserted in any order): You MUST use a Li-Chao Tree.
 * - If queries are random (but slopes are sorted): You can use Binary Search 
 *   on this deque, or just use a Li-Chao Tree.
 * ============================================================================
 */

// A structure to represent the line y = mx + c
struct Line {
    ll m, c;
    
    ll eval(ll x) {
        return m * x + c;
    }
    
    // Returns the exact X-coordinate where this line intersects another line
    double intersect(const Line& other) const {
        return (double)(other.c - c) / (m - other.m);
    }
};

struct ConvexHullTrick {
    deque<Line> dq;

    // Slopes MUST be added in strictly decreasing order
    void add(ll m, ll c) {
        Line cur = {m, c};
        
        // Remove lines from the back that are completely overshadowed by the new line
        while (dq.size() >= 2) {
            Line last = dq.back();
            Line second_last = dq[dq.size() - 2];
            
            // If the new line intersects the second-to-last line earlier than or at the 
            // same time as the last line did, the last line is redundant.
            if (cur.intersect(second_last) <= last.intersect(second_last)) {
                dq.pop_back();
            } else {
                break;
            }
        }
        dq.push_back(cur);
    }

    // Queries MUST be strictly increasing
    ll query(ll x) {
        // If the second line gives a better (smaller) Y value than the first line
        // at our current X, we can permanently discard the first line.
        while (dq.size() >= 2) {
            if (dq[1].eval(x) <= dq[0].eval(x)) {
                dq.pop_front();
            } else {
                break;
            }
        }
        return dq[0].eval(x);
    }
};
