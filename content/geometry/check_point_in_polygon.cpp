bool point_in_polygon(const vector<Point>& poly, const Point& p) {
    int cnt = 0, n = poly.size();
    for (int i = 0; i < n; i++) {
        Point a = poly[i];
        Point b = poly[(i + 1) % n];
        if (a.y > b.y) swap(a, b);

        if (fabs((p - a).cross(b - a)) < 1e-9 &&
            (p - a).dot(p - b) <= 1e-9) return true; // on edge

        if (p.y > a.y && p.y <= b.y && (b - a).cross(p - a) > 0)
            cnt ^= 1;
    }
    return cnt;
}
