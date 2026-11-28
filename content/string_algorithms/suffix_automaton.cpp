struct State {
    int len, link;
    int next[26]; // Replaced map with a fixed array
};

const int MAXN = 2e5 + 5;
State st[2 * MAXN];
int sz, last;

void sa_init() {
    st[0].len = 0;
    st[0].link = -1;
    // Initialize the root node's transitions to -1 (meaning no transition)
    fill(begin(st[0].next), end(st[0].next), -1);
    sz = 1;
    last = 0;
}

void sa_extend(char ch) {
    int c = ch - 'a'; // Convert character to 0-25 index
    int cur = sz++;
    
    st[cur].len = st[last].len + 1;
    // Initialize the new state's transitions to -1
    fill(begin(st[cur].next), end(st[cur].next), -1);
    
    int p = last;

    // Follow suffix links until we find a state with a transition for 'c'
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
            int clone = sz++;
            st[clone].len = st[p].len + 1;
            st[clone].link = st[q].link;
            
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

bool is_substring(const string& s) {
    int v = 0;
    for (char ch : s) {
        int c = ch - 'a'; // Convert character to index
        // If the transition is -1, the character sequence doesn't exist
        if (st[v].next[c] == -1)
            return false;
        v = st[v].next[c];
    }
    return true;
}

ll count_different_substrings() {
    ll res = 0;
    for (int i = 1; i < sz; i++) {
        res += st[i].len - st[st[i].link].len;
    }
    return res;
}