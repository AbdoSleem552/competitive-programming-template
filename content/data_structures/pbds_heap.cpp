#include <iostream>
#include <string>
#include <ext/pb_ds/priority_queue.hpp>

using namespace std;
using namespace __gnu_pbds;

// Define all 5 PBDS heap types (Max-Heaps by default)
using pbds_binary      = __gnu_pbds::priority_queue<int, less<int>, binary_heap_tag>;
using pbds_pairing     = __gnu_pbds::priority_queue<int, less<int>, pairing_heap_tag>;
using pbds_thin        = __gnu_pbds::priority_queue<int, less<int>, thin_heap_tag>;
using pbds_binomial    = __gnu_pbds::priority_queue<int, less<int>, binomial_heap_tag>;
using pbds_rc_binomial = __gnu_pbds::priority_queue<int, less<int>, rc_binomial_heap_tag>;

// A generic function to test all features of any PBDS heap
template <typename HeapType>
void demonstrate_heap(const string& heap_name) {
    cout << "========== " << heap_name << " ==========\n";
    
    HeapType h1, h2;

    // 1. PUSH (Returns a Point Iterator)
    // We use 'auto' to capture the point_iterator so we can modify it later.
    auto it1 = h1.push(10);
    auto it2 = h1.push(20);
    auto it3 = h1.push(30);
    
    cout << "[After Push] Top element: " << h1.top() << "\n"; // Outputs 30

    // 2. MODIFY (Decrease-Key / Increase-Key)
    // Change the value '10' (pointed to by it1) to '50'
    h1.modify(it1, 50);
    cout << "[After Modify] Top element changed to: " << h1.top() << "\n"; // Outputs 50

    // 3. ERASE (O(log N) deletion of an arbitrary element)
    // Delete the value '20' (pointed to by it2)
    h1.erase(it2);
    cout << "[After Erase] Size of heap is now: " << h1.size() << "\n"; // Outputs 2 (50 and 30 remain)

    // 4. POP (Extract Max)
    h1.pop(); // Removes the top (50)
    cout << "[After Pop] New top element: " << h1.top() << "\n"; // Outputs 30

    // 5. JOIN (Merge heaps)
    h2.push(100);
    h2.push(5);
    
    cout << "[Before Join] Size of h1: " << h1.size() << ", Size of h2: " << h2.size() << "\n";
    
    // Merge h2 into h1. 
    // Time complexity depends on the tag (O(1) for pairing, O(N) for binary/thin).
    h1.join(h2); 
    
    cout << "[After Join] Top element of h1: " << h1.top() << "\n"; // Outputs 100
    cout << "[After Join] Size of h1: " << h1.size() << ", Size of h2: " << h2.size() << "\n\n"; // h2 is now 0
}

int main() {
    demonstrate_heap<pbds_pairing>("Pairing Heap");
    demonstrate_heap<pbds_thin>("Thin Heap");
    demonstrate_heap<pbds_binomial>("Binomial Heap");
    demonstrate_heap<pbds_rc_binomial>("RC Binomial Heap");
    
    // WARNING regarding binary_heap_tag:
    // It works in this specific script because no memory reallocation triggered between 
    // saving the iterator and modifying it. In real competitive programming, 
    // pushes and pops will invalidate binary_heap iterators, making modify/erase unsafe.
    demonstrate_heap<pbds_binary>("Binary Heap");

    return 0;
}
