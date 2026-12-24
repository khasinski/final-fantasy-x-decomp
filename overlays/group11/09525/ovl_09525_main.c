#include "oef_overlay.h"
#include "vu0.h"
#include "externs.h"
#include "vu0_overlay.h"

extern u8 g_particle_prop_ops[];
extern float g_flag3_path_points[];
extern float g_flag2_path_points[];
extern int g_flag2_next_part_index;
extern float g_flag1_path_points[];
extern float g_flag3_path_table[];
extern float g_flag2_path_table[];
extern float g_flag1_path_table[];
extern OefPartObj g_flag0_part;
extern OefPartObj g_flag1_path_part;
extern OefPartObj g_flag2_trail_parts[8];
extern OefPartObj g_flag3_path_part;
extern OefPartObj g_flag4_part;
extern OefPartObj g_flag5_part;
extern OefPartObj g_flag6_fade_part;
extern OefPartObj g_flag6_tidus_part;
extern OefPartObj g_flag6_view_part8;
extern OefPartObj g_flag6_view_part9;
extern OefPartObj g_flag7_part10;
extern OefPartObj g_flag7_part11;
extern OefPartObj g_flag10_part;
extern OefPartObj g_flag11_part;
extern struct HeapMgr g_particle_heap_mgr;
/* DEBT(TYPE): this controller still reads the part table as raw words. */
typedef struct {
    u8 pad00[0x10];
    u32 **pdt;
    u8 pad14[0xC];
} Scene9525Config;
extern Scene9525Config g_particle_cfg_data;
struct PppMngFull;
void _pppStartPart(struct PppMngFull *slot, int mode, u32 *part, int flags);
void _pppInitData(Scene9525Config *cfg, void *ops);
void pppInitEnv(struct HeapMgr *heap, Scene9525Config *cfg, void *buf, int size);
extern u8 g_particle_heap_mem[];
extern u8 g_ppp_packet_mem[];

void _pppAllFreePObject(void *part);
void yiRenderEnable(int flags);
void yiRenderDisable(int flags);
void op_spline_xyz_table(float *curve, float *points, int count);
/* DEBT(ORDER): t travels in $f12 wherever it sits in the list; declaring it second gives
   the original argument evaluation order (mov.s before the pointer setup). */
void op_spline_xyz(float *dst, float t, float *pts, float *tbl, int n);
void salvage_sin_debris_emit(void *model, int count, float bias, float scale);
void salvage_sin_debris_update_draw(void);
void particle_slot_start_transform(OefPartObj *o, int id, float x, float y, float z, float rx, float ry, float rz,
                   float sx, float sy, float sz);
void particle_slot_update_active(OefPartObj *o);
void salvage_sin_step_part_world(OefPartObj *o);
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

    if (g_motion_ready == 0) {
        return 0;
    }
    if (g_effect_frame == 0) {
        _pppInitData(&g_particle_cfg_data, g_particle_prop_ops);
        pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg_data, g_particle_heap_mem, 0x80000);
    }
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    } else {
        g_pppUpdatePaused = 0;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    ((int (*)(void *))MsCopyCameraMatrix)(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_mem;

    if (AtelGetEffectFlag(10) != 0) {
        if (g_flag10_started == 0) {
            yiRenderDisable(0x400);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppAllFreePObject(&g_flag11_part);
            particle_slot_start_transform(&g_flag10_part, 5, -163.646606f, 248.576172f, -70.3990021f, 0.0f, -16384.0f, 0.0f,
                          0.5f, 0.5f, 0.5f);
            g_flag10_started = 1;
        }
        if (g_flag10_frame >= 90) {
            particle_slot_update_active(&g_flag10_part);
        }
        if (g_pppUpdatePaused == 0) {
            g_flag10_frame++;
        }
    } else if (AtelGetEffectFlag(11) != 0) {
        if (g_flag11_started == 0) {
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppAllFreePObject(&g_flag7_part10);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppAllFreePObject(&g_flag7_part11);
            particle_slot_start_transform(&g_flag11_part, 12, -52.1817017f, 1.5f, -10.3865128f, 0.0f, -15872.0f, 0.0f,
                          0.0240000002f, 0.0240000002f, 0.0240000002f);
            g_flag11_started = 1;
        }
        particle_slot_update_active(&g_flag11_part);
        if (g_pppUpdatePaused == 0) {
            g_flag11_frame++;
        }
    } else if (AtelGetEffectFlag(8) != 0) {
    } else if (AtelGetEffectFlag(7) != 0) {
        if (g_flag7_started == 0) {
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppAllFreePObject(&g_flag6_fade_part);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppAllFreePObject(&g_flag6_tidus_part);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppAllFreePObject(&g_flag6_view_part8);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppAllFreePObject(&g_flag6_view_part9);
            particle_slot_start_transform(&g_flag7_part10, 10, -13.9147501f, -4.41632414f, -72.7475128f, 0.0f, -19456.0f, 0.0f,
                          0.159998f, 0.159998f, 0.159998f);
            particle_slot_start_transform(&g_flag7_part11, 11, -50.0f, -1.5f, -42.0f, 0.0f, -16384.0f, 0.0f,
                          0.0299999993f, 0.0299999993f, 0.0299999993f);
            g_flag7_started = 1;
        }
        particle_slot_update_active(&g_flag7_part10);
        particle_slot_update_active(&g_flag7_part11);
        if (g_pppUpdatePaused == 0) {
            salvage_sin_debris_emit(g_tidus_chr, 3, -0.5f, 2.0f);
        }
        salvage_sin_debris_update_draw();
        if (g_pppUpdatePaused == 0) {
            g_flag7_frame++;
        }
    } else if (AtelGetEffectFlag(6) != 0) {
        if (g_flag6_started == 0) {
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppAllFreePObject(&g_flag5_part);
            particle_slot_start_transform(&g_flag6_fade_part, 7, -37.0f, -0.5f, -70.0f, 0.0f, -16384.0f, 0.0f,
                          0.0399999991f, 0.0399999991f, 0.0399999991f);
            particle_slot_start_transform(&g_flag6_view_part8, 8, 2.0f, 8.0f, 15.0f, 0.0f, -36352.0f, 0.0f, 0.1f, 0.1f, 0.1f);
            particle_slot_start_transform(&g_flag6_view_part9, 9, 2.40012407f, -2.5038631f, 24.7822456f, 0.0f, -1536.0f, 0.0f,
                          0.1f, 0.1f, 0.1f);
            g_flag6_started = 1;
        }
        if (g_flag6_frame < 34) {
            OefPartObj *flash = &g_flag6_fade_part;
            OefPartObj *glow = &g_flag6_tidus_part;
            float f = g_flag6_frame / 34.0f;
            int fade;

            f = 1.0f - f * f;
            fade = f * 4096.0f;
            /* DEBT(TYPE): the s16 alpha at 0x76 sits inside OefPartObj.pad70. */
            *(s16 *)&glow->pad70[6] = fade;
            *(s16 *)&flash->pad70[6] = fade;
            Ch_OptposGet(g_tidus_chr, 6, glow->position);
            glow->position[1] -= 0.5f;
            particle_slot_update_active(flash);
        }
        salvage_sin_step_part_world(&g_flag6_view_part8);
        salvage_sin_step_part_world(&g_flag6_view_part9);
        if (g_pppUpdatePaused == 0) {
            salvage_sin_debris_emit(g_tidus_chr, 8, -1.5f, 10.0f);
        }
        salvage_sin_debris_update_draw();
        if (g_pppUpdatePaused == 0) {
            g_flag6_frame++;
        }
    } else if (AtelGetEffectFlag(5) != 0) {
        if (g_flag5_started == 0) {
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppAllFreePObject(&g_flag4_part);
            particle_slot_start_transform(&g_flag5_part, 2, 0.0f, 0.0f, 0.0f, 0.0f, -16384.0f, 0.0f, 0.5f, 0.5f, 0.5f);
            g_flag5_started = 1;
        }
        particle_slot_update_active(&g_flag5_part);
        if (g_pppUpdatePaused == 0) {
            g_flag5_frame++;
        }
    } else if (AtelGetEffectFlag(9) != 0) {
    } else if (AtelGetEffectFlag(4) != 0 && g_flag3_frame >= 48) {
        if (g_flag4_started == 0) {
            {
                int k;

                for (k = 0; k < 8; k++) {
                    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
                    _pppAllFreePObject(&g_flag2_trail_parts[k]);
                }
            }
            particle_slot_start_transform(&g_flag4_part, 6, -30.4050217f, 18.0727482f, -247.125885f, 0.0f, 0.0f, 0.0f,
                          1.5f, 1.5f, 1.5f);
            g_flag4_started = 1;
        }
        if (g_flag4_frame >= 25) {
            particle_slot_update_active(&g_flag4_part);
        }
        if (g_pppUpdatePaused == 0) {
            g_flag4_frame++;
        }
    } else if (AtelGetEffectFlag(3) != 0) {
        OefPartObj *part;

        if (g_flag3_started == 0) {
            {
                int k;

                for (k = 0; k < 8; k++) {
                    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
                    _pppAllFreePObject(&g_flag2_trail_parts[k]);
                }
            }
            op_spline_xyz_table(g_flag3_path_table, g_flag3_path_points, 4);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppStartPart((struct PppMngFull *)&g_flag3_path_part, 0x1000, (u32 *)g_particle_cfg_data.pdt[14], 1);
            g_flag3_path_part.enabled = 1;
            g_flag3_started = 1;
            g_flag3_path_part.scale[2] = 0.360000014f;
            g_flag3_path_part.scale[1] = 0.360000014f;
            g_flag3_path_part.scale[0] = 0.360000014f;
        }
        part = &g_flag3_path_part;
        if (part->enabled != 0) {
            float t = g_flag3_frame / 48.0f;

            op_spline_xyz(a0, t, g_flag3_path_points, g_flag3_path_table, 4);
            op_spline_xyz(a1, t - 0.0199999996f, g_flag3_path_points, g_flag3_path_table, 4);
            sceVu0SubVector(a2, a1, a0);
            mtx_look_dir((float (*)[4])g_pppWorldMatrix, a2);
            scale_row(((float (*)[4])g_pppWorldMatrix)[0], part->scale[0]);
            scale_row(((float (*)[4])g_pppWorldMatrix)[1], part->scale[1]);
            scale_row(((float (*)[4])g_pppWorldMatrix)[2], part->scale[2]);
            ((float (*)[4])g_pppWorldMatrix)[3][0] = a0[0];
            ((float (*)[4])g_pppWorldMatrix)[3][1] = a0[1];
            ((float (*)[4])g_pppWorldMatrix)[3][2] = a0[2];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            if (_pppRunPart((struct PppMngFull *)part, 0x30) != 0) {
                part->enabled = 0;
            }
        }
        if (g_pppUpdatePaused == 0) {
            g_flag3_frame++;
        }
    } else if (AtelGetEffectFlag(2) != 0 && g_flag2_ready != 0) {
        int n;

        if (g_flag2_started == 0) {
            g_flag2_started = 1;
            op_spline_xyz_table(g_flag2_path_table, g_flag2_path_points, 4);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppAllFreePObject(&g_flag1_path_part);
            {
                int k;

                for (k = 0; k < 8; k++) {
                    g_flag2_trail_parts[k].enabled = 0;
                }
            }
        }
        n = g_flag2_frame - 220;
        if (n >= 0) {
            if (n % 5 == 0) {
                float t = n / 50.0f;
                OefPartObj *p = &g_flag2_trail_parts[g_flag2_next_part_index];

                if (p->enabled != 0) {
                    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
                    _pppAllFreePObject(p);
                }
                op_spline_xyz(b0, t, g_flag2_path_points, g_flag2_path_table, 4);
                particle_slot_start_transform(p, 0, b0[0], b0[1], b0[2], 0.0f, 0.0f, 0.0f, 0.4f, 0.4f, 0.4f);
                if (++g_flag2_next_part_index >= 8) {
                    g_flag2_next_part_index = 0;
                }
            }
            for (i = 0; i < 8; i++) {
                if (g_flag2_trail_parts[i].enabled != 0) {
                    particle_slot_update_active(&g_flag2_trail_parts[i]);
                }
            }
        }
        if (g_pppUpdatePaused == 0) {
            g_flag2_frame++;
        }
    } else if (AtelGetEffectFlag(1) != 0) {
        OefPartObj *part;

        if (g_flag1_started == 0) {
            yiRenderEnable(0x400);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppAllFreePObject(&g_flag0_part);
            g_flag1_started = 1;
            op_spline_xyz_table(g_flag1_path_table, g_flag1_path_points, 4);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppStartPart((struct PppMngFull *)&g_flag1_path_part, 0x1000, (u32 *)g_particle_cfg_data.pdt[14], 1);
            g_flag1_path_part.enabled = 1;
            g_flag1_path_part.scale[2] = 0.540000021f;
            g_flag1_path_part.scale[1] = 0.540000021f;
            g_flag1_path_part.scale[0] = 0.540000021f;
        }
        part = &g_flag1_path_part;
        if (part->enabled != 0) {
            float t = g_flag1_frame * 0.0078125f;

            op_spline_xyz(b0, t, g_flag1_path_points, g_flag1_path_table, 4);
            op_spline_xyz(b1, t - 0.0076923077f, g_flag1_path_points, g_flag1_path_table, 4);
            sceVu0SubVector(b2, b1, b0);
            mtx_look_dir((float (*)[4])g_pppWorldMatrix, b2);
            scale_row(((float (*)[4])g_pppWorldMatrix)[0], part->scale[0]);
            scale_row(((float (*)[4])g_pppWorldMatrix)[1], part->scale[1]);
            scale_row(((float (*)[4])g_pppWorldMatrix)[2], part->scale[2]);
            ((float (*)[4])g_pppWorldMatrix)[3][0] = b0[0];
            ((float (*)[4])g_pppWorldMatrix)[3][1] = b0[1];
            ((float (*)[4])g_pppWorldMatrix)[3][2] = b0[2];
            sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
            sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            if (_pppRunPart((struct PppMngFull *)part, 0x30) != 0) {
                part->enabled = 0;
            }
        }
        if (g_pppUpdatePaused == 0) {
            g_flag1_frame++;
            if (AtelGetEffectFlag(2) != 0) {
                g_flag2_ready = 1;
            }
        }
    } else if (AtelGetEffectFlag(0) != 0) {
        if (g_flag0_started == 0) {
            particle_slot_start_transform(&g_flag0_part, 1, -1811.23193f, 44.9242096f, -207.543579f, 0.0f, 0.0f, 0.0f,
                          0.899999976f, 0.899999976f, 0.899999976f);
            g_flag0_started = 1;
        }
        if (g_flag0_frame >= 170) {
            particle_slot_update_active(&g_flag0_part);
        }
        if (g_pppUpdatePaused == 0) {
            g_flag0_frame++;
        }
    }
    if (AtelGetEffectFlag(15) != 0) {
        MsEffectTerminate(g_effect_id);
    }
    g_effect_frame++;
    return 0;
}
