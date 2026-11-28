int main() {
    // Example Setup:
    // x1 ^ x2 = 1
    // x1 ^ x3 = 0
    // x1 ^ x2 ^ x3 = 1
    
    int n = 3; // 3 equations
    int m = 3; // 3 variables
    
    vector<bitset<MAX_VARS + 1>> mat(n);
    
    // Equation 1: 1 1 0 | 1
    mat[0][0] = 1; mat[0][1] = 1; mat[0][2] = 0; mat[0][3] = 1; 
    
    // Equation 2: 1 0 1 | 0
    mat[1][0] = 1; mat[1][1] = 0; mat[1][2] = 1; mat[1][3] = 0; 
    
    // Equation 3: 1 1 1 | 1
    mat[2][0] = 1; mat[2][1] = 1; mat[2][2] = 1; mat[2][3] = 1;
    
    bitset<MAX_VARS> ans;
    
    int result = gaussianEliminationGF2(mat, n, m, ans);
    
    if (result == 0) {
        cout << "No solution exists.\n";
    } else if (result == 2) {
        cout << "Multiple solutions exist.\n";
    } else {
        cout << "Unique solution found:\n";
        for (int i = 0; i < m; ++i) {
            cout << "x" << i + 1 << " = " << ans[i] << "\n";
        }
    }

    return 0;
}
