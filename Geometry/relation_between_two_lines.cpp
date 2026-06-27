bool parallel(Line l1, Line l2) {
    return fabs(l1.A * l2.B - l2.A * l1.B) < EPS;
}
bool sameLine(Line l1, Line l2) {
    return parallel(l1, l2) && fabs(l1.A * l2.C - l2.A * l1.C) < EPS && fabs(l1.B * l2.C - l2.B * l1.C) < EPS;
}
bool intersect(Line l1, Line l2, Point& p) {
    double det = l1.A * l2.B - l2.A * l1.B;
    if (fabs(det) < EPS) return false;  // Parallel or same line
    p.x = (l2.C * l1.B - l1.C * l2.B) / det;
    p.y = (l1.C * l2.A - l2.C * l1.A) / det;
    return true;
}
