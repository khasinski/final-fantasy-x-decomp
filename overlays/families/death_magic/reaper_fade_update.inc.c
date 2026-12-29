/* One function shared by containers 09487, 09730; the includer declares the types and externs. */
/* Keeps a value between 0 and 1.
 * DEBT(ORDER): the do/while matches the gcc 2.96 copies only; the 2.9 twin 09734_1400 needs the plain expression. */
#ifdef FFX_EFFECT_JP
#define CLAMP_UNIT(v) ((v) = ((v) < 0.0f) ? 0.0f : (((v) > 1.0f) ? 1.0f : (v)))
#else
#define CLAMP_UNIT(v) do { (v) = ((v) < 0.0f) ? 0.0f : (((v) > 1.0f) ? 1.0f : (v)); } while (0)
#endif

int reaper_fade_update(void)
{
    if (!g_hits_done) {
        return 1;
    }
    if (Sg_GetCurExecFrames()) {
        g_reaper_alpha -= 1.0f / g_reaper_fade_frames;
    }
    CLAMP_UNIT(g_reaper_alpha);
    Ch_SetTransparent(g_reaper_chr, g_reaper_alpha, 0);
    death_fury_draw_glow_model(g_reaper_alpha);
    if (g_reaper_alpha == 0.0f) {
        g_reaper_fade_done = 1;
        return 0;
    }
    return 1;
}
