const int mod = 1e9 + 7;
ll add(ll a, ll b) {
    return (a + b) % mod;
}
ll mul(ll a, ll b) {
    return a * b % mod;
}
vector<vector<int>> matrix_mul(const vector<vector<int>>& A, const vector<vector<int>>& B) {
    int rowsA = A.size();
    int colsA = A[0].size();
    int colsB = B[0].size();
    vector<vector<int>> result(rowsA, vector<int>(colsB, 0));
    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            for (int k = 0; k < colsA; k++) {
                result[i][j] = add(result[i][j], mul(A[i][k] , B[k][j]));
            }
        }
    }
    return result;
}
vector<vector<int>> matrix_power(vector<vector<int>> base, int exp) {
    int n = base.size();
    vector<vector<int>> result(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) result[i][i] = 1;
    while (exp > 0) {
        if (exp & 1) result = matrix_mul(result, base);
        base = matrix_mul(base, base);
        exp >>= 1;
    }
    return result;
}
