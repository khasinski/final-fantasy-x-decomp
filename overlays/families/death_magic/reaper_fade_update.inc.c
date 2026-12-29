/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
/* Keeps a value between 0 and 1.
 * DEBT(ORDER): the do/while matches the gcc 2.96 copies only; the 2.9 twin 09734_1400 needs the plain expression. */
#ifdef FFX_EFFECT_JP
#define CLAMP_UNIT(v) ((v) = ((v) < 0.0f) ? 0.0f : (((v) > 1.0f) ? 1.0f : (v)))
#else
#define CLAMP_UNIT(v) do { (v) = ((v) < 0.0f) ? 0.0f : (((v) > 1.0f) ? 1.0f : (v)); } while (0)
#endif

int SHARED_FN(void)
{
    if (!SHARED_S1) {
        return 1;
    }
    if (Sg_GetCurExecFrames()) {
        SHARED_S2 -= 1.0f / SHARED_S3;
    }
    CLAMP_UNIT(SHARED_S2);
    Ch_SetTransparent(g_reaper_chr, SHARED_S2, 0);
    SHARED_S4(SHARED_S2);
    if (SHARED_S2 == 0.0f) {
        SHARED_S5 = 1;
        return 0;
    }
    return 1;
}
