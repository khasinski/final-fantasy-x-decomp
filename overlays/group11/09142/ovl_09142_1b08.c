#include "common.h"
#include "ffx/chr_shade.h"

#include "ovl_resident.h"
extern void *g_reaper_chr;
extern s32 g_target_dies;
extern float g_reaper_alpha;

extern void death_draw_glow_model(float);

int death_fade_update(void)
{
    if (Sg_GetCurExecFrames()) {
        if (g_target_dies != 0) {
            g_reaper_alpha -= 0.033333336f;
        } else {
            g_reaper_alpha -= 0.04f;
        }
    }
    g_reaper_alpha = (g_reaper_alpha < 0.0f) ? 0.0f : ((g_reaper_alpha > 1.0f) ? 1.0f : g_reaper_alpha);
    {
        void *p = g_reaper_chr;
        float v = g_reaper_alpha;
        __asm__("" :  :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        Ch_SetTransparent(p, v, 0);
    }
    Ch_DrawMainSituation(1);
    death_draw_glow_model(g_reaper_alpha);
    if (g_reaper_alpha == 0.0f) {
        return 0;
    }
    return 1;
}
