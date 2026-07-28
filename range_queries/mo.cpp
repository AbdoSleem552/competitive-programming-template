const int block = 417;
struct Query {
    int l, r, id;
};

bool compare(Query& a, Query& b) {
    int ba = a.l / block, bb = b.l / block;
    if (ba != bb) return ba < bb;
    return (ba & 1) ? a.r < b.r : a.r > b.r; // Parity sort optimization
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
    sort(all(queries), compare);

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
