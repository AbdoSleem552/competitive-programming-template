#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace __gnu_pbds;

// 1. Red-Black Tree (Default, Best overall performance)
template<typename K, typename V, typename Comp = std::less<>>
using ordered_map = tree<K, V, Comp, rb_tree_tag, tree_order_statistics_node_update>;

template<typename K, typename Comp = std::less<>>
using ordered_set = ordered_map<K, null_type, Comp>;

template<typename K, typename Comp = std::less_equal<>>
using ordered_multiset = tree<K, null_type, Comp, rb_tree_tag, tree_order_statistics_node_update>;

// 2. Splay Tree (Fast if elements are accessed repeatedly)
template<typename K, typename Comp = std::less<>>
using splay_set = tree<K, null_type, Comp, splay_tree_tag, tree_order_statistics_node_update>;

// 3. Ordered-Vector Tree (Very fast for static data / reads, O(N) for insert/erase)
template<typename K, typename Comp = std::less<>>
using ov_set = tree<K, null_type, Comp, ov_tree_tag, tree_order_statistics_node_update>;
