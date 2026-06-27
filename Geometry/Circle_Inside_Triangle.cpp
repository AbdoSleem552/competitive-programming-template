Point incenter(Point a, Point b, Point c) {
    double ab = distance(b, c);
    double bc = distance(c, a);
    double ca = distance(a, b);
    double perimeter = ab + bc + ca;
    return Point((a.x * ab + b.x * bc + c.x * ca) / perimeter,
                 (a.y * ab + b.y * bc + c.y * ca) / perimeter);
}
double inradius(double a, double b, double c) {
    double s = (a + b + c) / 2.0;
    return sqrt((s - a) * (s - b) * (s - c) / s);
}

