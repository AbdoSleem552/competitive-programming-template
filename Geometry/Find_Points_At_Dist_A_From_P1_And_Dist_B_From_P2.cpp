// Find points at distance a from p1 and distance b from p2
vector<Point> findIntersection(Point p1, Point p2, double a, double b) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double d = hypot(dx, dy);
    vector<Point> result;

    // No solution: too far, too close, or infinite
    if (d > a + b || d < fabs(a - b) || (d == 0 && a == b))
        return result;

    double x = (a * a - b * b + d * d) / (2 * d);
    double h = sqrt(max(0.0, a * a - x * x));

    double xm = p1.x + x * dx / d;
    double ym = p1.y + x * dy / d;

    double rx = -dy * (h / d);
    double ry = dx * (h / d);

    result.push_back({xm + rx, ym + ry});
    if (h > 0)
        result.push_back({xm - rx, ym - ry});

    return result;
}
