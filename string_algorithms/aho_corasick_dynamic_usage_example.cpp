/*
add_word:
    Amortized time (*@ \smash{\raisebox{1.2ex}{$\mathcal{O}(L \log K \log \Sigma)$}} @*)

get_count:
    Worst Case (*@ \smash{\raisebox{1.2ex}{$\mathcal{O}(L \log K \log \Sigma)$}} @*)
*/
int main() {
    int i, j, k, n, m;
    cin >> n;
    for(int i = 0; i < n; i++)
        cin >> s[i];
    aho.clear();
    for(int i = 0; i < n; i++) {
        aho.add_word(s[i]);
        cout << aho.get_count("abcde") << endl;
    }
    return 0;
}
