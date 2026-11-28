int main() {
    int n = 4;
    ll m = 2;
    vector<int> p = {2, 3, 1, 4};

    // O(n log n)
    vector<int> target_perm = getNextMPermutation(p, m);

    for (int i = 0; i < n; i++) {
        cout << target_perm[i] << ' ';
    }
    cout << "\n";
    // Output: 2 4 1 3

    return 0;
}
