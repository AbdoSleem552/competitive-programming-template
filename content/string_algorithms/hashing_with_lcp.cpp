struct Hash {
    string s; // Store the original string for character comparisons

    Hash(string& str) {
        s = str;
        // Same
    }

    // ---------------- NEW FUNCTIONS ----------------

    // 1. LCP of substrings starting at index i and index j in the SAME string
    // Time Complexity: O(log N)
    int lcp(int i, int j) {
        int l = 1, r = min((int)s.size() - i, (int)s.size() - j), ans = 0;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (get(i, i + mid - 1) == get(j, j + mid - 1)) {
                ans = mid;
                l = mid + 1; // Try to find a longer match
            } else {
                r = mid - 1;
            }
        }
        return ans;
    }

    // 2. LCP of substring at index i in THIS string, and index j in ANOTHER string
    // Time Complexity: O(log N)
    int lcp(int i, Hash& other, int j) {
        int l = 1, r = min((int)s.size() - i, (int)other.s.size() - j), ans = 0;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (get(i, i + mid - 1) == other.get(j, j + mid - 1)) {
                ans = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        return ans;
    }

    // 3. Lexicographically compare s[l1...r1] and s[l2...r2]
    // Returns true if substring 1 is strictly less than substring 2
    // Time Complexity: O(log N)
    bool is_less(int l1, int r1, int l2, int r2) {
        int len1 = r1 - l1 + 1;
        int len2 = r2 - l2 + 1;
        int common = lcp(l1, l2);

        // If they match completely up to the end of the shorter string
        if (common >= min(len1, len2)) {
            return len1 < len2;
        }

        // Otherwise, compare the first character where they differ
        return s[l1 + common] < s[l2 + common];
    }
};
