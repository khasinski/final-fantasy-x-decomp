#include "scene.h"

s32 earthquake_ready_and_motion_step(void)
{
    /* DEBT(FAKE): The two unused locals preserve the stack offset of pos. */
    Mat4 mat;
    SceneVector v0;
    SceneVector pos;

    if (g_cue_done == 0) {
        if (op_et_cue_busy_check(g_effect_id) != 0) {
            return 0;
        }
        g_cue_done++;
    }
    if (g_ready_sent == 0) {
        g_ready_sent = 1;
        MsEffectReady(g_effect_id, 0);
    }
    if (g_motion_ready == 0) {
        if (MsEffectMotionLevel(g_effect_id) <= 0) {
            return 0;
        }
        g_motion_ready++;
    }
    if (g_effect_frame == 0x24) {
        MsEffectSetMotion(g_caster_id, 0xC9);
    } else if (g_effect_frame == 0x8F) {
        MsEffectSetMotion(g_caster_id, 0xCA);
    } else if (g_effect_frame == 0xA1) {
        MsEffectSetMotion(g_caster_id, 0xCB);
    }
    if ((u32)(g_effect_frame - 0x28) < 0x23) {
        Ch_ElemGetPos(g_caster_chr, 0x11, 0, (struct Vec4 *)pos);
        earthquake_debris_emit(pos);
    }
    (void)mat;
    (void)v0;
    return 0;
}
