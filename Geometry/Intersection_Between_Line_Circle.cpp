vector<Point> circleLineIntersection(Circle c, Point a, Point b) {
    Point d = b - a;
    Point f = a - c.center;

    double A = d.dot(d);
    double B = 2 * f.dot(d);
    double C = f.dot(f) - c.r * c.r;

    double D = B * B - 4 * A * C;
    vector<Point> res;

    if (D < -1e-9) return res;  // no intersection
    D = max(D, 0.0);            // numerical fix

    double t1 = (-B + sqrt(D)) / (2 * A);
    double t2 = (-B - sqrt(D)) / (2 * A);

    res.push_back(a + d * t1);
    if (D > 1e-9) res.push_back(a + d * t2);  // two distinct points

    return res;
}
