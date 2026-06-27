Point circumcenter(Point A, Point B, Point C) {
    double D = 2 * (A.x * (B.y - C.y) +
                    B.x * (C.y - A.y) +
                    C.x * (A.y - B.y));
    double Ux = ((A.x * A.x + A.y * A.y) * (B.y - C.y) +
                 (B.x * B.x + B.y * B.y) * (C.y - A.y) +
                 (C.x * C.x + C.y * C.y) * (A.y - B.y)) /
                D;
    double Uy = ((A.x * A.x + A.y * A.y) * (C.x - B.x) +
                 (B.x * B.x + B.y * B.y) * (A.x - C.x) +
                 (C.x * C.x + C.y * C.y) * (B.x - A.x)) /
                D;
    return {Ux, Uy};
}
double circumradius(double a, double b, double c) {
    double area = areaHeron(a, b, c);
    return (a * b * c) / (4.0 * area);
}
