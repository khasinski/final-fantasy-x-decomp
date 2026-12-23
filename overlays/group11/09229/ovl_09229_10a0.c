#include "ffx/particle_step.h"
#include "scene.h"

#define DRAW_SCENE_PART(part, matrix, factor) { \
    part.pose.scale[3] = factor; \
    part.pose.scale[2] = factor; \
    part.pose.scale[1] = factor; \
    part.pose.scale[0] = factor; \
    sceVu0ScaleVector(g_pppWorldMatrix[0], matrix[0], part.pose.scale[0]); \
    sceVu0ScaleVector(g_pppWorldMatrix[1], matrix[1], part.pose.scale[1]); \
    sceVu0ScaleVector(g_pppWorldMatrix[2], matrix[2], part.pose.scale[2]); \
    *(u_long128 *)g_pppWorldMatrix[3] = *(u_long128 *)matrix[3]; \
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix); \
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix); \
    SelectParticleHeap(&D_01B01BC0); \
    if (_pppRunPart(&part, PARTICLE_STEP_CALLBACKS) != 0) { \
        part.slotIndex = 0; \
    } \
}

s32 earthquake_update(void) {
    /* DEBT(FAKE): Reserve the original unused 16-byte stack slot. */
    u8 pad[16];
    s32 t0;
    s32 t1;
    s32 t2;
    (void)pad;

    if (D_01B00458 == 0) {
        return 0;
    }

    if (D_01D01C00 == 0) {
        op_oef2_se_on(D_01B01A34, 0x40, 0x100);
        op_oef2_se_on(D_01B01A38, 0x40, 0x100);
    }

    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);

    {
        s32 f = D_01D01C00;
        u32 d = (u32)(f - 0x28);
        g_pppPacketPtr = D_01C01C00;
        if (d < 0x43) {
            __asm__("" : : "r"(d));
            sceVu0CopyMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix);
            func_01B00BA8();
            f = D_01D01C00;
        }
        t0 = f - 0x65;
        t1 = f - 0x6F;
    }
    if (t0 >= 0 || t1 >= 0) {
        BindParticleResources(&D_01B01BC0, &D_01D02EF0);
        SelectParticleHeap(&D_01B01BC0);

        if (D_01B01A40.slotIndex != 0 && t0 >= 0) {
            DRAW_SCENE_PART(D_01B01A40, D_01D01E10, 0.12f);
        }

        if (D_01B01AC0.slotIndex != 0 && t1 >= 0) {
            DRAW_SCENE_PART(D_01B01AC0, D_01D01E50, 0.2f);
        }

        if (D_01B01B40.slotIndex != 0 && t1 >= 0) {
            DRAW_SCENE_PART(D_01B01B40, D_01D01E90, 0.2f);
        }

        {
            s32 v = t1;
            /* DEBT(ORDER): Keep a separate frame counter across the target loops. */
            __asm__("" : "+r"(v));
            if (v >= 0) {
                if (v == 0) {
                    s32 i1;
                    for (i1 = 0; i1 < D_01D01C0C; i1++) {
                        MsEffectSetMotion(D_01D01C10[i1].id, 0x40);
                    }
                }
                if ((u32)(v - 10) < 10) {
                    s32 i2;
                    for (i2 = 0; i2 < D_01D01C0C; i2++) {
                        SceneTarget *a = &D_01D01C10[i2];
                        Ch_SetMotionSpeed(a->chr, 0);
                    }
                }
                if (v >= 20) {
                    s32 i34;
                    if (t1 == 20) {
                        for (i34 = 0; i34 < D_01D01C0C; i34++) {
                            SceneTarget *a = &D_01D01C10[i34];
                            Ch_SetMotionSpeed(a->chr, 0x100);
                        }
                    }
                    for (i34 = 0; i34 < D_01D01C0C; i34++) {
                        if (MsTestCheckMotion(D_01D01C10[i34].id) != 0) {
                            MsEffectEndMotion(D_01D01C10[i34].id, 0);
                        }
                    }
                }
                if (v < 50) {
                    float f = (float)(1.0 - (double)((float)t1 / 50.0f));
                    /* Eight phases spaced 512 floats apart. */
                    float tbl = eff_sin_t[(t1 << 9) & 0xE00];
                    MsScreenOffset(0.0f, tbl * f * f * 16.0f);
                } else if (t1 == 50) {
                    MsScreenOffset(0.0f, 0.0f);
                }
                if (v < 20) {
                    s32 i5;
                    float f = (float)(1.0 - (double)((float)t1 / 40.0f));
                    for (i5 = 0; i5 < D_01D01C0C; i5++) {
                        float tbl = eff_sin_t[((t1 + i5) << 9) & 0xE00];
                        float r = (float)((double)tbl + 1.0) * f * 10.0f;
                        SceneTarget *a = &D_01D01C10[i5];
                        a->displaced.matrix[3][1] = a->root.matrix[3][1] - r;
                        Ch_SetOrgMatrix(a->chr, a->displaced.matrix[0]);
                    }
                } else if (t1 == 20) {
                    s32 i6;
                    for (i6 = 0; i6 < D_01D01C0C; i6++) {
                        SceneTarget *a = &D_01D01C10[i6];
                        Ch_SetOrgMatrix(a->chr, 0);
                        MsSetDamage(D_01B01A30, -5, 0);
                    }
                }
            }

            t2 = v - 10;
        }
        if (t2 >= 0) {
            if (t2 < 20) {
                earthquake_draw_screen_blur(0x60);
            } else if (t2 < 50) {
                earthquake_draw_screen_blur((50 - t2) * 0x60 / 30);
            }
        }
    }

    if (D_01D01C00 == 0xDE) {
        MsEffectEndMotion(D_01D01C04, 0);
        MsEffectTerminate(D_01B01A30);
    }
    D_01D01C00++;
    return 0;
}
