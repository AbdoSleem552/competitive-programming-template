struct SuffixTree {
    enum { ALPHA = 28 }; // ALPHA is 28 for LCS delimiters
    
    int toi(char c) { return c - 'a'; }
    
    string a;
    int v = 0, q = 0, m = 2;
    
    // Vectors for dynamic memory
    vector<vector<int>> t;
    vector<int> l, r, p, s;
    
    void ukkadd(int i, int c) { 
    suff:
        if (r[v] <= q) {
            if (t[v][c] == -1) { 
                t[v][c] = m; l[m] = i;
                p[m++] = v; v = s[v]; q = r[v]; 
                goto suff; 
            }
            v = t[v][c]; q = l[v];
        }
        if (q == -1 || c == toi(a[q])) {
            q++; 
        } else {
            l[m+1] = i; p[m+1] = m; l[m] = l[v]; r[m] = q;
            p[m] = p[v]; t[m][c] = m + 1; t[m][toi(a[q])] = v;
            l[v] = q; p[v] = m; t[p[m]][toi(a[l[m]])] = m;
            v = s[p[m]]; q = l[m];
            
            while (q < r[m]) { 
                v = t[v][toi(a[q])]; q += r[v] - l[v]; 
            }
            if (q == r[m]) s[m] = v; 
            else s[m] = m + 2;
            
            q = r[v] - (q - r[m]); m += 2; 
            goto suff;
        }
    }
    
    SuffixTree(string a) : a(a) {
        // A Suffix Tree has at most 2 * length + 1 nodes. 
        // We add 10 as a safety buffer.
        int N = 2 * (int)a.size() + 10;
        
        // Dynamically allocate memory based on input size
        t.assign(N, vector<int>(ALPHA, -1));
        l.assign(N, 0);
        r.assign(N, (int)a.size());
        p.assign(N, 0);
        s.assign(N, 0);
        
        fill(t[1].begin(), t[1].end(), 0);
        s[0] = 1; l[0] = l[1] = -1; r[0] = r[1] = p[0] = p[1] = 0;
        
        for (int i = 0; i < (int)a.size(); ++i) {
            ukkadd(i, toi(a[i]));
        }
    }
    
    pair<int, int> best; // {length, starting_index}
    
    int lcs(int node, int i1, int i2, int olen) {
        if (l[node] <= i1 && i1 < r[node]) return 1;
        if (l[node] <= i2 && i2 < r[node]) return 2;
        
        int mask = 0, len = node ? olen + (r[node] - l[node]) : 0;
        
        for (int c = 0; c < ALPHA; ++c) {
            if (t[node][c] != -1) {
                mask |= lcs(t[node][c], i1, i2, len);
            }
        }
        
        if (mask == 3) {
            best = max(best, {len, r[node] - len});
        }
            
        return mask;
    }
    
    static pair<int, int> LCS(string s, string t) {
        SuffixTree st(s + (char)('z' + 1) + t + (char)('z' + 2));
        st.lcs(0, (int)s.size(), (int)s.size() + 1 + (int)t.size(), 0);
        return st.best;
    }
};
