#include "common.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x20];
    Vec4 pos;
} Obj0CE0;

typedef struct {
    u8 pad00[0x20];
    Vec4 pos;
    u8 pad30[0x12C];
    void *p15C;
    u8 pad160[0x7C];
    float f1DC;
    u8 pad1E0[0x60];
    void *p240;
    u8 pad244[0x1C];
    s32 id260;
    u8 flags264;
} Cam0D10;

typedef struct {
    u8 pad00[0x30];
    float rgb[3];
    u8 pad3C[0x24];
    float rgba[4];
} Obj1220;

typedef struct {
    u8 pad00[0x1C];
    u8 b1C;
    u8 pad1D[3];
    float f20;
} Obj1550;

typedef struct {
    void *p0;
    s32 i4;
    float f8;
    float fC;
} MsgF190;

extern u8 g_sym_0a98[];
extern float g_sym_0b80[16];
extern Vec4 g_vec_0cd0;
extern Obj0CE0 g_obj_0ce0;
extern Cam0D10 g_cam_0d10;
extern Vec4 g_vec_0fc0;
extern Vec4 g_vec_0fd0;
extern Vec4 g_vec_0fe0;
extern void *g_val_0ff0;
extern float g_f_0684;
extern u8 g_u8_0688;
extern s32 g_state_11e0;
extern s32 g_id_11e4;
extern Obj1220 g_obj_1220;
extern Obj1550 g_obj_1550;
extern s32 g_step;
extern s32 g_u32_1578;
extern s32 g_flag_157c;
extern float g_time;
extern float g_f_1590;
extern float g_f_1594;
extern float g_f_1598;
extern float g_f_159c;
extern float g_f_15a0;
extern Vec4 g_vec_15b0;

extern void EgoCamera_init(void *msg);
struct Chr;
extern void Ch_SetOrgMatrix(struct Chr *chr, float *matrix);
extern void func_01B0FC38(void *msg);
extern void MsCameraSetRoll(s32 id, float val);
extern void EgoBgVal_start_fade_with_threshold(void *msg);
extern void MsScreenOffset(float a, float b);
extern void func_01B07E28(void *msg);
extern void EgoNode_detach(void *msg);
extern void EgoListItm_unlink(void *msg);
extern int MsGetChrMotionLevel(int idx);

void energy_ray_short_camera_task(void **arg0) {
    union {
        void *msg[2];
        Vec4 vec;
        MsgF190 f190;
    } u0;
    union {
        void *msg[2];
        MsgF190 f190;
    } u1;
    void *m6_1;
    void *m6_2;
    void *m6_3;
    void *m101_1;
    void *m101_2;
    void *m101_3;

    g_time += 1.0f / 30.0f;

retry:
    switch (g_step) {
        case 0:
            u0.msg[0] = &g_cam_0d10;
            u0.msg[1] = g_sym_0a98;
            EgoCamera_init(u0.msg);
            MsCameraSetScrDpt(g_cam_0d10.id260, 600.0f);
            Ch_SetOrgMatrix(g_val_0ff0, g_sym_0b80);
            g_step = 4;
        /* fallthrough */
        case 4:
            g_u32_1578 = 0;
            g_time = 4.5f;
            g_step++;
        /* fallthrough */
        case 5: {
            void **p;
            s32 id;

            if (g_state_11e0 == 1) {
                g_step = 100;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            sceVu0Normalize(&u0.vec, &g_vec_0fc0);
            sceVu0Normalize(&g_vec_15b0, &g_vec_0fe0);
            p = u1.msg;
            u1.msg[0] = &g_obj_0ce0;
            p[1] = g_sym_0a78;
            func_01B0FC38(p);
            sceVu0CopyVector(&g_obj_0ce0.pos, &g_vec_0fd0);
            g_obj_0ce0.pos.y = g_f_0684;
            MsCameraSetScrDpt(g_cam_0d10.id260, 600.0f);
            g_cam_0d10.p15C = g_sym_0830;
            g_cam_0d10.flags264 |= 1;
            g_cam_0d10.f1DC = 1.0f;
            g_cam_0d10.p240 = &g_obj_0ce0;
            sceVu0CopyVector(&g_cam_0d10.pos, &g_vec_0fd0);
            g_cam_0d10.pos.x -= u0.vec.x * 90.0f;
            g_cam_0d10.pos.z -= u0.vec.z * 90.0f;
            g_cam_0d10.pos.y = g_f_0684 - 15.0f;
            id = MsGetBattleScene();
            if (id != 0x2470000) {
                if (id == 0x24A0000) {
                    g_cam_0d10.pos.x -= u0.vec.x * 30.0f;
                    g_cam_0d10.pos.z -= u0.vec.z * 30.0f;
                    g_cam_0d10.pos.y -= 100.0f;
                }
            } else {
                g_cam_0d10.pos.x -= u0.vec.x * 60.0f;
                g_cam_0d10.pos.z -= u0.vec.z * 60.0f;
                g_cam_0d10.pos.y -= 200.0f;
            }
            if (g_state_11e0 == 2) {
                g_cam_0d10.pos.y -= 20.0f;
            }
            sceVu0ScaleVector(&g_vec_15b0, &g_vec_15b0, 20.0f);
            g_f_1590 = 0.31415927f;
            g_f_1594 = 1.0f;
            g_f_1598 = 30.0f;
            g_f_159c = 0.5f;
            g_f_15a0 = 0.5f;
            g_step++;
            break;
        }
        case 6: {
            g_obj_0ce0.pos.x += g_vec_15b0.x;
            g_obj_0ce0.pos.z += g_vec_15b0.z;
            g_obj_1550.b1C = 0;
            g_obj_1550.f20 = 1.0f;
            sceVu0ScaleVector(&g_vec_15b0, &g_vec_15b0, 0.75f);
            MsCameraSetRoll(g_cam_0d10.id260, 0.31415927f - g_f_1590);
            g_f_1590 *= 0.9f;
            if (g_time >= 6.3f) {
                if (g_flag_157c != 0) {
                    g_obj_1220.rgba[3] = 1.0f;
                    g_obj_1220.rgba[2] = 1.0f;
                    g_obj_1220.rgba[1] = 1.0f;
                    g_obj_1220.rgba[0] = 1.0f;
                    g_obj_1220.rgb[2] = 1.0f;
                    g_obj_1220.rgb[1] = 1.0f;
                    g_obj_1220.rgb[0] = 1.0f;
                    u0.f190.p0 = &g_obj_1220;
                    u0.f190.f8 = 0.02f;
                    u0.f190.fC = 1.0f;
                    u0.f190.i4 = 0;
                    EgoBgVal_start_fade_with_threshold(&u0.f190);
                    g_flag_157c = 0;
                }
                g_obj_1550.b1C = (u8)(s32)((g_f_15a0 + g_f_159c) * 120.0f);
                MsScreenOffset(0.0f, (frnd() - 1.49f) * g_f_1598);
                g_f_1598 *= 0.9f;
                g_f_159c *= 0.9f;
            }
            if (g_time >= 6.7f) {
                g_obj_0ce0.pos.y -= g_f_1594;
                g_f_1594 *= 0.9f;
            }
            if (g_time >= 7.5f) {
                g_f_15a0 *= 0.78f;
            }
            if (g_time >= 8.0f) {
                m6_1 = &g_cam_0d10;
                func_01B07E28(&m6_1);
                m6_2 = &g_obj_1550;
                EgoNode_detach(&m6_2);
                m6_3 = *arg0;
                EgoListItm_unlink(&m6_3);
            }
            break;
        }
        case 100: {
            void **p;
            float f20, f21, f22, f23, f24;
            float tx, tz;

            sceVu0Normalize(&u0.vec, &g_vec_0fc0);
            p = u1.msg;
            p[1] = g_sym_0a78;
            u1.msg[0] = &g_obj_0ce0;
            func_01B0FC38(p);
            sceVu0CopyVector(&g_obj_0ce0.pos, &g_vec_0cd0);
            MsCameraSetScrDpt(g_cam_0d10.id260, 800.0f);
            {
                s32 id;
                g_cam_0d10.flags264 |= 1;
                g_cam_0d10.p15C = g_sym_0830;
                g_cam_0d10.f1DC = 1.0f;
                g_cam_0d10.p240 = &g_obj_0ce0;
                id = g_id_11e4;

                switch (id) {
                case 4233:
                    f23 = -5.0f;
                    f20 = -150.0f;
                    f24 = 40.0f;
                    f21 = -80.0f;
                    f22 = 100.0f;
                    break;
                case 4232:
                    f23 = 5.0f;
                    f20 = -170.0f;
                    f24 = 40.0f;
                    f21 = 80.0f;
                    f22 = -100.0f;
                    break;
                case 4236:
                    f23 = 5.0f;
                    f20 = -300.0f;
                    f24 = 40.0f;
                    f21 = 80.0f;
                    f22 = -100.0f;
                    break;
                default:
                    switch (MsGetChrMotionLevel(g_u8_0688)) {
                        case 0:
                            f23 = 4.0f;
                            f20 = -600.0f;
                            f24 = 40.0f;
                            f21 = 100.0f;
                            f22 = 130.0f;
                            break;
                        case 2:
                            f23 = 4.0f;
                            f20 = -600.0f;
                            f24 = -50.0f;
                            f21 = 100.0f;
                            f22 = 130.0f;
                            break;
                        default:
                            f21 = 80.0f;
                            f23 = 4.0f;
                            f20 = -600.0f;
                            f22 = -50.0f;
                            f24 = 80.0f;
                            break;
                    }
                    break;
                }
            }

            sceVu0CopyVector(&g_cam_0d10.pos, &g_vec_0cd0);
            g_cam_0d10.pos.x += u0.vec.x * f20;
            g_cam_0d10.pos.z += u0.vec.z * f20;
            g_cam_0d10.pos.y -= f24;
            sceVu0Normalize(&u0.vec, &g_vec_0fc0);
            tx = u0.vec.x;
            tz = u0.vec.z;
            u0.vec.x = tz;
            u0.vec.y = 0.0f;
            u0.vec.z = -tx;
            u0.vec.w = 0.0f;
            sceVu0ScaleVector(&u0.vec, &u0.vec, f22);
            sceVu0AddVector(&g_cam_0d10.pos, &g_cam_0d10.pos, &u0.vec);
            sceVu0Normalize(&g_vec_15b0, &g_vec_0fe0);
            g_obj_0ce0.pos.x += g_vec_15b0.x * f21;
            g_obj_0ce0.pos.z += g_vec_15b0.z * f21;
            sceVu0ScaleVector(&g_vec_15b0, &g_vec_15b0, f23);
            MsCameraSetRoll(g_cam_0d10.id260, 0.23561947f);
            g_f_1594 = 1.0f;
            g_f_1598 = 60.0f;
            g_f_159c = 0.5f;
            g_f_15a0 = 0.5f;
            g_step++;
        }
        /* fallthrough */
        case 101: {
            g_obj_0ce0.pos.x -= g_vec_15b0.x;
            g_obj_0ce0.pos.z -= g_vec_15b0.z;
            g_obj_1550.b1C = 0;
            g_obj_1550.f20 = 1.0f;
            sceVu0ScaleVector(&g_vec_15b0, &g_vec_15b0, 0.95f);
            if (g_time >= 6.3f) {
                if (g_flag_157c != 0) {
                    MsgF190 *pm = &u1.f190;
                    u1.f190.p0 = &g_obj_1220;
                    pm->f8 = 0.02f;
                    pm->fC = 1.0f;
                    g_obj_1220.rgba[2] = 1.0f;
                    g_obj_1220.rgba[1] = 1.0f;
                    g_obj_1220.rgba[0] = 1.0f;
                    g_obj_1220.rgb[2] = 1.0f;
                    g_obj_1220.rgb[1] = 1.0f;
                    g_obj_1220.rgb[0] = 1.0f;
                    g_obj_1220.rgba[3] = 1.0f;
                    u1.f190.i4 = 0;
                    EgoBgVal_start_fade_with_threshold(pm);
                    g_flag_157c = 0;
                }
                g_obj_1550.b1C = (u8)(s32)((g_f_15a0 + g_f_159c) * 120.0f);
                MsScreenOffset(0.0f, (frnd() - 1.49f) * g_f_1598);
                g_f_1598 *= 0.9f;
                g_f_159c *= 0.9f;
            }
            if (g_time >= 6.7f) {
                g_obj_0ce0.pos.y -= g_f_1594;
                g_f_1594 *= 0.9f;
            }
            if (g_time >= 7.0f) {
                g_f_15a0 *= 0.78f;
            }
            if (g_time >= 7.5f) {
                m101_1 = &g_cam_0d10;
                func_01B07E28(&m101_1);
                m101_2 = &g_obj_1550;
                EgoNode_detach(&m101_2);
                m101_3 = *arg0;
                EgoListItm_unlink(&m101_3);
            }
            break;
        }
    }
}
