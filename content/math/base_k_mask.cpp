struct BaseMask {
    int base;
    BaseMask(int base) : base(base) {}
    // Get the digit at index idx in the base representation of mask
    int get(int mask, int idx) const {
        for (int i = 0; i < idx; ++i) {
            mask /= base;
        }
        return mask % base;
    }
    // Set the digit at index idx to val in the base representation of mask
    int put(int mask, int idx, int val) const {
        int powB = 1;
        for (int i = 0; i < idx; ++i) powB *= base;
        int cur = (mask / powB) % base;
        return mask - cur * powB + val * powB;
    }
};
