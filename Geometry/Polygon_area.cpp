double polygon_area(const vector<Point>& points) {
    int n = points.size();
    double area = 0;
    for (int i = 0; i < n; i++) {
        area += points[i].cross(points[(i + 1) % n]);
    }
    return fabs(area) / 2.0;
}
