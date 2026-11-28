// Sutherland-Hodgman Polygon Clipping (for convex clip polygon)
vector<Point> polygon_clip(const vector<Point>& subject, const vector<Point>& clip) {
    auto inside = [](Point p, Point a, Point b) {
        return (b - a).cross(p - a) >= -EPS;
    };

    auto intersection = [](Point a, Point b, Point c, Point d) {
        Point r = b - a, s = d - c;
        double t = (c - a).cross(s) / r.cross(s);
        return a + r * t;
    };

    vector<Point> output = subject;
    int n = clip.size();
    for (int i = 0; i < n; i++) {
        Point a = clip[i], b = clip[(i + 1) % n];
        vector<Point> input = output;
        output.clear();
        for (int j = 0; j < input.size(); j++) {
            Point p = input[j], q = input[(j + 1) % input.size()];
            bool pin = inside(p, a, b);
            bool qin = inside(q, a, b);
            if (pin && qin) output.push_back(q);
            else if (pin && !qin) output.push_back(intersection(p, q, a, b));
            else if (!pin && qin) {
                output.push_back(intersection(p, q, a, b));
                output.push_back(q);
            }
        }
    }
    return output;
}
