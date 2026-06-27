double polygon_perimeter(const vector<Point>& pts) {
    int n = pts.size();
    double len = 0;
    for (int i = 0; i < n; i++) {
        len += (pts[i] - pts[(i + 1) % n]).dist();
    }
    return len;
}
