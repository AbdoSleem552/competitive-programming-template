// Time O(N * N^(2/3)) = O(N^(5/3))
struct MosUpdates {
    static int BLOCK_SIZE;

    struct Query {
        int l, r, t, id;
        bool operator<(const Query& other) const {
            int l_block = l / BLOCK_SIZE;
            int other_l_block = other.l / BLOCK_SIZE;
            if (l_block != other_l_block) return l_block < other_l_block;
            
            int r_block = r / BLOCK_SIZE;
            int other_r_block = other.r / BLOCK_SIZE;
            if (r_block != other_r_block) return r_block < other_r_block;
            
            return t < other.t;
        }
    };

    struct Update {
        int pos, val;
    };

    int n;
    vector<int> a;
    vector<Query> queries;
    vector<Update> updates;

    // =========================================================
    // 1. DEFINE YOUR PROBLEM'S STATE VARIABLES HERE
    // =========================================================
    int current_ans;
    vector<int> freq;

    // Constructor to initialize array and state
    MosUpdates(const vector<int>& initial_array, int max_val = 1000005) {
        n = initial_array.size();
        a = initial_array;
        
        // Auto-calculate optimal block size (N^(2/3))
        BLOCK_SIZE = max(1, (int)pow(n, 0.666)); 
        
        current_ans = 0;
        freq.assign(max_val, 0); 
    }

    // =========================================================
    // 2. ONLY CHANGE THESE TWO FUNCTIONS
    // =========================================================
    inline void add(int x) {
        if (freq[x] == 0) current_ans++;
        freq[x]++;
    }

    inline void remove(int x) {
        freq[x]--;
        if (freq[x] == 0) current_ans--;
    }
    // =========================================================

    // Add a 0-based range query
    void add_query(int l, int r) {
        queries.push_back({l, r, (int)updates.size(), (int)queries.size()});
    }

    // Add a 0-based point update
    void add_update(int pos, int val) {
        updates.push_back({pos, val});
    }

private:
    inline void apply_update(Update& upd, int current_l, int current_r) {
        if (upd.pos >= current_l && upd.pos <= current_r) {
            remove(a[upd.pos]);
        }
        
        swap(a[upd.pos], upd.val);
        
        if (upd.pos >= current_l && upd.pos <= current_r) {
            add(a[upd.pos]);
        }
    }

public:
    // Runs the algorithm and returns answers in the original query order
    vector<int> solve() {
        sort(queries.begin(), queries.end());
        vector<int> answers(queries.size());

        int L = 0, R = -1, T = 0;

        for (const auto& q : queries) {
            // Move Time
            while (T < q.t) apply_update(updates[T++], L, R);
            while (T > q.t) apply_update(updates[--T], L, R);
            
            // Move Left pointer
            while (L > q.l) add(a[--L]);
            while (R < q.r) add(a[++R]);
            while (L < q.l) remove(a[L++]);
            while (R > q.r) remove(a[R--]);

            // Save answer for this specific query
            answers[q.id] = current_ans;
        }

        return answers;
    }
};

// Initialize the static block size
int MosUpdates::BLOCK_SIZE = 2150; // N ^ (2/3)
