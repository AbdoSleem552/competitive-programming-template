double circle_intersection_area(const Circle& c1, const Circle& c2) {
    double d = (c1.center - c2.center).dist();

    // No overlap
    if (d >= c1.r + c2.r - EPS)
        return 0.0;

    // One circle completely inside the other
    if (d <= fabs(c1.r - c2.r) + EPS) {
        double r = min(c1.r, c2.r);
        return M_PI * r * r;
    }

    double r1 = c1.r, r2 = c2.r;

    double alpha = acos((d * d + r1 * r1 - r2 * r2) / (2 * d * r1)) * 2;
    double beta = acos((d * d + r2 * r2 - r1 * r1) / (2 * d * r2)) * 2;

    double area1 = 0.5 * r1 * r1 * (alpha - sin(alpha));
    double area2 = 0.5 * r2 * r2 * (beta - sin(beta));

    return area1 + area2;
}
