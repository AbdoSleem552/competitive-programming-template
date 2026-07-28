const double EPS = 1e-9;
struct Point {
    double x, y;
    Point(double x = 0, double y = 0) : x(x), y(y) {}

    Point operator+(const Point& p) const { return {x + p.x, y + p.y}; }
    Point operator-(const Point& p) const { return {x - p.x, y - p.y}; }
    Point operator*(double d) const { return {x * d, y * d}; }
    Point operator/(double d) const { return {x / d, y / d}; }

    double dot(const Point& p) const { return x * p.x + y * p.y; }
    double cross(const Point& p) const { return x * p.y - y * p.x; }
    double dist2() const { return x * x + y * y; }
    double dist() const { return sqrt(dist2()); }

    bool operator==(const Point& p) const {
        return fabs(x - p.x) < EPS && fabs(y - p.y) < EPS;
    }
};

struct Line {
    double A, B, C;
    Line(Point p1, Point p2) {
        A = p2.y - p1.y;
        B = p1.x - p2.x;
        C = -(A * p1.x + B * p1.y);
    }
    Line(double A, double B, double C) : A(A), B(B), C(C) {}
};

struct Circle {
    Point center;
    double r;
    Circle(Point c, double radius) : center(c), r(radius) {}
};
