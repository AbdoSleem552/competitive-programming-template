struct SuffixArray {
    string s;
    int n;
    vector<int> sa, rnk, lcp;

    // Sparse table for O(1) range-min on LCP
    vector<vector<int>> sparse;
    vector<int> lg;

    vector<vector<int>> sparse_sa;       // For Range Min (First Occurrence)
    vector<vector<int>> sparse_sa_max;   // For Range Max (Last Occurrence)

    SuffixArray(const string& text) : s(text + "$"), n(text.size() + 1) {
        build_sa();
        build_lcp();
        build_sparse();
    }

    void build_sa() {
        const int alphabet = 256;
        sa.resize(n);
        rnk.resize(n);
        vector<int> cnt(max(alphabet, n), 0), pn(n), cn(n);

        for (int i = 0; i < n; i++) cnt[(unsigned char)s[i]]++;
        for (int i = 1; i < alphabet; i++) cnt[i] += cnt[i - 1];
        for (int i = 0; i < n; i++) sa[--cnt[(unsigned char)s[i]]] = i;

        rnk[sa[0]] = 0;
        int classes = 1;
        for (int i = 1; i < n; i++) {
            if (s[sa[i]] != s[sa[i - 1]]) classes++;
            rnk[sa[i]] = classes - 1;
        }

        for (int h = 0; (1 << h) < n; h++) {
            for (int i = 0; i < n; i++) {
                pn[i] = sa[i] - (1 << h);
                if (pn[i] < 0) pn[i] += n;
            }
            fill(cnt.begin(), cnt.begin() + classes, 0);
            for (int i = 0; i < n; i++) cnt[rnk[pn[i]]]++;
            for (int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
            for (int i = n - 1; i >= 0; i--) sa[--cnt[rnk[pn[i]]]] = pn[i];

            cn[sa[0]] = 0;
            classes = 1;
            for (int i = 1; i < n; i++) {
                pair<int,int> cur  = {rnk[sa[i]],   rnk[(sa[i]   + (1 << h)) % n]};
                pair<int,int> prev = {rnk[sa[i-1]], rnk[(sa[i-1] + (1 << h)) % n]};
                if (cur != prev) classes++;
                cn[sa[i]] = classes - 1;
            }
            rnk.swap(cn);
        }
    }

    // Kasai's algorithm: O(N)
    void build_lcp() {
        lcp.assign(n, 0);
        int h = 0;
        for (int i = 0; i < n; i++) {
            if (rnk[i] > 0) {
                int j = sa[rnk[i] - 1];
                while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
                lcp[rnk[i]] = h;
                if (h > 0) h--;
            }
        }
    }

    // Sparse table on LCP for O(1) range-min queries
    void build_sparse() {
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;

        int LOG = lg[n] + 1;
        sparse.assign(LOG, vector<int>(n));
        sparse_sa.assign(LOG, vector<int>(n));
        sparse_sa_max.assign(LOG, vector<int>(n));

        sparse[0] = lcp;
        sparse_sa[0] = sa;
        sparse_sa_max[0] = sa;

        for (int j = 1; j < LOG; j++) {
            for (int i = 0; i + (1 << j) <= n; i++) {
                sparse[j][i] = min(sparse[j-1][i], sparse[j-1][i + (1 << (j-1))]);
                sparse_sa[j][i] = min(sparse_sa[j-1][i], sparse_sa[j-1][i + (1 << (j-1))]);
                sparse_sa_max[j][i] = max(sparse_sa_max[j-1][i], sparse_sa_max[j-1][i + (1 << (j-1))]);
            }
        }
    }

    int query_min(int l, int r) {
        int k = lg[r - l + 1];
        return min(sparse[k][l], sparse[k][r - (1 << k) + 1]);
    }

    int query_sa_max(int l, int r) {
        int k = lg[r - l + 1];
        return max(sparse_sa_max[k][l], sparse_sa_max[k][r - (1 << k) + 1]);
    }

    // =========================================================
    // 1. LCP of two suffixes starting at positions i and j
    //    O(1) per query after O(N log N) build
    // =========================================================
    int get_lcp(int i, int j) {
        if (i == j) return n - 1 - i; // same suffix, exclude '$'
        int ri = rnk[i], rj = rnk[j];
        if (ri > rj) swap(ri, rj);
        return query_min(ri + 1, rj);
    }

    // =========================================================
    // 2. Compare two substrings in O(1)
    //    s[a..a+la-1] vs s[b..b+lb-1]
    //    Returns -1, 0, or 1
    // =========================================================
    int compare_substrings(int a, int la, int b, int lb) {
        int common = get_lcp(a, b);
        if (common >= la && common >= lb) return la == lb ? 0 : (la < lb ? -1 : 1);
        if (common >= la) return -1;
        if (common >= lb) return 1;
        return rnk[a] < rnk[b] ? -1 : 1;
    }

    // =========================================================
    // 3. Count distinct substrings: O(N)
    //    Sum of (len - lcp[i]) for each suffix, minus the '$'
    // =========================================================
    long long count_distinct_substrings() {
        long long total = 0;
        for (int i = 1; i < n; i++) // skip '$' suffix at rank 0
            total += (sa[i] < n - 1 ? (n - 1 - sa[i]) - lcp[i] : 0);
        return total;
    }

    // =========================================================
    // 4. Find the SA range [lo, hi] where pattern P occurs
    //    O(|P| * log N) via two binary searches
    //    Returns {-1, -1} if not found
    // =========================================================
    pair<int,int> find_pattern_range(const string& p) {
        int m = p.size();
        // Lower bound
        int lo = 1, hi = n - 1, left = -1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            int cmp = s.compare(sa[mid], m, p);
            if (cmp >= 0) { hi = mid - 1; if (cmp == 0) left = mid; }
            else lo = mid + 1;
        }
        if (left == -1) return {-1, -1};

        // Upper bound
        lo = left; hi = n - 1;
        int right = left;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            int cmp = s.compare(sa[mid], m, p);
            if (cmp <= 0) { lo = mid + 1; if (cmp == 0) right = mid; }
            else hi = mid - 1;
        }
        return {left, right};
    }

    // =========================================================
    // 5. Count pattern occurrences: O(|P| * log N)
    // =========================================================
    int count_pattern_occurrences(const string& p) {
        auto [l, r] = find_pattern_range(p);
        return l == -1 ? 0 : r - l + 1;
    }

    // =========================================================
    // 6. Longest Repeated Substring: O(N)
    //    The substring that appears >= 2 times with max length
    // =========================================================
    string longest_repeated_substring() {
        int best = 0, idx = 0;
        for (int i = 1; i < n; i++) {
            if (lcp[i] > best) {
                best = lcp[i];
                idx = sa[i];
            }
        }
        return best == 0 ? "" : s.substr(idx, best);
    }

    int query_sa_min(int l, int r) {
        int k = lg[r - l + 1];
        return min(sparse_sa[k][l], sparse_sa[k][r - (1 << k) + 1]);
    }

    pair<int, int> get_sa_range(int l, int r) {
        int len = r - l + 1;
        int rank_pos = rnk[l];
        
        int left_bound = rank_pos;
        int low = 1, high = rank_pos - 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            if (query_min(mid + 1, rank_pos) >= len) {
                left_bound = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        
        int right_bound = rank_pos;
        low = rank_pos + 1, high = n - 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            if (query_min(rank_pos + 1, mid) >= len) {
                right_bound = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return {left_bound, right_bound};
    }

    // =========================================================
    // 7. Get First Occurrence of Substring S[l..r]
    //    O(log N) using Binary Search + RMQ
    // =========================================================
    int get_first_occurrence(int l, int r) {
        auto [left, right] = get_sa_range(l, r);
        return query_sa_min(left, right);
    }

    // =========================================================
    // 8. Get Last Occurrence of Substring S[l..r]
    //    O(log N) using Binary Search + Max RMQ
    // =========================================================
    int get_last_occurrence(int l, int r) {
        auto [left, right] = get_sa_range(l, r);
        return query_sa_max(left, right);
    }

    // =========================================================
    // 9. Get Occurrence Count of Substring S[l..r]
    //    O(log N)
    // =========================================================
    int get_occurrence_count(int l, int r) {
        auto [left, right] = get_sa_range(l, r);
        return right - left + 1;
    }

    // =========================================================
    // 10. Get ALL starting positions of S[l..r]
    //    O(log N + C) where C is the number of occurrences.
    // =========================================================
    vector<int> get_all_occurrences(int l, int r) {
        auto [left, right] = get_sa_range(l, r);
        vector<int> occs;
        occs.reserve(right - left + 1);
        for (int i = left; i <= right; i++) {
            occs.push_back(sa[i]);
        }
        // Optional: sort(occs.begin(), occs.end()) if you need them in text order
        return occs;
    }
};
