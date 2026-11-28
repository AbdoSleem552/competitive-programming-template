#include <bits/stdc++.h>
using namespace std;

// ... [Paste RandomizedMatching Template Here] ...

int main() {
    int num_students = 5;
    RandomizedMatching rm(num_students);

    // Friendships (Edges)
    // 1 is friends with 2 and 3
    rm.add_edge(1, 2);
    rm.add_edge(1, 3);
    
    // 2 is friends with 3 (Notice this forms a triangle 1-2-3, breaking bipartite rules)
    rm.add_edge(2, 3);
    
    // 4 is friends with 5
    rm.add_edge(4, 5);

    // 1. Get the maximum number of pairs
    int max_pairs = rm.maximum_matching();
    cout << "Maximum pairs matched: " << max_pairs << "\n";
    // Output: 2

    // 2. See exactly who is paired with who
    cout << "\nExact Pairings:\n";
    for (int i = 1; i <= num_students; i++) {
        // match[i] holds the ID of the person 'i' is paired with.
        // We do i < match[i] to ensure we only print each pair once (e.g., 4-5, not 5-4)
        if (rm.match[i] != 0 && i < rm.match[i]) {
            cout << "Student " << i << " is paired with Student " << rm.match[i] << "\n";
        }
    }
    
    // Output might be:
    // Student 1 is paired with Student 2
    // Student 4 is paired with Student 5
    // (Note: Because it is randomized, 1 could also pair with 3, leaving 2 unmatched. Both are optimal).

    return 0;
}
