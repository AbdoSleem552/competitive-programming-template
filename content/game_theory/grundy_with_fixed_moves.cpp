struct GrundyGame {
private:
    int prefix = -1, cycle = -1;
    int size;
    vector<int> Grundy;

    void computeGrundy(const vector<int>& moves) {
        vector<int> seen(moves.size() + 2, -1);
        
        for (int i = 0; i < size; i++) {
            for (int m : moves) {
                if (i >= m) {
                    int g = Grundy[i - m];
                    if (g < seen.size()) {
                        seen[g] = i; 
                    }
                }
            }
            int g = 0;
            while (g < seen.size() && seen[g] == i) g++;
            Grundy[i] = g;
        }
    }

    void find_cycle() {
        if (cycle != -1) return; 

        // CRITICAL FIX: We must require the pattern to successfully repeat 
        // for a large number of elements to avoid false positives.
        // Verifying over at least 1/3rd of the array is extremely safe.
        int required_matches = size / 3; 

        for (int len = 1; len <= size / 2; len++) {
            // We restrict 'start' so that the verification loop (start+len to size)
            // is FORCED to check at least 'required_matches' elements.
            for (int start = 0; start <= size - len - required_matches; start++) {
                bool found = true;
                
                for (int i = start + len; i < size; i++) {
                    if (Grundy[i] != Grundy[i - len]) {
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
    GrundyGame(int limit, const vector<int>& moves) {
        size = limit;
        Grundy.resize(size);
        computeGrundy(moves);
        find_cycle();
    }

    int compute(ll val) {
        if (val < size) return Grundy[val];
        assert(cycle != -1 && "Cycle not found! Increase the limit.");
        return Grundy[prefix + (val - prefix) % cycle];
    }
    
    // Helper to print cycle info for debugging
    void debug_info() {
        if (cycle != -1) {
            cout << "Found pattern! Prefix length: " << prefix << ", Cycle length: " << cycle << "\n";
        } else {
            cout << "No cycle found within limit " << size << "\n";
        }
    }
};