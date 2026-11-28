struct Manhattan {
    int n;

    vector<ll> add;
    vector<ll> sub;

    Manhattan(const vector<pair<ll, ll>>& points) {
        n = points.size();

        add.reserve(n);
        sub.reserve(n);

        for (auto [x, y] : points) {
            add.push_back(x + y);
            sub.push_back(x - y);
        }

        sort(all(add));
        sort(all(sub));
    }

    // Maximum Manhattan distance from (x, y)
    ll maxDist(ll x, ll y) {
        ll a = x + y;
        ll b = x - y;

        return max({
            abs(a - add.front()),
            abs(a - add.back()),
            abs(b - sub.front()),
            abs(b - sub.back())
        });
    }
};
