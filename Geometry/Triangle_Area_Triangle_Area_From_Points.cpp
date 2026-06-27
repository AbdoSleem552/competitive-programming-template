double areaTriangle(Point a, Point b, Point c) {
    return abs((b - a).cross(c - a)) / 2.0;
}
