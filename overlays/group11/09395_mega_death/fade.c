#include "common.h"
#include "ffx/chr_shade.h"
#include "shared/battle/resident_api.h"

extern void *g_reaper_chr;
extern float g_reaper_fade_frames;
extern s32 g_no_target_dies;
extern float g_reaper_alpha;
extern s32 g_reaper_fade_done;
extern s32 g_flash_frames;
extern s32 g_tt_scene;

extern void effect_chr_build_mdc_delhide(void);
extern void mega_death_draw_glow_model(float);

/* Keeps a value between 0 and 1.
 * DEBT(ORDER): the do/while matches the gcc 2.96 copies only; the 2.9 twin 09734_1400 needs the plain expression. */
#ifdef FFX_EFFECT_JP
#define CLAMP_UNIT(v) ((v) = ((v) < 0.0f) ? 0.0f : (((v) > 1.0f) ? 1.0f : (v)))
#else
#define CLAMP_UNIT(v) do { (v) = ((v) < 0.0f) ? 0.0f : (((v) > 1.0f) ? 1.0f : (v)); } while (0)
#endif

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
        CLAMP_UNIT(g_reaper_alpha);
        Ch_SetTransparent(g_reaper_chr, g_reaper_alpha, 0);
        mega_death_draw_glow_model(g_reaper_alpha);
        if (g_reaper_alpha == 0.0f) {
            g_reaper_fade_done = 1;
            return 0;
        }
    }
    return 1;
}
