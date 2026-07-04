void gaussian_elimination(vector<vector<double>>& mat, int n) {
    for (int i = 0; i < n; i++) {
        // Partial pivoting
        int maxRow = i;
        for (int k = i + 1; k < n; k++)
            if (abs(mat[k][i]) > abs(mat[maxRow][i]))
                maxRow = k;

        swap(mat[i], mat[maxRow]);

        // Make leading coefficient = 1
        double lead = mat[i][i];
        for (int j = i; j <= n; j++)
            mat[i][j] /= lead;

        // Eliminate all rows below and above
        for (int k = 0; k < n; k++) {
            if (k != i) {
                double factor = mat[k][i];
                for (int j = i; j <= n; j++)
                    mat[k][j] -= factor * mat[i][j];
            }
        }
    }

    // Print result
    cout << fixed << setprecision(4);
    for (int i = 0; i < n; i++)
        cout << "Variable " << i + 1 << " = " << mat[i][n] << '\n';
}
