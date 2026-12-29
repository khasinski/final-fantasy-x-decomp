/* Effect 09563: effect of an event; no battle command uses it. The event script steers this per-frame update with
 * effect flags 0 to 7: they advance frame counters that start particles at fixed places or on nodes of two
 * characters, a screen flash and a frame buffer copy blended over the picture. From flag 3 to flag 4 all characters
 * and the map are hidden and the effect moves its own camera over a black background. Flag 7 ends the effect after
 * 300 frames. */
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "event_timing.h"
#include "shared/particle/particle_resource_bindings.h"

extern void *g_pppPacketPtr;

extern T6_PrOps g_particle_prop_ops[];
extern int g_black_back_color;
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern CameraKeyframe g_camera_keyframes[];
extern HeapMgr g_particle_heap_mgr;
extern int g_saved_back_color;
extern HeapCfg g_particle_cfg_data;
extern u8 g_work_mem[];
extern u8 g_ppp_packet_mem[];

extern void yiGetBackColor(int *);
extern int MsEffectCameraGet(int, u32, int);
extern void pppCreateHeap(HeapMgr *, void *, int);

extern void particle_slot_start_transform(Slot80 *slot, int part, float x, float y, float z,
    float angleX, float angleY, float angleZ, float scaleX, float scaleY, float scaleZ);
extern void scene_camera_update_all(void);
extern void scene_camera_set_yaw_pos(void *, int);
extern void scene_camera_seq_stop(void);
extern int scene_camera_seq_step(void);
extern void event_scene_draw_fb_fade_quad(u32);
extern void scene_screen_flash_draw(int, int, int, int, u8, u8, u8, int);
extern void event_hide_all_chr_effects(void);
extern void event_show_all_chr_effects(void);

/* yaw: 0x10000 = full turn */
void vec3_rotate_yaw_neg90(float *dst, float *src, int yaw) {
    float mat[16];
    pppGetRotMatrixY(mat, -yaw - 0x4000);
    src[3] = 1.0f;
    sceVu0ApplyMatrix(dst, mat, src);
}

void event_particle_entry_start(EventParticle *particle, int part, int mode, int bone, int secondBone,
                   float x, float y, float z,
                   float angleX, float angleY, float angleZ,
                   float scaleX, float scaleY, float scaleZ) {
    particle->mode = mode;
    particle->bone = bone;
    particle->secondBone = secondBone;
    particle->offset[0] = x;
    particle->offset[1] = y;
    particle->offset[2] = z;
    particle->offset[3] = 1.0f;
    particle_slot_start_transform(&particle->slot, part, x, y, z,
        angleX, angleY, angleZ, scaleX, scaleY, scaleZ);
}

void event_particle_entry_stop(EventParticle *particle) {
    if (particle->slot.slotIndex != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&particle->slot);
        particle->slot.slotIndex = 0;
    }
}

void event_particle_groups_clear_heap(void) {
    int i, j;
    EventParticleGroup *g = g_particle_groups;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 12; j++) {
            g->objs[j].slot.slotIndex = 0;
        }
        g++;
    }
    pppCreateHeap(&g_particle_heap_mgr, g_work_mem, 0x80000);
}

int event_scene_ovl_update(void) {
    u8 pad[0x50]; /* DEBT(PADDING): 80 bytes of the stack, nothing uses them */
    (void)pad;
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
    if (g_particle_env_ready == 0) {
        g_particle_env_ready = 1;
        _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
        pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_work_mem, 0x80000);
    }

    if (AtelGetEffectFlag(7) != 0) {
        if (g_pppUpdatePaused == 0) {
            g_flag7_frame++;
        }
    } else if (AtelGetEffectFlag(6) != 0) {
        if (g_pppUpdatePaused == 0) {
            g_flag6_frame++;
        }
    } else if (AtelGetEffectFlag(5) != 0) {
        if (g_pppUpdatePaused == 0) {
            if (++g_flag5_frame == 10) {
                event_particle_group_bind_chr(&g_particle_groups[1], 0x1084);
            }
        }
    } else if (AtelGetEffectFlag(4) != 0) {
        if (g_pppUpdatePaused == 0) {
            g_flag4_frame++;
            g_flag3_frame++;
        }
    } else if (AtelGetEffectFlag(3) != 0) {
        if (g_pppUpdatePaused == 0) {
            g_flag3_frame++;
        }
    } else if (AtelGetEffectFlag(2) != 0) {
        if (g_pppUpdatePaused == 0) {
            g_flag2_frame++;
        }
    } else if (AtelGetEffectFlag(1) != 0) {
        if (g_pppUpdatePaused == 0) {
            g_flag0_frame++;
            g_flag1_frame++;
        }
    } else if (AtelGetEffectFlag(0) != 0) {
        if (g_pppUpdatePaused == 0) {
            g_flag0_frame++;
        }
    }

    if (g_pppUpdatePaused == 0) {
        if (g_flag0_frame == 0x64) {
            event_particle_entry_start(&g_particle_groups[0].objs[0], 0, 0, -1, -1,
                          0.08083400130271912f, 0.0f, -52.57814025878906f,
                          0.0f, 0.0f, 0.0f, 0.052f, 0.052f, 0.052f);
        } else if (g_flag0_frame == 0x87) {
            event_particle_entry_start(&g_particle_groups[0].objs[1], 1, 0, -1, -1,
                          -0.903922975063324f, 0.0f, -54.75206756591797f,
                          0.0f, 0.0f, 0.0f, 0.04f, 0.04f, 0.04f);
        } else if (g_flag0_frame == 0x8A) {
            event_particle_entry_start(&g_particle_groups[0].objs[2], 2, 0, 0x44, 0x45,
                          -0.9999989867210388f, -1.0f, -1.8f,
                          0.0f, 0.0f, 0.0f, 0.021f, 0.021f, 0.021f);
        } else if (g_flag0_frame == 0x122) {
            event_particle_groups_clear_heap();
            event_particle_entry_start(&g_particle_groups[0].objs[0], 4, 1, 0x20, -1,
                          16.0f, 0.0f, 0.0f,
                          0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
            event_particle_entry_start(&g_particle_groups[0].objs[1], 3, 0, -1, -1,
                          -0.8191660046577454f, -17.89988899230957f, -54.17824172973633f,
                          0.0f, 0.0f, 0.0f, 0.031f, 0.031f, 0.031f);
        } else if (g_flag1_frame == 0x290) {
            event_particle_entry_start(&g_particle_groups[0].objs[2], 12, 0, 0x20, -1,
                          0.09997600317001343f, -0.8f, 1.6999989748001099f,
                          0.0f, 0.0f, 0.0f, 0.007f, 0.007f, 0.007f);
        }

        if (g_flag1_frame == 0x2E1) {
            event_particle_entry_stop(&g_particle_groups[0].objs[2]);
            event_particle_entry_start(&g_particle_groups[0].objs[2], 13, 2, -1, -1,
                          0.04794599860906601f, 2.6739609241485596f, 9.634370803833008f,
                          -9216.0f, 0.0f, 0.0f, 0.005f, 0.005f, 0.005f);
        }

        if (g_flag1_frame == 0x106 || g_flag1_frame == 0x14D || g_flag1_frame == 0x20F || g_flag1_frame == 0x2E1) {
            g_particle_groups[0].objs[0].slot.slotIndex = 0;
        } else if (g_flag1_frame == 0x122 || g_flag1_frame == 0x1A4 || g_flag1_frame == 0x23F) {
            g_particle_groups[0].objs[0].slot.slotIndex = 1;
        } else if (g_flag2_frame == 0) {
            event_particle_groups_clear_heap();
            op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 19, 0x100);
        } else if (g_flag2_frame == 30) {
            op_oef2_tex_clut_cue_multi(g_effect_oef2, 20, 39, 0x100);
        } else if (g_flag3_frame == 0) {
            float vec[4];
            float z;
            event_hide_all_chr_effects();
            z = 0.0f;
            yiRenderDisable(1);
            yiRenderDisable(4);
            yiRenderDisable(16);
            yiGetBackColor(&g_saved_back_color);
            yiSetBackColor(&g_black_back_color);
            event_particle_groups_clear_heap();
            vec[2] = z;
            vec[3] = 1.0f;
            vec[1] = z;
            vec[0] = z;
            g_effect_camera_id = MsEffectCameraGet(8, 0, 7);
            scene_camera_set_yaw_pos(vec, 0);
            scene_camera_seq_start(g_camera_keyframes);
            event_particle_entry_start(&g_particle_groups[0].objs[0], 5, 0, -1, -1,
                          z, z, z,
                          z, z, z, 0.1f, 0.1f, 0.1f);
        } else if (g_flag4_frame == 0) {
            event_particle_groups_clear_heap();
            MsEffectCameraEnd(0);
            scene_camera_seq_stop();
            event_show_all_chr_effects();
            yiRenderEnable(1);
            yiRenderEnable(4);
            yiRenderEnable(16);
            yiSetBackColor(&g_saved_back_color);
        } else if (g_flag5_frame == 0) {
            op_oef2_tex_clut_cue_multi(g_effect_oef2, 40, 49, 0x100);
        } else if (g_flag5_frame == 200) {
            event_particle_entry_start(&g_particle_groups[1].objs[0], 6, 0, 0x2A, -1,
                          0.0f, 0.0f, 0.0f,
                          0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
            event_particle_entry_start(&g_particle_groups[1].objs[1], 6, 0, 0x2E, -1,
                          0.0f, 0.0f, 0.0f,
                          0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
        } else if (g_flag6_frame == 0) {
            event_particle_entry_start(&g_particle_groups[1].objs[2], 11, 0, -1, -1,
                          0.2f, -0.4f, 6.299993991851807f,
                          0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
        } else if (g_flag6_frame == 100) {
            event_particle_entry_start(&g_particle_groups[1].objs[3], 10, 0, 0x22, -1,
                          11.599957466125488f, -13.19992733001709f, -7.799983024597168f,
                          0.0f, 0.0f, 0.0f, 0.135f, 0.135f, 0.135f);
            event_particle_entry_start(&g_particle_groups[1].objs[4], 10, 0, 0x43, -1,
                          -7.399992942810059f, -7.899992942810059f, -7.79999303817749f,
                          0.0f, 0.0f, 0.0f, 0.19999800622463226f, 0.19999800622463226f, 0.19999800622463226f);
            event_particle_entry_start(&g_particle_groups[1].objs[5], 10, 0, 0x1E, -1,
                          -1.2f, 8.899958610534668f, -6.999825954437256f,
                          0.0f, 0.0f, 0.0f, 0.13599899411201477f, 0.13599899411201477f, 0.13599899411201477f);
            event_particle_entry_start(&g_particle_groups[1].objs[6], 10, 0, 0x3F, -1,
                          3.1999969482421875f, 19.899839401245117f, -1.0999970436096191f,
                          0.0f, 0.0f, 0.0f, 0.21199800074100494f, 0.21199800074100494f, 0.21199800074100494f);
            event_particle_entry_start(&g_particle_groups[1].objs[7], 9, 0, 0x1E, -1,
                          -6.899959087371826f, -9.899933815002441f, -9.599946022033691f,
                          0.0f, -2560.0f, 0.0f, 0.11299899965524673f, 0.11299899965524673f, 0.11299899965524673f);
            event_particle_entry_start(&g_particle_groups[1].objs[8], 9, 0, 0x3F, -1,
                          8.099992752075195f, -1.2999980449676514f, -5.699972152709961f,
                          0.0f, -9216.0f, 0.0f, 0.117f, 0.117f, 0.117f);
        } else if (g_flag7_frame == 0) {
            event_particle_entry_start(&g_particle_groups[1].objs[9], 6, 0, 0x4C, -1,
                          0.0f, 0.0f, 0.0f,
                          0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
            event_particle_entry_start(&g_particle_groups[1].objs[10], 6, 0, 0x4F, -1,
                          0.0f, 0.0f, 0.0f,
                          0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
        } else if (g_flag7_frame == 300) {
            yiRenderEnable(1);
            yiRenderEnable(4);
            yiRenderEnable(16);
            yiSetBackColor(&g_saved_back_color);
            MsEffectTerminate(g_effect_id);
        }
    }

    if (g_pppUpdatePaused == 0) {
        if (g_camera_keyframe != 0) {
            scene_camera_seq_step();
        }
    }
    if (g_camera_keyframe != 0) {
        scene_camera_update_all();
    }
    return 0;
}

int event_scene_ovl_draw(void) {
    if (g_motion_ready == 0) {
        return 0;
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_mem;
    event_particle_group_update(&g_particle_groups[0]);
    event_particle_group_update(&g_particle_groups[1]);

    if (g_flag0_frame >= 0x11E && g_flag0_frame < 0x13C) {
        scene_screen_flash_draw(g_flag0_frame, 0x11E, 4, 15, 0x80, 0x80, 0x80, 0x48);
    } else if (g_flag3_frame >= 0xA0) {
        int t = g_flag3_frame - 0xA0;
        if (t >= 0) {
            if (t < 40) {
                event_scene_draw_fb_fade_quad((t * 0x70) / 40);
            } else if (t < 80) {
                event_scene_draw_fb_fade_quad(((80 - t) * 0x70) / 40);
            }
        }
    }

    if (g_pppUpdatePaused == 0) {
        g_effect_frame++;
    }
    return 0;
}
