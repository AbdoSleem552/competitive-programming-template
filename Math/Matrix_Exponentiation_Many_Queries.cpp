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
struct matrixExpoQueryies {
    private:
    int n, bits;
    vector<vector<vector<int>>>dp;
    void init() {
        for (int i = 1; i < bits; i++) {
            dp[i] = matrix_mul(dp[i-1], dp[i-1]);
        }
    };
    public:
    matrixExpoQueryies(vector<vector<int>>matrix, int _bits = 32) {
        bits = _bits;
        n = matrix.size();
        dp.resize(bits, vector<vector<int>>(n, vector<int>(n, 0)));
        dp[0] = matrix;
        init();
    }
    vector<int> query_row(int row, int power) { // indexed 0
        vector<int> vec(n, 0);
        vec[row] = 1;
        for (int bit = 0; bit < bits; bit++) {
            if (power & (1 << bit)) {
                vector<int> new_vec(n, 0);
                for (int i_node = 0; i_node < n; i_node++) {
                    if (vec[i_node] == 0) continue;
                    for (int j_node = 0; j_node < n; j_node++) {
                        new_vec[j_node] = (new_vec[j_node] + (ll)vec[i_node] * dp[bit][i_node]
[j_node]) % mod;
                    }
                }
                vec = move(new_vec);
            }
        }
        return vec;
    }
};
