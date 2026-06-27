int max_xor(vector<int>& nums) {
    int res = 0;
    int mask = 0;

    for (int bit = 31; bit >= 0; bit--) {
        mask |= (1 << bit);
        unordered_set<int> st;
        for (int x : nums) {
            st.insert(x & mask);
        }
        int candidate = res | (1 << bit);
        for (int p : st) {
            if (st.count(p ^ candidate)) {
                res = candidate;
                break;
            }
        }
    }
    return res;
}
