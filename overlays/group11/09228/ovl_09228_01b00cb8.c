#include "scene.h"

s32 regurgitate_ready_and_motion_step(void)
{
    Vec4 v0 __attribute__((aligned(16)));
    Vec4 v1 __attribute__((aligned(16)));
    Mat4 tmpMtx;
    Mat4 rotMtx;
    s32 frame;
    s32 t0;
    s32 t1;
    s32 t2;

    if (D_01B00450 == 0) {
        if (op_et_cue_busy_check(D_01B01940) != 0) {
            return 0;
        }
        D_01B00450++;
    }
    if (D_01B00454 == 0) {
        D_01B00454 = 1;
        MsEffectReady(D_01B01940, 0);
    }
    if (D_01B00458 == 0) {
        if (MsEffectMotionLevel(D_01B01940) <= 0) {
            return 0;
        }
        D_01B00458++;
    }

    if (D_01D023C0 == 0x47) {
        MsEffectSetMotion(D_01D023C4, 0xB8);
    } else if (D_01D023C0 == 0x10E) {
        MsEffectEndMotion(D_01D023C4, 0);
    }

    frame = D_01D023C0;
    t2 = frame - 0xF1;
    t1 = frame - 0xDD;
    t0 = frame - 0x83;
    if (t0 >= 0 || t1 >= 0 || t2 >= 0) {
        if (t0 >= 0) {
            Ch_ElemGetPos(D_01D023CC, 0xA8, 0, &v0);
            Ch_ElemGetPos(D_01D023CC, 0xEB, 0, &v1);
            SetBoneMidpoint(D_01D02420, &v0, &v1);

            Ch_ElemGetMatrix(D_01D023CC, 0x2D, &D_01D02440);
            sceVu0ScaleVector(D_01D02440[0], D_01D02440[0], 100.0f);
            sceVu0ScaleVector(D_01D02440[1], D_01D02440[1], 100.0f);
            sceVu0ScaleVector(D_01D02440[2], D_01D02440[2], 100.0f);

            if (D_01B01AE0.slotIndex != 0) {
                pppGetRotMatrixZ(tmpMtx, 0x4000);
                sceVu0MulMatrix(D_01D02500, D_01D02440, tmpMtx);
                pppGetRotMatrixX(tmpMtx, -0x4000);
                sceVu0MulMatrix(D_01D02500, D_01D02500, tmpMtx);
                pppGetRotMatrixZ(tmpMtx, 0x8000);
                sceVu0MulMatrix(D_01D02500, D_01D02500, tmpMtx);
                *(u_long128 *)D_01D02500[3] = *(u_long128 *)D_01D02420;
            }
            if (D_01B01960.slotIndex != 0) {
                pppGetRotMatrixZ(tmpMtx, 0x4000);
                sceVu0MulMatrix(D_01D02440, D_01D02440, tmpMtx);
                *(u_long128 *)D_01D02440[3] = *(u_long128 *)D_01D02420;
            }
        }

        if (t1 == 0) {
            MsSetChrVisibleAppear(D_01D023C8, 1);
            *(u_long128 *)D_01D02430 = *(u_long128 *)D_01D02420;
            sceVu0InterVector(D_01D02400, D_01D023F0, D_01D02430, 0.7f);
            D_01D02400[1] = D_01D023F0[1];
            sceVu0SubVector(tmpMtx[0], D_01D023F0, D_01D02430);
            tmpMtx[0][1] = 0.0f;
            sceVu0Normalize(tmpMtx[0], tmpMtx[0]);
            sceVu0ScaleVector(D_01D02410, tmpMtx[0], 20.0f);
            sceVu0UnitMatrix(D_01D02480);
            *(u_long128 *)D_01D02480[3] = *(u_long128 *)D_01D02400;
            D_01D02480[3][1] -= 0.1f;
            D_01D02480[3][3] = 1.0f;
            MsEffectSetMotion(D_01D023C8, 0x22);
        }
        if ((u32)t1 < 0x14) {
            float ft = (float)t1 / 20.0f + 0.1f;
            float ft2;
            float y;

            sceVu0UnitMatrix(D_01D024C0);
            sceVu0InterVector(D_01D024C0[3], D_01D02400, D_01D02430, ft);
            ft2 = ft * ft;
            D_01D024C0[3][3] = 1.0f;
            D_01D024C0[3][1] = (D_01D02400[1] - D_01D02430[1]) * ft2 + D_01D02430[1];
            if (t1 == 0x13) {
                MsEffectSetMotion(D_01D023C8, 0x49);
            }
            pppGetRotMatrixX(rotMtx, D_01D023DC);
            sceVu0MulMatrix(D_01D02580, D_01D025C0, rotMtx);
            tmpMtx[1][0] = tmpMtx[1][2] = 0.0f;
            tmpMtx[1][1] = D_01D02600 * 100.0f;
            tmpMtx[1][3] = 1.0f;
            sceVu0ApplyMatrix(tmpMtx[1], D_01D02580, tmpMtx[1]);
            y = tmpMtx[1][1] - D_01D02600;
            tmpMtx[1][1] = y;
            D_01D02580[3][0] = D_01D024C0[3][0] + tmpMtx[1][0];
            D_01D02580[3][1] = D_01D024C0[3][1] + y + D_01D02600 * (1.0f - ft2);
            D_01D02580[3][2] = D_01D024C0[3][2] + tmpMtx[1][2];
            D_01D02580[3][3] = 1.0f;
            Ch_SetOrgMatrix(D_01D023D0, D_01D02580[0]);
        }

        if ((u32)t2 < 0x14) {
            float ft = (float)t2 / 20.0f;
            float s = eff_sin_t[((u32)(s32)(ft * ft * 98304.0f) >> 4) & 0xFFF];
            float inv2;

            if (s < 0.0f) {
                s = -s;
            }
            sceVu0CopyMatrix(D_01D02580, D_01D025C0);
            ft = 1.0f - ft;
            inv2 = ft * ft;
            sceVu0InterVector(D_01D02580[3], D_01D02400, D_01D023F0, inv2);
            tmpMtx[2][0] = D_01D02580[3][0] + D_01D02410[0];
            tmpMtx[2][1] = D_01D02580[3][1];
            tmpMtx[2][2] = D_01D02580[3][2] + D_01D02410[2];
            regurgitate_debris_emit(tmpMtx[2], 2, 15.0f, (float)((ft + 0.1) * 0.2));
            D_01D02580[3][1] -= s * inv2 * 10.0f;
            if (t2 == 0xA) {
                MsSetDamage(D_01B01940, -5, 6);
            }
        } else if (t2 == 0x14) {
            Ch_SetOrgMatrix(D_01D023D0, 0);
            MsEffectSetMotion(D_01D023C8, 0x4A);
        }
    }

    D_01D023DC -= 0x1000;
    return 0;
}

