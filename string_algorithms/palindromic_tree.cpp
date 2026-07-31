struct Node {
    int len;         // Length of the palindrome represented by this node
    int link;        // Suffix link: points to the longest palindromic suffix
    int cnt;         // Number of occurrences of this palindrome
    int next[26];    // Transitions (edges to new palindromes)
};

struct Eertree {
    vector<Node> tree;
    string s;
    int curr; // Node of the longest palindromic suffix of the processed prefix
    int sz;   // Total number of nodes

    Eertree(int max_len) {
        tree.resize(max_len + 2);
        s = "";
        
        // Initialize Root 0 (Even length, length 0)
        tree[0].len = 0;
        tree[0].link = 1; // Suffix link of Root 0 points to Root 1
        
        // Initialize Root 1 (Odd length, length -1)
        tree[1].len = -1;
        tree[1].link = 1; // Suffix link of Root 1 points to itself
        
        sz = 2;   // We have 2 nodes initially
        curr = 0; // Start at Root 0
    }

    // Finds the largest palindromic suffix of the current string that 
    // can be expanded by appending character c.
    int get_link(int v) {
        int len = s.length();
        
        while (len - tree[v].len - 2 < 0 || s[len - tree[v].len - 2] != s[len - 1]) {
            v = tree[v].link;
        }
        return v;
    }

    // Add a character to the Eertree
    void add_char(char c) {
        s += c;
        int c_idx = c - 'a';

        int p = get_link(curr);

        // If this exact palindrome doesn't exist yet, create it!
        if (tree[p].next[c_idx] == 0) {
            int new_node = sz++;
            tree[new_node].len = tree[p].len + 2;
            if (tree[new_node].len == 1) {
                tree[new_node].link = 0;
            } else {
                tree[new_node].link = tree[get_link(tree[p].link)].next[c_idx];
            }
            
            tree[p].next[c_idx] = new_node;
        }

        curr = tree[p].next[c_idx];
        tree[curr].cnt++;
    }

    // Propagate the occurrence counts down the suffix links
    // Must be called AFTER the entire string is processed!
    void count_occurrences() {
        // Traverse backwards to ensure parents get counts from their children
        for (int i = sz - 1; i > 1; i--) {
            tree[tree[i].link].cnt += tree[i].cnt;
        }
    }
};
