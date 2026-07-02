double angle(double a, double b, double c) {
    return acos((b * b + c * c - a * a) / (2 * b * c));
}
bool pointInTriangle(Point a, Point b, Point c, Point p) {
    double A = areaTriangle(a, b, c);
    double A1 = areaTriangle(p, b, c);
    double A2 = areaTriangle(a, p, c);
    double A3 = areaTriangle(a, b, p);
    return abs(A - (A1 + A2 + A3)) < 1e-9;
}
