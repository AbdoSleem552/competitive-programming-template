int main() {
    // Example: A graph with up to 1000 vertices
    IndexedMinHeap pq(1000);

    // Push {vertex_id, distance}
    pq.push(5, 200); 
    pq.push(8, 150);
    pq.push(3, 300);

    cout << "Top before modify: Vertex " << pq.top().id << " with dist " << pq.top().val << "\n"; // Outputs Vertex 8 (150)

    // A shorter path to Vertex 3 is found! We safely update it to 50 in O(log N) time.
    pq.modify(3, 50);

    cout << "Top after modify: Vertex " << pq.top().id << " with dist " << pq.top().val << "\n"; // Outputs Vertex 3 (50)

    // Extract it
    pq.pop();
    cout << "Top after pop: Vertex " << pq.top().id << " with dist " << pq.top().val << "\n"; // Outputs Vertex 8 (150)

    return 0;
}
