#include <bits/stdc++.h>
using namespace std;

// Returns the Lyndon Factorization of string s
vector<string> duval_factorization(const string& s) {
    int n = s.length();
    int i = 0;
    vector<string> factorization;

    while (i < n) {
        int j = i + 1;
        int k = i;
        
        // Find the maximal Lyndon prefix or repeating Lyndon prefixes
        while (j < n && s[k] <= s[j]) {
            if (s[k] < s[j]) {
                k = i;     // The sequence remains a Lyndon word
            } else {
                k++;       // The sequence is periodic
            }
            j++;
        }
        
        // Once s[k] > s[j], the periodicity breaks.
        // We cut the string into lengths of (j - k).
        while (i <= k) {
            factorization.push_back(s.substr(i, j - k));
            i += j - k;
        }
    }

    return factorization;
}
