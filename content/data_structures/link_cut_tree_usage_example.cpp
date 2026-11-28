int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n = 5;
    LinkCutTree lct(n);

    // Set initial values
    for (int i = 1; i <= n; i++) {
        lct.update(i, i * 10); // Node values: 10, 20, 30, 40, 50
    }

    // Build tree: 1-2, 2-3, 3-4
    lct.link(1, 2);
    lct.link(2, 3);
    lct.link(3, 4);

    // Query path 1 -> 4 (10 ^ 20 ^ 30 ^ 40 = 60)
    cout << "Path 1-4 XOR: " << lct.query(1, 4) << "\n"; // Output: 60

    // Cut edge 2-3
    lct.cut(2, 3);

    // Now 1 and 4 are disconnected
    cout << "Are 1 and 4 connected? " << (lct.connected(1, 4) ? "Yes" : "No") << "\n"; // Output: No

    // Link 4-5 and 2-5
    lct.link(4, 5);
    lct.link(2, 5);

    // Query new path 1-4 (1-2-5-4)
    cout << "Path 1-4 XOR after relinking: " << lct.query(1, 4) << "\n";

    return 0;
}
