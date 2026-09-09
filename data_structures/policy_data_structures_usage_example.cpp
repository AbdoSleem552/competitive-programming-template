#include <iostream>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

// 1. rb_tree_tag
template<typename K, typename Comp = std::less<>>
using ordered_set = tree<K, null_type, Comp, rb_tree_tag, tree_order_statistics_node_update>;

// 2. splay_tree_tag
template<typename K, typename Comp = std::less<>>
using splay_set = tree<K, null_type, Comp, splay_tree_tag, tree_order_statistics_node_update>;

// 3. ov_tree_tag
template<typename K, typename Comp = std::less<>>
using ov_set = tree<K, null_type, Comp, ov_tree_tag, tree_order_statistics_node_update>;

int main() {
    // 1. Red-Black Tree (Standard Usage)
    ordered_set<int> rb_set;
    rb_set.insert(5); rb_set.insert(2); rb_set.insert(8);
    cout << "RB Tree 1st element: " << *rb_set.find_by_order(1) << "\n"; // 5
    cout << "RB Tree elements strictly smaller than 5: " << rb_set.order_of_key(5) << "\n"; // 1

    // 2. Splay Tree (Useful when locality of reference is high)
    splay_set<int> sp_set;
    sp_set.insert(5); sp_set.insert(2); sp_set.insert(8);
    cout << "Splay Tree 1st element: " << *sp_set.find_by_order(1) << "\n"; // 5

    // 3. Ordered Vector Tree (Useful for static data, fast reads, slow writes)
    ov_set<int> ov_st;
    ov_st.insert(5); ov_st.insert(2); ov_st.insert(8); // O(N) per insert!
    cout << "OV Tree 1st element: " << *ov_st.find_by_order(1) << "\n"; // 5
    
    return 0;
}
