int pointCircleRelation(Circle c, Point p) {
    double d2 = (p - c.center).dist2();
    double r2 = c.r * c.r;
    if (abs(d2 - r2) < 1e-9) return 0;  // on the circle
    if (d2 < r2) return -1;             // inside the circle
    return 1;                           // outside the circle
}
