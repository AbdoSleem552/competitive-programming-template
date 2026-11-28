// MAIN ALGORITHM: Returns {true, {u, v}} if paths intersect at path u <-> v.
// Returns {false, {-1, -1}} if they do not intersect.
pair<bool, pair<int, int>> intersect(int a, int b, int c, int d) {
    int x = get_lca(a, b);
    int y = get_lca(c, d);

    // We need 'x' to be the deeper LCA
    if (depth[x] < depth[y]) {
        swap(x, y);
        swap(a, c);
        swap(b, d);
    }

    // Check if they intersect: x must be an ancestor of C or D
    if (get_lca(x, c) != x && get_lca(x, d) != x) {
        return {false, {-1, -1}};
    }

    // Calculate the 4 cross-LCAs
    vector<int> lcas = {
        get_lca(a, c), 
        get_lca(a, d), 
        get_lca(b, c), 
        get_lca(b, d)
    };

    // Sort them descending by depth
    sort(lcas.begin(), lcas.end(), [&](int u, int v) {
        return depth[u] > depth[v];
    });

    // The intersection is exactly the path between the two deepest LCAs
    return {true, {lcas[0], lcas[1]}};
}
