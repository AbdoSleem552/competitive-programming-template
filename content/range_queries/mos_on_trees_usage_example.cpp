int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    cin >> n >> q;

    vector<int> val(n + 1);
    for (int i = 1; i <= n; i++) cin >> val[i];

    MosOnTrees mo(n, val);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        mo.add_edge(u, v);
    }

    mo.build(1); // Run DFS from root 1 to build Euler Tour and LCA

    for (int i = 0; i < q; i++) {
        int u, v;
        cin >> u >> v;
        mo.add_query(u, v);
    }

    vector<int> ans = mo.solve();
    for (int x : ans) cout << x << "\n";

    return 0;
}
