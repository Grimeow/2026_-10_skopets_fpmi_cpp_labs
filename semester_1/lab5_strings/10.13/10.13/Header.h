#pragma once
struct Point2D {
    int32_t x;
    int32_t y;
};
struct Triangle {
    Point2D a, b, c;
};
bool isPointInTriangle(const Triangle& t, const Point2D p) {
    double z1 = (t.a.x - p.x) * (t.b.y - t.a.y) - (t.b.x - t.a.x) * (t.a.y - p.y);
    double z2 = (t.b.x - p.x) * (t.c.y - t.b.y) - (t.c.x - t.b.x) * (t.b.y - p.y);
    double z3 = (t.c.x - p.x) * (t.a.y - t.c.y) - (t.a.x - t.c.x) * (t.c.y - p.y);

    bool neg_value = (z1 < 0) || (z2 < 0) || (z3 < 0);
    bool pos_value = (z1 > 0) || (z2 > 0) || (z3 > 0);

    return !(neg_value && pos_value);
}