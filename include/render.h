// SPDX-License-Identifier: MIT
// Copyright (c) 2026 TrixxLab Studios
#pragma once
#include "geometry.h"
#include <stdexcept>
// 3D CPU deferred shading. Linear colour until the display transform.
M headTex, torsoTex;
bool texHero = false;
int W, H, N, SS;
float focal, invF;
struct Stage {
    float cold = 0;
    V beamColor = {1, 1, 1};
    V eye = {0, 1.3, 4}, aim = {0, 1, 0}, X, Y, Z, key = {-.57f, .75f, .39f},
      sun = {1.26f, 1.31f, 1.56f};
    V amb = {.25, .4, .68}, rim = {.46, .75, 1.12}, fog = {.24f, .39f, .68f};
    V beamPos{}, beamDir{};
    float beam = 0;
    float fov = 32, focus = 0, aperture = 0.009f, air = .006f, exposure = 1, storm = 0, roll = 0,
          fade = 1, time = 0, glory = 0;
    bool indoor = false;
    void lens() {
        Z = unit(aim - eye);
        X = unit(cross(Z, {0, 1, 0}));
        Y = cross(X, Z);
        V a = X;
        X = a * cosf(roll) + Y * sinf(roll);
        Y = Y * cosf(roll) - a * sinf(roll);
        key = unit(key);
        if (!focus)
            focus = len(aim - eye);
        focal = .5f * H / tanf(fov * PI / 360);
        invF = 1 / focal;
    }
    V view(V p) const {
        V d = p - eye;
        return {dot(d, X), dot(d, Y), dot(d, Z)};
    }
    V project(V a) const {
        float iz = 1 / a.z;
        return {a.x * focal * iz + W * .5f, H * .5f - a.y * focal * iz, iz};
    }
    V worldRay(float x, float y) const {
        return Z + X * ((x - W * .5f) * invF) + Y * ((H * .5f - y) * invF);
    }
} sc;
vector<float> zbuf, shadow;
vector<V> norm, frame, tmpC;
vector<int> owners;
vector<unsigned char> dataOut;
struct ShadeCam {
    V u, v, w;
    float s, span;
    void fit() {
        span = clamp(sc.focus * H * invF * 2.15f, 3.8f, 52.f);
        s = SS / span;
        w = sc.key;
        u = unit(cross(w, {0, 1, 0})) * s;
        v = cross(w, u);
    }
    V cast(V p) const {
        V a = p - sc.aim;
        return {dot(a, u) + .5f * SS, dot(a, v) + .5f * SS, dot(a, w)};
    }
    float vis(V p, float n) const {
        V a = cast(p);
        int x = a.x, y = a.y;
        if (x < 3 || x >= SS - 4 || y < 3 || y >= SS - 4)
            return 1;
        float bias = (1.3f + 2.6f * (1.f - n)) / s;
        int i = y * SS + x;
        float sum = 0;
        for (int j : {-2 * SS, 0, 2 * SS})
            for (int k : {-2, 0, 2}) {
                float d = a.z - shadow[i + j + k] + bias;
                sum += sat(.48f + d * s * .44f);
            }
        return .07f + sum * .10333f;
    }
} sunCam;
template <bool sh> inline void scan(V a, V b, V c, V n1, V n2, V n3, int id) {
    int width = sh ? SS : W, height = sh ? SS : H;
    int xmin = max(0, (int)ceilf(min({a.x, b.x, c.x}))),
        xmax = min(width - 1, (int)floorf(max({a.x, b.x, c.x})));
    int ymin = max(0, (int)ceilf(min({a.y, b.y, c.y}))),
        ymax = min(height - 1, (int)floorf(max({a.y, b.y, c.y})));
    if (xmin > xmax || ymin > ymax)
        return;
    V l = b - a, h = c - a;
    float det = l.x * h.y - h.x * l.y;
    if (fabsf(det) < 1.e-7f)
        return;
    float inv = 1.f / det, ux = h.y * inv, uy = -h.x * inv, vx = -l.y * inv, vy = l.x * inv;
    float *buf = sh ? shadow.data() : zbuf.data();
    if (!sh) {
        n1 = n1 * a.z;
        n2 = n2 * b.z - n1;
        n3 = n3 * c.z - n1;
    }
    for (int y = ymin; y <= ymax; ++y) {
        float u0 = ux * (xmin - a.x) + uy * (y - a.y), v0 = vx * (xmin - a.x) + vy * (y - a.y);
        int start = y * width + xmin;
        // Clip spans on wide triangles, retaining the same pixel centre and coverage test.
        int from = 0, to = xmax - xmin;
        if (to > 30) {
            auto guard = [&](float value, float slope) {
                if (abs(slope) < .000000001f)
                    return;
                float w = clamp((-.00012f - value) / slope, -4.f, float(width + 4));
                if (slope < 0)
                    to = min(to, int(w) + 2);
                else
                    from = max(from, int(w) - 2);
            };
            guard(u0, ux);
            guard(v0, vx);
            guard(1 - u0 - v0, -ux - vx);
        }
        for (int x = from; x <= to; ++x) {
            float u = u0 + x * ux, v = v0 + x * vx;
            if ((u >= -.000023f) & (v >= -.000023f) & (u + v <= 1.000023f)) {
                float z = a.z + u * l.z + v * h.z;
                int i = start + x;
                if (z > buf[i]) {
                    buf[i] = z;
                    if (!sh) {
                        norm[i] = n1 + n2 * u + n3 * v;
                        owners[i] = id;
                    }
                }
            }
        }
    }
}
void raster() {
    sunCam.fit();
    shadow.assign(SS * SS, -1000.f);
    zbuf.assign(N, 0.f);
    norm.resize(N);
    owners.resize(N);
    int id = -1;
    for (const Face &f : soup) {
        id++;
        scan<true>(sunCam.cast(f.a), sunCam.cast(f.b), sunCam.cast(f.c), {}, {}, {}, 0);
        V a = sc.view(f.a), b = sc.view(f.b), c = sc.view(f.c);
        const float near = .056f;
        if (min({a.z, b.z, c.z}) >= near) {
            scan<false>(sc.project(a), sc.project(b), sc.project(c), f.i, f.j, f.k, id);
            continue;
        }
        if (max({a.z, b.z, c.z}) <= near)
            continue;
        P poly[5], vc[3] = {{a, f.i}, {b, f.j}, {c, f.k}};
        int num = 0;
        for (int j = 0; j < 3; j++) {
            P A = vc[j], B = vc[(j + 1) % 3];
            if (A.v.z >= near)
                poly[num++] = A;
            if ((A.v.z < near) != (B.v.z < near)) {
                float t = (near - A.v.z) / (B.v.z - A.v.z);
                poly[num++] = {lerpV(A.v, B.v, t), lerpV(A.n, B.n, t)};
            }
        }
        for (int j = 2; j < num; j++)
            scan<false>(sc.project(poly[0].v), sc.project(poly[j - 1].v), sc.project(poly[j].v),
                        poly[0].n, poly[j - 1].n, poly[j].n, id);
    }
}
constexpr int SW = 2816, SH = 1728;
vector<V> dome;
V skyColor(float x, float y) {
    // Luminous bands and cloud texture on a large inclined planet.
    float p = x + .54f, q = y + .32f, ds = .655f * .655f - p * p - q * q;
    float skyNoise = fb(4 * x, 6 * y);
    V c =
        lerpV(V{.13, .234, .423}, V{.004, .012, .05}, sm(-.04, .42, y)) * (.36f + skyNoise * 1.07f);
    float strip = .51f + .13f * sinf(5 * x) + .12f * x;
    float veils = sm(.38, .75, fb(7 * x + y * 1.9f, 12 * y, 6));
    c += V{.078, .143, .24} * veils * (1 - sm(0, .15f, fabsf(y - strip))) * .65f;
    float height =
        y - .26f - .12f * sinf(x * 4.3f) - .075f * sinf(x * 9 + .7f) - .035f * sinf(x * 16);
    float fil = fb(73 * x - 18 * y, 2 * y, 4);
    float strength = sm(-.045f, .055f, height) * (1 - sm(0, .32f, height)) * sm(-.25, .5, x) *
                     (.12f + 1.5f * fil * fil);
    c += lerpV(V{.015, .56, .52}, V{.13, .11, .44}, sm(.04, .22, height)) * strength;
    if (ds >= 0) {
        float z = sqrtf(ds), axis = q + .35f * p - .12f * z;
        float swirl = fb(x * 12, axis * 34, 5);
        float patches = fb(42 * x + swirl * 6, axis * 144, 5);
        float bands = sm(.27, .83, .57 * patches + .31 * swirl + .12 * noise(axis * 63, 3));
        V body = lerpV(V{.04, .11, .235}, V{.52, .62, .75}, bands);
        c = body * (.18f + .76f * sq(1 - z)) + V{.035, .10, .26} * sq(1 - z) +
            V{.41, .7, 1} * expf(-19 * z);
    }
    c += V{.16, .41, .83} * expf(-fabsf(ds) * 41.f);
    if (ds < 0) {
        for (int j = 0; j < 2; j++) {
            float freq = j ? 342 : 105;
            float u = (x + 1) * freq, v = (y + .35f) * freq;
            unsigned s = unsigned(int(floorf(u) + floorf(v) * 17813)) + 814;
            float size = rn(s);
            if (size < .91f)
                continue;
            float d = sq(fract(u) - .25f - .5f * rn(s + 1)) + sq(fract(v) - .25f - .5f * rn(s + 2));
            c += lerpV(V{.46, .77, 1}, V{1, .72, .44}, rn(s + 3)) * sq((size - .91f) * 11.f) *
                 (j ? 1.5f * expf(-d * 50.f) : 10.f * expf(-d * 480.f) + .28f * expf(-d * 26.f));
        }
    }
    return c;
}
void makeSky() {
    dome.resize(SH * SW);
    for (int j = 0; j < SH; j++)
        for (int i = 0; i < SW; i++)
            dome[j * SW + i] = skyColor((i - SW * .5f) / 1380.f, (j - 390.f) / 1380.f);
}
V sky(V dir) {
    float lenInv = 1 / sqrtf(dot(dir, dir));
    float u = dir.x * lenInv * 1380.f + SW * .5f,
          v = clamp(dir.y * lenInv * 1380.f + 390, 0.f, float(SH - 2));
    int i = int(v) * SW + int(u);
    float a = fract(u), b = fract(v);
    V col = lerpV(lerpV(dome[i], dome[i + 1], a), lerpV(dome[i + SW], dome[i + SW + 1], a), b);
    col += V{.08f, .37f, .33f} * (sc.glory * sq(sat(1.f - dir.y)));
    return lerpV(col, sc.fog, max(.88f * sc.storm, sm(-.16f, -.29f, dir.y * lenInv)));
}

// Contact occlusion in screen space, pinned to the projected scale of the scene
float cavity(int i, int x, int y, float z, float dz, V n, V ray) {
    float sum = 0;
    float r = clamp(.17f * focal * dz, H * .009f, H * .049f);
    float j = rn(i);
    float delta = z * invF;
    float nx = dot(n, sc.X) * delta, ny = -dot(n, sc.Y) * delta, nz = dot(n, ray);
    static const V taps[] = {{.13, .14}, {-.14, .13}, {-.13, -.14}, {.14, -.13},
                             {.1, .55},  {-.55, .1},  {-.10, -.55}, {.55, -.1},
                             {.8, .53},  {-.53, .8},  {-.8, -.53},  {.53, -.8}};
    for (auto a : taps) {
        float R = r * (.65f + .6f * j);
        int dx = lrintf(a.x * R), dy = lrintf(a.y * R);
        if (unsigned(x + dx) >= unsigned(W) || unsigned(y + dy) >= unsigned(H))
            continue;
        float zd = zbuf[i + dx + dy * W];
        if (zd <= 0)
            continue;
        float dd = 1 / zd - z, rad = sq(dd) + (dx * dx + dy * dy) * sq(delta);
        float dif = (dx * nx + dy * ny + dd * nz) / sqrtf(rad + .0000001f);
        sum += sat(dif - .08f) * sat(1 - 6.2f * rad);
    }
    return sq(1 - sat(sum * .102f));
}
#include "optics.h"
inline float power8(float a) { return sq(sq(sq(a))); }
V illuminate(int i, int x, int y, float z, V ray) {
    V p = sc.eye + ray * z, eye = -unit(ray);
    V n = unit(norm[i]);
    if (dot(n, eye) < 0)
        n = -n;
    Mat m = soup[owners[i]].ma;
    V base = rgb(m.rgb);
    if (m.kind == PEARL) {
        float b = sat((len(norm[i]) * z - .96f) * .5f);
        base = lerpV(V{.018, .492, .54}, V{.98, .79, .445}, b);
        m.glow *= .31f + .64f * b;
    }
    if (transmissive(m.kind)) {
        float nd = sat(dot(n, eye)), rim = sq(1 - nd);
        bool jelly = m.kind == PEARL;
        V through = transmitted(p, ray);
        float path = jelly ? .55f + nd * .74f : .28f + .24f / (.14f + nd);
        V tint = {expf(-1.6f * path), expf(-.54f * path), expf(-.46f * path)};
        float g = sat(soup[owners[i]].ma.glow);
        float t1 = sq(1 - nd);
        V silk = jelly ? V{.038f, .891f, .765f} : V{.052f, .631f, .70f};
        float coat = power8(sat(dot(n, unit(eye + sc.key))));
        V trans = through * tint * (jelly ? .65f : .86f);
        float fill = jelly ? .31f + .211f * nd : .172f + .4f * rim;
        V scatter = silk * (fill * (.19f + g * .93f)) +
                    V{.61f, 1.f, .966f} * ((jelly ? .51f : .33f) * t1 * (.2f + .88f * g));
        if (jelly)
            scatter +=
                V{1.f, .587f, .16f} * (sat((len(norm[i]) * z - 1.f) * .5f) * (.23f + .4f * g));
        if (jelly)
            scatter += V{.42f, .74f, .99f} * (.174f * rim + .071f * sq(sat(n.y)));
        else
            scatter += V{.27f, .41f, .84f} * (.107f * sq(sinf(nd * 6.5f)));
        return scatter + trans + V{.73f, 1, .96f} * (sq(coat) * (.15f + g * .42f));
    }
    float nd = dot(n, eye), lam = sat(dot(sc.key, n));
    float ao = cavity(i, x, y, z, zbuf[i], n, ray);
    float vis = lam > 0 ? sunCam.vis(p, lam) : 0;
    float metal = m.kind == METAL, gleam = m.kind == GLASS;
    float gr = rn(i);
    float fres = sq(1 - nd);
    V reflection = n * (2 * nd) - eye;
    float sheen = sat(.5f + .5f * reflection.y);
    float smudge = 1;
    V uv = p;
    bool enamel = m.rgb == 0xeda321 || m.rgb == 0xb9741e, chest = m.rgb == 0xefdabe;
    if (texHero && (enamel || chest || m.kind == FABRIC)) {
        M o = (enamel ? headTex : torsoTex);
        V d = p - o.p;
        uv = {dot(d, o.x), dot(d, o.y), dot(d, o.z)};
    }
    float u = uv.x + .37f * uv.z, v = uv.y - .82f * uv.z;
    if (m.kind == WOOD) {
        float l = noise(u * 3.1f, v * 3.1f);
        float vein = noise(u * 5.2f, v * 87 + l * 13 + 2 * noise(u * 5, v * 13));
        smudge = .49f + .56f * vein + .26f * l + .15f * noise(u * 17, v * 29);
        smudge *= .94f + .09f * sinf(610 * v + l * 67 + vein * 4);
    } else if (m.kind == PAINT || metal) {
        float fleck = noise(u * 113, v * 111), wear = noise(u * 29, v * 29);
        smudge = .8f + .172f * fleck + .21f * wear;
        float chip = sm(.77, .85, wear * .52f + fleck * .48f);
        base = lerpV(base, V{.075, .046, .026}, chip * .43f);
        if (enamel || chest) {
            float pat = fb(u * 15, v * 18, 3);
            float rim = sm(.92f, 1.02f, max(abs(uv.y) / .26f, abs(uv.x) / .424f));
            float crack = sm(.733f, .799f, .57f * pat + .32f * fleck + .139f * rim);
            base = lerpV(base, V{.102f, .063f, .032f}, crack * .89f);
            smudge *= .839f + .32f * pat + .118f * noise(u * 244, v * 239);
            metal = crack;
        }
    } else if (m.kind == SNOW || m.kind == STONE) {
        smudge = .706f + .26f * noise(u * 3.4f, v * 4.5f) + .118f * noise(17 * u, 32 * v) +
                 .14f * noise(u * 139, v * 140) + gr * .047f;
    } else if (m.kind == FABRIC)
        smudge = .81f + .126f * noise(u * 157, v * 121) + .1f * gr +
                 .087f * sq(sinf((u + v * .45f) * 395)) * sq(cosf((v - u * .45f) * 289));
    V skyFill = sc.amb * (.65f + .34f * n.y);
    V C = (skyFill + sc.sun * (lam * vis)) * ao;
    float spec = power8(sat(dot(n, unit(eye + sc.key))));
    float specAmt = .028f + .4f * metal + .18f * (m.kind == PAINT) + .63f * gleam;
    V highlights = sc.sun * (vis * sq(sq(spec)) * specAmt * 1.65f);
    float back = dot(n, unit(V{.54f, .52f, -.79f}));
    highlights += sc.rim * (sq(sat(back)) * (.2f + .8f * fres)) * (.38f + specAmt);
    if (metal || gleam || m.kind == PAINT) {
        float refraction = (.015f + .54f * fres) * (.14f + .86f * sheen);
        highlights += sc.rim * refraction * (.4f + metal + gleam);
        float band = sm(.16, .195, reflection.y) * (1 - sm(.23, .52, reflection.y));
        highlights += V{.52, .71, .98} * band * (.022f + metal * .15f + gleam * .081f) *
                      sm(.18, .75, abs(reflection.x));
    }
    for (auto l : bulbs) {
        V d = l.p - p;
        float d2 = dot(d, d) + .0001f, a = d2 * l.inv;
        if (a > 38)
            continue;
        V ll = d * (1 / sqrtf(d2));
        float ndl = sat(.11f + .89f * dot(n, ll));
        float attenuation = (1.f / (1 + a) - .02564f);
        V e = l.c * attenuation;
        C += e * (ndl * (.24f + .76f * ao));
        float sp = power8(sat(dot(n, unit(ll + eye))));
        highlights += e * (sq(sq(sq(sp))) * specAmt * (1 - .64f * gleam));
    }
    V result = base * (C * smudge + V{m.glow, m.glow, m.glow}) + highlights * ao * smudge;
    if (m.kind == GLASS && m.rgb == 0x0b121e) {
        V reflected = transmitted(p + n * .004f, reflection, .033f);
        result += reflected * (.084f + .104f * fres);
    }
    if (sc.cold > 0) {
        float y = dot(result, V{.262f, .626f, .112f});
        V cool = {.113f * y + .14f * result.x, .364f * y + .192f * result.y,
                  .78f * y + .45f * result.z};
        bool keeper = m.rgb == 0xeda321 || m.rgb == 0xb9741e || m.rgb == 0xefdabe ||
                      m.rgb == 0xb7231c || m.rgb == 0x901b14 || m.rgb == 0xd3381b;
        float coverage = keeper ? .29f : (m.glow > .8f ? .17f : m.kind == GLASS ? .62f : .962f);
        if (m.glow > .7f && z > sc.focus + .65f)
            coverage = .96f;
        result = lerpV(result, cool, sc.cold * coverage);
    }
    if (m.kind == STONE) {
        float band = sm(19, 52, z) * .35f + sm(46, 91, z) * .245f;
        result = lerpV(result, sc.fog + V{.093f, .122f, .172f}, band);
    }
    if (m.kind == SNOW)
        result += V{.035f, .055f, .098f} * ao;
    float fogginess = sc.air * max(0.f, z - (sc.indoor ? .6f : 1.55f));
    return lerpV(result, sc.fog, sat(fogginess / (1 + fogginess)));
}
void scatter() {
    if (sc.beam <= 0)
        return;
    V ad = sc.beamPos - sc.eye, b = sc.beamDir;
    float ab = dot(ad, b);
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            int i = y * W + x;
            V d = sc.worldRay(x, y);
            float a = dot(d, d), c = dot(b, d), e = dot(d, ad);
            float dist = (e - c * ab) / max(.001f, a - c * c);
            float l = clamp(c * dist - ab, 0.f, 39.f);
            if (l < .05f)
                continue;
            dist = (e + c * l) / a;
            if (dist < 0 || dist * zbuf[i] > 1.02f)
                continue;
            V off = d * dist - ad - b * l;
            float d2 = dot(off, off) / sq(.36f + l * .135f);
            if (d2 >= 6)
                continue;
            float value =
                (.38f * sq(sat(1.f - d2)) + .28f * expf(-4 * d2) + .052f * sq(1 - d2 / 6)) *
                sm(39, 12, l);
            frame[i] += sc.beamColor * V{1, .53, .157} * (sc.beam * value);
        }
}
void addSpot(float u, float v, float z, float rad, V col, float slide = 0) {
    rad = max(.9f, rad);
    float inv = 1 / rad;
    int x0 = max(0, int(u - rad - fabsf(slide))), x1 = min(W - 1, int(u + rad + fabsf(slide)));
    int y0 = max(0, int(v - rad)), y1 = min(H - 1, int(v + rad));
    for (int y = y0; y <= y1; ++y) {
        float dy = (y - v) * inv;
        for (int x = x0; x <= x1; ++x) {
            int i = y * W + x;
            if (z * zbuf[i] > 1.f)
                continue;
            float dx = (x - u + slide * dy) * inv;
            float t = sat(1 - dx * dx - dy * dy);
            frame[i] += col * sq(t);
        }
    }
}
void particles() {
    for (auto e : sprites) {
        V q = sc.view(e.p);
        if (q.z < .03f)
            continue;
        V v = sc.project(q);
        float r = e.r * focal * v.z;
        addSpot(v.x, v.y, q.z - e.r * .77f, r, e.c, 0);
    }
    int flakes = sc.indoor ? 160 : 1750 + sc.storm * 12700;
    float t = sc.time, storm = sc.storm;
    if (storm > 0)
        for (int i = 1; i <= 280; i++) {
            float u = fract(rn(i + 711) + t * (.94f + rn(i))) * 1.2f - .1f;
            float v = fract(rn(i + 75) + .273f * t);
            for (int j = 0; j < 20; j++) {
                float w = j / 20.f;
                addSpot((u + .029f * w) * W, (v + .0074f * w) * H, 1.64f,
                        H * (.001f + .0017f * rn(i + 119)),
                        V{.59, .77, 1} * (storm * (1 - w) * .29f), -1.f);
            }
        }
    for (int k = 0; k < flakes; k++) {
        int seed = k * 8;
        float s = rn(seed + 1);
        float z = sc.indoor ? (.7f + rn(seed + 3) * 5.f)
                            : (.5f + sq(.98f - .78f * s) * min(68.f, sc.focus * 2.9f + 10.f));
        float speed = (.3f + .7f * rn(seed + 4)) * (sc.indoor ? .025f : .14f + .97f / (1 + z));
        float x =
            fract(rn(seed + 2) + speed * (.19f * t + storm * 3.1f * t + .06f * sinf(t + 17 * s)));
        float y = fract(rn(seed + 5) + speed * (.45f * t + .16f * sinf(1.7f * t + 90 * s)));
        float r = H * (.00088f + .0065f / (z + .1f)) * (.55f + .9f * rn(seed + 7));
        float f = sat(1.5f / z);
        V col = sc.indoor ? V{.62, .36, .15} : V{.61, .81, 1};
        col = col * (rn(seed + 6) * (.58f - .38f * f) * (.6f + .4f * sinf(174 * s + 2 * t)));
        addSpot((x * 1.08f - .04f) * W, (y * 1.04f - .02f) * H, z, r, col, r * (.5f - storm * 5.f));
    }
}
void lensBlur() {
    if (sc.aperture <= 0)
        return;
    tmpC.resize(N);
    // separable, depth-dependent kernel with highlights preserved
    for (int pass = 0; pass < 2; pass++) {
        int stride = pass ? W : 1;
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) {
                int i = y * W + x;
                float q = zbuf[i], delta = abs(1 - sc.focus * q);
                float r = min(.012f * H, sc.aperture * H * delta) * (q == 0 ? .23f : 1.f);
                int l = int(r);
                if (l < 1) {
                    tmpC[i] = frame[i];
                    continue;
                }
                int p = pass ? y : x, dim = pass ? H : W;
                int n = min(l, 13);
                V sum = frame[i];
                float num = 1;
                for (int a = -n; a <= n; a++) {
                    if (a == 0)
                        continue;
                    int k = lrintf(a * r / n);
                    if (unsigned(p + k) >= unsigned(dim))
                        continue;
                    int j = i + k * stride;
                    float w = (1 - .93f * sq(a / (n + .65f))) * sat(r + .6f - abs(k)) *
                              sat(1 + sc.focus * (q - zbuf[j]) * 3.f);
                    sum += frame[j] * w;
                    num += w;
                }
                tmpC[i] = sum / num;
            }
        frame.swap(tmpC);
    }
}
void diffusion() {
    int w = W, h = H;
    vector<V> src = frame, dst;
    for (int l = 1; l <= 6; l++) {
        int ww = w / 2, hh = h / 2;
        if (ww < 2 || hh < 2)
            break;
        dst.resize(ww * hh);
        for (int y = 0; y < hh; y++)
            for (int x = 0; x < ww; x++) {
                int a = y * w * 2 + 2 * x;
                V c = (src[a] + src[a + 1] + src[a + w] + src[a + w + 1]) * .25f;
                if (l == 1)
                    c = c * sm(.38f, 1.66f, max({c.x, c.y, c.z}));
                dst[y * ww + x] = c;
            }
        src.swap(dst);
        w = ww;
        h = hh;
        if (l != 2 && l != 4 && l != 6)
            continue;
        for (int y = 0; y < H; y++) {
            float yy = (y + .5f) * h / H - .5f;
            int j = clamp((int)yy, 0, h - 2);
            float b = sat(yy - j);
            for (int x = 0; x < W; x++) {
                float xx = (x + .5f) * w / W - .5f;
                int i = clamp((int)xx, 0, w - 2);
                float a = sat(xx - i);
                int k = j * w + i;
                frame[y * W + x] +=
                    lerpV(lerpV(src[k], src[k + 1], a), lerpV(src[k + w], src[k + w + 1], a), b) *
                    (l == 2   ? .104f
                     : l == 4 ? .145f
                              : .209f);
            }
        }
    }
}
// Narkowicz filmic fit with a separate display transform. See THIRD_PARTY.md.
float tone(float c) {
    c = max(0.f, c * .69f);
    return sqrtf(sat((c * (2.51f * c + .03f)) / (c * (2.43f * c + .59f) + .14f)));
}
void finish() {
    dataOut.resize(N * 3);
    tmpC.resize(N);
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            int i = y * W + x;
            float dist = sq(x * 2.f / W - 1) + sq(y * 2.f / H - 1);
            V c = frame[i] * (sc.exposure * (1.f - .26f * dist));
            tmpC[i] = {tone(c.x), tone(c.y), tone(c.z)};
        }
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            int i = y * W + x;
            V c = tmpC[i];
            if (y && x && x + 1 < W && y + 1 < H) {
                V nb = (tmpC[i - 1] + tmpC[i + 1] + tmpC[i + W] + tmpC[i - W]) * .25f;
                c = lerpV(c, nb, .54f * sm(.016, .16, len(c - nb)));
            }
            float grain = (rn(i + int(sc.time * 24) * 92789u) - .5f) * .012f;
            auto out = [&](float a) {
                return (unsigned char)(sat(a + grain) * sc.fade * 255 + .49f);
            };
            dataOut[i * 3] = out(c.x);
            dataOut[i * 3 + 1] = out(c.y);
            dataOut[i * 3 + 2] = out(c.z);
        }
}
void render() {
    if (!W)
        throw logic_error("Call start(width) first");
    sc.lens();
    raster();
    frame.resize(N);
    static bool schematic = getenv("CLAY");
    if (schematic) {
        for (int i = 0; i < N; i++) {
            auto m = zbuf[i] ? soup[owners[i]].ma : Mat{0x787878};
            float val = zbuf[i] ? (.038f + .38f * sat(len(rgb(m.rgb)) * .93f + .048f)) *
                                          (.48f + .79f * abs(dot(unit(norm[i]), sc.key))) +
                                      m.glow * .49f
                                : .093f;
            frame[i] = {val, val, val};
        }
        scatter();
        particles();
        finish();
        return;
    }
    traceSetup();
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            int i = y * W + x;
            V ray = sc.worldRay(x, y);
            frame[i] = zbuf[i] ? illuminate(i, x, y, 1 / zbuf[i], ray) : sky(ray);
        }
    scatter();
    particles();
    lensBlur();
    diffusion();
    finish();
}
// Only one framebuffer is active. Set the dimensions once, before the first frame.
void start(int width, bool portrait = false) {
    if (width < 64 || width > 4096)
        throw invalid_argument("width must be in [64,4096]");
    W = width;
    H = portrait ? width * 16 / 9 : width * 9 / 16;
    N = W * H;
    SS = clamp(W, 640, 2048);
    makeSky();
}
void clearSet(float t) {
    texHero = false;
    sc = Stage{};
    sc.time = t;
    soup.clear();
    bulbs.clear();
    sprites.clear();
}
