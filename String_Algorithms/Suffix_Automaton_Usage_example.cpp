int main() {
    string s;
    cin >> s;
    sa_init();
    for (char c : s)
        sa_extend(c);

    cout << "Total distinct substrings: " << count_different_substrings() << '\n';

    string query;
    while (cin >> query) {
         cout << (is_substring(query) ? "Yes" : "No") << '\n';
     }
    return 0;
}
