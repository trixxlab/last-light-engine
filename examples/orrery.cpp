// SPDX-License-Identifier: MIT
// Copyright (c) 2026 TrixxLab Studios
#include "render.h"
#include <charconv>
#include <iostream>
#include <string_view>

// A brass orrery carved from primitives. The clock makes one turn every 8 s.
void orrery(float seconds) {
    clearSet(seconds);
    float phase = seconds * TAU / 8;
    sc.eye = {.35f + .48f * sinf(phase), 1.69f, 4.35f};
    sc.aim = {0, 1.05f, 0};
    sc.fov = 33;
    sc.aperture = .012f;
    sc.sun = {.81f, .94f, 1.32f};
    sc.amb = {.11f, .175f, .32f};
    sc.key = {-.71f, .49f, .31f};
    const Mat brass{0xcd853b, .04f, METAL}, edge{0xffbc62, .24f, METAL}, blue{0x163c50, 0, PAINT},
        frost{0xcaddef, 0, SNOW}, dark{0x283449, 0, STONE};
    box(T(0, -.17f, 0), {19, .30f, 12}, frost, .08f, 2);
    for (int i = 0; i < 50; i++) {
        float x = rn(i) * 17 - 8.5f, y = .35f + rn(i + 50) * 1.5f, z = -4 + rn(i + 100) * 1.9f;
        M rock = T(x, .02f, z) * Rz(.4f - rn(i + 150) * .8f) * Ry(rn(i + 200) * PI);
        cyl(rock, .72f, y, dark, 6, .45f);
        cyl(rock * T(0, y * .5f, 0), .5f, .081f, frost, 6, .47f);
    }
    for (int i = 0; i < 100; i++) {
        float x = 6 * rn(5 * i + 2) - 3, z = rn(5 * i + 3) * 5 - 3;
        float r = .009f + .066f * rn(5 * i + 4);
        ball(T(x, -.022f, z), {r, r * .48f, r}, frost, 9);
    }
    for (int i = 0; i < 5; i++) {
        float r = .83f - .048f * i;
        cyl(T(0, .045f + .086f * i, 0), r, .09f, i % 2 ? brass : blue, 64, r - .028f);
        ring(T(0, .072f + .086f * i, 0), r - .014f, .012f, edge, 64);
    }
    for (int i = 0; i < 30; i++) {
        M m = Ry(TAU * i / 30) * T(0, .207f, .72f);
        box(m, {.036f, .037f, .025f}, edge, .005f);
    }
    cyl(T(0, .56f, 0), .22f, .30f, brass, 48, .09f);
    M pivot = T(0, 1.33f, 0);
    for (int i = 0; i < 3; i++) {
        M axle =
            pivot * Rz(.24f + .7f * i) * Ry((i == 1 ? -phase : phase) + i) * Rx(.94f + .2f * i);
        float radius = .9f - .11f * i;
        ring(axle, radius, .023f, i == 0 ? edge : brass, 96, 10);
        for (int k = 0; k < 32; k++) {
            M marker = axle * Ry(TAU * k / 32) * T(radius, 0, 0);
            ball(marker, {.035f, .035f, .035f}, k % 4 == 0 ? edge : blue, 10);
        }
        M moon = axle * T(radius, 0, 0);
        ball(moon, {.109f, .109f, .109f}, {0x54f3ff, .9f, PEARL}, 32);
        halo(moon.p, 0x63e9ff, .5f, .35f);
        light(moon.p, 0x5ffaff, 1.15f, .23f);
    }
    ring(pivot * Rx(PI / 2), .925f, .028f, brass, 100);
    for (int i = 0; i < 12; i++)
        box(pivot * Rz(i * TAU / 12) * T(0, .925f, 0), {.051f, .073f, .05f}, edge, .008f);
    ball(pivot, {.235f, .235f, .235f}, {0xffdb8a, 4.7f}, 48);
    light(pivot.p, 0xff963a, 5.6f, .63f);
    halo(pivot.p, 0xffae51, 1.66f, .66f);
    render();
}

int number(string_view arg, int low, int high) {
    int n;
    auto r = from_chars(arg.data(), arg.data() + arg.size(), n);
    if (r.ec != errc{} || r.ptr != arg.data() + arg.size() || n < low || n > high)
        throw invalid_argument("Number out of range or malformed");
    return n;
}
int main(int argc, char **argv) {
    try {
        if (argc != 3 && argc != 4)
            throw invalid_argument("Wrong number of arguments");
        int width = number(argv[1], 64, 4096);
        int first = number(argv[2], 0, 1000000);
        int count = argc == 4 ? number(argv[3], 1, 10000) : 1;
        start(width);
        // A single frame is a portable pixmap. A sequence is headerless RGB24.
        if (argc == 3)
            cout << "P6\n" << W << " " << H << "\n255\n";
        for (int i = 0; i < count; i++) {
            orrery((first + i) / 24.f);
            cout.write(reinterpret_cast<const char *>(dataOut.data()), dataOut.size());
            if (!cout)
                throw runtime_error("Output write failed");
        }
        shutdownRenderer();
        return 0;
    } catch (const exception &e) {
        cerr << e.what() << "\nUsage: orrery WIDTH FRAME [COUNT]\n";
        return 1;
    }
}
