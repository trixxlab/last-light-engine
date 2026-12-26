// SPDX-License-Identifier: MIT
// Copyright (c) 2026 TrixxLab Studios
#pragma once
#include <cmath>
#include <algorithm>
#include <vector>
#include <array>
#include <cstdint>
using namespace std;
constexpr float PI = 3.14159265359f, TAU = PI * 2;
inline float sat(float a) { return clamp(a, 0.f, 1.f); }
inline float sm(float a, float b, float v) {
    float q = sat((v - a) / (b - a));
    return q * q * (3 - 2 * q);
}
template <class D> inline D lerpV(D a, D b, float f) { return a + (b - a) * f; }
struct V {
    float x = 0, y = 0, z = 0;
    V operator+(V a) const { return {x + a.x, y + a.y, z + a.z}; }
    V operator-(V a) const { return {x - a.x, y - a.y, z - a.z}; }
    V operator-() const { return {-x, -y, -z}; }
    V operator*(float v) const { return {x * v, y * v, z * v}; }
    V operator/(float v) const { return *this * (1.f / v); }
    V operator*(V a) const { return {x * a.x, y * a.y, z * a.z}; }
    V &operator+=(V a) { return *this = *this + a; }
};
inline V operator*(float s, V a) { return a * s; }
inline float dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V cross(V a, V b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
inline float len(V a) { return sqrtf(dot(a, a)); }
inline V unit(V a) { return a / sqrtf(max(1.e-18f, dot(a, a))); }
struct M {
    V x = {1, 0, 0}, y = {0, 1, 0}, z = {0, 0, 1}, p = {0, 0, 0};
    V dir(V v) const { return x * v.x + y * v.y + z * v.z; }
    V operator*(V v) const { return dir(v) + p; }
    M operator*(M a) const { return {dir(a.x), dir(a.y), dir(a.z), *this * a.p}; }
};
inline M T(V p) {
    M m;
    m.p = p;
    return m;
}
inline M T(float x, float y, float z) { return T({x, y, z}); }
inline M Rx(float a) {
    float c = cosf(a), s = sinf(a);
    return {{1, 0, 0}, {0, c, s}, {0, -s, c}};
}
inline M Ry(float a) {
    float c = cosf(a), s = sinf(a);
    return {{c, 0, -s}, {0, 1, 0}, {s, 0, c}};
}
inline M Rz(float a) {
    float c = cosf(a), s = sinf(a);
    return {{c, s, 0}, {-s, c, 0}, {0, 0, 1}};
}
inline M scale(float x, float y, float z) { return {{x, 0, 0}, {0, y, 0}, {0, 0, z}}; }
inline M scale(float s) { return scale(s, s, s); }
enum Finish { PLAIN, METAL, PAINT, SNOW, WOOD, STONE, GLASS, FABRIC, PEARL, SILK };
struct Mat {
    int rgb;
    float glow = 0;
    Finish kind = PLAIN;
}; // hex sRGB, glow e.g. 1.5; metal is shiny; glass opaque glossy
// y up, front +Z camera at +Z, all sizes FULL except ball radii. All shapes centered at M.p
void box(M m, V size, Mat ma, float bevel = 0, int steps = 1);
void ball(M m, V radii, Mat ma, int seg = 12);
void cyl(M m, float radius, float height, Mat ma, int seg = 16, float topRadius = -1); // axis Y
void ring(M m, float radius, float tube, Mat ma, int seg = 20, int sides = 6); // torus axis Y
void rod(V a, V b, float radius, Mat ma, int seg = 8, float endRadius = -1);
void tri(V a, V b, V c, Mat ma); // two sided
void smoothtri(V a, V b, V c, V na, V nb, V nc, Mat ma);
void light(V p, int rgb, float power,
           float radius); // point lamp. power at center, half power at radius
void halo(V p, int rgb, float power, float radius); // additive billboard, radius in world units
