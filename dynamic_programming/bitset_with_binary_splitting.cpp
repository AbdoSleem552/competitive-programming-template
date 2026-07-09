vector<int>binary_spliting(vector<int>&vec) {
    unordered_map<int, int>freq;
    for (int &i:vec) freq[i]++;
    vector<int> res;
    for (auto &[ele, frq]:freq) {
        if (frq > 0) {
            int count = frq;
            int k = 1;
            while (count >= k) {
                res.push_back(ele * k);
                count -= k;
                k *= 2;
            }
            if (count > 0) {
                res.push_back(ele * count);
            }
        }
    }
    return res;
}

const int N = 2e5 + 3;

void solve() {
    int n;
    cin >> n;

    vector<int>v(n);
    for (int i=0; i<n; i++) {
        cin >> v[i];
    }

    bitset<N>dp;
    auto res = binary_spliting(v);    

    dp[0] = 1;
    for (int i=0; i<res.size(); i++) {
        dp |= dp << res[i];
    }
    
    int target = 25;
    cout << dp[target];
}
