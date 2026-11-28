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

    // for depend on build_lifting
    vector<int> pref_state;        // Stores the state ID for each prefix of the string
    vector<vector<int>> up;        // Binary lifting table
    vector<int> depth;             // Depth in the suffix-link tree (root = 0)
    const int LOG = 20;            // Enough for strings up to length 10^6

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

    // =========================================================
    // 9. Distinct Counts Per Frequency
    // =========================================================
    vector<pair<ll, ll>> get_distinct_counts_per_frequency() {
        unordered_map<ll, ll> freq;
        vector<pair<ll, ll>> res;
        for (int i = 1; i < sz; i++) {
            ll distinct_in_state = st[i].len - st[st[i].link].len;
            ll occurrences = st[i].cnt;
            freq[occurrences] += distinct_in_state;
        }
        for (auto &it : freq) res.emplace_back(it.first, it.second);
        return res;
    }
    // =========================================================
    // 10. Build Binary Lifting (independent of build_helpers)
    // =========================================================
    // pref_state[i] = the SAM state that represents the prefix s[0..i]
    // Only requires that all characters have been extended via extend().
    // Does NOT require build_helpers() to be called first.

    // Recursive helper: fills up[u][*] and depth[u] lazily.
    void compute_lifting(int u, vector<bool>& vis) {
        if (vis[u]) return; // Already computed

        int p = max(0, st[u].link); // Parent is the suffix link (root's link becomes 0)
        compute_lifting(p, vis);    // Recursively ensure parent is built first

        depth[u] = depth[p] + 1;
        up[u][0] = p;
        for (int i = 1; i < LOG; i++) {
            up[u][i] = up[up[u][i-1]][i-1];
        }

        vis[u] = true;
    }

    void build_lifting() {
        // Build pref_state by replaying the string through the automaton
        pref_state.resize(processed_text.size());
        int v = 0;
        for (int i = 0; i < (int)processed_text.size(); i++) {
            v = st[v].next[processed_text[i] - 'a'];
            pref_state[i] = v;
        }

        up.assign(sz, vector<int>(LOG, 0));
        depth.assign(sz, 0);
        vector<bool> vis(sz, false);

        vis[0] = true; // Base case: the root node is fully computed

        // Compute lifting tables for every state lazily
        for (int i = 1; i < sz; i++) {
            compute_lifting(i, vis);
        }
    }

    // =========================================================
    // 11. Get canonical SAM state for substring s[l..r]
    // Requires: build_lifting()
    // Returns -1 if indices are invalid.
    // =========================================================
    int get_state(int l, int r) {
        if (l > r || r >= (int)pref_state.size() || l < 0) return -1;

        int len = r - l + 1;
        int u = pref_state[r];

        for (int i = LOG - 1; i >= 0; i--) {
            if (st[up[u][i]].len >= len) {
                u = up[u][i];
            }
        }
        return u;
    }

    // =========================================================
    // 12. First Occurrence of Substring s[l..r]
    // Requires: build_lifting()
    // =========================================================
    int get_first_occurrence(int l, int r) {
        int u = get_state(l, r);
        if (u == -1) return -1;
        return st[u].first_pos - (r - l + 1) + 1;
    }

    // =========================================================
    // 13. Occurrence Count of Substring s[l..r]
    // Requires: build_lifting() + build_helpers() (for cnt)
    // =========================================================
    long long get_occurrence_count(int l, int r) {
        int u = get_state(l, r);
        if (u == -1) return 0;
        return st[u].cnt;
    }

    // DFS helper for get_all_occurrences(int, int)
    void dfs_occ(int u, int len, vector<int>& res) {
        if (!st[u].is_clone) res.push_back(st[u].first_pos - len + 1);
        for (int v : link_tree[u]) dfs_occ(v, len, res);
    }

    // =========================================================
    // 14. All Occurrences of Substring s[l..r]
    // Requires: build_lifting() + build_helpers() (for link_tree)
    // =========================================================
    vector<int> get_all_occurrences(int l, int r) {
        int u = get_state(l, r);
        if (u == -1) return {};
        vector<int> res;
        dfs_occ(u, r - l + 1, res);
        sort(res.begin(), res.end());
        return res;
    }

    // =========================================================
    // 15. Equality Check: s[l1..r1] == s[l2..r2]
    // Requires: build_lifting()
    // =========================================================
    bool are_substrings_equal(int l1, int r1, int l2, int r2) {
        int len1 = r1 - l1 + 1;
        int len2 = r2 - l2 + 1;
        if (len1 != len2) return false;
        if (len1 <= 0) return true;
        return get_state(l1, r1) == get_state(l2, r2);
    }

    // =========================================================
    // 16. LCA in the Suffix-Link Tree
    // Requires: build_lifting()
    // =========================================================
    int get_lca(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        int diff = depth[u] - depth[v];

        for (int i = 0; i < LOG; i++) {
            if ((diff >> i) & 1) u = up[u][i];
        }
        if (u == v) return u;

        for (int i = LOG - 1; i >= 0; i--) {
            if (up[u][i] != up[v][i]) {
                u = up[u][i];
                v = up[v][i];
            }
        }
        return up[u][0];
    }

    // =========================================================
    // 17. LCS of two prefixes s[0..r1] and s[0..r2]
    // Requires: build_lifting()
    // Returns st[lca].len where lca is the LCA of the two states.
    // =========================================================
    int get_lcs_of_prefixes(int r1, int r2) {
        if (r1 < 0 || r2 < 0) return 0;
        int u = pref_state[r1];
        int v = pref_state[r2];
        int lca = get_lca(u, v);
        return st[lca].len;
    }

    // =========================================================
    // 18. LCS of two substrings s[l1..r1] and s[l2..r2]
    // Requires: build_lifting()
    // =========================================================
    int get_lcs_of_substrings(int l1, int r1, int l2, int r2) {
        int max_possible_lcs = get_lcs_of_prefixes(r1, r2);
        int len1 = r1 - l1 + 1;
        int len2 = r2 - l2 + 1;
        return min({max_possible_lcs, len1, len2});
    }

    // =========================================================
    // 19. LCP of Two Substrings s[l1..r1] and s[l2..r2]
    // Requires: build_lifting()
    // =========================================================
    int get_lcp(int l1, int r1, int l2, int r2) {
        int len1 = r1 - l1 + 1;
        int len2 = r2 - l2 + 1;
        int min_len = min(len1, len2);

        int low = 0, high = min_len, lcp = 0;

        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (mid == 0 || are_substrings_equal(l1, l1 + mid - 1, l2, l2 + mid - 1)) {
                lcp = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return lcp;
    }

    // =========================================================
    // 20. Compare Two Substrings Lexicographically
    // Requires: build_lifting()
    // Returns -1, 0, or 1.
    // =========================================================
    int compare_substrings(int l1, int r1, int l2, int r2) {
        int len1 = r1 - l1 + 1;
        int len2 = r2 - l2 + 1;

        int lcp = get_lcp(l1, r1, l2, r2);

        if (lcp == min(len1, len2)) {
            if (len1 == len2) return 0;
            return len1 < len2 ? -1 : 1;
        }

        char c1 = processed_text[l1 + lcp];
        char c2 = processed_text[l2 + lcp];
        return c1 < c2 ? -1 : 1;
    }
};
