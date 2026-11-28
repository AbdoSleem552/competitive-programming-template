struct Dish {
    long long v, w;
};

int main() {
    vector<Dish> a; // assume populated
    int k;

    // Example oracle for finding k items that maximize the ratio
    auto oracle_k_items = [&](double lambda) -> pair<long long, long long> {
        vector<pair<double, int>> scores(a.size());
        for (int i = 0; i < a.size(); i++) {
            scores[i] = {a[i].v - lambda * a[i].w, i};
        }
        
        nth_element(scores.begin(), scores.begin() + k - 1, scores.end(),
            [](const auto &x, const auto &y) { return x.first > y.first; });

        long long sum_v = 0, sum_w = 0;
        for (int i = 0; i < k; i++) {
            sum_v += a[scores[i].second].v;
            sum_w += a[scores[i].second].w;
        }
        return {sum_v, sum_w};
    };

    // Calculate initial solution, e.g., the first `k` items
    long long initial_v = 0, initial_w = 0;
    for (int i = 0; i < k; i++) {
        initial_v += a[i].v;
        initial_w += a[i].w;
    }

    // Solve it:
    auto best = maximize_ratio({initial_v, initial_w}, oracle_k_items);

    return 0;
}
