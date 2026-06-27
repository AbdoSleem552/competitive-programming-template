struct grundy {
    private:
    int prefix = -1, cycle = -1;
    int size;
    vector<int> Grundy;

    void computeGrundy(vector<int>&moves) {
        for (int i = 0; i < size; i++) {
            set<int> next;
            for (int m : moves) {
                if (i >= m)
                    next.insert(Grundy[i - m]);
            }
            int g = 0;
            while (next.count(g)) g++;
            Grundy[i] = g;
        }
    }
    void find_cycle() {
        static bool done = false;
        if (done) return;
        done = true;
        for (int len = 2; len <= size; len++) {
            for (int start = 2; start < size - len; start++) {
                bool found = true;
                for (int i = 0; i < len; i++) {
                    if (Grundy[start + i] != Grundy[start + len + i]) {
                        found = false;
                        break;
                    }
                }
                if (found) {
                    prefix = start;
                    cycle = len;
                    return;
                }
            }
        }
    }
    public:
    grundy(int max, vector<int>moves) {
        size = max;
        Grundy.resize(max);
        computeGrundy(moves);
    }
    int compute(ll val) {
        if (val < prefix + cycle) return Grundy[val];
        find_cycle();
        return Grundy[prefix + (val - prefix) % cycle];
    }

};
