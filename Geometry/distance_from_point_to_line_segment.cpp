double distanceToLine(Point p, Line l) {
    return fabs(l.A * p.x + l.B * p.y + l.C) / hypot(l.A, l.B);
}

// Distance from point p to line segment ab
double distanceToSegment(Point p, Point a, Point b) {
    if (a == b) return (p - a).dist();
    Point ap = p - a, ab = b - a;
    double u = ap.dot(ab) / ab.dot(ab);
    u = max(0.0, min(1.0, u));
    Point proj = a + ab * u;
    return (p - proj).dist();
}
