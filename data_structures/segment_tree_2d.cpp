ll SegOp(ll a, ll b) {
    return a + b;
}
ll SegDefault = 0;

struct SegmentTree2D {
    int n, m;
    vector<vector<int>> tree;

    SegmentTree2D(int _n, int _m) {
        n = _n;
        m = _m;
        tree.assign(4 * n, vector<int>(4 * m, SegDefault));
    }

    int get_y(int vx, int vy, int tly, int try_, int ly, int ry) {
        if (ly > ry)
            return SegDefault;
        if (ly == tly && try_ == ry)
            return tree[vx][vy];
        int tmy = (tly + try_) / 2;
        return SegOp(
            get_y(vx, vy * 2, tly, tmy, ly, min(ry, tmy)),
            get_y(vx, vy * 2 + 1, tmy + 1, try_, max(ly, tmy + 1), ry));
    }

    int get_x(int vx, int tlx, int trx, int lx, int rx, int ly, int ry) {
        if (lx > rx)
            return SegDefault;
        if (lx == tlx && trx == rx)
            return get_y(vx, 1, 0, m - 1, ly, ry);
        int tmx = (tlx + trx) / 2;
        return SegOp(
            get_x(vx * 2, tlx, tmx, lx, min(rx, tmx), ly, ry),
            get_x(vx * 2 + 1, tmx + 1, trx, max(lx, tmx + 1), rx, ly, ry));
    }

    int get(int lx, int ly, int rx, int ry) {
        return get_x(1, 0, n - 1, lx, rx, ly, ry);
    }

    void update_y(int vx, int lx, int rx, int vy, int ly, int ry, int x, int y, int new_val) {
        if (ly == ry) {
            if (lx == rx) {
                tree[vx][vy] = new_val;
            } else {
                tree[vx][vy] = SegOp(tree[vx * 2][vy], tree[vx * 2 + 1][vy]);
            }
        } else {
            int my = (ly + ry) / 2;
            if (y <= my)
                update_y(vx, lx, rx, vy * 2, ly, my, x, y, new_val);
            else
                update_y(vx, lx, rx, vy * 2 + 1, my + 1, ry, x, y, new_val);
            tree[vx][vy] = SegOp(tree[vx][vy * 2], tree[vx][vy * 2 + 1]);
        }
    }

    void update_x(int vx, int lx, int rx, int x, int y, int new_val) {
        if (lx != rx) {
            int mx = (lx + rx) / 2;
            if (x <= mx)
                update_x(vx * 2, lx, mx, x, y, new_val);
            else
                update_x(vx * 2 + 1, mx + 1, rx, x, y, new_val);
        }
        update_y(vx, lx, rx, 1, 0, m - 1, x, y, new_val);
    }

    void update(int x, int y, int new_val) {
        update_x(1, 0, n - 1, x, y, new_val);
    }
};
