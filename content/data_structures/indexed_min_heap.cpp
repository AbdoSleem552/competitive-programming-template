#include <bits/stdc++.h>

using namespace std;

struct IndexedMinHeap {
    struct Node {
        int id;
        long long val;
    };

    int sz;
    vector<Node> heap; // 1-indexed array representing the tree
    vector<int> pos;   // pos[id] = current index of 'id' in the heap array

    // Initialize with the maximum possible node ID (e.g., N vertices in a graph)
    IndexedMinHeap(int max_nodes) {
        sz = 0;
        heap.resize(max_nodes + 1);
        pos.assign(max_nodes + 1, -1); // -1 means the ID is not currently in the heap
    }

    bool empty() const {
        return sz == 0;
    }

    // The core interceptor: safely swaps two elements and updates their tracked positions
    void swap_nodes(int i, int j) {
        pos[heap[i].id] = j;
        pos[heap[j].id] = i;
        swap(heap[i], heap[j]);
    }

    // Sifts an element UP the tree if it is smaller than its parent
    void heapify_up(int i) {
        while (i > 1 && heap[i].val < heap[i / 2].val) {
            swap_nodes(i, i / 2);
            i /= 2;
        }
    }

    // Sifts an element DOWN the tree if it is larger than its children
    void heapify_down(int i) {
        while (2 * i <= sz) {
            int left = 2 * i;
            int right = 2 * i + 1;
            int smallest = i;

            if (left <= sz && heap[left].val < heap[smallest].val) {
                smallest = left;
            }
            if (right <= sz && heap[right].val < heap[smallest].val) {
                smallest = right;
            }
            if (smallest == i) break;

            swap_nodes(i, smallest);
            i = smallest;
        }
    }

    // Insert a new node into the heap
    void push(int id, long long val) {
        if (pos[id] != -1) {
            // Node already exists, just update it
            modify(id, val);
            return;
        }
        sz++;
        heap[sz] = {id, val};
        pos[id] = sz;
        heapify_up(sz);
    }

    // Return the minimum element {id, val}
    Node top() {
        return heap[1];
    }

    // Extract the minimum element
    void pop() {
        if (empty()) return;
        
        // The element being removed is no longer in the heap
        pos[heap[1].id] = -1;
        
        // Move the last element to the root and shrink the heap size
        swap_nodes(1, sz);
        sz--;
        
        // Restore heap property from the root down
        heapify_down(1);
    }

    // O(log N) safe modification of an existing element
    void modify(int id, long long new_val) {
        int i = pos[id];
        if (i == -1) return; // ID is not in the heap

        long long old_val = heap[i].val;
        heap[i].val = new_val;

        // If the value got smaller, it needs to float up. 
        // If it got bigger, it needs to sink down.
        if (new_val < old_val) {
            heapify_up(i);
        } else {
            heapify_down(i);
        }
    }
};
