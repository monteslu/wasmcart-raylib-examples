// This translation unit is solely for launcher captures. All imagery comes
// through the game's normal renderer, materials, lighting and post-processing.
#include PHOTO_GAME

static void arrangePrint(void) {
#ifndef SHOWCASE
    mode = PLAY;
    tick = 94;
#if STYLE == 1 && !defined(PARTY)
    boat = pulse = V(399, 212);
    face = 1;
    jet = 10;
    sonar = 234;
    pearl[0] = V(451, 208);
    pearl[1] = V(355, 302);
#elif STYLE == 1
    crownWait = 0;
    carrier = -1;
    crown = V(400, 219);
    for (int i = 0; i < 4; i++) {
        divers[i].origin = divers[i].p =
            V(400 + (i % 2 ? 1 : -1) * (i < 2 ? 34 : 32), i < 2 ? 190 : 255);
        divers[i].cargo = 1 + i;
        divers[i].charge = 0;
        divers[i].stun = 0;
    }
    divers[3].charge = 0;
    gems[0] = V(411, 328);
#elif STYLE == 2
    path = 23;
    roll = .38f;
    dash = 2;
#elif STYLE == 3
    side[0].p = V(361, 236);
    side[1].p = V(443, 282);
    ball = V(376, 191);
    for (int i = 0; i < 18; i++)
        trail[i] = V(376 + 5 * i, 191 - i * 4 + i * i * .081f);
#elif STYLE == 4
    for (int i = 0; i < 4; i++)
        nodes[i].p = V(400 + (i % 2 ? 1 : -1) * (i < 2 ? 39 : 37), i < 2 ? 219 : 286);
    nodes[0].jump = 44;
    rails[0] = (Rail){252, 4, 0, false, false};
    rails[1] = (Rail){402, -3, 0, true, true};
    breakTime = 0;
    elapsed = 449;
#elif STYLE == 5
    for (int i = 0; i < side * side; i++) {
        cell[i] = answer[i];
        bloomSize[i] = 1;
    }
    illuminate();
#endif
#endif
}
