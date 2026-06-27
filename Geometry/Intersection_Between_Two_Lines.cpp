bool lineLineIntersection(Point a, Point b, Point c, Point d, Point& inter) {
    Point ab = b - a, cd = d - c;
    double det = ab.cross(cd);
    if (fabs(det) < EPS) return false;  // Parallel
    double t = (c - a).cross(cd) / det;
    inter = a + ab * t;
    return true;
}
