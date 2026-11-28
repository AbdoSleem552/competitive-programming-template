#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

const int MAXN = 64; 
vector<bitset<MAXN>> adj;
int n; 

/**
 * Optimized Bron-Kerbosch algorithm using Pivoting and bitsets.
 */
void bronKerboschPivot(bitset<MAXN> R, bitset<MAXN> P, bitset<MAXN> X) {
    if (P.none() && X.none()) {
        cout << "Maximal Clique: { ";
        for (int i = 0; i < n; i++) {
            if (R.test(i)) cout << i << " ";
        }
        cout << "}\n";
        return;
    }

    // 1. Find a Pivot
    // We want to pick a vertex u in (P U X) that maximizes the number of neighbors in P.
    // This minimizes the number of vertices in P \ Neighbors(u) that we have to branch on.
    bitset<MAXN> P_union_X = P | X;
    int pivot = -1;
    int max_degree_in_P = -1;

    for (int i = 0; i < n; i++) {
        if (P_union_X.test(i)) {
            // Count how many neighbors this vertex has inside P
            int degree_in_P = (P & adj[i]).count();
            if (degree_in_P > max_degree_in_P) {
                max_degree_in_P = degree_in_P;
                pivot = i;
            }
        }
    }

    if (pivot == -1) return;

    // 2. Branch only on vertices in P that are NOT neighbors of the pivot
    // Bitwise: P AND (NOT Neighbors of pivot)
    bitset<MAXN> branch_candidates = P & ~adj[pivot];

    for (int v = 0; v < n; v++) {
        if (branch_candidates.test(v)) {
            // Include v in the current clique R
            bitset<MAXN> next_R = R;
            next_R.set(v);

            // Intersect P and X with the neighbors of v
            bitset<MAXN> next_P = P & adj[v];
            bitset<MAXN> next_X = X & adj[v];

            // Recurse
            bronKerboschPivot(next_R, next_P, next_X);

            // Backtrack: Move v from P to X so we don't find duplicates
            P.reset(v);
            X.set(v);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    n = 5; 
    adj.resize(n);

    auto add_edge = [](int u, int v) {
        adj[u].set(v);
        adj[v].set(u);
    };

    add_edge(0, 1);
    add_edge(0, 4);
    add_edge(1, 4);
    add_edge(1, 2); 
    add_edge(0, 3);
    add_edge(3, 4);

    bitset<MAXN> R, P, X;
    for (int i = 0; i < n; i++) P.set(i);

    cout << "Finding all maximal cliques with Pivoting...\n";
    bronKerboschPivot(R, P, X);

    return 0;
}
