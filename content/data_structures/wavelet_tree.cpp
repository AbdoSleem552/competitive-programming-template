// Note: This tree uses 1-based indexing for queries.
// Array indices must be queried as [1, N].
struct WaveletTree {
    int lo, hi;
    WaveletTree *l, *r;
    vector<int> b; // b[i] stores the number of elements in prefix [1..i] that went left

    // Constructor: 
    // from, to: iterators/pointers to the array range
    // x, y: the minimum and maximum VALUES in the entire array (the alphabet)
    WaveletTree(int *from, int *to, int x, int y) {
        lo = x, hi = y;
        if (from >= to || lo == hi) {
            l = r = nullptr;
            return;
        }
        
        int mid = lo + (hi - lo) / 2;
        auto f = [mid](int c) { return c <= mid; };
        
        b.reserve(to - from + 1);
        b.push_back(0);
        for (auto it = from; it != to; ++it) {
            b.push_back(b.back() + f(*it));
        }
        
        // stable_partition moves elements <= mid to the front, > mid to the back
        // It maintains the original relative order.
        auto pivot = stable_partition(from, to, f);
        
        l = new WaveletTree(from, pivot, lo, mid);
        r = new WaveletTree(pivot, to, mid + 1, hi);
    }

    ~WaveletTree() {
        delete l;
        delete r;
    }

    // 1. K-th smallest element in range [L, R]
    int kth(int L, int R, int k) {
        if (L > R) return 0;
        if (lo == hi) return lo; // We found the value
        
        int inLeft = b[R] - b[L - 1]; // Elements in [L, R] that went left
        int lb = b[L - 1];            // Elements before L that went left
        int rb = b[R];                // Elements up to R that went left
        
        if (k <= inLeft) {
            // The answer is in the left child
            return this->l->kth(lb + 1, rb, k);
        } else {
            // The answer is in the right child
            return this->r->kth(L - lb, R - rb, k - inLeft);
        }
    }

    // 2. Count occurrences of value k in range [L, R]
    int count_eq(int L, int R, int k) {
        if (L > R || k < lo || k > hi) return 0;
        if (lo == hi) return R - L + 1;
        
        int lb = b[L - 1];
        int rb = b[R];
        int mid = lo + (hi - lo) / 2;
        
        if (k <= mid) return this->l->count_eq(lb + 1, rb, k);
        return this->r->count_eq(L - lb, R - rb, k);
    }

    // 3. Count elements <= k in range [L, R]
    int count_LTE(int L, int R, int k) {
        if (L > R || k < lo) return 0;
        if (hi <= k) return R - L + 1; // The entire range is <= k
        
        int lb = b[L - 1];
        int rb = b[R];
        
        return this->l->count_LTE(lb + 1, rb, k) + 
               this->r->count_LTE(L - lb, R - rb, k);
    }
};
