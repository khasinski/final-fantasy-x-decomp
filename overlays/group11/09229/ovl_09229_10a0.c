/* Effect 09229 (Earthquake): Per-frame update that draws and ends the scene. First it draws the debris that
 * ovl_09229_0f70.c emits at a bone of the caster. Then three particles start, the screen shakes and blurs, and all
 * targets are thrown up and down; when they are set back, the damage is applied. ovl_09229_0f70.c also plays the
 * caster's three motions. */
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
    SelectParticleHeap(&g_particle_heap_mgr); \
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

    if (g_motion_ready == 0) {
        return 0;
    }

    if (g_effect_frame == 0) {
        op_oef2_se_on(g_sound_cue_0, 0x40, 0x100);
        op_oef2_se_on(g_sound_cue_1, 0x40, 0x100);
    }

    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);

    {
        s32 f = g_effect_frame;
        u32 d = (u32)(f - 0x28);
        g_pppPacketPtr = g_ppp_packet_mem;
        if (d < 0x43) {
            /* DEBT(ORDER): Keep d live across the branch so global-alloc assigns $6 instead of coalescing into $3 (diff=4). */
            __asm__("" : : "r"(d));
            sceVu0CopyMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix);
            earthquake_debris_draw();
            f = g_effect_frame;
        }
        t0 = f - 0x65;
        t1 = f - 0x6F;
    }
    if (t0 >= 0 || t1 >= 0) {
        BindParticleResources(&g_particle_heap_mgr, &g_particle_cfg_data);
        SelectParticleHeap(&g_particle_heap_mgr);

        if (g_center_part.slotIndex != 0 && t0 >= 0) {
            DRAW_SCENE_PART(g_center_part, g_caster_part_mtx, 0.12f);
        }

        if (g_pos_x_part.slotIndex != 0 && t1 >= 0) {
            DRAW_SCENE_PART(g_pos_x_part, g_pos_x_part_mtx, 0.2f);
        }

        if (g_neg_x_part.slotIndex != 0 && t1 >= 0) {
            DRAW_SCENE_PART(g_neg_x_part, g_neg_x_part_mtx, 0.2f);
        }

        {
            s32 v = t1;
            /* DEBT(ORDER): Keep a separate frame counter across the target loops. */
            __asm__("" : "+r"(v));
            if (v >= 0) {
                if (v == 0) {
                    s32 i1;
                    for (i1 = 0; i1 < g_target_count; i1++) {
                        MsEffectSetMotion(g_targets[i1].id, 0x40);
                    }
                }
                if ((u32)(v - 10) < 10) {
                    s32 i2;
                    for (i2 = 0; i2 < g_target_count; i2++) {
                        SceneTarget *a = &g_targets[i2];
                        Ch_SetMotionSpeed(a->chr, 0);
                    }
                }
                if (v >= 20) {
                    s32 i34;
                    if (t1 == 20) {
                        for (i34 = 0; i34 < g_target_count; i34++) {
                            SceneTarget *a = &g_targets[i34];
                            Ch_SetMotionSpeed(a->chr, 0x100);
                        }
                    }
                    for (i34 = 0; i34 < g_target_count; i34++) {
                        if (MsTestCheckMotion(g_targets[i34].id) != 0) {
                            MsEffectEndMotion(g_targets[i34].id, 0);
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
                    for (i5 = 0; i5 < g_target_count; i5++) {
                        float tbl = eff_sin_t[((t1 + i5) << 9) & 0xE00];
                        float r = (float)((double)tbl + 1.0) * f * 10.0f;
                        SceneTarget *a = &g_targets[i5];
                        a->displaced.matrix[3][1] = a->root.matrix[3][1] - r;
                        Ch_SetOrgMatrix(a->chr, a->displaced.matrix[0]);
                    }
                } else if (t1 == 20) {
                    s32 i6;
                    for (i6 = 0; i6 < g_target_count; i6++) {
                        SceneTarget *a = &g_targets[i6];
                        Ch_SetOrgMatrix(a->chr, 0);
                        MsSetDamage(g_effect_id, -5, 0);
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

    if (g_effect_frame == 0xDE) {
        MsEffectEndMotion(g_caster_id, 0);
        MsEffectTerminate(g_effect_id);
    }
    g_effect_frame++;
    return 0;
}
