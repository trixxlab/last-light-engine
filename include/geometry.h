// SPDX-License-Identifier: MIT
// Copyright (c) 2026 TrixxLab Studios
#pragma once
#include "api.h"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <cstring>
struct Face {
    V a, b, c, i, j, k;
    Mat ma;
};
struct Lamp {
    V p, c;
    float inv;
};
struct Sprite {
    V p, c;
    float r;
};
vector<Face> soup;
vector<Lamp> bulbs;
vector<Sprite> sprites;
inline float sq(float x) { return x * x; }
V rgb(int c) {
    return {sq(((c >> 16) & 255) / 255.f), sq(((c >> 8) & 255) / 255.f), sq((c & 255) / 255.f)};
}
int pack(V c) {
    return (int(255 * sat(sqrtf(max(c.x, 0.f)))) << 16) +
           (int(255 * sat(sqrtf(max(c.y, 0.f)))) << 8) + int(255 * sat(sqrtf(max(c.z, 0.f))));
}
void light(V p, int c, float power, float radius) {
    if (power > .001f)
        bulbs.push_back({p, rgb(c) * power, 1 / sq(radius)});
}
void halo(V p, int c, float power, float r) {
    if (power > .001f)
        sprites.push_back({p, rgb(c) * power, r});
}
void smoothtri(V a, V b, V c, V na, V nb, V nc, Mat ma) {
    soup.push_back({a, b, c, na, nb, nc, ma});
}
void tri(V a, V b, V c, Mat ma) {
    V n = unit(cross(b - a, c - a));
    smoothtri(a, b, c, n, n, n, ma);
}
struct P {
    V v, n;
};
inline void panel(P a, P b, P c, P d, Mat m) {
    smoothtri(a.v, b.v, c.v, a.n, b.n, c.n, m);
    smoothtri(a.v, c.v, d.v, a.n, c.n, d.n, m);
}
void box(M m, V size, Mat ma, float bevel, int steps) {
    V h = size * .5f;
    bevel = max(0.f, bevel);
    steps = max(1, steps);
    float r = min({bevel, h.x * .999f, h.y * .999f, h.z * .999f});
    steps = r < 1.e-6f ? 0 : min(steps, 10);
    int n = steps * 2 + 1;
    auto sample = [&](float a, int i) {
        return (i <= steps ? -1 : 1) * (a - r * min(i, n - i) / max(1, steps));
    };
    for (int ax = 0; ax < 3; ax++) {
        for (int s : {1, -1}) {
            P row[24];
            for (int j = 0; j <= n; j++) {
                P l{}, l2{};
                for (int i = 0; i <= n; i++) {
                    V p = {sample(h.x, i), sample(h.y, j), s * h.z};
                    V q = {clamp(p.x, r - h.x, h.x - r), clamp(p.y, r - h.y, h.y - r),
                           s * (h.z - r)};
                    V normal = steps ? unit(p - q) : V{0, 0, float(s)};
                    P el = {m * (q + normal * r), unit(m.dir(normal))};
                    if (i && j)
                        panel(l2, row[i], el, l, ma);
                    l = el;
                    l2 = row[i];
                    row[i] = el;
                }
            }
        }
        m = {m.y, m.z, m.x, m.p};
        h = {h.y, h.z, h.x};
    }
}
template <class F> void sweep(int n, int ny, Mat ma, F fn) {
    P row[257];
    n = clamp(n, 3, 256);
    ny = max(1, ny);
    for (int j = 0; j <= ny; j++) {
        P l{}, l2{};
        for (int i = 0; i <= n; i++) {
            P e = fn(float(i) / n, float(j) / ny);
            if (i && j)
                panel(l2, row[i], e, l, ma);
            l = e;
            l2 = row[i];
            row[i] = e;
        }
    }
}
void ball(M m, V r, Mat ma, int seg) {
    if (min({r.x, r.y, r.z}) <= 0)
        return;
    M n = {m.x / (dot(m.x, m.x) * r.x), m.y / (dot(m.y, m.y) * r.y), m.z / (dot(m.z, m.z) * r.z)};
    sweep(seg, max(4, seg / 2), ma, [&](float u, float v) {
        float a = TAU * u, b = (v - .5f) * PI;
        V p = {cosf(a) * cosf(b), sinf(b), sinf(a) * cosf(b)};
        return P{m * (p * r), unit(n.dir(p))};
    });
}
void cyl(M m, float r, float h, Mat ma, int seg, float r1) {
    seg = clamp(seg, 3, 256);
    if (r1 < 0)
        r1 = r;
    V lo = m.p - m.y * (h * .5f), hi = m.p + m.y * (h * .5f);
    P b{}, t{};
    for (int i = 0; i <= seg; i++) {
        float a = TAU * i / seg;
        V v = m.x * cosf(a) + m.z * sinf(a), n = unit(v * h + m.y * (r - r1));
        P bb{lo + v * r, n}, tt{hi + v * r1, n};
        if (i) {
            panel(b, bb, tt, t, ma);
            tri(lo, b.v, bb.v, ma);
            if (r1 > 0)
                tri(hi, tt.v, t.v, ma);
        }
        b = bb;
        t = tt;
    }
}
M along(V a, V b) {
    V y = unit(b - a), x = unit(cross(y, fabsf(y.z) > .85f ? V{1, 0, 0} : V{0, 0, 1}));
    return {x, y, cross(x, y), (a + b) * .5f};
}
void rod(V a, V b, float r, Mat ma, int seg, float r1) {
    cyl(along(a, b), r, len(a - b), ma, seg, r1);
}
void ring(M m, float r, float tube, Mat ma, int seg, int sides) {
    sweep(seg, sides, ma, [&](float u, float v) {
        V rad = m.x * cosf(TAU * u) + m.z * sinf(TAU * u),
          n = rad * cosf(TAU * v) + m.y * sinf(TAU * v);
        return P{m.p + rad * r + n * tube, unit(n)};
    });
}
// Wellons, lowbias32. See THIRD_PARTY.md.
unsigned hashU(unsigned u) {
    u ^= u >> 16;
    u *= 0x7feb352d;
    u ^= u >> 15;
    u *= 0x846ca68b;
    return u ^ (u >> 16);
}
float rn(unsigned u) { return (hashU(u) >> 8) * (1.f / 16777216); }
float fract(float f) { return f - floorf(f); }
float noise(float x, float y) {
    int u = floorf(x), v = floorf(y);
    float a = sm(0, 1, x - u), b = sm(0, 1, y - v);
    unsigned k = u + v * 713177u;
    return lerpV(lerpV(rn(k), rn(k + 1), a), lerpV(rn(k + 713177u), rn(k + 713178u), a), b);
}
float fb(float x, float y, int oct = 5) {
    float p = 0, k = .54f;
    for (int i = 0; i < oct; i++) {
        p += k * noise(x, y);
        float a = x * 1.72f - y * 1.1f;
        y = x * 1.1f + y * 1.72f;
        x = a;
        k *= .49f;
    }
    return p;
}
