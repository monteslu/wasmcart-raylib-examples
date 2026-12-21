// Pick the strongest first move on a real puzzle. Repeating it after
// undo must leave the original chain and its payout untouched.
static void checkHarvest(void) {
    difficulty = ARCADE;
    int gain = 0;
    for (stage = 0; stage < 12; stage++) {
        garden();
        assert(!nectar() && lightCount == peakLit);
        for (int i = 0; i < side * side; i++) {
            int old = cell[i];
            cell[i] = rotateTile(i, old, false);
            illuminate();
            if (lightCount - peakLit > gain) {
                gain = lightCount - peakLit;
                cursor = i;
            }
            cell[i] = old;
        }
        if (gain >= 2)
            break;
        gain = 0;
    }
    assert(gain >= 2);
    illuminate();
    int start = lightCount;
    button = A;
    step();
    assert(peakLit == start + gain && chainFlash > 0 && nectar() == (gain - 1) * 10);
    button = B;
    step();
    button = 0;
    step();
    assert(!moves && lightCount == start && peakLit == start + gain);
    button = A;
    step();
    assert(nectar() == (gain - 1) * 10 && chainFlash == 87);
    garden();
    assert(!nectar() && !chainFlash);
    button = B;
    for (int i = 0; i < 32; i++)
        step();
    assert(hints == 1 && hintTurns >= 1 && hintTurns <= 3);
    int m = cell[cursor];
    for (int i = 0; i < hintTurns; i++)
        m = rotateTile(cursor, m, false);
    assert(m == answer[cursor]);
    button = 0;
    step();
    assert(moves == 0);
}
