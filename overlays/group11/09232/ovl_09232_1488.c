#include "common.h"
#include "ffx/chr_shade.h"
#include "ovl_resident.h"

extern void *g_reaper_chr;
extern float g_reaper_fade_frames;
extern s32 g_doom_inflicted;
extern float g_reaper_alpha;
extern s32 g_reaper_fade_done;
extern s32 g_tt_scene;

extern void doom_draw_glow_model(float);

int doom_fade_update(void)
{
    if (g_doom_inflicted != 0 && g_tt_scene < 153) {
        return 1;
    }
    if (Sg_GetCurExecFrames()) {
        g_reaper_alpha -= 1.0f / g_reaper_fade_frames;
    }
    g_reaper_alpha = (g_reaper_alpha < 0.0f) ? 0.0f : ((g_reaper_alpha > 1.0f) ? 1.0f : g_reaper_alpha);
    {
        void *p = g_reaper_chr;
        float v = g_reaper_alpha;
        __asm__("" :  :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        Ch_SetTransparent(p, v, 0);
    }
    doom_draw_glow_model(g_reaper_alpha);
    if (g_reaper_alpha == 0.0f) {
        g_reaper_fade_done = 1;
        return 0;
    }
    return 1;
}
