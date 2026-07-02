int main() {
    int n;
    cout << "Enter number of variables: ";
    cin >> n;
    vector<vector<double>> mat(n, vector<double>(n + 1));
    cout << "Enter coefficients and constants for each equation:\n";
    for (int i = 0; i < n; i++) {
        cout << "Equation " << i + 1 << ":\n";
        for (int j = 0; j <= n; j++) {
            cin >> mat[i][j];
        }
    }
    gaussian_elimination(mat, n);
    return 0;
}
