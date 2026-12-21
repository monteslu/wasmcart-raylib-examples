// This translation unit is solely for launcher captures. All imagery comes
// through the game's normal renderer, materials, lighting and post-processing.
#include PHOTO_GAME

static void arrangePrint(void) {
#if !defined(SHOWCASE) && !defined(STORY_ACTIVE)
    mode = PLAY;
    tick = 94;
#if STYLE == 1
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
#elif STYLE == 3
    side[0].p = V(361, 236);
    side[1].p = V(443, 282);
    ball = V(376, 191);
    for (int i = 0; i < 18; i++)
        trail[i] = V(376 + 5 * i, 191 - i * 4 + i * i * .081f);
#elif STYLE == 4
    bug.eye = V(400,211);
    bug.nextShot = 98;
    bug.stage = 1;
    bug.flash = 0;
    elapsed = 96;
    nodes[0] = (Node){.p = V(345,356),.bearing=-1.21f,.life=3};
    nodes[1] = (Node){.p = V(472,368),.bearing=-1.9f,.life=3};
    bug.bolts[0] = (Bolt){V(420,305),V(1,3),-1,1,true};
    bug.bolts[1] = (Bolt){V(365,310),V(3,-7),0,1,false};
    bug.bolts[2] = (Bolt){V(453,325),V(-3,-7),1,1,false};
#elif STYLE == 5
    for (int i = 0; i < side * side; i++) {
        cell[i] = answer[i];
        bloomSize[i] = 1;
    }
    illuminate();
#endif
#endif
}
