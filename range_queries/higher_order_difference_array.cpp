void add(vector<ll>& A, int L, int R, int iter) {
    int len = R - L + 1;
    A[L]++;
    for (int j = 0; j < iter && R + 1 + j < A.size(); j++) {
        ll val = nCr(len + j - 1, j) * nCr(len + iter - 1, iter - 1 - j);
        if (j % 2 == 0) A[R + 1 + j] -= val;
        else            A[R + 1 + j] += val;
    }
}
