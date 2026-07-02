struct Node {
    Node* child[26];
    bool end;
    Node() {
        memset(child, NULL, sizeof(child));
        end = false;
    }
};

struct Trie {
    Node* root;
    Trie() {
        root = new Node();
    }
    void add(string s) {
        Node* cur = root;
        for (auto c : s) {
            if (!cur->child[c - 'a']) cur->child[c - 'a'] = new Node();
            cur = cur->child[c - 'a'];
        }
        cur->end = true;
    }
    bool find(string s) {
        Node* cur = root;
        for (auto c : s) {
            if (!cur->child[c - 'a']) return false;
            cur = cur->child[c - 'a'];
        }
        return cur->end;
    }
};
