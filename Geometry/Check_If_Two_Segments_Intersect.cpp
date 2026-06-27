// Check if segments ab and cd intersect
bool segmentsIntersect(Point a, Point b, Point c, Point d) {
    double d1 = (d - c).cross(a - c);
    double d2 = (d - c).cross(b - c);
    double d3 = (b - a).cross(c - a);
    double d4 = (b - a).cross(d - a);

    if ((d1 * d2 < 0) && (d3 * d4 < 0)) return true;
    if (fabs(d1) < EPS && onSegment(a, c, d)) return true;
    if (fabs(d2) < EPS && onSegment(b, c, d)) return true;
    if (fabs(d3) < EPS && onSegment(c, a, b)) return true;
    if (fabs(d4) < EPS && onSegment(d, a, b)) return true;
    return false;
}
