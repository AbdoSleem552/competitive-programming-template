const int ALPHABET_SIZE = 26;

struct State {
    int len, link;
    int next[ALPHABET_SIZE];
    
    int first_pos;      
    bool is_clone;      
    long long cnt;      
    long long paths;    
};

struct SuffixAutomaton {
    vector<State> st;
    int sz, last;
    vector<vector<int>> link_tree; 
    string processed_text; // Stores the concatenated text as we build

    SuffixAutomaton(int max_len) {
        st.assign(max_len * 2, State());
        link_tree.assign(max_len * 2, vector<int>());
        sz = 0;
        last = new_state();
        processed_text = "";
    }

    int new_state() {
        int cur = sz++;
        st[cur].len = 0;
        st[cur].link = -1;
        st[cur].cnt = 0;
        st[cur].first_pos = -1;
        st[cur].is_clone = false;
        st[cur].paths = 0;
        fill(begin(st[cur].next), end(st[cur].next), -1);
        return cur;
    }

    // Call this before adding a new independent string for Generalized SAM
    void reset_last() {
        last = 0; 
    }

    void extend(char ch) {
        processed_text += ch;
        int c = ch - 'a';
        int cur = new_state();
        st[cur].len = st[last].len + 1;
        st[cur].cnt = 1;
        st[cur].first_pos = processed_text.length() - 1; 
        st[cur].is_clone = false;

        int p = last;
        while (p != -1 && st[p].next[c] == -1) {
            st[p].next[c] = cur;
            p = st[p].link;
        }

        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = new_state();
                st[clone].len = st[p].len + 1;
                st[clone].link = st[q].link;
                st[clone].cnt = 0;
                st[clone].first_pos = st[q].first_pos; 
                st[clone].is_clone = true;             
                copy(begin(st[q].next), end(st[q].next), begin(st[clone].next));

                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }

    // Call ONCE after all characters/strings are inserted
    void build_helpers() {
        vector<pair<int, int>> order;
        for (int i = 1; i < sz; i++) {
            order.push_back({st[i].len, i});
            link_tree[st[i].link].push_back(i);
        }
        
        sort(order.begin(), order.end(), greater<pair<int, int>>());

        for (auto& p : order) {
            int cur = p.second;
            int link = st[cur].link;
            if (link != -1) st[link].cnt += st[cur].cnt;
        }

        for (int i = 0; i < sz; i++) st[i].paths = 1; 
        for (auto& p : order) {
            int u = p.second;
            for (int c = 0; c < ALPHABET_SIZE; c++) {
                if (st[u].next[c] != -1) {
                    st[u].paths += st[st[u].next[c]].paths;
                }
            }
        }
        st[0].paths = 0; 
        for (int c = 0; c < ALPHABET_SIZE; c++) {
            if (st[0].next[c] != -1) st[0].paths += st[st[0].next[c]].paths;
        }
    }

    // =========================================================
    // 1. Longest Common Substring
    // =========================================================
    string get_lcs(const string& T) {
        int v = 0, l = 0, best = 0, best_pos = 0;
        for (int i = 0; i < T.length(); i++) {
            int c = T[i] - 'a';
            while (v != 0 && st[v].next[c] == -1) {
                v = st[v].link;
                l = st[v].len;
            }
            if (st[v].next[c] != -1) {
                v = st[v].next[c];
                l++;
            }
            if (l > best) {
                best = l;
                best_pos = i;
            }
        }
        return T.substr(best_pos - best + 1, best);
    }

    // =========================================================
    // 2. First Occurrence Index
    // =========================================================
    int get_first_occurrence(const string& p) {
        int v = 0;
        for (char ch : p) {
            int c = ch - 'a';
            if (st[v].next[c] == -1) return -1;
            v = st[v].next[c];
        }
        return st[v].first_pos - p.length() + 1;
    }

    // =========================================================
    // 3. All Occurrences Indices
    // =========================================================
    void dfs_link_tree(int u, int pattern_len, vector<int>& res) {
        if (!st[u].is_clone) res.push_back(st[u].first_pos - pattern_len + 1);
        for (int v : link_tree[u]) dfs_link_tree(v, pattern_len, res);
    }

    vector<int> get_all_occurrences(const string& p) {
        int v = 0;
        for (char ch : p) {
            int c = ch - 'a';
            if (st[v].next[c] == -1) return {};
            v = st[v].next[c];
        }
        vector<int> res;
        dfs_link_tree(v, p.length(), res);
        sort(res.begin(), res.end());
        return res;
    }

    // =========================================================
    // 4. Count Exact Number of Occurrences
    // =========================================================
    long long get_occurrence_count(const string& p) {
        int v = 0;
        for (char ch : p) {
            int c = ch - 'a';
            if (st[v].next[c] == -1) return 0;
            v = st[v].next[c];
        }
        return st[v].cnt;
    }

    // =========================================================
    // 5. Lexicographically k-th Distinct Substring
    // =========================================================
    string get_kth_substring(long long k) {
        if (k > st[0].paths) return "-1"; 
        string res = "";
        int v = 0;
        while (k > 0) {
            for (int c = 0; c < ALPHABET_SIZE; c++) {
                if (st[v].next[c] != -1) {
                    int nxt = st[v].next[c];
                    if (k <= st[nxt].paths) { 
                        res += (char)('a' + c);
                        k--; 
                        v = nxt;
                        break;
                    } else {
                        k -= st[nxt].paths; 
                    }
                }
            }
        }
        return res;
    }

    // =========================================================
    // 6. Shortest Non-Appearing Substring
    // =========================================================
    string get_shortest_non_appearing() {
        queue<pair<int, string>> q;
        q.push({0, ""});
        while (!q.empty()) {
            auto [v, s] = q.front();
            q.pop();
            for (int c = 0; c < ALPHABET_SIZE; c++) {
                if (st[v].next[c] == -1) return s + (char)('a' + c);
                q.push({st[v].next[c], s + (char)('a' + c)});
            }
        }
        return "";
    }

    // =========================================================
    // 7. Longest Repeating Substring
    // =========================================================
    string get_longest_repeating_substring(int min_occurrences = 2) {
        int max_len = 0, best_state = -1;
        for (int i = 1; i < sz; i++) {
            if (st[i].cnt >= min_occurrences && st[i].len > max_len) {
                max_len = st[i].len;
                best_state = i;
            }
        }
        if (best_state == -1) return "";
        return processed_text.substr(st[best_state].first_pos - max_len + 1, max_len);
    }

    // =========================================================
    // 8. Smallest Cyclic Shift
    // Requires building SAM with (S + S)
    // =========================================================
    string get_smallest_cyclic_shift(int original_length) {
        int v = 0;
        string res = "";
        for (int i = 0; i < original_length; i++) {
            for (int c = 0; c < ALPHABET_SIZE; c++) {
                if (st[v].next[c] != -1) {
                    res += (char)('a' + c);
                    v = st[v].next[c];
                    break;
                }
            }
        }
        return res;
    }
};
