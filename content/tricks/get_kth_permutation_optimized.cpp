// Optimized k-th permutation for huge K (given as string)
// Time Complexity:
// - buildLehmerCode: O(N * L), where L is the number of digits in K.
// - getPermutationOptimized: O(N log N) using PBDS.
// - Overall Time Complexity: O(N log N + N * L)

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

// PBDS Order Statistic Tree Setup
typedef tree<
    int,
    null_type,
    less<int>,
    rb_tree_tag,
    tree_order_statistics_node_update> ordered_set;

void subtractOne(string& s) {
    for (int i = s.length() - 1; i >= 0; i--) {
        if (s[i] != '0') {
            s[i]--;
            break;
        } else {
            s[i] = '9';
        }
    }
    if (s.length() > 1 && s[0] == '0') {
        s.erase(0, 1);
    }
}

int divideStringBy(string& s, int divisor) {
    ll rem = 0;
    string quotient = "";
    
    for (char c : s) {
        rem = rem * 10 + (c - '0');
        if (rem / divisor > 0 || !quotient.empty()) {
            quotient += (char)('0' + (rem / divisor));
        }
        rem %= divisor;
    }
    
    s = quotient.empty() ? "0" : quotient;
    return rem;
}

// Builds the Lehmer code (k_remainders) from the BigInt string
vector<int> buildLehmerCode(int n, string k_str) {
    subtractOne(k_str); 
    vector<int> k_remainders(n, 0);
    
    for (int i = 1; i <= n; i++) {
        if (k_str == "0") break; 
        int rem = divideStringBy(k_str, i);
        k_remainders[n - i] = rem;
    }
    return k_remainders;
}

vector<int> getPermutationOptimized(int n, vector<int>& k_remainders) {
    ordered_set available_numbers;
    
    // O(N log N) initialization
    for (int i = 1; i <= n; i++) {
        available_numbers.insert(i);
    }
    
    vector<int> ans;
    ans.reserve(n);
    
    // O(N log N) processing
    for (int i = 0; i < n; i++) {
        int index = k_remainders[i]; 
        
        // Find the element at 'index' in O(log N)
        auto it = available_numbers.find_by_order(index);
        
        ans.push_back(*it);
        
        // Erase it from the available pool in O(log N)
        available_numbers.erase(it);
    }
    
    return ans;
}


