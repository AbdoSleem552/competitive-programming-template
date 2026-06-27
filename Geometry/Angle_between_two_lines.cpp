double angleBetween(Point a, Point b, Point c, Point d) {
    Point v1 = b - a, v2 = d - c;
    double dot_prod = v1.dot(v2);
    double len = v1.dist() * v2.dist();
    return acos(dot_prod / len);
}
