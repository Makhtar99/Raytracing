# 12. Triangles: Möller-Trumbore, facing set by the corners' order

## Context

Partner studios build their sets out of triangles, so the ray tracer must render one: three corners and a material, like any other shape (ADR 10).

A triangle lies in a plane, so half the test is the plane's. For the other half, whether the point is inside the three edges, we compared two methods described by Scratchapixel:

- **Geometric.** Find where the ray meets the plane, as `Plane` does, then check that the point is on the inner side of each edge, with three cross products.
- **Möller-Trumbore** (Möller and Trumbore, 1997). Solve `O + t D = a + u (b - a) + v (c - a)` directly for `t`, `u` and `v`. The ray hits when `u ≥ 0`, `v ≥ 0`, `u + v ≤ 1` and `t > 0`. It needs no plane equation and no stored normal for the test itself.

Both need the cross product, which `Vector` didn't have.

## Decision

`Triangle` implements `Shape` with Möller-Trumbore, in `src/geometry/triangle.cpp`. `Vector` gets `cross`.

The normal is `(b - a) × (c - a)`, made unit, so the order of the corners decides which way the triangle faces, as the normal given to a `Plane` does. Like a plane, a triangle is lit on its front only.

A ray counts as parallel when the determinant is below `1e-12`, rather than exactly 0, because corners from a mesh won't give round numbers.

## Status

Accepted

## Consequences

- Adding the triangle needed one new class, one new `Vector` operation, and a line in each `CMakeLists.txt`. `Shape`, `Scene`, `trace` and `Camera` didn't change: ADR 10's interface held.
- Meshes will be lists of triangles. Their corners must be given in a consistent order, or some will face away and look black.
- Möller-Trumbore is the usual choice in production ray tracers, and it is fast: it stops as soon as `u` or `v` is out of range.
- `1e-12` is a judgement call. A tolerance shared by all shapes is worth deciding when meshes arrive.
