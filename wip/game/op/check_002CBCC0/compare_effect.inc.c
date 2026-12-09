/* Run both EE implementations with the same seeded stack and compare their work area and call trace. */
void runTests(void) {
    unsigned k, pass, i, count, n, first;
    REPORT[3] = 0x1111;
    while (!REPORT[2000]) {
    }
    for (k = 0; k < 128; k++) {
        n = 0;
        first = 0;
        for (pass = 0; pass < 2; pass++) {
            REPORT[1] = k;
            REPORT[2] = pass;
            init(k);
            run_seeded(pass ? trial : original, 0x3e000000 + (k << 16));
            if (pass && k == 127 && REPORT[2001])
                AREA[0x11] ^= 1;
            count = eventCount;
            if (!valid())
                n = 0xffff;
            for (i = 0; i < AREA_SIZE; i++) {
                if (!pass)
                    SNAP[i] = AREA[i];
                else if (SNAP[i] != AREA[i]) {
                    if (!n)
                        first = i;
                    n++;
                }
            }
            if (!pass)
                ((u32 *)(SNAP + AREA_SIZE))[0] = count;
            else if (((u32 *)(SNAP + AREA_SIZE))[0] != count)
                n++;
            for (i = 0; i < count; i++) {
                if (!pass)
                    ((u32 *)(SNAP + AREA_SIZE))[1 + i] = trace[i];
                else if (((u32 *)(SNAP + AREA_SIZE))[1 + i] != trace[i])
                    n++;
            }
        }
        REPORT[8 + 2 * k] = first;
        REPORT[9 + 2 * k] = n;
    }
    REPORT[0] = 0x600d;
}
