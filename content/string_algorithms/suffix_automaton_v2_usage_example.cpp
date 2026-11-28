int main() {
    // Basic text for general features
    string text = "abacaba";
    SuffixAutomaton sam(text.length());
    for (char c : text) sam.extend(c);
    sam.build_helpers();
    
    cout << "--- General Features (" << text << ") ---\n";
    cout << "1. LCS with 'xacabc': " << sam.get_lcs("xacabc") << "\n";
    cout << "2. First occurrence of 'ca': Index " << sam.get_first_occurrence("ca") << "\n";
    cout << "3. All occurrences of 'aba': ";
    for (int idx : sam.get_all_occurrences("aba")) cout << idx << " ";
    cout << "\n";
    
    // Testing Count Occurrences
    cout << "4. Count occurrences of 'a': " << sam.get_occurrence_count("a") << " times\n";
    cout << "   Count occurrences of 'aba': " << sam.get_occurrence_count("aba") << " times\n";
    
    cout << "5. 3rd lexicographical substring: " << sam.get_kth_substring(3) << "\n";
    cout << "6. Shortest non-appearing substring: " << sam.get_shortest_non_appearing() << "\n";
    cout << "7. Longest repeating substring: " << sam.get_longest_repeating_substring(2) << "\n\n";

    // Smallest Cyclic Shift test
    string shift_target = "cba"; 
    SuffixAutomaton cyclic_sam(shift_target.length() * 2);
    for (char c : shift_target + shift_target) cyclic_sam.extend(c);
    cout << "--- Cyclic Shift ---\n";
    cout << "8. Smallest cyclic shift of 'cba': " << cyclic_sam.get_smallest_cyclic_shift(shift_target.length()) << "\n\n";

    // Generalized SAM test
    SuffixAutomaton gen_sam(20);
    gen_sam.extend('a'); gen_sam.extend('p'); gen_sam.extend('p'); gen_sam.extend('l'); gen_sam.extend('e');
    gen_sam.reset_last(); // Reset root to add new string
    gen_sam.extend('a'); gen_sam.extend('p'); gen_sam.extend('e'); gen_sam.extend('x');
    cout << "--- Generalized SAM ---\n";
    cout << "9. LCS of 'apple' and 'apex': " << gen_sam.get_lcs("apex") << "\n\n";

    return 0;
}
