string classifyTriangle(double a, double b, double c) {
    if (a == b && b == c) return "Equilateral";
    if (a == b || b == c || a == c) return "Isosceles";
    return "Scalene";
}
string angleType(double a, double b, double c) {
    vector<double> sides = {a, b, c};
    sort(sides.begin(), sides.end());
    double x = sides[0], y = sides[1], z = sides[2];
    if (x * x + y * y == z * z) return "Right";
    if (x * x + y * y < z * z) return "Obtuse";
    return "Acute";
}
