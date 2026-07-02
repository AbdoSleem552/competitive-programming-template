int circleCircleRelation(Circle c1, Circle c2) {
    double d = (c1.center - c2.center).dist();
    if (d > c1.r + c2.r + 1e-9) return 0;                                             // no intersection (outside)
    if (d + min(c1.r, c2.r) < max(c1.r, c2.r) - 1e-9) return 0;                       // one inside the other
    if (abs(d - (c1.r + c2.r)) < 1e-9 || abs(d - abs(c1.r - c2.r)) < 1e-9) return 1;  // touch
    return 2;                                                                         // intersect at two points
}
