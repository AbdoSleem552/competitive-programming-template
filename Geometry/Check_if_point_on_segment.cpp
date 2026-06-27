// Check if point p lies on segment ab
bool onSegment(Point p, Point a, Point b) {
    return fabs((b - a).cross(p - a)) < EPS && (p - a).dot(p - b) <= 0;
}
