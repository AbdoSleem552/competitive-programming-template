int main() {
    int num_nodes = 6;
    MCMF mcmf(num_nodes);

    int source = 0;
    int sink = 5;

    // 1. Connect Source to Workers (Capacity 1, Cost 0)
    // This enforces that each worker can only take 1 job.
    mcmf.add_edge(source, 1, 1, 0); 
    mcmf.add_edge(source, 2, 1, 0); 

    // 2. Connect Jobs to Sink (Capacity 1, Cost 0)
    // This enforces that each job is completed exactly once.
    mcmf.add_edge(3, sink, 1, 0);
    mcmf.add_edge(4, sink, 1, 0);

    // 3. Connect Workers to Jobs (Capacity 1, Cost = Price)
    // Worker 1
    mcmf.add_edge(1, 3, 1, 10); // Worker 1 to Job 1 costs $10
    mcmf.add_edge(1, 4, 1, 50); // Worker 1 to Job 2 costs $50
    // Worker 2
    mcmf.add_edge(2, 3, 1, 40); // Worker 2 to Job 1 costs $40
    mcmf.add_edge(2, 4, 1, 20); // Worker 2 to Job 2 costs $20

    // Run the algorithm
    pair<long long, long long> result = mcmf.min_cost_max_flow(source, sink);
    
    long long total_jobs_done = result.first;
    long long total_cost = result.second;

    cout << "Jobs Completed: " << total_jobs_done << "\n"; // Output: 2
    cout << "Minimum Cost: $" << total_cost << "\n";       // Output: 30 (10 + 20)

    // Optional: See exactly who was assigned to what
    cout << "\nAssignments:\n";
    for (int u = 1; u <= 2; u++) { // For each worker
        for (auto& edge : mcmf.adj[u]) {
            // If it's a job node (3 or 4), and flow was pushed through it (flow > 0)
            if (edge.to >= 3 && edge.to <= 4 && edge.flow > 0) {
                cout << "Worker " << u << " was assigned to Job " << (edge.to - 2) << "\n";
            }
        }
    }

    return 0;
}
