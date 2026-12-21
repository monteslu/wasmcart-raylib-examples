// A lofted boat is built from station rings. Every point and tangent is
// evaluated after steering, pitching and barrel rolling the entire assembly.
enum Shell { FLOAT_HULL, TUNNEL, CANOPY, FOIL, FIN };
typedef struct {
    enum Shell part;
    int side;
    bool rival;
    Color paint, ivory, carbon, brass;
} Mould;
static Color lacquer(Color c) {
    c.a = 248;
    return c;
}
static float chine(float x) { return x * (1.5f - .5f * x * x); }
static Vector3 station(Mould m, float u, float sn, float cs) {
    int s = m.side;
    if (m.part == FLOAT_HULL) {
        float taper = sqrtf(.001f + u * (2 - u));
        float nose = (1 - u) * (1 - u);
        float radius = (.38f + .079f * sinf(PI * u)) * taper;
        float x = s * (.942f + .16f * nose + .071f * u * u);
        float y = .178f + .24f * nose - .045f * u;
        float z = -3.13f + 4.85f * u;
        float width = sn * (1.16f - .16f * sn * sn);
        float keel = cs > 0 ? .396f * chine(cs) : .497f * cs * (1 - .41f * sn * sn);
        return boat(x + radius * width, y + taper * keel, z + .08f * nose * cs);
    }
    if (m.part == TUNNEL) {
        float width = .04f + .702f * sqrtf(u * (2 - u)) + .16f * sinf(PI * u);
        float depth = .04f + .213f * sqrtf(u * (2 - u)) + .074f * sinf(PI * u);
        return boat(width * chine(sn), .369f + .067f * sinf(PI * u) + depth * chine(cs),
                    -2.45f + 4.08f * u);
    }
    if (m.part == CANOPY) {
        float v = PI * u, shape = sinf(v);
        return boat(.51f * sn * shape,
                    .528f + (cs > 0 ? .712f : .251f) * cs * shape + .064f * shape,
                    -.447f - 1.17f * cosf(v) + .245f * cs * shape);
    }
    if (m.part == FIN) {
        u += .105f * cs * sinf(PI * u);
        float z = .88f + .65f * u + .15f * sinf(PI * u);
        return boat(s * (1.236f + .208f * u) + sn * (.079f - .035f * u), .297f + .86f * u,
                    z + cs * (.71f - .316f * u) + .055f * sn);
    }
    float f = 2 * u - 1, sweep = f * f;
    return boat(f * 1.45f, .789f + .292f * sweep + .046f * cs + .026f * sn,
                1.61f + .069f * sweep - .239f * sn);
}
static Color livery(Mould m, float u, float sn, float cs) {
    if (m.part == CANOPY) {
        if (cs < .213f)
            return m.carbon;
        if (cs < .286f)
            return m.brass;
        if (u > .716f && u < .763f)
            return m.carbon;
        if (u > .763f && u < .797f)
            return m.ivory;
        if (u > .797f)
            return m.carbon;
        if (fabsf(sn) < .062f && u > .21f)
            return m.carbon;
        Color glass = C(06263b);
        glass.a = 250;
        return glass;
    }
    if (m.part == FIN) {
        if (u > .915f || cs < -.78f)
            return m.carbon;
        if (u > .837f)
            return m.brass;
        if (u > .63f && u < .774f)
            return m.ivory;
        return m.paint;
    }
    if (m.part == FOIL) {
        float span = fabsf(u - .5f) * 2;
        if (sn < -.87f)
            return m.brass;
        if (span > .895f || span < .19f)
            return m.carbon;
        if (span > .68f && span < .813f)
            return m.ivory;
        return m.paint;
    }
    if (m.part == FLOAT_HULL) {
        if (cs < -.06f || u > .97f)
            return m.carbon;
        if (cs < .13f)
            return m.brass;
        float stripe = sn * m.side + .24f;
        if (stripe > .55f && stripe < .92f)
            return m.ivory;
        if (stripe > .966f && stripe < 1.1f)
            return m.carbon;
        if (u > .754f && u < .81f && sn * m.side < .01f)
            return m.brass;
        return m.paint;
    }
    if (cs < .12f || u > .718f)
        return m.carbon;
    if (fabsf(sn) < .24f)
        return m.ivory;
    return m.paint;
}
typedef struct {
    Vector3 p, n;
} SkinPoint;
static void skinVertex(SkinPoint v) { smoothVertex(v.p, v.n); }
static void loft(Mould m, int steps, int sides) {
    // Circular buffer with one extra section on both ends for tangents.
    Vector3 points[3][48];
    SkinPoint rim[2][48];
    float ss[48], cc[48];
    for (int i = 0; i < sides; i++) {
        float a = 2 * PI * i / sides;
        ss[i] = sinf(a);
        cc[i] = cosf(a);
    }
    rlBegin(RL_TRIANGLES);
    for (int k = 0; k <= steps + 2; k++) {
        float u = Clamp((k - 1.f) / steps, .0005f, .9995f);
        for (int i = 0; i < sides; i++)
            points[k % 3][i] = station(m, u, ss[i], cc[i]);
        if (k < 2)
            continue;
        Vector3 *cur = points[(k - 1) % 3];
        SkinPoint *next = rim[k % 2], *prev = rim[(k - 1) % 2];
        for (int i = 0; i < sides; i++) {
            Vector3 radial = Vector3Subtract(cur[(i + 1) % sides], cur[(i + sides - 1) % sides]);
            Vector3 along = Vector3Subtract(points[k % 3][i], points[(k - 2) % 3][i]);
            // A fin has a vertical spine in place of the hull's longitudinal one.
            Vector3 normal = Vector3Normalize(Vector3CrossProduct(along, radial));
            if (m.part == FIN)
                normal = Vector3Negate(normal);
            next[i] = (SkinPoint){cur[i], normal};
        }
        if (k == 2)
            continue;
        for (int i = 0; i < sides; i++) {
            int j = (i + 1) % sides;
            Color c = livery(m, (k - 2.5f) / steps, .5f * (ss[i] + ss[j]), .5f * (cc[i] + cc[j]));
            rlColor4ub(c.r, c.g, c.b, c.a);
            int a = m.part == FIN ? j : i, b = m.part == FIN ? i : j;
            skinVertex(prev[a]);
            skinVertex(next[a]);
            skinVertex(next[b]);
            skinVertex(prev[a]);
            skinVertex(next[b]);
            skinVertex(prev[b]);
        }
    }
    rlTexCoord2f(0, 0);
    rlEnd();
    // Seal the transom and exposed ends of the stabilisers.
    if (m.part == CANOPY)
        return;
    for (int side = 0; side <= 1; side++) {
        float u = side ? .9995f : .0005f;
        Vector3 hub = station(m, u, 0, 0);
        for (int i = 0; i < sides; i++) {
            int j = (i + 1) % sides;
            tri(hub, station(m, u, ss[i], cc[i]), station(m, u, ss[j], cc[j]), m.carbon);
        }
    }
}
// Twin contra-rotating impellers inside stepped titanium pump housings.
static void waterJet(Mould m, bool burning, bool detail) {
    float x = m.side * 1.01f, y = .153f;
    Color metal = lacquer(C(899aaa)), deep = C(081427), lip = lacquer(C(474b59));
    Color jet = burning ? (m.rival ? C(ffba47) : C(6beaff)) : C(f36c19);
    static const float lipSections[][3] = {
        {1.57f, .346f, .359f},  {1.737f, .36f, .395f},  {1.777f, .395f, .396f},
        {1.813f, .394f, .344f}, {1.859f, .344f, .344f}, {1.934f, .345f, .366f},
        {1.953f, .366f, .372f}, {1.978f, .372f, .347f}, {2.01f, .347f, .319f},
        {2.027f, .319f, .302f}, {2.033f, .302f, .296f}};
    Color finish[] = {m.carbon, m.brass, metal, lip,   m.carbon,
                      m.paint,  metal,   lip,   metal, m.carbon};
    for (int i = 0; i < 10; i++) {
        const float *r = lipSections[i];
        smoothTube(boat(x, y, r[0]), boat(x, y, lipSections[i + 1][0]), r[1], r[2],
                   detail ? 32 : 14, finish[i]);
    }
    smoothTube(boat(x, y, 2.034f), boat(x, y, 2.038f), .281, .28, detail ? 32 : 14, deep);
    int blades = detail ? 13 : 7;
    for (int i = 0; i < blades; i++) {
        float a = 2 * PI * i / blades + surf * (burning ? 13 : 5) * m.side;
        float b = a + .36f * m.side, c = a + .58f * m.side;
        Vector3 root = boat(x + .127f * cosf(a), y + .127f * sinf(a), 2.049f);
        Vector3 vane = boat(x + .26f * cosf(b), y + .26f * sinf(b), 2.041f);
        Vector3 tip = boat(x + .263f * cosf(c), y + .263f * sinf(c), 2.063f);
        tri(root, vane, tip, metal);
        tri(root, tip, boat(x + .135f * cosf(b), y + .135f * sinf(b), 2.055f), lip);
    }
    smoothTube(boat(x, y, 2.042f), boat(x, y, 2.076f), .164, .169, 24, jet);
    smoothTube(boat(x, y, 2.076f), boat(x, y, 2.115f), .13, .119, 24, m.carbon);
    smoothTube(boat(x, y, 2.116f), boat(x, y, 2.151f), .094, .064, 20, metal);
    smoothTube(boat(x, y, 2.152f), boat(x, y, 2.161f), .05, .048, 12, jet);
    if (burning) {
        float surge = .5f + .5f * sinf(surf * 31 + m.side);
        smoothTube(boat(x, y, 2.164f), boat(x, y + .047f, 2.516f + .05f * surge), .097, .013, 16,
                   WHITE);
        for (int k = 0; k < 9; k++) {
            float q = k * 2.4f * PI + m.side * surf * 3;
            float a = x + .115f * cosf(q), b = y + .115f * sinf(q);
            float len = .26f + .5f * rnd(k + 12) + .12f * sinf(k + surf * 21);
            smoothTube(boat(a, b, 2.152f), boat(a + .042f * cosf(q), b + .071f, 2.174f + len), .043,
                       .002, 6, Fade(k % 3 == 0 ? WHITE : C(32dbff), .61f));
        }
    }
    if (!detail)
        return;
    for (int i = 0; i < 8; i++) {
        float a = 2 * PI * (i + .5f) / 8;
        float u = x + .364f * cosf(a), v = y + .364f * sinf(a);
        smoothTube(boat(u, v, 1.81f), boat(u, v, 1.86f), .028, .021, 6, lip);
        smoothTube(boat(u, v, 1.86f), boat(u, v, 1.87f), .017, .017, 6, metal);
    }
    // Curved cooling hose with crimped collars, anchored behind the intake.
    Vector3 end = boat(x, .473f, 1.87f);
    for (int i = 1; i < 10; i++) {
        float u = i / 9.f;
        Vector3 p = boat(x - .256f * m.side * u, .473f + .156f * sinf(u * PI), 1.87f - .78f * u);
        smoothTube(end, p, .036, .036, 9,
                   (i == 1 || i == 9)   ? metal
                   : (i == 2 || i == 8) ? m.brass
                                        : m.carbon);
        end = p;
    }
}
static void bodywork(bool rival, bool burning) {
    Mould m = {FLOAT_HULL,
               1,
               rival,
               lacquer(rival ? C(008f91) : C(d32d13)),
               lacquer(C(f7ead2)),
               lacquer(C(172337)),
               lacquer(rival ? C(cef031) : C(f79823))};
    bool detail = !rival || hullZ > -24;
    bool inside = cockpit && !rival && mode != TITLE;
    m.part = TUNNEL;
    loft(m, detail ? 20 : 10, detail ? 32 : 16);
    if (!inside) {
        m.part = CANOPY;
        loft(m, detail ? 32 : 16, detail ? 48 : 24);
    }
    for (int s = -1; s <= 1; s += 2) {
        m.side = s;
        m.part = FLOAT_HULL;
        loft(m, detail ? 26 : 13, detail ? 40 : 16);
        if (inside)
            continue;
        m.part = FIN;
        loft(m, detail ? 16 : 8, detail ? 24 : 12);
        waterJet(m, burning, detail);
        // Aerofoil endplates extend into the float shells, with tension struts
        // bracketing the rear hatch and deck-mounted ceramic exhaust slats.
        smoothTube(boat(s * .504f, .383f, 1.44f), boat(s * .716f, .882f, 1.66f), .072f, .041f, 12,
                   m.carbon);
        smoothTube(boat(s * .69f, .813f, 1.63f), boat(s * .711f, .863f, 1.65f), .05f, .05f, 12,
                   m.brass);
        if (detail) {
            for (int k = 0; k < 4; k++) {
                float z = .751f + k * .132f;
                smoothTube(boat(.87f * s, .58f, z), boat(1.145f * s, .525f, z + .065f), .033f,
                           .022f, 9, m.carbon);
            }
            // Red and green navigation lights sit in recessed carbon collars.
            smoothTube(boat(1.422f * s, 1.128f, 1.807f), boat(1.422f * s, 1.129f, 1.977f), .038,
                       .043, 14, m.carbon);
            smoothOrb(boat(1.422f * s, 1.129f, 1.98f), .035, 6, 11, s < 0 ? C(ff4612) : SEA);
        }
    }
    if (inside)
        return;
    // Rear cooling vents above the hatch, gasket trim and two rails.
    for (int s = -1; s <= 1; s += 2) {
        sheet(boat(0, .98f, .65f), boat(s * .22f, .891f, .547f), boat(s * .35f, .617f, .86f),
              boat(0, .666f, .93f), m.carbon);
        smoothTube(boat(.233f * s, .899f, .549f), boat(.412f * s, .652f, 1.14f), .025, .017, 10,
                   m.brass);
        for (int k = 0; k < 4; k++) {
            float y = .953f - k * .068f;
            float z = .688f + .056f * k;
            smoothTube(boat(s * .05f, y, z), boat(s * (.18f + .027f * k), y - .045f, z - .09f),
                       .025, .031, 9, lacquer(C(536276)));
        }
    }
    // Central transom, heat exchanger and brake light.
    smoothTube(boat(0, .377f, 1.625f), boat(0, .377f, 1.681f), .249f, .24f, 24, m.carbon);
    for (int i = -2; i <= 2; i++) {
        float r = .557f - .038f * i * i;
        smoothTube(boat(-r, .395f + i * .078f, 1.702f), boat(r, .395f + i * .078f, 1.702f), .023,
                   .023, 8, i == 0 ? m.brass : lacquer(C(596673)));
    }
    if (!rival) {
        m.part = FOIL;
        loft(m, 30, detail ? 20 : 10);
        smoothTube(boat(-.33f, .766f, 1.864f), boat(.33f, .766f, 1.864f), .024, .024, 12,
                   burning ? SEA : C(ee5815));
        for (int j = -1; j <= 1; j += 2)
            smoothTube(boat(j * .39f, .782f, 1.859f), boat(j * .75f, .846f, 1.869f), .016, .016, 10,
                       m.ivory);
    } else {
        // Vega carries a central skeg and V-tail.
        m.part = FIN;
        m.side = 0;
        loft(m, 10, 16);
        for (int j = -1; j <= 1; j += 2) {
            smoothTube(boat(0, .82f, 1.32f), boat(j * 1.38f, 1.077f, 1.68f), .072, .093, 12,
                       m.brass);
            smoothTube(boat(j * .12f, .74f, 1.27f), boat(j * 1.38f, 1.05f, 1.68f), .064, .045, 12,
                       m.carbon);
        }
    }
}
