int main() {
    string s = "banana";
    vector<string> factors = duval_factorization(s);

    cout << "Lyndon Factorization of '" << s << "':\n";
    for (const string& w : factors) {
        cout << w << " ";
    }
    cout << "\n";
    // Output: b an an a 
    
    return 0;
}
