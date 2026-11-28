#include <bits/stdc++.h>
using namespace std;

// ... [Paste Eertree Template Here] ...

int main() {
    string str = "abacaba";
    Eertree pt(str.length());
    
    // 1. Build the tree online
    for (char c : str) {
        pt.add_char(c);
    }
    
    // 2. Propagate counts
    pt.count_occurrences();
    
    // PROBLEM 1: Count distinct palindromic substrings
    // The number of distinct palindromes is simply the number of nodes minus the 2 roots.
    cout << "Distinct palindromes: " << pt.sz - 2 << "\n";
    
    // PROBLEM 2: Find the occurrence count of each distinct palindrome
    // (And maybe find the one that maximizes length * occurrences)
    long long max_score = 0;
    for (int i = 2; i < pt.sz; i++) {
        long long score = 1LL * pt.tree[i].len * pt.tree[i].cnt;
        max_score = max(max_score, score);
    }
    cout << "Max (length * occurrences) score: " << max_score << "\n";
    
    return 0;
}
