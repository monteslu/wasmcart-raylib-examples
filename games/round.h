#pragma once
#include "rlgl.h"
// The world shaders don't sample UVs. Mark curved vertices in the unused
// UV channel so adjacent flat panels keep their geometric normals even
// when raylib batches both in the same draw call.
static inline void smoothVertex(Vector3 p, Vector3 n) {
    rlTexCoord2f(-8, 0);
    rlNormal3f(n.x, n.y, n.z);
    rlVertex3f(p.x, p.y, p.z);
}
static void smoothTube(Vector3 a, Vector3 b, float r, float s, int sides, Color c) {
    Vector3 axis = Vector3Subtract(b, a);
    float len = Vector3Length(axis);
    if (len < 1e-7f)
        return;
    axis = Vector3Scale(axis, 1 / len);
    Vector3 u = Vector3Normalize(Vector3Perpendicular(axis));
    Vector3 v = Vector3CrossProduct(axis, u);
    if (sides < 6)
        sides = 6;
    Vector3 slope = Vector3Scale(axis, (r - s) / len), lo = {0}, hi = {0}, last = {0};
    rlBegin(RL_TRIANGLES);
    rlColor4ub(c.r, c.g, c.b, c.a);
    for (int i = 0; i <= sides; i++) {
        float angle = i * 2 * PI / sides;
        Vector3 radial = Vector3Add(Vector3Scale(u, cosf(angle)), Vector3Scale(v, sinf(angle)));
        Vector3 p = Vector3Add(a, Vector3Scale(radial, r));
        Vector3 q = Vector3Add(b, Vector3Scale(radial, s));
        Vector3 n = Vector3Normalize(Vector3Add(radial, slope));
        if (i) {
            if (r > 0) {
                smoothVertex(lo, last);
                smoothVertex(p, n);
                smoothVertex(hi, last);
                Vector3 down = Vector3Negate(axis);
                smoothVertex(a, down);
                smoothVertex(p, down);
                smoothVertex(lo, down);
            }
            if (s > 0) {
                smoothVertex(p, n);
                smoothVertex(q, n);
                smoothVertex(hi, last);
                smoothVertex(b, axis);
                smoothVertex(hi, axis);
                smoothVertex(q, axis);
            }
        }
        lo = p;
        hi = q;
        last = n;
    }
    rlTexCoord2f(0, 0);
    rlEnd();
}
static inline void globePoint(Vector3 p, float r, Vector3 n) {
    smoothVertex(Vector3Add(p, Vector3Scale(n, r)), n);
}
static void smoothOrb(Vector3 center, float radius, int rings, int slices, Color color) {
    if (radius <= 0)
        return;
    if (slices < 8)
        slices = 8;
    if (rings < 5)
        rings = 5;
    Vector2 circle[97];
    if (slices > 96)
        slices = 96;
    for (int i = 0; i <= slices; i++)
        circle[i] = (Vector2){cosf(2 * PI * i / slices), sinf(2 * PI * i / slices)};
    rlBegin(RL_TRIANGLES);
    rlColor4ub(color.r, color.g, color.b, color.a);
    float sy = -1, sr = 0;
    for (int k = 0; k <= rings; k++) {
        float a = PI * ((k + 1.f) / (rings + 1) - .5f), ey = sinf(a), er = cosf(a);
        Vector3 lo = {sr, sy, 0}, hi = {er, ey, 0};
        for (int i = 1; i <= slices; i++) {
            Vector3 p = {sr * circle[i].x, sy, sr * circle[i].y},
                    q = {er * circle[i].x, ey, er * circle[i].y};
            if (k) {
                globePoint(center, radius, lo);
                globePoint(center, radius, hi);
                globePoint(center, radius, p);
            }
            if (k < rings) {
                globePoint(center, radius, p);
                globePoint(center, radius, hi);
                globePoint(center, radius, q);
            }
            lo = p;
            hi = q;
        }
        sy = ey;
        sr = er;
    }
    rlTexCoord2f(0, 0);
    rlEnd();
}
