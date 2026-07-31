#include <bits/stdc++.h>
using namespace std;

// ... [Paste RandomizedMaxCostMatching Template Here] ...

int main() {
    // CRITICAL: Seed the random number generator so random_shuffle() works differently each time
    srand(time(NULL));

    int num_astronauts = 4;
    RandomizedMatching rm(num_astronauts);

    // add_edge(u, v, weight)
    
    // Obvious pairing: 1 with 2, and 3 with 4 yields 10 + 10 = 20
    rm.add_edge(1, 2, 10);
    rm.add_edge(3, 4, 10);
    
    // Better pairing: 2 with 3, and 1 with 4 yields 20 + 5 = 25!
    rm.add_edge(2, 3, 20);
    rm.add_edge(1, 4, 5);
    
    // Sub-optimal pairings
    rm.add_edge(1, 3, 1);
    rm.add_edge(2, 4, 1);

    // 1. Calculate the maximum total compatibility score
    ll max_cost = rm.maximum_matching();
    cout << "Maximum Total Compatibility Score: " << max_cost << "\n";
    // Output: 25

    // 2. See exactly who was paired with who
    cout << "\nOptimal Pairs:\n";
    for (int i = 1; i <= num_astronauts; i++) {
        // match[i] contains the partner of 'i'. 
        // We check i < match[i] so we only print "1 and 4", not "4 and 1" again.
        if (rm.match[i] != 0 && i < rm.match[i]) {
            cout << "Astronaut " << i << " is paired with Astronaut " << rm.match[i] << "\n";
        }
    }
    // Expected Output:
    // Astronaut 1 is paired with Astronaut 4
    // Astronaut 2 is paired with Astronaut 3

    return 0;
}
