struct doubleHash {
    Hash *hs1, *hs2;
    doubleHash(string &s) {
        hs1 = new Hash(s, 1e9 + 9, 31);
        hs2 = new Hash(s, 1e9 + 7, 53);
    }
    pair<int, int> get(int l, int r) {
        int hash1 = hs1->get(l, r);
        int hash2 = hs2->get(l, r);
        return {hash1, hash2};
    }
    pair<int, int> merge(pair<int, int> left, pair<int, int> right, int right_sz) {
        int merged1 = hs1->merge(left.first, right.first, right_sz);
        int merged2 = hs2->merge(left.second, right.second, right_sz);
        return {merged1, merged2};
    }
};