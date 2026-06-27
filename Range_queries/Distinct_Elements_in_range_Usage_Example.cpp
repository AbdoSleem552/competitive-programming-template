int main() {
    // query is [L, R [ if size of array 5 the full range is from 0, 5
    vector<int> arr{1, 2, 5, 1, 2, 7};
    vector<int> input = build_index(arr);
    SegmentTree tree(input, 0, arr.size());
    cout << tree.query(0, arr.size(), 0, arr.size());
}
