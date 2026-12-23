#include "common.h"
#include "ffx/particle_slot.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
typedef struct {
    u8 f00;
    u8 pad01[3];
    int f04;
    int f08;
    u8 pad0C[4];
    float f10;
    float f14;
    float f18;
    float f1C;
    Slot80 slot;
} Ovl09563Obj;

typedef struct {
    u8 pad00[0x10];
    Ovl09563Obj objs[12];
} OvlGroup;

extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;

extern u8 D_01B00040;
extern u8 D_01B008B0;
extern int D_01B009A4;
extern int D_01B009A8;
extern int D_01B009AC;
extern u8 D_01B00A30;
extern u8 D_01B06068;
extern OvlGroup D_01B060A0[2];
extern u8 D_01B06830;
extern u8 D_01B06FF0;
extern u8 D_01B07CF0;
extern u8 D_01D07390;
extern u8 D_01D87790;

extern void yiGetBackColor(void *);
extern void yiSetBackColor(void *);
extern int MsEffectCameraGet(int, int, int);
struct PppMngFull;
extern void _pppAllFreePObject(struct PppMngFull *);
extern void _pppInitData(void *, void *);
extern void pppInitEnv(void *, void *, void *, int);
extern void pppCreateHeap(void *, void *, int);
extern void pppGetRotMatrixY(void *, int);

extern void particle_slot_start_transform(void *, int, float, float, float, float, float, float, float, float, float);
extern void func_01B01B08(void);
extern void scene_camera_set_yaw_pos(void *, int);
extern void scene_camera_seq_start(void *);
extern void scene_camera_seq_stop(void);
extern void scene_camera_seq_step(void);
extern void event_scene_draw_fb_fade_quad(int);
extern void scene_screen_flash_draw(int, int, int, int, int, int, int, int);
extern void event_particle_group_update(void *);
extern void event_hide_all_chr_effects(void);
extern void event_show_all_chr_effects(void);

void vec3_rotate_yaw_neg90(void *a0, float *a1, int a2) {
    float mat[16];
    pppGetRotMatrixY(mat, -a2 - 0x4000);
    a1[3] = 1.0f;
    sceVu0ApplyMatrix(a0, mat, a1);
}

void event_particle_entry_start(Ovl09563Obj *a0, int a1, int a2, int a3, int a4,
                   float f0, float f1, float f2, float f3, float f4, float f5,
                   float f6, float f7, float f8) {
    a0->f00 = a2;
    a0->f04 = a3;
    a0->f08 = a4;
    a0->f10 = f0;
    a0->f14 = f1;
    a0->f18 = f2;
    a0->f1C = 1.0f;
    particle_slot_start_transform(&a0->slot, a1, f0, f1, f2, f3, f4, f5, f6, f7, f8);
}

void event_particle_entry_stop(Ovl09563Obj *a0) {
    if (a0->slot.slotIndex != 0) {
        g_PppCurrentHeapMgr = &D_01B06068;
        _pppAllFreePObject(&a0->slot);
        a0->slot.slotIndex = 0;
    }
}

void event_particle_groups_clear_heap(void) {
    int i, j;
    OvlGroup *g = D_01B060A0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 12; j++) {
            g->objs[j].slot.slotIndex = 0;
        }
        g++;
    }
    pppCreateHeap(&D_01B06068, &D_01D07390, 0x80000);
}

int event_scene_ovl_update(void) {
    u8 pad[0x50];
    (void)pad;
    if (D_01B009A4 == 0) {
        if (op_et_cue_busy_check(D_01B06060) != 0) {
            return 0;
        }
        D_01B009A4++;
    }
    if (D_01B009A8 == 0) {
        D_01B009A8 = 1;
        MsEffectReady(D_01B06060, 0);
    }
    if (D_01B009AC == 0) {
        if (MsEffectMotionLevel(D_01B06060) <= 0) {
            return 0;
        }
        D_01B009AC++;
    }
    if (D_01B06FC8 == 0) {
        D_01B06FC8 = 1;
        _pppInitData(&D_01B07CF0, &D_01B00040);
        pppInitEnv(&D_01B06068, &D_01B07CF0, &D_01D07390, 0x80000);
    }

    if (AtelGetEffectFlag(7) != 0) {
        if (g_pppUpdatePaused == 0) {
            D_01B06FE8++;
        }
    } else if (AtelGetEffectFlag(6) != 0) {
        if (g_pppUpdatePaused == 0) {
            D_01B06FE4++;
        }
    } else if (AtelGetEffectFlag(5) != 0) {
        if (g_pppUpdatePaused == 0) {
            if (++D_01B06FE0 == 10) {
                event_particle_group_bind_chr(&D_01B06830, 0x1084);
            }
        }
    } else if (AtelGetEffectFlag(4) != 0) {
        if (g_pppUpdatePaused == 0) {
            D_01B06FDC++;
            D_01B06FD8++;
        }
    } else if (AtelGetEffectFlag(3) != 0) {
        if (g_pppUpdatePaused == 0) {
            D_01B06FD8++;
        }
    } else if (AtelGetEffectFlag(2) != 0) {
        if (g_pppUpdatePaused == 0) {
            D_01B06FD4++;
        }
    } else if (AtelGetEffectFlag(1) != 0) {
        if (g_pppUpdatePaused == 0) {
            D_01B06FCC++;
            D_01B06FD0++;
        }
    } else if (AtelGetEffectFlag(0) != 0) {
        if (g_pppUpdatePaused == 0) {
            D_01B06FCC++;
        }
    }

    if (g_pppUpdatePaused == 0) {
        if (D_01B06FCC == 0x64) {
            event_particle_entry_start(&D_01B060A0[0].objs[0], 0, 0, -1, -1,
                          0.08083400130271912f, 0.0f, -52.57814025878906f,
                          0.0f, 0.0f, 0.0f, 0.052f, 0.052f, 0.052f);
        } else if (D_01B06FCC == 0x87) {
            event_particle_entry_start(&D_01B060A0[0].objs[1], 1, 0, -1, -1,
                          -0.903922975063324f, 0.0f, -54.75206756591797f,
                          0.0f, 0.0f, 0.0f, 0.04f, 0.04f, 0.04f);
        } else if (D_01B06FCC == 0x8A) {
            event_particle_entry_start(&D_01B060A0[0].objs[2], 2, 0, 0x44, 0x45,
                          -0.9999989867210388f, -1.0f, -1.8f,
                          0.0f, 0.0f, 0.0f, 0.021f, 0.021f, 0.021f);
        } else if (D_01B06FCC == 0x122) {
            event_particle_groups_clear_heap();
            event_particle_entry_start(&D_01B060A0[0].objs[0], 4, 1, 0x20, -1,
                          16.0f, 0.0f, 0.0f,
                          0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
            event_particle_entry_start(&D_01B060A0[0].objs[1], 3, 0, -1, -1,
                          -0.8191660046577454f, -17.89988899230957f, -54.17824172973633f,
                          0.0f, 0.0f, 0.0f, 0.031f, 0.031f, 0.031f);
        } else if (D_01B06FD0 == 0x290) {
            event_particle_entry_start(&D_01B060A0[0].objs[2], 12, 0, 0x20, -1,
                          0.09997600317001343f, -0.8f, 1.6999989748001099f,
                          0.0f, 0.0f, 0.0f, 0.007f, 0.007f, 0.007f);
        }

        if (D_01B06FD0 == 0x2E1) {
            event_particle_entry_stop(&D_01B060A0[0].objs[2]);
            event_particle_entry_start(&D_01B060A0[0].objs[2], 13, 2, -1, -1,
                          0.04794599860906601f, 2.6739609241485596f, 9.634370803833008f,
                          -9216.0f, 0.0f, 0.0f, 0.005f, 0.005f, 0.005f);
        }

        if (D_01B06FD0 == 0x106 || D_01B06FD0 == 0x14D || D_01B06FD0 == 0x20F || D_01B06FD0 == 0x2E1) {
            D_01B060A0[0].objs[0].slot.slotIndex = 0;
        } else if (D_01B06FD0 == 0x122 || D_01B06FD0 == 0x1A4 || D_01B06FD0 == 0x23F) {
            D_01B060A0[0].objs[0].slot.slotIndex = 1;
        } else if (D_01B06FD4 == 0) {
            event_particle_groups_clear_heap();
            op_oef2_tex_clut_cue_multi(D_01B06FC0, 0, 19, 0x100);
        } else if (D_01B06FD4 == 30) {
            op_oef2_tex_clut_cue_multi(D_01B06FC0, 20, 39, 0x100);
        } else if (D_01B06FD8 == 0) {
            float vec[4];
            float z;
            event_hide_all_chr_effects();
            z = 0.0f;
            yiRenderDisable(1);
            yiRenderDisable(4);
            yiRenderDisable(16);
            yiGetBackColor(&D_01B06FF0);
            yiSetBackColor(&D_01B008B0);
            event_particle_groups_clear_heap();
            vec[2] = z;
            vec[3] = 1.0f;
            vec[1] = z;
            vec[0] = z;
            D_01B07014 = MsEffectCameraGet(8, 0, 7);
            scene_camera_set_yaw_pos(vec, 0);
            scene_camera_seq_start(&D_01B00A30);
            event_particle_entry_start(&D_01B060A0[0].objs[0], 5, 0, -1, -1,
                          z, z, z,
                          z, z, z, 0.1f, 0.1f, 0.1f);
        } else if (D_01B06FDC == 0) {
            event_particle_groups_clear_heap();
            MsEffectCameraEnd(0);
            scene_camera_seq_stop();
            event_show_all_chr_effects();
            yiRenderEnable(1);
            yiRenderEnable(4);
            yiRenderEnable(16);
            yiSetBackColor(&D_01B06FF0);
        } else if (D_01B06FE0 == 0) {
            op_oef2_tex_clut_cue_multi(D_01B06FC0, 40, 49, 0x100);
        } else if (D_01B06FE0 == 200) {
            event_particle_entry_start(&D_01B060A0[1].objs[0], 6, 0, 0x2A, -1,
                          0.0f, 0.0f, 0.0f,
                          0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
            event_particle_entry_start(&D_01B060A0[1].objs[1], 6, 0, 0x2E, -1,
                          0.0f, 0.0f, 0.0f,
                          0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
        } else if (D_01B06FE4 == 0) {
            event_particle_entry_start(&D_01B060A0[1].objs[2], 11, 0, -1, -1,
                          0.2f, -0.4f, 6.299993991851807f,
                          0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
        } else if (D_01B06FE4 == 100) {
            event_particle_entry_start(&D_01B060A0[1].objs[3], 10, 0, 0x22, -1,
                          11.599957466125488f, -13.19992733001709f, -7.799983024597168f,
                          0.0f, 0.0f, 0.0f, 0.135f, 0.135f, 0.135f);
            event_particle_entry_start(&D_01B060A0[1].objs[4], 10, 0, 0x43, -1,
                          -7.399992942810059f, -7.899992942810059f, -7.79999303817749f,
                          0.0f, 0.0f, 0.0f, 0.19999800622463226f, 0.19999800622463226f, 0.19999800622463226f);
            event_particle_entry_start(&D_01B060A0[1].objs[5], 10, 0, 0x1E, -1,
                          -1.2f, 8.899958610534668f, -6.999825954437256f,
                          0.0f, 0.0f, 0.0f, 0.13599899411201477f, 0.13599899411201477f, 0.13599899411201477f);
            event_particle_entry_start(&D_01B060A0[1].objs[6], 10, 0, 0x3F, -1,
                          3.1999969482421875f, 19.899839401245117f, -1.0999970436096191f,
                          0.0f, 0.0f, 0.0f, 0.21199800074100494f, 0.21199800074100494f, 0.21199800074100494f);
            event_particle_entry_start(&D_01B060A0[1].objs[7], 9, 0, 0x1E, -1,
                          -6.899959087371826f, -9.899933815002441f, -9.599946022033691f,
                          0.0f, -2560.0f, 0.0f, 0.11299899965524673f, 0.11299899965524673f, 0.11299899965524673f);
            event_particle_entry_start(&D_01B060A0[1].objs[8], 9, 0, 0x3F, -1,
                          8.099992752075195f, -1.2999980449676514f, -5.699972152709961f,
                          0.0f, -9216.0f, 0.0f, 0.117f, 0.117f, 0.117f);
        } else if (D_01B06FE8 == 0) {
            event_particle_entry_start(&D_01B060A0[1].objs[9], 6, 0, 0x4C, -1,
                          0.0f, 0.0f, 0.0f,
                          0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
            event_particle_entry_start(&D_01B060A0[1].objs[10], 6, 0, 0x4F, -1,
                          0.0f, 0.0f, 0.0f,
                          0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
        } else if (D_01B06FE8 == 300) {
            yiRenderEnable(1);
            yiRenderEnable(4);
            yiRenderEnable(16);
            yiSetBackColor(&D_01B06FF0);
            MsEffectTerminate(D_01B06060);
        }
    }

    if (g_pppUpdatePaused == 0) {
        if (D_01B07CD4 != 0) {
            scene_camera_seq_step();
        }
    }
    if (D_01B07CD4 != 0) {
        func_01B01B08();
    }
    return 0;
}

int event_scene_ovl_draw(void) {
    if (D_01B009AC == 0) {
        return 0;
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = &D_01D87790;
    event_particle_group_update(&D_01B060A0[0]);
    event_particle_group_update(&D_01B060A0[1]);

    if (D_01B06FCC >= 0x11E && D_01B06FCC < 0x13C) {
        scene_screen_flash_draw(D_01B06FCC, 0x11E, 4, 15, 0x80, 0x80, 0x80, 0x48);
    } else if (D_01B06FD8 >= 0xA0) {
        int t = D_01B06FD8 - 0xA0;
        if (t >= 0) {
            if (t < 40) {
                event_scene_draw_fb_fade_quad((t * 0x70) / 40);
            } else if (t < 80) {
                event_scene_draw_fb_fade_quad(((80 - t) * 0x70) / 40);
            }
        }
    }

    if (g_pppUpdatePaused == 0) {
        D_01B06FC4++;
    }
    return 0;
}
