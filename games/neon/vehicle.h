#pragma once
// Opaque surface IDs are carried in the vertex alpha byte of the road shader.
static Color finishCoat(Color c, unsigned char surface) {
    c.a = surface;
    return c;
}
static int lastBodyClass;
static Color carChrome, carCarbon, bodyPaint, autoGlass;
static Vector3 wheelHub;
static float wheelCos, wheelSin;
static Vector3 wheelAt(float x, float y, float z) {
    return P(wheelHub.x + x * wheelCos - z * wheelSin, wheelHub.y + y,
             wheelHub.z + z * wheelCos + x * wheelSin);
}
static Vector3 rimPoint(float depth, float radius, float phase) {
    return wheelAt(depth, radius * cosf(phase), radius * sinf(phase));
}
static void wheel(float side, int axle, float phase, bool player, bool close) {
    float turn = player && !walking && axle < 0 ? .38f * steer : 0;
    float ca = cosf(turn), sa = sinf(turn);
    wheelCos = carCos * ca - carSin * sa;
    wheelSin = carSin * ca + carCos * sa;
    wheelHub = local(side * .932f, 0, axle * 1.46f);
    wheelHub.y = .368f;
    int edges = player ? 26 : close ? 16 : 10;
    DrawCylinderEx(wheelAt(-side * .135f, 0, 0), wheelAt(side * .123f, 0, 0), .367f, .367f, edges,
                   carCarbon);
    DrawCylinderEx(wheelAt(side * .121f, 0, 0), wheelAt(side * .166f, 0, 0), .366f, .328f, edges,
                   carCarbon);
    DrawCylinderEx(wheelAt(side * .165f, 0, 0), wheelAt(side * .172f, 0, 0), .281f, .264f, edges,
                   carChrome);
    DrawCylinderEx(wheelAt(side * .171f, 0, 0), wheelAt(side * .175f, 0, 0), .248f, .248f, edges,
                   carCarbon);
    if (!close)
        return;
    DrawCylinderEx(wheelAt(side * .176f, 0, 0), wheelAt(side * .18f, 0, 0), .202f, .198f, edges,
                   finishCoat(C(333a49), 252));
    DrawCylinderEx(wheelAt(side * .18f, -.081f, .147f), wheelAt(side * .18f, .081f, .147f), .033f,
                   .034f, 6, C(e33a19));
    // A fixed caliper behind split, rotating spokes and a machined lip.
    for (int i = 0; i < 5; i++) {
        float angle = i * 2 * PI / 5 + phase;
        for (int f = -1; f <= 1; f += 2) {
            Vector3 heel = rimPoint(side * .208f, .066f, angle + f * .094f);
            Vector3 toe = rimPoint(side * .19f, .267f, angle + f * .31f);
            DrawCylinderEx(heel, toe, .019f, .011f, 5, carChrome);
        }
        if (player) {
            DrawCylinderEx(rimPoint(side * .205f, .052f, angle),
                           rimPoint(side * .225f, .052f, angle), .009f, .009f, 5, carChrome);
            for (int j = 0; j < 3; j++) {
                Vector3 dot = rimPoint(side * .184f, .164f, angle + .38f * j);
                DrawSphereEx(dot, .008f, 3, 4, carCarbon);
            }
        }
    }
    DrawCylinderEx(wheelAt(.181f * side, 0, 0), wheelAt(.219f * side, 0, 0), .077f, .066f, 10,
                   carCarbon);
    DrawCylinderEx(wheelAt(.219f * side, 0, 0), wheelAt(.222f * side, 0, 0), .035f, .031f, 9,
                   carChrome);
}
// Longitudinal stations follow the wheel arches. Each cross section runs from
// the lower sill over the shoulder, beltline and greenhouse to the centreline.
static void shell(float s, int model, bool close) {
    static const float stations[][5] = {
        {-2.34f, .736f, .44f, .65f, .50f},    {-2.26f, .885f, .54f, .74f, .55f},
        {-2.1f, .976f, .62f, .77f, .63f},     {-1.90f, 1.021f, .71f, .78f, .68f},
        {-1.84f, 1.034f, .754f, .78f, .70f},  {-1.76f, 1.043f, .791f, .79f, .71f},
        {-1.62f, 1.06f, .833f, .79f, .734f},  {-1.46f, 1.072f, .85f, .80f, .762f},
        {-1.30f, 1.065f, .845f, .814f, .77f}, {-1.16f, 1.057f, .84f, .824f, .795f},
        {-1.08f, 1.045f, .83f, .82f, .821f},  {-1.02f, 1.031f, .821f, .808f, .843f},
        {-.82f, 1.017f, .81f, .768f, .964f},  {-.48f, 1.0f, .802f, .713f, 1.168f},
        {-.29f, .987f, .796f, .697f, 1.248f}, {-.13f, .976f, .793f, .672f, 1.283f},
        {.21f, .987f, .795f, .668f, 1.306f},  {.45f, 1.011f, .802f, .684f, 1.294f},
        {.65f, 1.035f, .819f, .696f, 1.243f}, {.87f, 1.06f, .841f, .735f, 1.152f},
        {1.02f, 1.077f, .86f, .76f, 1.072f},  {1.08f, 1.081f, .87f, .764f, 1.04f},
        {1.16f, 1.088f, .879f, .771f, 1.01f}, {1.30f, 1.095f, .893f, .777f, .962f},
        {1.46f, 1.104f, .9f, .79f, .919f},    {1.62f, 1.099f, .888f, .797f, .91f},
        {1.76f, 1.092f, .87f, .789f, .904f},  {1.84f, 1.086f, .852f, .793f, .898f},
        {1.90f, 1.077f, .848f, .78f, .89f},   {2.08f, 1.047f, .82f, .775f, .875f},
        {2.17f, .988f, .791f, .763f, .842f},  {2.218f, .938f, .766f, .76f, .796f}};
    Vector3 prev[11];
    int count = sizeof stations / sizeof stations[0];
    for (int j = 0; j < count; j++) {
        if (!close && j % 3 && j != count - 1 && j != 14 && j != 17 && j != 24)
            continue;
        float z = stations[j][0], w = s * stations[j][1], belt = stations[j][2],
              roof = s * stations[j][3], h = stations[j][4];
        if (model == 1) {
            // Forward cab followed by a level cargo roof and split barn doors.
            // Keep the upper panels planar over the flared wheel arches.
            roof = s * .85f;
            belt = .93f - .2f * Clamp(-z - 1.4f, 0, 1);
            h = .93f + Clamp((z + 1.61f) * 1.28f, 0, 1) * 1.08f;
            if (z > 2.08f)
                h -= .13f;
        } else if (model == 2) {
            // Long bonnet, recessed side glass and a tall, square tail.
            belt = .873f - .064f * fmaxf(0, -z - 1.56f);
            h = .893f + .51f * Clamp(fminf((z + .8f) * 1.8f, (1.36f - z) * 1.85f), 0, 1);
            roof = s * .761f;
        }
        bool side = j >= 12 && j <= 20;
        float arch = fabsf(fabsf(z) - 1.46f);
        float sill = arch < .435f ? .365f + sqrtf(fmaxf(0, .417f * .417f - arch * arch)) : .138f;
        float depth = belt - sill;
        float span = h - belt;
        Vector3 row[] = {local(w * .91f, sill, z),
                         local(w * .979f, sill + depth * .055f, z),
                         local(w * .971f, sill + depth * .24f, z),
                         local(w * .997f, sill + depth * .81f, z),
                         local(w, belt - .019f, z),
                         local(w * .969f, belt + .021f, z),
                         local(w * .902f, belt + .024f, z),
                         local(Lerp(w * .902f, roof, .77f), belt + span * .81f + .018f, z),
                         local(roof, h, z),
                         local(roof * .79f, h + .032f, z),
                         local(0, h + .043f, z)};
        if (model == 1 && z > -1.63f) {
            row[6] = local(.93f * s, belt + .024f, z);
            row[7] = local(.865f * s, belt + span * .81f + .018f, z);
        }
        if (j) {
            for (int k = 0; k < 10; k++) {
                bool glass = (side && (k == 6 || k == 7) && j != 17) ||
                             (k >= 8 && ((j >= 12 && j <= 14) || (j >= 18 && j <= 24)));
                if (model == 1)
                    glass =
                        (k >= 8 && j >= 7 && j <= 12) || ((k == 6 || k == 7) && j >= 9 && j <= 15);
                if (model == 2)
                    glass = (k >= 8 && ((j >= 13 && j <= 15) || (j >= 19 && j <= 23))) ||
                            ((k == 6 || k == 7) && j >= 13 && j <= 19 && j != 17);
                Color col = glass                   ? autoGlass
                            : k == 0                ? carCarbon
                            : k == 1 && arch > .43f ? finishCoat(C(151928), 254)
                                                    : bodyPaint;
                quad(prev[k], prev[k + 1], row[k + 1], row[k], col);
            }
            if (close && j >= 12 && j <= 20) {
                DrawCylinderEx(prev[6], row[6], .011f, .011f, 5, carChrome);
                DrawCylinderEx(prev[8], row[8], .014f, .014f, 5, carCarbon);
            }
            if (close && arch < .435f)
                DrawCylinderEx(prev[1], row[1], .014f, .014f, 5, carCarbon);
        }
        if (j == 0 || j == count - 1) {
            for (int k = 0; k < 10; k++) {
                quad(row[k], row[k + 1], local(0, row[k + 1].y, z), local(0, row[k].y, z),
                     k < 4 ? carCarbon : bodyPaint);
            }
        }
        for (int k = 0; k < 11; k++)
            prev[k] = row[k];
    }
}
static void bodywork(float s, bool player, bool van) {
    if (!van) {
        // A-pillar, mirror, door release, lower intake and a folded sill.
        DrawCylinderEx(local(s * .87f, .825f, -.99f), local(s * .695f, 1.26f, -.28f), .023f, .034f,
                       6, bodyPaint);
        DrawCylinderEx(local(s * .886f, .843f, -.66f), local(s * 1.046f, .913f, -.75f), .032f,
                       .052f, 6, carCarbon);
        DrawCylinderEx(local(s * 1.031f, .916f, -.75f), local(s * 1.226f, .947f, -.744f), .092f,
                       .059f, 9, bodyPaint);
        DrawCylinderEx(local(s * 1.034f, .914f, -.68f), local(s * 1.21f, .939f, -.683f), .037f,
                       .029f, 8, carChrome);
        DrawCylinderEx(local(.999f * s, .694f, .16f), local(1.024f * s, .697f, .367f), .017f, .02f,
                       7, carChrome);
    }
    quad(local(s * .993f, .164f, -1.01f), local(s * 1.069f, .137f, .97f),
         local(s * 1.078f, .245f, .962f), local(s * 1.008f, .196f, -1.02f), carCarbon);
    quad(local(s * 1.042f, .305f, .59f), local(s * 1.077f, .293f, .915f),
         local(s * 1.091f, .679f, .957f), local(s * 1.062f, .564f, .759f), carCarbon);
    if (player) {
        lamp(local(s * .995f, .168f, -1.011f), local(s * 1.071f, .144f, .94f), .012f, SEA);
        for (int j = 0; j < 4; j++) {
            float z = -1.73f + j * .094f;
            DrawCylinderEx(local(.47f * s, .78f + .014f * j, z),
                           local(.73f * s, .758f + .015f * j, z - .024f), .02f, .016f, 5,
                           carCarbon);
        }
    }
    // Pair of projector lenses recessed into each nose corner.
    quad(local(.25f * s, .29f, -2.349f), local(.854f * s, .308f, -2.279f),
         local(.855f * s, .544f, -2.273f), local(.32f * s, .493f, -2.348f), carCarbon);
    for (int k = 0; k < 2; k++) {
        float x = .48f + .191f * k, z = -2.337f + .021f * k;
        DrawCylinderEx(local(x * s, .41f, z), local(x * s, .41f, z - .055f), .087f, .085f, 12,
                       carChrome);
        DrawCylinderEx(local(x * s, .41f, z - .056f), local(x * s, .41f, z - .064f), .059f, .059f,
                       12, lit(WHITE));
    }
    lamp(local(.30f * s, .504f, -2.354f), local(.85f * s, .551f, -2.278f), .018f, C(aeedff));
    lamp(local(.849f * s, .55f, -2.278f), local(.956f * s, .602f, -2.136f), .014f, SUN);
}
// Raised enamel sign on the sliding door. Offset each layer along the
// sloped side so the painted details stay clear in motion.
static Vector3 doorPoint(float s, float u, float v, int layer) {
    return local(s * (.95f - .073f * v + layer * .005f), 1.f + v, .018f + u);
}
static void decal(float s, int layer, Color c, Vector2 a, Vector2 b, Vector2 d, Vector2 e) {
    quad(doorPoint(s, a.x, a.y, layer), doorPoint(s, b.x, b.y, layer),
         doorPoint(s, d.x, d.y, layer), doorPoint(s, e.x, e.y, layer), finishCoat(c, 254));
}
static void deliveryMark(float s) {
    Color ink = C(10172e), ivory = C(fff1bd);
    int brand = bodyPaint.g > 165 ? 0 : bodyPaint.r > 120 ? 1 : 2;
    decal(s, 0, ink, V(.01f, .03f), V(1.99f, .03f), V(1.99f, .90f), V(.01f, .90f));
    if (!brand) {
        // Last ferry to the keys. Sun sinks behind two ridgelines.
        for (int i = 0; i < 22; i++) {
            float a = i * PI / 11, b = (i + 1) * PI / 11;
            Vector2 p = V(1.26f, .48f);
            decal(s, 1, C(ff9e53), p, V(p.x + .37f * cosf(a), p.y + .37f * sinf(a)),
                  V(p.x + .37f * cosf(b), p.y + .37f * sinf(b)), p);
        }
        decal(s, 2, C(b53970), V(.12f, .19f), V(.70f, .62f), V(1.4f, .19f), V(1, .16f));
        decal(s, 3, C(632965), V(.55f, .15f), V(1.53f, .48f), V(1.92f, .14f), V(1, .12f));
        decal(s, 4, C(29cbd3), V(.05f, .11f), V(1.94f, .08f), V(1.82f, .27f), V(.17f, .27f));
        decal(s, 5, ivory, V(.21f, .26f), V(.73f, .26f), V(.66f, .17f), V(.35f, .18f));
        decal(s, 5, ivory, V(.52f, .32f), V(.52f, .75f), V(.29f, .32f), V(.29f, .32f));
        decal(s, 5, C(f56549), V(.56f, .32f), V(.56f, .59f), V(.69f, .32f), V(.69f, .32f));
    } else if (brand == 1) {
        decal(s, 1, C(fb4b36), V(.1f, .14f), V(.84f, .44f), V(.73f, .78f), V(.37f, .77f));
        decal(s, 2, ivory, V(.34f, .08f), V(1.11f, .59f), V(.82f, .44f), V(.38f, .44f));
        decal(s, 3, ivory, V(.65f, .35f), V(1.88f, .82f), V(1.22f, .81f), V(.99f, .65f));
    } else {
        decal(s, 1, C(fb5b8c), V(.13f, .18f), V(.93f, .32f), V(.82f, .47f), V(.72f, .49f));
        decal(s, 2, ivory, V(.63f, .19f), V(1.56f, .19f), V(1.78f, .75f), V(.85f, .75f));
        decal(s, 3, C(2868b6), V(.83f, .71f), V(1.22f, .36f), V(1.8f, .71f), V(1.22f, .47f));
    }
    DrawCylinderEx(local(s * .958f, 1.015f, -.081f), local(s * .88f, 1.92f, -.081f), .026f, .034f,
                   6, carCarbon);
    DrawCylinderEx(local(s * 1.012f, .81f, .08f), local(s * 1.012f, .81f, .32f), .039f, .039f, 7,
                   carCarbon);
    DrawCylinderEx(local(s * 1.021f, .87f, -.95f), local(s * 1.18f, 1.17f, -.97f), .039f, .051f, 7,
                   carCarbon);
    DrawCylinderEx(local(s * 1.18f, 1.10f, -.97f), local(s * 1.18f, 1.37f, -.97f), .11f, .089f, 9,
                   bodyPaint);
}
static void vanDetails(float s, bool close) {
    quad(local(.054f * s, 1.18f, 2.229f), local(.736f * s, 1.18f, 2.229f),
         local(.713f * s, 1.81f, 2.229f), local(.054f * s, 1.81f, 2.229f), autoGlass);
    lamp(local(.832f * s, .57f, 2.23f), local(.79f * s, 1.48f, 2.23f), .046f, ROSE);
    if (!close)
        return;
    DrawCylinderEx(local(.023f * s, .83f, 2.226f), local(.023f * s, 1.86f, 2.226f), .016f, .015f, 5,
                   carCarbon);
    DrawCylinderEx(local(.093f * s, .992f, 2.231f), local(.271f * s, .992f, 2.231f), .033f, .032f,
                   5, carCarbon);
    DrawCylinderEx(local(.72f * s, 2.122f, -.51f), local(.72f * s, 2.122f, 2.f), .042f, .041f, 6,
                   carChrome);
    for (int i = 0; i < 3; i++) {
        float z = -.41f + 1.13f * i;
        DrawCylinderEx(local(.813f * s, 2.107f, z), local(0, 2.107f, z), .059f, .056f, 5,
                       carCarbon);
        DrawCylinderEx(local(.803f * s, 1.92f, z), local(.8f * s, 2.14f, z), .033f, .032f, 5,
                       carChrome);
    }
    deliveryMark(s);
    lamp(local(.29f * s, 1.928f, 2.194f), local(0, 1.928f, 2.194f), .024f, ROSE);
}
static void muscleDetails(float s, bool close) {
    // Contrast rally bands wrap the bonnet and rear deck, with a blacked-out grille.
    for (int i = 0; i < 3; i++) {
        float a = i == 0 ? -2.34f : i == 1 ? -.24f : 1.37f;
        float b = i == 0 ? -.81f : i == 1 ? .79f : 2.214f;
        float y = i == 1 ? 1.453f : .943f;
        quad(local(.041f * s, y, a), local(.298f * s, y - .004f, a), local(.298f * s, y - .004f, b),
             local(.041f * s, y, b), carCarbon);
    }
    quad(local(0, .29f, -2.352f), local(.73f * s, .29f, -2.352f), local(.73f * s, .782f, -2.352f),
         local(0, .782f, -2.352f), carCarbon);
    for (int j = 0; j < 2; j++) {
        float x = (.419f + j * .254f) * s;
        DrawCylinderEx(local(x, .603f, -2.355f), local(x, .603f, -2.38f), .121f, .121f, 12,
                       carChrome);
        DrawCylinderEx(local(x, .603f, -2.379f), local(x, .603f, -2.391f), .096f, .094f, 12,
                       lit(WHITE));
    }
    if (!close)
        return;
    for (int j = 0; j < 5; j++) {
        float z = .93f + .106f * j, y = 1.394f - .093f * j;
        DrawCylinderEx(local(0, y, z), local(.698f * s, y - .026f, z), .027f, .027f, 6, carCarbon);
    }
    DrawCylinderEx(local(.96f * s, .305f, 2.238f), local(0, .305f, 2.249f), .055f, .056f, 6,
                   carChrome);
    DrawCylinderEx(local(.96f * s, .192f, -2.351f), local(0, .192f, -2.355f), .048f, .049f, 6,
                   carChrome);
}
static void rearTrim(float s, bool player, bool close, int model) {
    Color brake = player && nitro ? SEA : C(ff173e);
    lamp(local(.176f * s, .718f, 2.233f), local(.929f * s, .724f, 2.232f), .028f, brake);
    lamp(local(.927f * s, .716f, 2.23f), local(.867f * s, .566f, 2.23f), .028f, brake);
    lamp(local(.867f * s, .558f, 2.23f), local(.48f * s, .558f, 2.23f), .018f, brake);
    lamp(local(.931f * s, .703f, 2.229f), local(1.02f * s, .70f, 2.131f), .026f, brake);
    if (!close)
        return;
    for (int j = 0; j < 7; j++) {
        float x = .49f + .052f * j;
        lamp(local(x * s, .588f, 2.236f), local((x + .047f) * s, .679f, 2.236f), .012f, brake);
    }
    for (int j = 1; j < 4; j++) {
        float x = s * (.171f * j + .16f);
        quad(local(x, .126f, 2.264f), local(x + .026f, .126f, 2.264f),
             local(x + .026f, .337f, 2.221f), local(x, .337f, 2.221f), carChrome);
    }
    DrawCylinderEx(local(.783f * s, .288f, 2.175f), local(.783f * s, .288f, 2.31f), .139f, .122f,
                   16, carChrome);
    DrawCylinderEx(local(.783f * s, .288f, 2.307f), local(.783f * s, .288f, 2.32f), .106f, .109f,
                   16, carCarbon);
    if (!player)
        return;
    if (nitro) {
        DrawCylinderEx(local(.783f * s, .288f, 2.325f),
                       local(.783f * s, .288f, 3.5f + .49f * seed(tick)), .105f, .01f, 10,
                       lit(SEA));
        DrawCylinderEx(local(.783f * s, .288f, 2.331f), local(.783f * s, .288f, 2.83f), .079f,
                       .019f, 8, lit(WHITE));
    }
    if (motor < -.5f)
        lamp(local(.26f * s, .592f, 2.255f), local(.39f * s, .592f, 2.255f), .021f, WHITE);
    if (axis(1) > .25f || down(B, KEY_X))
        lamp(local(.18f * s, .712f, 2.251f), local(.918f * s, .712f, 2.251f), .041f, C(ff5947));
    if (model != 0)
        return;
    // Slotted wing and small fins set into the rear deck.
    for (int j = 0; j < 4; j++) {
        float t = .137f * j;
        DrawCylinderEx(local(s * .33f, .964f - t * .113f, 1.49f + t),
                       local(s * .681f, .942f - t * .11f, 1.49f + t), .024f, .022f, 5, carCarbon);
    }
    quad(local(.777f * s, .876f, 1.68f), local(.797f * s, 1.19f, 1.91f),
         local(.796f * s, 1.196f, 2.076f), local(.791f * s, .864f, 1.87f), carCarbon);
    quad(local(0, 1.163f, 1.84f), local(1.156f * s, 1.154f, 1.75f),
         local(1.156f * s, 1.221f, 2.091f), local(0, 1.22f, 2.131f), carCarbon);
    quad(local(1.156f * s, 1.083f, 1.719f), local(1.156f * s, 1.27f, 1.803f),
         local(1.156f * s, 1.319f, 2.131f), local(1.156f * s, 1.122f, 2.09f), bodyPaint);
    lamp(local(0, 1.22f, 2.131f), local(1.156f * s, 1.221f, 2.091f), .013f, brake);
}
static void coupe(float x, float z, Color base, bool player, int model, float angle) {
    static float spin;
    static int lastTick;
    bool close = player || Vector2Distance(driver, V(x, z)) < 24;
    lastBodyClass = model;
    carX = x;
    carZ = z;
    carCos = cosf(angle);
    carSin = sinf(angle);
    // Three nested footprints taper the contact shadow at the tires.
    roll = 0;
    for (int i = 0; i < 3; ++i) {
        float w = 1.39f - .19f * i, d = 2.69f - .27f * i, y = .016f + .007f * i;
        Color shadow = Fade(C(010212), .18f + .108f * i);
        for(int j=0;j<12;j++){
            float a=j*PI/6, b=(j+1)*PI/6;
            DrawTriangle3D(local(0,y,0), local(w*cosf(b),y,d*sinf(b)),
                           local(w*cosf(a),y,d*sinf(a)), shadow);
        }
    }
    roll = player && !walking ? steer * (model == 1 ? .135f : .075f) : 0;
    carChrome = finishCoat(C(9aa6bd), 252);
    carCarbon = finishCoat(C(0a0c17), 251);
    bodyPaint = finishCoat(base, 254);
    autoGlass = finishCoat(C(071328), 253);
    if (player && !walking && tick != lastTick) {
        spin = fmodf(spin - motor / (60 * .368f), PI * 2);
        lastTick = tick;
    }
    for (int s = -1; s <= 1; s += 2) {
        shell(s, model, close);
        if (close)
            bodywork(s, player, model == 1);
        else
            lamp(local(.42f * s, .43f, -2.34f), local(.72f * s, .43f, -2.34f), .062f, WHITE);
        for (int axle = -1; axle <= 1; axle += 2)
            wheel(s, axle, player ? spin : (z * carCos - x * carSin) / .368f, player, close);
        if (model == 1)
            vanDetails(s, close);
        if (model == 2)
            muscleDetails(s, close);
        rearTrim(s, player, close, model);
    }
    quad(local(-.242f, .36f, 2.226f), local(.242f, .36f, 2.226f), local(.242f, .524f, 2.226f),
         local(-.242f, .524f, 2.226f), carChrome);
    quad(local(-.209f, .38f, 2.233f), local(.209f, .38f, 2.233f), local(.209f, .504f, 2.233f),
         local(-.209f, .504f, 2.233f), carCarbon);
    for (int i = -1; i <= 1; i++)
        lamp(local(.085f * i - .042f, .625f, 2.251f), local(.085f * i + .027f, .735f, 2.251f),
             .014f, i < 1 ? MILK : ROSE);
    if (close)
        for (int i = -3; i <= 3; i++) {
            DrawCylinderEx(local(i * .049f, .414f, 2.24f), local(i * .049f, .469f, 2.24f), .012f,
                           .008f, 4, MILK);
        }
}
