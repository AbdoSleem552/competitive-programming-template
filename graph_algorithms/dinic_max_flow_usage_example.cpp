#include <bits/stdc++.h>
using namespace std;

// ... [Paste Dinic Template Here] ...

int main() {
    int n = 4; // 4 nodes: 0, 1, 2, 3
    Dinic dinic(n);

    int source = 0;
    int sink = 3;

    // add_edge(from, to, capacity)
    dinic.add_edge(0, 1, 3); // Source to Node 1, capacity 3
    dinic.add_edge(0, 2, 2); // Source to Node 2, capacity 2
    dinic.add_edge(1, 2, 5); // Node 1 to Node 2, capacity 5
    dinic.add_edge(1, 3, 2); // Node 1 to Sink, capacity 2
    dinic.add_edge(2, 3, 3); // Node 2 to Sink, capacity 3

    // 1. Calculate Maximum Flow
    long long max_water = dinic.max_flow(source, sink);
    cout << "Maximum Flow: " << max_water << "\n"; // Output: 5

    // 2. Find the Minimum Cut (The Bottleneck)
    // min_cut returns a boolean array where true = connected to the Source side
    vector<bool> cut_side = dinic.min_cut(source);
    
    cout << "Nodes on the Source side of the cut: ";
    for (int i = 0; i < n; i++) {
        if (cut_side[i]) cout << i << " ";
    }
    cout << "\n";

    // To find the exact bottleneck edges:
    // Any edge going from a 'true' node to a 'false' node is part of the min cut.
    cout << "Bottleneck edges (Min Cut): \n";
    for (int u = 0; u < n; u++) {
        if (!cut_side[u]) continue; // Only look at nodes on the source side
        
        for (auto& edge : dinic.adj[u]) {
            // If the edge goes to the sink side, and it's a forward edge (cap > 0 initially)
            if (!cut_side[edge.to] && edge.cap > 0) {
                cout << "Edge " << u << " -> " << edge.to << "\n";
            }
        }
    }

    return 0;
}
