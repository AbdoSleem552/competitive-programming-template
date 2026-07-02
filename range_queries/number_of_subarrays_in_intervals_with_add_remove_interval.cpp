set<pair<int, int>> ones;
ll total = 0;

ll count_subarrays(int len) {
    return 1LL * len * (len + 1) / 2;
}

void add_interval(int l, int r) {
    auto it = ones.lower_bound({l, -1});
    if (it != ones.begin()) --it;
    int new_l = l, new_r = r;
    vector<pair<int, int>> to_erase;
    while (it != ones.end() && it->first <= r) {
        int il = it->first, ir = it->second;
        if (ir < l) { ++it; continue; }
        new_l = min(new_l, il);
        new_r = max(new_r, ir);
        total -= count_subarrays(ir - il + 1);
        to_erase.push_back(*it);
        ++it;
    }
    for (auto &seg : to_erase) ones.erase(seg);
    ones.insert({new_l, new_r});
    total += count_subarrays(new_r - new_l + 1);
}

void remove_interval(int l, int r) {
    auto it = ones.lower_bound({l, -1});
    if (it != ones.begin()) --it;
    vector<pair<int, int>> to_erase;
    vector<pair<int, int>> to_add;
    while (it != ones.end() && it->first <= r) {
        int il = it->first, ir = it->second;
        if (ir < l) { ++it; continue; }

        total -= count_subarrays(ir - il + 1);
        to_erase.push_back(*it);

        if (il < l) {
            to_add.emplace_back(il, l - 1);
            total += count_subarrays(l - il);
        }
        if (ir > r) {
            to_add.emplace_back(r + 1, ir);
            total += count_subarrays(ir - r);
        }
        ++it;
    }
    for (auto &seg : to_erase) ones.erase(seg);
    for (auto &seg : to_add) ones.insert(seg);
}
