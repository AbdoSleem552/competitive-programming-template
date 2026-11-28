// Define the maximum number of variables for the bitset size.
// The +1 accounts for the augmented column (the right side of the equations).
const int MAX_VARS = 1000; 

/**
 * Solves a system of linear equations over GF(2).
 * 
 * @param mat The augmented matrix representing the system.
 * @param n The number of equations (rows).
 * @param m The number of variables (columns, excluding the augmented column).
 * @param ans A bitset to store the final solution.
 * 
 * @return 0 if no solution, 1 if a unique solution, 2 if multiple solutions.
 */
int gaussianEliminationGF2(vector<bitset<MAX_VARS + 1>>& mat, int n, int m, bitset<MAX_VARS>& ans) {
    int r = 0;

    // Iterate through all variable columns
    for (int c = 0; c < m && r < n; ++c) {
        int pivot = r;
        
        while (pivot < n && !mat[pivot][c]) {
            pivot++;
        }

        if (pivot == n) {
            continue;
        }

        // Swap the pivot row into the current active row position
        swap(mat[r], mat[pivot]);

        for (int i = 0; i < n; ++i) {
            if (i != r && mat[i][c]) {
                mat[i] ^= mat[r]; // XOR replaces subtraction in GF(2)
            }
        }
        r++;
    }

    for (int i = r; i < n; ++i) {
        if (mat[i][m]) {
            return 0; // No solution
        }
    }

    // in each row corresponds to that variable's resolved value.
    for (int i = 0; i < r; ++i) {
        for (int c = 0; c < m; ++c) {
            if (mat[i][c]) {
                ans[c] = mat[i][m];
                break; // Move to the next equation
            }
        }
    }

    // If the number of pivot rows is strictly less than the number of variables,
    // we have free variables, meaning there are 2^(m - r) possible solutions.
    if (r < m) {
        return 2; // Multiple solutions
    }
    
    return 1; // Unique solution
}
