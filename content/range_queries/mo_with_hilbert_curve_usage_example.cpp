int main() {
    // 1. Read input array and queries
    cin >> n >> q;
    for (int i = 0; i < n; i++) cin >> nums[i];
    
    // 2. Add queries
    for (int i = 0; i < q; i++) {
        int l, r;
        cin >> l >> r;
        queries.push_back({l, r, i, 0});
    }
    
    // 3. Run Mo's algorithm
    Mo();
    
    // 4. Print answers
    for (int i = 0; i < q; i++) {
        cout << ans[i] << "\n";
    }
    
    return 0;
}
