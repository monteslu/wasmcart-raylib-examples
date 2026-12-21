#pragma once

// All measurements for the hand rig are in metres. The finger pads curl
// towards the palm as the coils discharge. +Z points out from the camera.
static void gauntlet(Camera3D cam, float t, float reloadLift) {
    float reach = arcLife
                      ? Clamp(arcLife / 14.f, 0, 1)
                      : Clamp((gloveWait - 86) / 7.f, 0, 1) * Clamp((109 - gloveWait) / 6.f, 0, 1);
    bool loading = reach <= 0 && reloadLift > .03f;
    if (reach <= 0 && !loading)
        return;
    Vector3 forward = Vector3Normalize(Vector3Subtract(cam.target, cam.position));
    Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, cam.up));
    Vector3 up = Vector3CrossProduct(right, forward);
    float grip = loading ? 1 : 1 - reach;
    float span = loading ? reloadLift : reach;
    float x = loading ? -.18f + .251f * span : -.253f + .096f * reach;
    handOrigin =
        Vector3Add(cam.position,
                   Vector3Add(Vector3Scale(right, x),
                              Vector3Add(Vector3Scale(up, -.34f + (loading ? .125f : .266f) * span +
                                                              .003f * cosf(stride)),
                                         Vector3Scale(forward, .29f + .122f * span))));
    handZ =
        Vector3Normalize(Vector3Add(forward, Vector3Add(Vector3Scale(right, loading ? .52f : .17f),
                                                        Vector3Scale(up, loading ? .3f : -.27f))));
    handX = Vector3Normalize(Vector3CrossProduct(handZ, up));
    handY = Vector3CrossProduct(handX, handZ);
    Color nylon = finishCoat(C(344261), 249), plate = finishCoat(C(576887), 254),
          rubber = finishCoat(C(111929), 251), rim = finishCoat(C(d98837), 254),
          chrome = finishCoat(C(b3b2bf), 252), hot = lit(arcLife ? SUN : SEA);
#define G(x, y, z) weaponPoint(x, y, z)
    Vector3 wrist = G(-.022, -.078, -.024), arm = G(-.19, -.218, -.166);
    smoothTube(arm, wrist, .082, .047, 18, nylon);
    for (int i = 0; i < 3; i++) {
        float f = .43f + i * .18f;
        Vector3 a = Vector3Lerp(arm, wrist, f), b = Vector3Lerp(arm, wrist, f + .09f);
        smoothTube(a, b, .086 - .035 * f, .082 - .035 * f, 20, i == 1 ? rim : rubber);
    }
    casing(-.059, -.098, -.087, .033, .029, .014, nylon);
    casing(-.059, -.098, -.103, .027, .021, .004, rubber);
    for (int i = 0; i < 4; i++)
        casing(-.079 + i * .013, -.097, -.108, .004, .012, .002, i < 2 ? hot : rim);
    smoothTube(wrist, G(0, .024, 0), .039, .047, 12, rubber);
    casing(0, .002, 0, .042, .033, .025, nylon);
    // Hidden side of each joint remains flexible leather under the plates.
    for (int i = 0; i < 4; i++) {
        float u = i - 1.5f;
        float len = (float[]){.069f, .087f, .096f, .087f}[i];
        float curl = grip + .08f * sinf(t * 11 + i * 2);
        Vector3 a = G(.021 * u, .03, .003);
        Vector3 b = G(.026 * u, .03 + len * .45, .012 + .023 * curl);
        Vector3 c = G(.030 * u, .028 + len * (.78f - .14 * curl), .022 + .049 * curl);
        Vector3 d = G(.033 * u, .025 + len * (1 - .55f * curl), .037 + .061 * curl);
        smoothTube(a, b, .012, .010, 8, nylon);
        smoothTube(b, c, .010, .009, 8, plate);
        smoothTube(c, d, .009, .007, 8, nylon);
        smoothOrb(b, .011, 5, 8, rubber);
        smoothOrb(c, .0095, 5, 8, rubber);
        smoothOrb(d, .0075, 5, 8, plate);
        // The metal splint and its insulated lead pivot with the first joint.
        smoothTube(Vector3Lerp(a, b, .16), Vector3Lerp(a, b, .72), .012, .0118, 14, plate);
        smoothTube(Vector3Lerp(a, b, .74), Vector3Lerp(a, b, .81), .0118, .0114, 12, rim);
        smoothTube(Vector3Lerp(b, c, .26), Vector3Lerp(b, c, .44), .0105, .0104, 12, chrome);
        smoothTube(G(.022 * u, .041, -.008), Vector3Subtract(b, Vector3Scale(handZ, .011)), .002,
                   .0016, 8, rim);
        casing(u * .021, .031, -.01, .009, .012, .009, plate);
        casing(u * .021, .035, -.02, .005, .002, .001, hot);
    }
    Vector3 joint = G(.065, -.012, .018);
    smoothTube(G(.022, -.035, 0), joint, .022, .015, 9, nylon);
    smoothTube(joint, G(.084 - .027 * grip, .022, .04), .015, .012, 8, plate);
    smoothOrb(joint, .0155, 6, 8, rubber);
    smoothOrb(G(.084 - .027 * grip, .022, .04), .012, 6, 9, nylon);
    for (int k = -1; k <= 1; k += 2) {
        smoothTube(G(.039 * k, -.035, -.022), G(.036 * k, .02, -.018), .011, .01, 8, plate);
        smoothTube(G(.033 * k, -.036, -.033), G(.027 * k, .016, -.038), .003, .002, 8, rim);
    }
    // Counter-rotating induction rings surround the arc emitter. The larger
    // ceramic slugs go bright in sequence as the glove discharges.
    casing(0, -.006, -.041, .035, .036, .014, plate);
    smoothTube(G(0, -.006, -.052), G(0, -.006, -.059), .034, .031, 36, chrome);
    smoothTube(G(0, -.006, -.059), G(0, -.006, -.064), .030, .029, 36, rubber);
    smoothTube(G(0, -.006, -.064), G(0, -.006, -.066), .021, .019, 32, rim);
    smoothTube(G(0, -.006, -.066), G(0, -.006, -.069), .016, .014, 24, plate);
    smoothOrb(G(0, -.006, -.067), .011, 8, 18, hot);
    smoothOrb(G(0, -.006, -.075), .005, 6, 10, lit(MILK));
    for (int j = 0; j < 12; j++) {
        float phase = t * (arcLife ? 5.2f : 1.3f);
        float a = j * PI / 6 + phase;
        float b = a + .33f;
        Vector3 p = G(.025 * cosf(a), -.006 + .025 * sinf(a), -.065);
        Vector3 q = G(.025 * cosf(b), -.006 + .025 * sinf(b), -.065);
        smoothTube(p, q, .0027, .0027, 8, (j + (int)(t * 12)) % 4 ? rim : hot);
        float inner = j * PI / 6 - phase;
        smoothOrb(G(.014 * cosf(inner), -.006 + .014 * sinf(inner), -.069), .0017, 5, 8,
                  j % 3 ? chrome : hot);
    }
    for (int i = -1; i <= 1; i += 2) {
        smoothTube(G(.026 * i, -.03, -.05), G(.021 * i - .02, -.075, -.069), .004, .0035, 10, rim);
        smoothTube(G(.021 * i - .02, -.075, -.069), G(.016 * i - .049, -.09, -.096), .0035, .004,
                   10, chrome);
        for (int j = -1; j <= 1; j += 2) {
            float x = .027 * i, y = -.006 + .028 * j;
            smoothTube(G(x, y, -.054), G(x, y, -.058), .0036, .003, 12, chrome);
            smoothTube(G(x, y, -.058), G(x, y, -.059), .0017, .0017, 6, rubber);
        }
    }
    if (loading) {
        casing(0, .08, .042, .023, .068, .022, finishCoat(rubber, 251));
        for (int j = 0; j < 5; j++) {
            casing(0, .059f + j * .015f, .013, .007f, .004f, .003f, j < 3 ? lit(SEA) : lit(SUN));
        }
        for (int s = -1; s <= 1; s += 2) {
            casing(s * .018, .088, .017, .003f, .048f, .003f, finishCoat(rim, 254));
            casing(s * .022, .127, .04, .003f, .006f, .02f, rubber);
        }
        casing(0, .138, .042, .023, .012, .023, rim);
        casing(0, .085, .017, .011, .043, .002, plate);
    } else if (arcLife > 8) {
        Sentry g = guards[arcGuard];
        Vector3 dest = P(g.pos.x, g.y, g.pos.y), start = G(.034, .095, .043);
        // Subdivide a common leader, with short forks at irregular bends.
        Vector3 prev = start;
        for (int j = 1; j <= 21; j++) {
            float f = j / 21.f;
            int key = 1327 * j + 431 * (arcLife / 3);
            Vector3 v = Vector3Lerp(start, dest, f);
            float r = f * (1 - f) * .94f;
            v.x += r * (seed(key) - .5f);
            v.y += r * (seed(key + 5) - .5f);
            lamp(prev, v, .0016f + .021f * f, j % 3 == 1 ? SEA : MILK);
            if (seed(j * 7) > .58f) {
                Vector3 off =
                    Vector3Add(v, P(r * (seed(key + 8) - .5f), r * (seed(key + 1) - .5f), -.08f));
                lamp(v, off, .001f + .01f * f, SEA);
                lamp(off, Vector3Add(off, P(.09f * f, .085f * f, -.18f * f)), .005f * f, SEA);
            }
            prev = v;
        }
    }
#undef G
}
