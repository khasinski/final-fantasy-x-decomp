#include "common.h"
#include "ffx/chr_shade.h"
#include "ovl_resident.h"

extern void *g_reaper_chr;
extern float g_reaper_fade_frames;
extern s32 g_no_target_dies;
extern float g_reaper_alpha;
extern s32 g_reaper_fade_done;
extern s32 g_flash_frames;
extern s32 g_tt_scene;

extern void effect_chr_build_mdc_delhide(void);
extern void mega_death_draw_glow_model(float);

int reaper_fade_init(void)
{
    effect_chr_build_mdc_delhide();
    g_reaper_alpha = 1.0f;
    return 1;
}

int mega_death_fade_update(void)
{
    if (g_flash_frames >= 61 || (g_no_target_dies != 0 && g_tt_scene >= 186)) {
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
        mega_death_draw_glow_model(g_reaper_alpha);
        if (g_reaper_alpha == 0.0f) {
            g_reaper_fade_done = 1;
            return 0;
        }
    }
    return 1;
}
