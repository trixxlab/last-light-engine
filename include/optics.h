// SPDX-License-Identifier: MIT
// Copyright (c) 2026 TrixxLab Studios
#pragma once
#ifdef USE_EMBREE
#include <embree4/rtcore.h>
RTCDevice optDevice = nullptr;
RTCScene optScene = nullptr;
#endif
bool transmissive(Finish f) { return f == PEARL || f == SILK; }
void traceSetup() {
#ifdef USE_EMBREE
    if (optScene) {
        rtcReleaseScene(optScene);
        optScene = nullptr;
    }
    if (soup.empty())
        return;
    if (!optDevice)
        optDevice = rtcNewDevice("threads=1");
    if (!optDevice)
        throw runtime_error("Unable to initialize Embree");
    optScene = rtcNewScene(optDevice);
    rtcSetSceneBuildQuality(optScene, RTC_BUILD_QUALITY_LOW);
    auto geom = rtcNewGeometry(optDevice, RTC_GEOMETRY_TYPE_TRIANGLE);
    size_t nf = soup.size();
    // Own the vertices on the Embree side. Scene memory may outlive the triangle list.
    auto positions = static_cast<float *>(
        rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_VERTEX, 0, RTC_FORMAT_FLOAT3, 12, nf * 3));
    auto idx = (unsigned *)rtcSetNewGeometryBuffer(geom, RTC_BUFFER_TYPE_INDEX, 0, RTC_FORMAT_UINT3,
                                                   12, nf);
    for (size_t i = 0; i < nf; i++) {
        unsigned k = i * 3;
        unsigned j = 3 * k;
        for (V p : {soup[i].a, soup[i].b, soup[i].c}) {
            positions[j++] = p.x;
            positions[j++] = p.y;
            positions[j++] = p.z;
        }
        idx[i * 3] = k;
        idx[i * 3 + 1] = k + 1;
        idx[i * 3 + 2] = transmissive(soup[i].ma.kind) ? k : k + 2;
    }
    rtcSetGeometryBuildQuality(geom, RTC_BUILD_QUALITY_LOW);
    rtcCommitGeometry(geom);
    rtcAttachGeometry(optScene, geom);
    rtcReleaseGeometry(geom);
    rtcCommitScene(optScene);
#endif
}
V transmitted(V p, V d, float near = .008f) {
#ifdef USE_EMBREE
    if (optScene) {
        RTCRayHit q{};
        q.ray.org_x = p.x;
        q.ray.org_y = p.y;
        q.ray.org_z = p.z;
        q.ray.dir_x = d.x;
        q.ray.dir_y = d.y;
        q.ray.dir_z = d.z;
        q.ray.tnear = near;
        q.ray.tfar = 18.f;
        q.ray.mask = 0xffffffff;
        q.hit.geomID = RTC_INVALID_GEOMETRY_ID;
        rtcIntersect1(optScene, &q);
        if (q.hit.geomID != RTC_INVALID_GEOMETRY_ID) {
            auto &m = soup[q.hit.primID].ma;
            return rgb(m.rgb) *
                   (m.glow + .16f +
                    .28f * abs(dot(unit(V{q.hit.Ng_x, q.hit.Ng_y, q.hit.Ng_z}), sc.key)));
        }
    }
#endif
    (void)p;
    (void)near;
    return sky(d) * .46f;
}

void shutdownRenderer() {
#ifdef USE_EMBREE
    if (optScene)
        rtcReleaseScene(optScene);
    if (optDevice)
        rtcReleaseDevice(optDevice);
    optScene = nullptr;
    optDevice = nullptr;
#endif
}
