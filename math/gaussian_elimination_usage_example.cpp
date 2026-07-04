void solve() {
    int n = 2; // number of equations
    int m = 2; // number of variables

    vector<vector<double>> matrix = {
        {2, 3,  8}, // 2x + 3y = 8
        {5, -1, 3}  // 5x - y = 3
    };

    vector<double> ans;
    int status = Gauss(matrix, ans);

    if (status == 1) {
        cout << "Unique solution found:\n";
        for (int i = 0; i < m; i++) {
            cout << "Variable " << i << " = " << ans[i] << '\n';
        }
    }
    else if (status == 2) {
        cout << "Infinite solutions.\n";
    }
    else if (status == -1) {
        cout << "No solution.\n";
    }
}