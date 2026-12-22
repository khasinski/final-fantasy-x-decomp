#include "p8_types.h"
#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct Ovl09493Cfg {
    s32 unk00;
    s32 count;
} Ovl09493Cfg;

typedef struct Ovl09493Fade {
    u8 pad00[0x80];
    u8 r0, g0, b0, a0;
    u8 r1, g1, b1, a1;
    s32 dur;
    u8 pad8C[0xC];
    u8 unk98;
    u8 unk99;
    u8 pad9A[6];
} Ovl09493Fade;

typedef struct Ovl09493Sub1130 {
    s32 unk00;
    s32 unk04;
    float unk08;
    s32 unk0C;
    float unk10;
    float unk14;
    s32 unk18;
    u8 pad1C[0x10];
    u16 unk2C;
    u16 pad2E;
} Ovl09493Sub1130;

typedef struct Ovl09493Item {
    float mat00[16];
    float mat40[12];
    float v70[4];
    s32 v80[4];
    float v90[4];
    float vA0[4];
    float vB0[4];
    float vC0[4];
    s32 unkD0;
    s32 unkD4;
    s32 unkD8;
    s32 unkDC;
} Ovl09493Item;

typedef struct Ovl09493Work {
    P8PObj objs[10];
    u8 padBE0[0x3D4];
    float unkFB4;
    u8 padFB8[8];
    float vecFC0[4];
    u8 padFD0[0xC0];
    Ovl09493Fade fade;
    Ovl09493Sub1130 sub1130;
    u8 pad1160[0xB0];
    float unk1210;
    u8 pad1214[0x3D3C];
    Ovl09493Item items[8];
    u8 pad5650[0x80];
    u8 unk56D0[0x58];
    s32 unk5728;
    s32 unk572C;
} Ovl09493Work;

extern u8 D_01B00778[];
extern u8 D_01B00790[];
extern Ovl09493Cfg D_01B00880;
extern void D_01B01C90(void);
extern Ovl09493Work *D_01B08E28;

struct Chr;

extern float effect_target_get_height(s32);
extern float effect_target_get_width(s32);
extern void effect_target_get_root_mtx(s32, float *);
extern s32 effect_target_can_move(s32, s32);
extern void effect_target_set_org_mtx(s32, float *);
extern u8 *effect_task_alloc(void (*)(void));
extern void effect_task_enqueue(u8 *);
extern void particle_mgr_start(void *, void *, s32, s32, s32, s32, float);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern void effect_color_flash_start(Ovl09493Fade *, s32);
extern void effect_screen_shake_start(Ovl09493Sub1130 *, s32);
extern void effect_screen_fade_gray_start(float *, s32, s32, float, float);

void func_01B01F20(void) {
    float mat0[16];
    float mat40[16];
    float vec80[4];
    float ang90[4];
    Ovl09493Work *work = D_01B08E28;
    u8 *tbl;
    s32 idx;
    P8PObj *obj;
    Ovl09493Fade *fade;
    Ovl09493Sub1130 *sub1130;
    Ovl09493Item *item;
    s32 i;
    u8 *p;

    if (work->unk572C != 0) {
        idx = 0;
        tbl = D_01B00778;
    } else {
        idx = 9;
        tbl = D_01B00790;
    }

    obj = &work->objs[idx];
    particle_mgr_start(D_01B08D60, obj, idx, 0, 0, 0, 0.3f);
    obj->rot.v.y = work->unkFB4;
    MMI_COPY_VEC_A3(obj->trans.f, work->vecFC0);
    obj->trans.f[1] -= 0.5f;

    effect_sound_seq_init(work->unk56D0, D_01B0F3A0, tbl);
    obj->attachment = work->unk56D0;

    fade = &work->fade;
    fade->a0 = 0x80;
    fade->b0 = 0x80;
    fade->g0 = 0x80;
    fade->r0 = 0x80;
    fade->r1 = 0x80;
    fade->g1 = 0x80;
    fade->b1 = 0x80;
    fade->a1 = 0;
    fade->dur = 0;
    fade->unk98 = 0x48;
    fade->unk99 = 0;
    effect_color_flash_start(fade, 20);

    sub1130 = &work->sub1130;
    effect_screen_shake_start(sub1130, 50);
    sub1130->unk08 = 0.2f;
    sub1130->unk10 = 3.0f;
    sub1130->unk14 = 1.5f;
    sub1130->unk04 = 0;
    sub1130->unk0C = 0;
    sub1130->unk18 = 0;
    sub1130->unk2C |= 3;

    vec80[3] = 1.0f;
    *(s32 *)&vec80[0] = 0;
    *(s32 *)&vec80[1] = 0;
    sceVu0UnitMatrix(mat0);

    item = work->items;
    for (i = 0; i < D_01B00880.count; i++, item++) {
        /* DEBT(REG): Keep duration in a1 for the frame counters. */
        register s32 dur __asm__("$5");
        effect_target_get_root_mtx(i, item->mat40);
        MMI_COPY_VEC_A3(item->vA0, item->v70);
        effect_target_set_org_mtx(i, item->mat40);
        dur = func_002EFD78() % 6 + 45;
        item->unkD0 = dur;
        item->unkD4 = dur;
        item->unkDC = effect_target_can_move(i, dur);
        if (item->unkDC == 1) {
            float a, b;
            vec3_dir_to_pitch_yaw(ang90, item->vA0, work->vecFC0);
            vec80[2] = 1.2f;
            sceVu0RotMatrixX(mat40, mat0, ang90[0]);
            sceVu0RotMatrixY(mat40, mat40, ang90[1]);
            sceVu0ApplyMatrix(item->vB0, mat40, vec80);
            {
                u32 raw;
                float *pC0 = item->vC0;
                float neg_d = -(float)item->unkD0;
                /* DEBT(REG): Transfer MFC1 bits through v1 to QMTC2. */
                __asm__ volatile("mfc1     %0, %1\n"
                                 "lqc2     $vf1, 0(%2)\n"
                                 "qmtc2.ni %0, $vf2\n"
                                 "vdiv     Q, $vf0w, $vf2x\n"
                                 "vwaitq\n"
                                 "vmulq.xyz $vf1, $vf1, Q\n"
                                 "sqc2     $vf1, 0(%3)"
                                 : "=&r"(raw)
                                 : "f"(neg_d), "r"(item->vB0), "r"(pC0)
                                 : "memory");
            }
            sceVu0CopyMatrix(item->mat00, item->mat40);
            item->v80[0] = 0;
            item->v80[1] = 0;
            item->v80[2] = 0;
            if ((func_002EFD78() & 1) == 0) {
                item->v90[0] = 6.2831854820251465f;
            } else {
                item->v90[0] = -6.2831854820251465f;
            }
            item->v90[1] = op_random(0.3141592741012573f);
            item->v90[2] = op_random(1.5707963705062866f);
            a = effect_target_get_width(i);
            b = effect_target_get_height(i);
            if (a <= 13.0f && b <= 26.0f) {
                item->unkD8 = 1;
            } else {
                item->unkD8 = 0;
            }
        } else {
            item->unkD0 = 4;
        }
    }

    p = effect_task_alloc(D_01B01C90);
    p[0x18] = 1;
    effect_task_enqueue(p);
    effect_screen_fade_gray_start(&work->unk1210, 30, 50, 0.5f, 1.0f);
    work->unk1210 = 0.6f;
    op_et_weapon_afterimage_fade(work->unk5728);
    work->unk5728 = -1;
}
