struct Node {
    ll pref, suff, mx, sum;
    Node() {
        pref = suff = mx = sum = 0;
    }
};

Node merge(Node &a, Node &b) {
    Node c;
    c.sum = a.sum + b.sum;
    c.pref = max(a.pref, a.sum + b.pref);
    c.suff = max(b.suff, b.sum + a.suff);
    c.mx = max(a.mx, max(b.mx, a.suff + b.pref));
    return c;
}
