inline ll hilbertOrder(int x, int y, int pow, int rotate) {
    if (pow == 0) {
        return 0;
    }
    int hpow = 1 << (pow-1);
    int seg = (x < hpow) ? (
        (y < hpow) ? 0 : 3
    ) : (
        (y < hpow) ? 1 : 2
    );
    seg = (seg + rotate) & 3;
    const int rotateDelta[4] = {3, 0, 0, 1};
    int nx = x & (x ^ hpow), ny = y & (y ^ hpow);
    int nrot = (rotate + rotateDelta[seg]) & 3;
    ll subSquareSize = (ll)(1) << (2*pow - 2);
    ll ans = seg * subSquareSize;
    ll add = hilbertOrder(nx, ny, pow-1, nrot);
    ans += (seg == 1 || seg == 2) ? add : (subSquareSize - add - 1);
    return ans;
}

struct Query {
    int l, r, id;
    ll ord;
    void calcOrder() {
        ord = hilbertOrder(l, r, 21, 0); // 2^21 > 2e6, enough for typical problems
    }
};

bool compare(const Query& a, const Query& b) {
    return a.ord < b.ord;
}

const int N = 5e6 + 1;
ll nums[N], n, q;
ll ans[N], res = 0;

void add(int i) {
    //
}

void remove(int i) {
    //
}

vector<Query> queries;

void Mo() {
    for (auto& q : queries) {
        q.calcOrder();
    }
    sort(queries.begin(), queries.end(), compare);

    int mo_left = 0, mo_right = -1;
    for (auto& cur : queries) {
        int l = cur.l, r = cur.r, id = cur.id;
        while (mo_left > l) add(--mo_left);
        while (mo_right < r) add(++mo_right);
        while (mo_left < l) remove(mo_left++);
        while (mo_right > r) remove(mo_right--);
        ans[id] = res;
    }
}
