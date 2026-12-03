#include "geometry/triangle.h"

#include <cmath>

// Below this, the ray runs along the triangle's plane.
static const double parallelLimit = 1e-12;

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c, const Material& material)
    : _a(a), _b(b), _c(c), _normal((b - a).cross(c - a).normalised()), _material(material) {}

// Möller-Trumbore: solve O + t D = a + u (b - a) + v (c - a) for t, u and v.
// The ray hits the triangle when u >= 0, v >= 0, u + v <= 1, and t > 0.
std::optional<Hit> Triangle::hit(const Ray& ray) const {
    Vector edge1 = _b - _a;
    Vector edge2 = _c - _a;

    Vector p = ray.direction().cross(edge2);
    double determinant = edge1.dot(p);
    if (std::abs(determinant) < parallelLimit) {
        return std::nullopt;
    }

    Vector s = ray.origin() - _a;
    double u = s.dot(p) / determinant;
    if (u < 0.0 || u > 1.0) {
        return std::nullopt;
    }

    Vector q = s.cross(edge1);
    double v = ray.direction().dot(q) / determinant;
    if (v < 0.0 || u + v > 1.0) {
        return std::nullopt;
    }

    double t = edge2.dot(q) / determinant;
    if (t <= 0.0) {
        return std::nullopt;
    }

    return Hit{t, ray.at(t), _normal, _material};
}
