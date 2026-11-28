int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Initialize the struct, estimating 10,000 operations
    PersistentHeap pq(10000);

    vector<int> versions;
    versions.push_back(0); // v0: empty heap

    // v1: push 50
    versions.push_back(pq.push(versions[0], 50));
    
    // v2: push 10
    versions.push_back(pq.push(versions[1], 10));
    
    // v3: push 30
    versions.push_back(pq.push(versions[2], 30));

    // v4: pop the minimum from v3
    versions.push_back(pq.pop(versions[3]));

    cout << "--- Struct Persistent Heap Tests ---\n";
    cout << "Top of v2 (50, 10): " << pq.top(versions[2]) << "\n";
    cout << "Top of v3 (50, 10, 30): " << pq.top(versions[3]) << "\n";
    cout << "Top of v4 (Popped min from v3): " << pq.top(versions[4]) << "\n";
    
    // Prove that branching works! Let's branch off v1 (which only had 50 in it)
    int alternate_timeline = pq.push(versions[1], 500);
    cout << "Top of alternate timeline branching from v1: " << pq.top(alternate_timeline) << "\n"; // Outputs 50

    return 0;
}
