vector<Point> tangentsFromPointToCircle(Point p, Circle c) {
    vector<Point> res;
    double d2 = (p - c.center).dist2();
    double r2 = c.r * c.r;
    if (d2 < r2 - 1e-9) return res;  // no tangent
    if (abs(d2 - r2) < 1e-9) {
        // exactly one tangent (point on circle)
        Point dir = p - c.center;
        Point unit = Point(-dir.y, dir.x) * (c.r / dir.dist());
        res.push_back(p + unit);
        return res;
    }
    double d = sqrt(d2);
    double l = sqrt(d2 - r2);
    Point dir = (p - c.center) * (c.r / d);
    Point orth = Point(-dir.y, dir.x) * (l / c.r);

    res.push_back(c.center + dir + orth);
    res.push_back(c.center + dir - orth);
    return res;
}
