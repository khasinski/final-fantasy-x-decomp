#include "effect_script.h"
#include "common.h"
#include "ffx/op_timed.h"
#include "ovl_resident.h"

extern s32 D_01B0E194;
extern s32 D_01B0E198;
extern s32 D_01B0E19C;
extern s32 D_01B0E1A0;
extern s32 D_01B0E1A4;
extern s32 D_01B0E1A8;

extern void Sg_SetFocus(s32, s32);
extern void TOBtlInitWakkaLimitWindow(void);
extern void TOBtlOpenWakkaLimitWindow(void);
extern void TOBtlCloseWakkaLimitWindow(void);
extern s32 TOBtlGetWakkaLimitWindowStatus(void);
extern void effect_overdrive_slot_reset(void);
extern void reels_limit_window_draw(void *arg0, void *arg1);
extern void reels_slot_start(void);
extern s32 reels_slot_update(void);
extern void effect_target_get_chr_id(s32);

void reels_limit_window_init(void) {
    D_01B0E1A0 = 0;
    D_01B0E1A4 = 0;
    D_01B0E1A8 = 0;
    D_01B0E19C = 10;
    D_01B0E198 = op_func_after_ot3d_set(reels_limit_window_draw, 0, 0, 0);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
}

void reels_limit_window_step(EffectScript *arg0) {
    effect_target_get_chr_id(-1);
    switch (D_01B0E1A0) {
    case 0:
        D_01B0E19C--;
        if (D_01B0E19C <= 0) {
            TOBtlInitWakkaLimitWindow();
            TOBtlOpenWakkaLimitWindow();
            D_01B0E1A8 = 1;
            D_01B0E1A0 = 1;
        }
        break;
    case 1:
        if (TOBtlGetWakkaLimitWindowStatus() == 1) {
            reels_slot_start();
            D_01B0E1A0 = 2;
        }
        break;
    case 2:
        if (reels_slot_update() == 1) {
            TOBtlCloseWakkaLimitWindow();
            D_01B0E1A8 = 0;
            D_01B0E19C = 0;
            D_01B0E1A0 = 3;
        }
        break;
    case 3:
        D_01B0E19C++;
        if (D_01B0E19C >= 10) {
            D_01B0E1A0 = 4;
            arg0->state = EFFECT_SCRIPT_RUNNING;
        }
        break;
    case 4:
        break;
    }
}

void reels_limit_window_free(void) {
    Sg_SetPause(0);
    op_func_after_ot3d_free(D_01B0E198);
    D_01B0E198 = -1;
}

void overdrive_reel_reset(void) {
    D_01B0E194 = -1;
    effect_overdrive_slot_reset();
}
