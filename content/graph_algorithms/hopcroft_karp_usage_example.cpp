#include <bits/stdc++.h>
using namespace std;

// ... [Paste HopcroftKarp Template Here] ...

int main() {
    int num_applicants = 3;
    int num_jobs = 4;
    
    // Initialize: Left side = 3 nodes, Right side = 4 nodes
    HopcroftKarp hk(num_applicants, num_jobs);
    
    // Add edges (NOTE: Use 1-based indexing for BOTH sides)
    
    // Applicant 1 can do Job 1 and Job 2
    hk.add_edge(1, 1);
    hk.add_edge(1, 2);
    
    // Applicant 2 can do Job 2 and Job 3
    hk.add_edge(2, 2);
    hk.add_edge(2, 3);
    
    // Applicant 3 can only do Job 1
    hk.add_edge(3, 1);
    
    // 1. Get the maximum number of pairs we can match
    int max_matches = hk.maximum_matching();
    cout << "Maximum applicants assigned: " << max_matches << "\n";
    // Output: 3

    // 2. Retrieve exactly who was assigned to what
    cout << "\nExact Assignments:\n";
    for (int u = 1; u <= num_applicants; u++) {
        if (hk.l[u] != 0) {
            // Because the template shifted the right-side ID by 'n', 
            // we must subtract 'n' (num_applicants) to get the real Job ID back.
            int job_id = hk.l[u] - num_applicants;
            cout << "Applicant " << u << " -> Job " << job_id << "\n";
        }
    }
    // Output:
    // Applicant 1 -> Job 2
    // Applicant 2 -> Job 3
    // Applicant 3 -> Job 1

    return 0;
}
