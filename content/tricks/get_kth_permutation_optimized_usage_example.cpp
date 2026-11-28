// Example Usage:
int main() {
    int n = 4;
    string k_str = "9";
    
    // 1. Convert the huge string K into the remainders array
    vector<int> k_remainders = buildLehmerCode(n, k_str);
    
    // 2. Feed the remainders array into the PBDS generator
    vector<int> result = getPermutationOptimized(n, k_remainders);
    
    // Print result
    for (int i = 0; i < n; i++) {
        cout << result[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";
    
    // Output: 2 3 1 4
    
    return 0;
}
