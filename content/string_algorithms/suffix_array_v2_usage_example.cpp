int main() {
    string text = "abacaba";
    SuffixArray sa(text);

    cout << "Text: " << text << "\n\n";

    // 1. O(1) Substring LCP
    // LCP of suffix at 0 ("abacaba") and suffix at 4 ("aba") -> "aba" (length 3)
    cout << "1. LCP of 'abacaba' (idx 0) and 'aba' (idx 4) is length: " << sa.get_lcp(0, 4) << "\n";

    // 2. O(1) Substring Comparison
    // Compare "ab" (idx 0, len 2) and "ac" (idx 2, len 2)
    int cmp = sa.compare_substrings(0, 2, 2, 2);
    cout << "2. Comparing 'ab' and 'ac': " << (cmp == -1 ? "'ab' < 'ac'" : (cmp == 0 ? "==" : "'ab' > 'ac'")) << "\n";

    // 3. Count distinct substrings
    cout << "3. Distinct substrings in '" << text << "': " << sa.count_distinct_substrings() << "\n";

    // 4. Pattern matching
    string pattern = "aba";
    cout << "4. Occurrences of pattern '" << pattern << "': " << sa.count_pattern_occurrences(pattern) << "\n";
    
    auto range = sa.find_pattern_range(pattern);
    if (range.first != -1) {
        cout << "   Found at indices: ";
        for (int i = range.first; i <= range.second; i++) {
            cout << sa.sa[i] << " ";
        }
        cout << "\n";
    }

    // 5. Longest Repeated Substring
    cout << "5. Longest repeated substring: " << sa.longest_repeated_substring() << "\n";

    return 0;
}
