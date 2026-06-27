int main() {
    string s;
    cin >> s;
    int n;
    cin >> n;
    vector<string>pat(n+1);
    vector<int>k(n+1), len(n+1);
    for (int i=1; i<=n; i++) {
        cin >> k[i] >> pat[i];
        len[i] = pat[i].size();
        add(pat[i], i);
    }
    build();
    vector<vector<int>>res = find_matches(s, len);
}
