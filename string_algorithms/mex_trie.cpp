struct Node {
    Node* child[2];
    int distinct_count; // How many UNIQUE numbers are in this subtree

    Node() {
        child[0] = child[1] = nullptr;
        distinct_count = 0;
    }
};

class MEXTrie {
private:
    Node* root;
    const int MAX_BIT = 29; // Enough for numbers up to 10^9

public:
    MEXTrie() {
        root = new Node();
    }
    // Insert number into the trie
    void insert(int num) {
        Node* curr = root;
        for (int i = MAX_BIT; i >= 0; --i) {
            int b = (num >> i) & 1;
            if (!curr->child[b]) {
                curr->child[b] = new Node();
            }
            curr = curr->child[b];
            curr->distinct_count++;
        }
    }

    // Queries the MEX of the set if all elements were XORed by 'xor_val'
    int query_mex(int xor_val) {
        Node* curr = root;
        int mex = 0;
        for (int i = MAX_BIT; i >= 0; --i) {
            if (!curr) break;
            int b = (xor_val >> i) & 1;
            int max_capacity = 1 << i; 
            int child_count = curr->child[b] ? curr->child[b]->distinct_count : 0;
            if (child_count == max_capacity) {
                mex |= (1 << i);
                curr = curr->child[1 - b]; 
            } else {
                curr = curr->child[b];
            }
        }
        return mex;
    }
};
