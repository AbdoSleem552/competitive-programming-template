void solve() {
    int N = 5;
    PersistentDSU dsu(N); // Version 0 is automatically created

    // Timeline of events
    dsu.do_union(1, 2); // Version 1: {1, 2}, {3}, {4}, {5}
    dsu.do_union(3, 4); // Version 2: {1, 2}, {3, 4}, {5}
    dsu.do_union(2, 3); // Version 3: {1, 2, 3, 4}, {5}

    // Queries across different versions
    cout << "Version 1: 1 and 4 connected? " << (dsu.is_connected(1, 1, 4) ? "Yes" : "No") << "\n"; // No
    cout << "Version 2: 3 and 4 connected? " << (dsu.is_connected(2, 3, 4) ? "Yes" : "No") << "\n"; // Yes
    cout << "Version 3: 1 and 4 connected? " << (dsu.is_connected(3, 1, 4) ? "Yes" : "No") << "\n"; // Yes
}
