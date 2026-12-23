#include "effect_script.h"
#include "common.h"
#include "ffx/op_timed.h"
#include "ovl_resident.h"
#include "externs.h"

extern s32 g_limit_fade_timer;
extern s32 g_limit_stage;
extern s32 g_limit_mode;
extern s32 g_framebuffer_captured;

extern void MsEffectLimitStart(s32, s32);
extern int MsEffectLimitSync(s32);
extern void effect_limit_overlay_draw(void *arg0, void *arg1);
extern s32 effect_target_get_chr_id(s32);

void effect_limit_overlay_init(void) {
    g_limit_fade_timer = 10;
    g_limit_stage = 0;
    g_framebuffer_captured = 0;
    g_limit_draw_hook_id = op_func_after_ot3d_set(effect_limit_overlay_draw, 0, 0, 0);
}

void effect_limit_overlay_step(EffectScript *arg0) {
    s32 v = effect_target_get_chr_id(-1);

    switch (g_limit_stage) {
    case 0:
        g_limit_fade_timer--;
        if (g_limit_fade_timer <= 0) {
            MsEffectLimitStart(v, 0);
            g_limit_stage = 1;
        }
        break;
    case 1:
        if (MsEffectLimitSync(v) >= 0) {
            g_limit_fade_timer = 0;
            g_limit_stage = 2;
        }
        break;
    case 2:
        g_limit_fade_timer++;
        if (g_limit_fade_timer >= 10) {
            g_limit_stage = 3;
            arg0->state = EFFECT_SCRIPT_RUNNING;
        }
        break;
    }
}

void effect_limit_overlay_free(void) {
    Sg_SetPause(0);
    op_func_after_ot3d_free(g_limit_draw_hook_id);
    g_limit_draw_hook_id = -1;
    g_limit_mode = MsGetDamageLimit(g_effect_id, effect_target_get_chr_id(0));
}
