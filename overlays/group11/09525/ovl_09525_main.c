#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "oef_overlay.h"
#include "vu0.h"
#include "externs.h"
#include "vu0_overlay.h"

extern T6_PrOps D_01B00040[];
extern float D_01B00590[];
extern float D_01B005D0[];
extern int D_01B00610;
extern float D_01B00620[];
extern float D_01B05720[];
extern float D_01B05760[];
extern float D_01B057A0[];
extern Slot80 D_01B057F0;
extern Slot80 D_01B05870;
extern Slot80 D_01B058F0[8];
extern Slot80 D_01B05CF0;
extern Slot80 D_01B05D70;
extern Slot80 D_01B05DF0;
extern Slot80 D_01B05E70;
extern Slot80 D_01B05EF0;
extern Slot80 D_01B05F70;
extern Slot80 D_01B05FF0;
extern Slot80 D_01B06070;
extern Slot80 D_01B060F0;
extern Slot80 D_01B06170;
extern Slot80 D_01B061F0;
extern HeapMgr D_01B06270;
extern HeapCfg D_01B06360;
extern u8 D_01B650F0[];
extern u8 D_01BE54F0[];

void yiRenderEnable(int flags);
void yiRenderDisable(int flags);
void op_spline_xyz_table(float *curve, float *points, int count);
void op_spline_xyz(float *dst, float t, float *pts, float *tbl, int n);
void salvage_sin_debris_emit(void *model, int count, float bias, float scale);
void salvage_sin_debris_update_draw(void);
void particle_slot_start_transform(Slot80 *o, int id, float x, float y, float z, float rx, float ry, float rz,
                   float sx, float sy, float sz);
void particle_slot_update_active(Slot80 *o);
void salvage_sin_step_part_world(Slot80 *o);
void mtx_look_dir(float (*dst)[4], float *dir);

/* Tier 1.5: row.xyz *= s, one straight-line VU0 block (scales one matrix row in place). */
static inline void scale_row(float *row, float s)
{
    OVL_SCALE_ROW(row, s);
}

int salvage_sin_update(void)
{
    float a0[4];
    float a1[4];
    float a2[4];
    float b0[4];
    float b1[4];
    float b2[4];
    int i;

    if (D_01B00580 == 0) {
        return 0;
    }
    if (D_01B0629C == 0) {
        _pppInitData(&D_01B06360, D_01B00040);
        pppInitEnv(&D_01B06270, &D_01B06360, D_01B650F0, 0x80000);
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    ((int (*)(void *))MsCopyCameraMatrix)(g_pppCameraMatrix);
    g_pppPacketPtr = D_01BE54F0;

    if (AtelGetEffectFlag(10) != 0) {
        if (D_01B062F8 == 0) {
            yiRenderDisable(0x400);
            g_PppCurrentHeapMgr = &D_01B06270;
            _pppAllFreePObject(&D_01B061F0);
            particle_slot_start_transform(&D_01B06170, 5, -163.646606f, 248.576172f, -70.3990021f, 0.0f, -16384.0f, 0.0f,
                          0.5f, 0.5f, 0.5f);
            D_01B062F8 = 1;
        }
        if (D_01B062CC >= 90) {
            particle_slot_update_active(&D_01B06170);
        }
        if (g_pppUpdatePaused == 0) {
            D_01B062CC++;
        }
    } else if (AtelGetEffectFlag(11) != 0) {
        if (D_01B062FC == 0) {
            g_PppCurrentHeapMgr = &D_01B06270;
            _pppAllFreePObject(&D_01B06070);
            g_PppCurrentHeapMgr = &D_01B06270;
            _pppAllFreePObject(&D_01B060F0);
            particle_slot_start_transform(&D_01B061F0, 12, -52.1817017f, 1.5f, -10.3865128f, 0.0f, -15872.0f, 0.0f,
                          0.0240000002f, 0.0240000002f, 0.0240000002f);
            D_01B062FC = 1;
        }
        particle_slot_update_active(&D_01B061F0);
        if (g_pppUpdatePaused == 0) {
            D_01B062D0++;
        }
    } else if (AtelGetEffectFlag(8) != 0) {
    } else if (AtelGetEffectFlag(7) != 0) {
        if (D_01B062F0 == 0) {
            g_PppCurrentHeapMgr = &D_01B06270;
            _pppAllFreePObject(&D_01B05E70);
            g_PppCurrentHeapMgr = &D_01B06270;
            _pppAllFreePObject(&D_01B05EF0);
            g_PppCurrentHeapMgr = &D_01B06270;
            _pppAllFreePObject(&D_01B05F70);
            g_PppCurrentHeapMgr = &D_01B06270;
            _pppAllFreePObject(&D_01B05FF0);
            particle_slot_start_transform(&D_01B06070, 10, -13.9147501f, -4.41632414f, -72.7475128f, 0.0f, -19456.0f, 0.0f,
                          0.159998f, 0.159998f, 0.159998f);
            particle_slot_start_transform(&D_01B060F0, 11, -50.0f, -1.5f, -42.0f, 0.0f, -16384.0f, 0.0f,
                          0.0299999993f, 0.0299999993f, 0.0299999993f);
            D_01B062F0 = 1;
        }
        particle_slot_update_active(&D_01B06070);
        particle_slot_update_active(&D_01B060F0);
        if (g_pppUpdatePaused == 0) {
            salvage_sin_debris_emit(D_01B062A0, 3, -0.5f, 2.0f);
        }
        salvage_sin_debris_update_draw();
        if (g_pppUpdatePaused == 0) {
            D_01B062C4++;
        }
    } else if (AtelGetEffectFlag(6) != 0) {
        if (D_01B062EC == 0) {
            g_PppCurrentHeapMgr = &D_01B06270;
            _pppAllFreePObject(&D_01B05DF0);
            particle_slot_start_transform(&D_01B05E70, 7, -37.0f, -0.5f, -70.0f, 0.0f, -16384.0f, 0.0f,
                          0.0399999991f, 0.0399999991f, 0.0399999991f);
            particle_slot_start_transform(&D_01B05F70, 8, 2.0f, 8.0f, 15.0f, 0.0f, -36352.0f, 0.0f, 0.1f, 0.1f, 0.1f);
            particle_slot_start_transform(&D_01B05FF0, 9, 2.40012407f, -2.5038631f, 24.7822456f, 0.0f, -1536.0f, 0.0f,
                          0.1f, 0.1f, 0.1f);
            D_01B062EC = 1;
        }
        if (D_01B062C0 < 34) {
            Slot80 *flash = &D_01B05E70;
            Slot80 *glow = &D_01B05EF0;
            float f = D_01B062C0 / 34.0f;
            int fade;

            f = 1.0f - f * f;
            fade = f * 4096.0f;
            glow->scale[3] = fade;
            flash->scale[3] = fade;
            Ch_OptposGet(D_01B062A0, 6, &glow->pose.position.x);
            glow->pose.position.y -= 0.5f;
            particle_slot_update_active(flash);
        }
        salvage_sin_step_part_world(&D_01B05F70);
        salvage_sin_step_part_world(&D_01B05FF0);
        if (g_pppUpdatePaused == 0) {
            salvage_sin_debris_emit(D_01B062A0, 8, -1.5f, 10.0f);
        }
        salvage_sin_debris_update_draw();
        if (g_pppUpdatePaused == 0) {
            D_01B062C0++;
        }
    } else if (AtelGetEffectFlag(5) != 0) {
        if (D_01B062E8 == 0) {
            g_PppCurrentHeapMgr = &D_01B06270;
            _pppAllFreePObject(&D_01B05D70);
            particle_slot_start_transform(&D_01B05DF0, 2, 0.0f, 0.0f, 0.0f, 0.0f, -16384.0f, 0.0f, 0.5f, 0.5f, 0.5f);
            D_01B062E8 = 1;
        }
        particle_slot_update_active(&D_01B05DF0);
        if (g_pppUpdatePaused == 0) {
            D_01B062BC++;
        }
    } else if (AtelGetEffectFlag(9) != 0) {
    } else if (AtelGetEffectFlag(4) != 0 && D_01B062B4 >= 48) {
        if (D_01B062E4 == 0) {
            {
                int k;

                for (k = 0; k < 8; k++) {
                    g_PppCurrentHeapMgr = &D_01B06270;
                    _pppAllFreePObject(&D_01B058F0[k]);
                }
            }
            particle_slot_start_transform(&D_01B05D70, 6, -30.4050217f, 18.0727482f, -247.125885f, 0.0f, 0.0f, 0.0f,
                          1.5f, 1.5f, 1.5f);
            D_01B062E4 = 1;
        }
        if (D_01B062B8 >= 25) {
            particle_slot_update_active(&D_01B05D70);
        }
        if (g_pppUpdatePaused == 0) {
            D_01B062B8++;
        }
    } else if (AtelGetEffectFlag(3) != 0) {
        Slot80 *part;

        if (D_01B062E0 == 0) {
            {
                int k;

                for (k = 0; k < 8; k++) {
                    g_PppCurrentHeapMgr = &D_01B06270;
                    _pppAllFreePObject(&D_01B058F0[k]);
                }
            }
            op_spline_xyz_table(D_01B05720, D_01B00590, 4);
            g_PppCurrentHeapMgr = &D_01B06270;
            _pppStartPart(&D_01B05CF0, 0x1000, PARTICLE_PART(D_01B06360.parts, 14), 1);
            D_01B05CF0.slotIndex = 1;
            D_01B062E0 = 1;
            D_01B05CF0.pose.scale[2] = 0.360000014f;
            D_01B05CF0.pose.scale[1] = 0.360000014f;
            D_01B05CF0.pose.scale[0] = 0.360000014f;
        }
        part = &D_01B05CF0;
        if (part->slotIndex != 0) {
            float t = D_01B062B4 / 48.0f;

            op_spline_xyz(a0, t, D_01B00590, D_01B05720, 4);
            op_spline_xyz(a1, t - 0.0199999996f, D_01B00590, D_01B05720, 4);
            sceVu0SubVector(a2, a1, a0);
            mtx_look_dir((float (*)[4])g_pppWorldMatrix, a2);
            scale_row(((float (*)[4])g_pppWorldMatrix)[0], part->pose.scale[0]);
            scale_row(((float (*)[4])g_pppWorldMatrix)[1], part->pose.scale[1]);
            scale_row(((float (*)[4])g_pppWorldMatrix)[2], part->pose.scale[2]);
            ((float (*)[4])g_pppWorldMatrix)[3][0] = a0[0];
            ((float (*)[4])g_pppWorldMatrix)[3][1] = a0[1];
            ((float (*)[4])g_pppWorldMatrix)[3][2] = a0[2];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            g_PppCurrentHeapMgr = &D_01B06270;
            if (_pppRunPart(part, PARTICLE_STEP_CALLBACKS) != 0) {
                part->slotIndex = 0;
            }
        }
        if (g_pppUpdatePaused == 0) {
            D_01B062B4++;
        }
    } else if (AtelGetEffectFlag(2) != 0 && D_01B062AC != 0) {
        int n;

        if (D_01B062DC == 0) {
            D_01B062DC = 1;
            op_spline_xyz_table(D_01B05760, D_01B005D0, 4);
            g_PppCurrentHeapMgr = &D_01B06270;
            _pppAllFreePObject(&D_01B05870);
            {
                int k;

                for (k = 0; k < 8; k++) {
                    D_01B058F0[k].slotIndex = 0;
                }
            }
        }
        n = D_01B062B0 - 220;
        if (n >= 0) {
            if (n % 5 == 0) {
                float t = n / 50.0f;
                Slot80 *p = &D_01B058F0[D_01B00610];

                if (p->slotIndex != 0) {
                    g_PppCurrentHeapMgr = &D_01B06270;
                    _pppAllFreePObject(p);
                }
                op_spline_xyz(b0, t, D_01B005D0, D_01B05760, 4);
                particle_slot_start_transform(p, 0, b0[0], b0[1], b0[2], 0.0f, 0.0f, 0.0f, 0.4f, 0.4f, 0.4f);
                if (++D_01B00610 >= 8) {
                    D_01B00610 = 0;
                }
            }
            for (i = 0; i < 8; i++) {
                if (D_01B058F0[i].slotIndex != 0) {
                    particle_slot_update_active(&D_01B058F0[i]);
                }
            }
        }
        if (g_pppUpdatePaused == 0) {
            D_01B062B0++;
        }
    } else if (AtelGetEffectFlag(1) != 0) {
        Slot80 *part;

        if (D_01B062D8 == 0) {
            yiRenderEnable(0x400);
            g_PppCurrentHeapMgr = &D_01B06270;
            _pppAllFreePObject(&D_01B057F0);
            D_01B062D8 = 1;
            op_spline_xyz_table(D_01B057A0, D_01B00620, 4);
            g_PppCurrentHeapMgr = &D_01B06270;
            _pppStartPart(&D_01B05870, 0x1000, PARTICLE_PART(D_01B06360.parts, 14), 1);
            D_01B05870.slotIndex = 1;
            D_01B05870.pose.scale[2] = 0.540000021f;
            D_01B05870.pose.scale[1] = 0.540000021f;
            D_01B05870.pose.scale[0] = 0.540000021f;
        }
        part = &D_01B05870;
        if (part->slotIndex != 0) {
            float t = D_01B062A8 * 0.0078125f;

            op_spline_xyz(b0, t, D_01B00620, D_01B057A0, 4);
            op_spline_xyz(b1, t - 0.0076923077f, D_01B00620, D_01B057A0, 4);
            sceVu0SubVector(b2, b1, b0);
            mtx_look_dir((float (*)[4])g_pppWorldMatrix, b2);
            scale_row(((float (*)[4])g_pppWorldMatrix)[0], part->pose.scale[0]);
            scale_row(((float (*)[4])g_pppWorldMatrix)[1], part->pose.scale[1]);
            scale_row(((float (*)[4])g_pppWorldMatrix)[2], part->pose.scale[2]);
            ((float (*)[4])g_pppWorldMatrix)[3][0] = b0[0];
            ((float (*)[4])g_pppWorldMatrix)[3][1] = b0[1];
            ((float (*)[4])g_pppWorldMatrix)[3][2] = b0[2];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            g_PppCurrentHeapMgr = &D_01B06270;
            if (_pppRunPart(part, PARTICLE_STEP_CALLBACKS) != 0) {
                part->slotIndex = 0;
            }
        }
        if (g_pppUpdatePaused == 0) {
            D_01B062A8++;
            if (AtelGetEffectFlag(2) != 0) {
                D_01B062AC = 1;
            }
        }
    } else if (AtelGetEffectFlag(0) != 0) {
        if (D_01B062D4 == 0) {
            particle_slot_start_transform(&D_01B057F0, 1, -1811.23193f, 44.9242096f, -207.543579f, 0.0f, 0.0f, 0.0f,
                          0.899999976f, 0.899999976f, 0.899999976f);
            D_01B062D4 = 1;
        }
        if (D_01B062A4 >= 170) {
            particle_slot_update_active(&D_01B057F0);
        }
        if (g_pppUpdatePaused == 0) {
            D_01B062A4++;
        }
    }
    if (AtelGetEffectFlag(15) != 0) {
        MsEffectTerminate(D_01B057E0);
    }
    D_01B0629C++;
    return 0;
}
