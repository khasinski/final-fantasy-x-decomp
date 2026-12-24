#include "common.h"
#include "ffx/chr_shade.h"

#include "ovl_resident.h"
extern void *g_reaper_chr;
extern s32 g_target_dies;
extern float g_reaper_alpha;

extern void death_draw_glow_model(float);

/* Keeps a value between 0 and 1.
 * DEBT(ORDER): the do/while matches the gcc 2.96 copies only; the 2.9 twin 09734_1400 needs the plain expression. */
#define CLAMP_UNIT(v) do { (v) = ((v) < 0.0f) ? 0.0f : (((v) > 1.0f) ? 1.0f : (v)); } while (0)

int death_fade_update(void)
{
    if (Sg_GetCurExecFrames()) {
        if (g_target_dies != 0) {
            g_reaper_alpha -= 0.033333336f;
        } else {
            g_reaper_alpha -= 0.04f;
        }
    }
    CLAMP_UNIT(g_reaper_alpha);
    Ch_SetTransparent(g_reaper_chr, g_reaper_alpha, 0);
    Ch_DrawMainSituation(1);
    death_draw_glow_model(g_reaper_alpha);
    if (g_reaper_alpha == 0.0f) {
        return 0;
    }
    return 1;
}
