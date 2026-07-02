vector<Point> convex_hull(vector<Point> pts) {
    sort(pts.begin(), pts.end());
    int n = pts.size(), k = 0;
    vector<Point> hull(2 * n);

    auto cross = [](const Point& o, const Point& a, const Point& b) {
        return (a - o).cross(b - o);
    };

    // Lower hull
    for (int i = 0; i < n; i++) {
        while (k >= 2 && cross(hull[k - 2], hull[k - 1], pts[i]) <= 0) k--;
        hull[k++] = pts[i];
    }
    // Upper hull
    for (int i = n - 2, t = k + 1; i >= 0; i--) {
        while (k >= t && cross(hull[k - 2], hull[k - 1], pts[i]) <= 0) k--;
        hull[k++] = pts[i];
    }

    hull.resize(k - 1);
    return hull;
}
