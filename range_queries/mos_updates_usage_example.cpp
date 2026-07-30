int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    vector<int> initial_a(n);
    for (int i = 0; i < n; i++) {
        cin >> initial_a[i];
    }

    // 1. Create the struct
    MosUpdates mo(initial_a);

    // 2. Read all operations
    for (int i = 0; i < q; i++) {
        int type;
        cin >> type;
        if (type == 1) {
            int l, r;
            cin >> l >> r;
            mo.add_query(l - 1, r - 1); // Pass as 0-based index
        } else {
            int pos, val;
            cin >> pos >> val;
            mo.add_update(pos - 1, val); // Pass as 0-based index
        }
    }

    // 3. Solve and print
    vector<int> answers = mo.solve();
    
    for (int ans : answers) {
        cout << ans << "\n";
    }

    return 0;
}
