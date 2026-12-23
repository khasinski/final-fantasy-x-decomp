#include "scene.h"

s32 earthquake_ready_and_motion_step(void)
{
    /* DEBT(FAKE): The two unused locals preserve the stack offset of pos. */
    Mat4 mat;
    SceneVector v0;
    SceneVector pos;

    if (D_01B00450 == 0) {
        if (op_et_cue_busy_check(D_01B01A30) != 0) {
            return 0;
        }
        D_01B00450++;
    }
    if (D_01B00454 == 0) {
        D_01B00454 = 1;
        MsEffectReady(D_01B01A30, 0);
    }
    if (D_01B00458 == 0) {
        if (MsEffectMotionLevel(D_01B01A30) <= 0) {
            return 0;
        }
        D_01B00458++;
    }
    if (D_01D01C00 == 0x24) {
        MsEffectSetMotion(D_01D01C04, 0xC9);
    } else if (D_01D01C00 == 0x8F) {
        MsEffectSetMotion(D_01D01C04, 0xCA);
    } else if (D_01D01C00 == 0xA1) {
        MsEffectSetMotion(D_01D01C04, 0xCB);
    }
    if ((u32)(D_01D01C00 - 0x28) < 0x23) {
        Ch_ElemGetPos(D_01D01C08, 0x11, 0, (struct Vec4 *)pos);
        earthquake_debris_emit(pos);
    }
    (void)mat;
    (void)v0;
    return 0;
}
