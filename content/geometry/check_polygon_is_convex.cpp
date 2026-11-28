bool is_convex(const vector<Point>& pts) {
    int n = pts.size(), sign = 0;
    for (int i = 0; i < n; i++) {
        Point a = pts[i];
        Point b = pts[(i + 1) % n];
        Point c = pts[(i + 2) % n];

        double cross = (b - a).cross(c - b);
        if (fabs(cross) > 1e-9) {
            int current_sign = cross > 0 ? 1 : -1;
            if (sign == 0)
                sign = current_sign;
            else if (sign != current_sign)
                return false;
        }
    }
    return true;
}
