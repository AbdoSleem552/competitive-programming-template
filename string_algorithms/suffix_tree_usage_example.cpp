int main() {
    string str1 = "abracadabra";
    string str2 = "macadamia";

    pair<int, int> result = SuffixTree::LCS(str1, str2);

    int lcs_length = result.first;
    int start_index = result.second;

    string combined = str1 + (char)('z' + 1) + str2 + (char)('z' + 2);
    string lcs_string = combined.substr(start_index, lcs_length);

    cout << "String 1: " << str1 << "\n";
    cout << "String 2: " << str2 << "\n";
    cout << "----------------------\n";
    cout << "LCS Length: " << lcs_length << "\n";
    cout << "LCS Word:   " << lcs_string << "\n";

    return 0;
}
