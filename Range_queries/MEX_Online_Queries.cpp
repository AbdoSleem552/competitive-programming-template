struct MEX {
    const static int N = 1e5 + 5;
    bitset<N> mex;
    vector<int> freq;

    MEX() : freq(N, 0) {
        mex.set();
    }
 
    void add(int x) {
        x--;
        if (x >= N) return;
        freq[x]++;
        if (freq[x] == 1) {
            mex.reset(x);
        }
    }
 
    void remove(int x) {
        x--;
        if (x >= N) return;
        freq[x]--;
        if (freq[x] == 0) {
            mex.set(x);
        }
    }
 
    int max_perm() {
        return mex._Find_first();
    }
};
