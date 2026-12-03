#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <optional>

#include "colour/colour.h"
#include "geometry/hit.h"
#include "geometry/ray.h"
#include "geometry/triangle.h"
#include "material/material.h"
#include "math/vector.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

// A triangle in the plane z = 5, facing the eye: corners (-1, -1), (0, 1) and (1, -1).
// (b - a) x (c - a) = (1, 2, 0) x (2, 0, 0) = (0, 0, -4), so the normal is (0, 0, -1).
static Triangle facingTheEye() {
    return Triangle(Vector(-1, -1, 5), Vector(0, 1, 5), Vector(1, -1, 5), Material(Colour(0, 1, 0)));
}

TEST_CASE("a ray through a triangle hits it", "[triangle]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));

    std::optional<Hit> hit = facingTheEye().hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(6, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 5));
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
    requireColoursEqual(hit->material.colour(), Colour(0, 1, 0));
}

// At y = -0.5, the triangle spans x from -0.75 to 0.75.
TEST_CASE("a ray through a triangle off its centre hits it", "[triangle]") {
    Ray ray(Vector(0.25, -0.5, -1), Vector(0, 0, 1));

    std::optional<Hit> hit = facingTheEye().hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(6, tolerance));
    requireVectorsEqual(hit->point, Vector(0.25, -0.5, 5));
}

// At y = 0, the triangle spans x from -0.5 to 0.5: x = 2 is in its plane, but outside it.
TEST_CASE("a ray that meets the triangle's plane outside it misses", "[triangle]") {
    Ray ray(Vector(2, 0, -1), Vector(0, 0, 1));

    REQUIRE_FALSE(facingTheEye().hit(ray).has_value());
}

// At y = -0.5, x = 0.8 is just past the right edge, at 0.75.
TEST_CASE("a ray just past an edge misses", "[triangle]") {
    Ray ray(Vector(0.8, -0.5, -1), Vector(0, 0, 1));

    REQUIRE_FALSE(facingTheEye().hit(ray).has_value());
}

TEST_CASE("a triangle behind the ray is missed", "[triangle]") {
    Ray ray(Vector(0, 0, 10), Vector(0, 0, 1));

    REQUIRE_FALSE(facingTheEye().hit(ray).has_value());
}

TEST_CASE("a ray parallel to the triangle misses it", "[triangle]") {
    Ray ray(Vector(0, 0, 5), Vector(1, 0, 0));

    REQUIRE_FALSE(facingTheEye().hit(ray).has_value());
}

// A tilted triangle in the plane z = 5 - 0.75 y: corners (-1, -1, 5.75), (0, 1, 4.25), (1, -1, 5.75).
// (b - a) x (c - a) = (1, 2, -1.5) x (2, 0, 0) = (0, -3, -4), so the normal is (0, -0.6, -0.8).
TEST_CASE("a tilted triangle gives its normal as a unit vector", "[triangle]") {
    Triangle tilted(Vector(-1, -1, 5.75), Vector(0, 1, 4.25), Vector(1, -1, 5.75),
                    Material(Colour(0, 1, 0)));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));

    std::optional<Hit> hit = tilted.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(6, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 5));
    requireVectorsEqual(hit->normal, Vector(0, -0.6, -0.8));
}
