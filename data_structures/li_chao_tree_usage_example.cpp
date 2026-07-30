int main() {
    int max_x = 100005;

    // --- MIN TREE ---
    LiChaoTree<false> min_lct(max_x);
    min_lct.add_line(-2, 10); // y = -2x + 10
    min_lct.add_line(1, 2);   // y = x + 2
    
    cout << "MIN at x=2: " << min_lct.get_best(2) << "\n"; // min(6, 4) = 4
    cout << "MIN at x=4: " << min_lct.get_best(4) << "\n"; // min(2, 6) = 2

    // --- MAX TREE ---
    LiChaoTree<true> max_lct(max_x);
    max_lct.add_line(-2, 10); // y = -2x + 10
    max_lct.add_line(1, 2);   // y = x + 2
    
    cout << "MAX at x=2: " << max_lct.get_best(2) << "\n"; // max(6, 4) = 6
    cout << "MAX at x=4: " << max_lct.get_best(4) << "\n"; // max(2, 6) = 6

    return 0;
}
