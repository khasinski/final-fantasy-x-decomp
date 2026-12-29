#include "shared/script/effect_script.h"
#include "common.h"
#include "ffx/op_timed.h"
#include "shared/battle/resident_api.h"

extern s32 g_reels_draw_hook_id;
extern s32 g_limit_draw_hook_id;
extern s32 g_limit_fade_timer;
extern s32 g_limit_window_state;
extern s32 g_framebuffer_captured;
extern s32 g_limit_window_visible;

extern void TOBtlInitWakkaLimitWindow(void);
extern void TOBtlOpenWakkaLimitWindow(void);
extern void TOBtlCloseWakkaLimitWindow(void);
extern s32 TOBtlGetWakkaLimitWindowStatus(void);
extern void effect_overdrive_slot_reset(void);
extern void reels_limit_window_draw(void *unused1, void *unused2);
extern void reels_slot_start(void);
extern s32 reels_slot_update(void);
extern int effect_target_get_chr_id(s32);

void reels_limit_window_init(void) {
    g_limit_window_state = 0;
    g_framebuffer_captured = 0;
    g_limit_window_visible = 0;
    g_limit_fade_timer = 10;
    g_limit_draw_hook_id = op_func_after_ot3d_set(reels_limit_window_draw, 0, 0, 0);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
}

void reels_limit_window_step(EffectScript *script) {
    effect_target_get_chr_id(-1);
    switch (g_limit_window_state) {
    case 0:
        g_limit_fade_timer--;
        if (g_limit_fade_timer <= 0) {
            TOBtlInitWakkaLimitWindow();
            TOBtlOpenWakkaLimitWindow();
            g_limit_window_visible = 1;
            g_limit_window_state = 1;
        }
        break;
    case 1:
        if (TOBtlGetWakkaLimitWindowStatus() == 1) {
            reels_slot_start();
            g_limit_window_state = 2;
        }
        break;
    case 2:
        if (reels_slot_update() == 1) {
            TOBtlCloseWakkaLimitWindow();
            g_limit_window_visible = 0;
            g_limit_fade_timer = 0;
            g_limit_window_state = 3;
        }
        break;
    case 3:
        g_limit_fade_timer++;
        if (g_limit_fade_timer >= 10) {
            g_limit_window_state = 4;
            script->state = EFFECT_SCRIPT_RUNNING;
        }
        break;
    case 4:
        break;
    }
}

void reels_limit_window_free(void) {
    Sg_SetPause(0);
    op_func_after_ot3d_free(g_limit_draw_hook_id);
    g_limit_draw_hook_id = -1;
}

void overdrive_reel_reset(void) {
    g_reels_draw_hook_id = -1;
    effect_overdrive_slot_reset();
}
