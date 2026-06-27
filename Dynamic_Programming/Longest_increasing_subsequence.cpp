vector<int>LIS(vector<int>&arr) {
    int N = arr.size();
    vector<int> LIS(N, 1);
    vector<int> dp;

    for (int i = 0; i < N; i++) {
        auto it = lower_bound(dp.begin(), dp.end(), arr[i]);
        int pos = distance(dp.begin(), it);
        if (it == dp.end()) dp.push_back(arr[i]);
        else *it = arr[i];
        LIS[i] = pos + 1;
    }
    return LIS;
}
