int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n = 8;
    // We use a 1-based array by padding the 0-th index
    vector<int> a = {0, 3, 1, 4, 1, 5, 9, 2, 8}; 
    
    // Find min and max values to define the alphabet range
    int min_val = *min_element(a.begin() + 1, a.end());
    int max_val = *max_element(a.begin() + 1, a.end());

    // Build the tree (we pass from a.data() + 1 to end)
    // Note: The array 'a' will be modified (partitioned) during construction!
    WaveletTree wt(a.data() + 1, a.data() + n + 1, min_val, max_val);

    // Query 1: 3rd smallest element in range [2, 7] (which is [1, 4, 1, 5, 9, 2])
    // Sorted: 1, 1, 2, 4, 5, 9. The 3rd smallest is 2.
    cout << "3rd smallest in [2, 7]: " << wt.kth(2, 7, 3) << "\n"; // 2

    // Query 2: Count elements <= 4 in range [1, 8]
    cout << "Count <= 4 in [1, 8]: " << wt.count_LTE(1, 8, 4) << "\n"; // 5
    
    // Query 3: Count occurrences of 1 in range [1, 5]
    cout << "Occurrences of 1 in [1, 5]: " << wt.count_eq(1, 5, 1) << "\n"; // 2

    return 0;
}
