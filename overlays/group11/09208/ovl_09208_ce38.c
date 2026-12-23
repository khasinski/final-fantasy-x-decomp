#include "common.h"
#include "ovl_resident.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    float f1C;      /* 0x1C */
    float f20;      /* 0x20 */
    float f24;      /* 0x24 */
    float f28;      /* 0x28 */
    float f2C;      /* 0x2C */
    u8 pad30[4];
    s32 f34;        /* 0x34 */
    s32 f38;        /* 0x38 */
    s32 f3C;        /* 0x3C */
} ObjCE38;

typedef struct {
    void *node;
    ObjCE38 *obj;
} EffectUpdate;

#include "externs.h"

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[4];
    void *p40;
    u8 pad44[0x0C];
} Obj8FE0; /* size 0x50 */

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
} Obj9230;

typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2C[4];
} Obj9560; /* size 0x30 */

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
} Obj8CC0;

typedef struct {
    u8 pad00[0x20];
    float f20[4];
    float f30;
    float f34;
    s32 w38;
} Obj70C0;

typedef struct {
    u8 pad00[0x114];
    int id;
    u8 pad118[0x290 - 0x118];
} Entry7240;

typedef struct {
    Entry7240 entries[9];
    u8 pad[0x1720 - 9 * 0x290];
    int count;
} Table7240;

extern int MsGetChrModelID(int);
extern void ego_task_start_with_arg(void *, void *);
extern void EgoTgts_init_special_center(void *);
extern void EgoCam_set_eye_src(void *);
extern void EgoCam_set_target_src(void *);
extern void EgoCam_set_target_damp(void *);
extern void EgoCam_set_eye_damp(void *);
extern void EgoCam_set_roll(void *);
extern void EgoCam_set_screen_offset(void *);
extern void EgoCam_start_depth_ramp(void *);
extern void EgoCam_init(void *);
extern void func_01B11220(void *);
extern void func_01B11820(void *);
extern void EgdBlur2_init(void *);
extern void func_01B11FF0(void *);
extern void func_01B125C0(void *);
extern void ego_color_scalar_fade_start(void *);
extern void func_01B138D8(void *);
extern void func_01B13CC8(void *);
extern void func_01B13D38(void *);
extern int func_01B17790(void *);
extern void func_01B17C60(void *);
extern void func_01B182F8(void *);
extern void EgoListItm_unlink(void *);

extern s32 D_01B00904;
extern u8 D_01B00A50[];
extern u8 D_01B00D10[];
extern u8 D_01B070C0[];
extern u8 D_01B07100[];
extern Table7240 D_01B07240;
extern u8 D_01B08C00[];
extern u8 D_01B08CC0[];
extern u8 D_01B08EA0[];
extern Obj8FE0 D_01B08FE0[2];
extern u8 D_01B09140[];
extern Obj9230 D_01B09230;
extern Obj9560 D_01B09560[2];
extern u8 D_01B09DA0[];
extern u8 D_01B09EF0[];
extern u8 D_01B0B9D8[];
extern float D_01B1E338;

static __inline__ void p6_13d38(void *a0, void *a1, s32 a2, s8 a3) {
    struct { void *a0; void *a1; s32 a2; s8 a3; } m;
    m.a1 = a1; m.a2 = a2; m.a0 = a0; m.a3 = a3;
    func_01B13D38(&m);
}
static __inline__ void p6_17790(void *a0, void *a1) {
    struct { void *a0; void *a1; } m;
    m.a0 = a0; m.a1 = a1;
    func_01B17790(&m);
}
static __inline__ void p6_17790_a1(void *a0, void *a1) {
    struct { void *a0; void *a1; } m;
    m.a1 = a1; m.a0 = a0;
    func_01B17790(&m);
}
static __inline__ void p6_13bb0(void *a0, void *a1) {
    struct { void *a0; void *a1; } m;
    m.a0 = a0; m.a1 = a1;
    func_01B13BB0(&m);
}
static __inline__ void p6_182f8(void *a0, void *a1) {
    struct { void *a0; void *a1; } m;
    m.a1 = a1; m.a0 = a0;
    func_01B182F8(&m);
}
static __inline__ void p6_13cc8(void *a0, void *a1) {
    struct { void *a0; void *a1; } m;
    m.a0 = a0; m.a1 = a1;
    func_01B13CC8(&m);
}
static __inline__ void p6_18fb0(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) {
    struct { void *a0; void *a1; void *a2; void *a3; void *a4; void *a5; } m;
    m.a3 = a3; m.a1 = a1; m.a4 = a4; m.a5 = a5; m.a0 = a0; m.a2 = a2;
    func_01B18FB0(&m);
}
static __inline__ void p6_18fb0_c100(void *a0, void *a1, void *a3, void *a4, void *a5) {
    struct { void *a0; void *a1; void *a2; void *a3; void *a4; void *a5; } m;
    void **mp;
    register void *t3 __asm__("$4") = a3; /* DEBT(REG): Keep D_01B09140 in $a0 to match sw a0, 140(sp) before lui a0, 0x1b0. */
    register void *t2 __asm__("$3") = (void *)0x01B00000; /* DEBT(REG): Keep high half of D_01B00AB0 in $v1 to split lui v1 (Cycle 29) from +0xAB0 (Cycle 31). */
    __asm__("" : "+r"(t3)); /* DEBT(ORDER): Keep D_01B09140 high/low before D_01B09DA0 in sched2. */
    __asm__("" : "+r"(t2)); /* DEBT(ORDER): Keep lui v1, 0x1b0 split from +0xAB0 so addiu v0, sp, 128 issues before addiu v1, 2736. */
    m.a3 = t3;
    mp = &m.a0;
    m.a0 = a0;
    __asm__("" : "+r"(mp), "+r"(t2), "+m"(m.a3) : "m"(m.a0), "r"(t3)); /* DEBT(ORDER): Order m.a3, mp, m.a0 before t2+0xAB0 and keep $a0 live past m.a0 so lui a0 (D_01B00A50) issues after addiu v1. */
    t2 = (u8 *)t2 + 0xAB0;
    mp[2] = t2;
    m.a4 = a4;
    mp[1] = a1;
    mp[5] = a5;
    func_01B18FB0(mp);
}
static __inline__ void p6_138d8(void *a0, s32 a1) {
    struct { void *a0; s32 a1; } m;
    m.a0 = a0; m.a1 = a1;
    func_01B138D8(&m);
}
static __inline__ void p6_10380(void *a0, void *a1, s32 a2, s32 a3, s8 a4) {
    struct { void *a0; void *a1; s32 a2; s32 a3; s8 a4; } m;
    m.a1 = a1; m.a2 = a2; m.a3 = a3; m.a4 = a4; m.a0 = a0;
    EgoTgts_init_special_center(&m);
}
static __inline__ void p6_17c60(void *a0, void *a1, void *a2) {
    struct { void *a0; void *a1; void *a2; } m;
    m.a1 = a1; m.a2 = a2; m.a0 = a0;
    func_01B17C60(&m);
}
static __inline__ void p6_11110(void *a0, void *a1, float a2) {
    struct { void *a0; void *a1; float a2; } m;
    m.a1 = a1; m.a2 = a2; m.a0 = a0;
    EgoCam_init(&m);
}
static __inline__ void p6_10ce0(void *a0, void *a1) {
    struct { void *a0; void *a1; } m;
    m.a0 = a0; m.a1 = a1;
    EgoCam_set_target_damp(&m);
}
static __inline__ void p6_10c40(void *a0, void *a1) {
    struct { void *a0; void *a1; } m;
    m.a0 = a0; m.a1 = a1;
    EgoCam_set_eye_src(&m);
}
static __inline__ void p6_10c60(void *a0, void *a1) {
    struct { void *a0; void *a1; } m;
    m.a0 = a0; m.a1 = a1;
    EgoCam_set_target_src(&m);
}
static __inline__ void p6_11f68(void *a0, void *a1, void *a2, void *a3) {
    struct { void *a0; void *a1; void *a2; void *a3; } m;
    m.a0 = a0; m.a1 = a1; m.a2 = a2; m.a3 = a3;
    EgdBlur2_init(&m);
}
static __inline__ void p6_12628(void *a0, void *a1, float a2, float a3) {
    struct { void *a0; void *a1; float a2; float a3; } m;
    m.a0 = a0; m.a1 = a1; m.a2 = a2; m.a3 = a3;
    ego_color_scalar_fade_start(&m);
}
static __inline__ void p6_10f30(void *a0, void *a1) {
    struct { void *a0; void *a1; } m;
    m.a1 = a1; m.a0 = a0;
    EgoCam_set_screen_offset(&m);
}
static __inline__ void p6_10f30_a0(void *a0, void *a1) {
    struct { void *a0; void *a1; } m;
    m.a0 = a0; m.a1 = a1;
    EgoCam_set_screen_offset(&m);
}
static __inline__ void p6_10f30_105(void *a0, float *a1, Obj9560 *p9590) {
    struct { void *a0; void *a1; } m;
    __asm__("" : "=m"(m.a0), "+m"(a1[1]), "+m"(a1[2])); /* DEBT(ORDER): Hold m.a0 store until after vec[1..2] stores while letting p7100 high/low hoist to Cycle 28-29. */
    m.a0 = a0; m.a1 = a1;
    p9590->w20 = 0;
    EgoCam_set_screen_offset(&m);
}
static __inline__ void p6_410_seq(void *a0, void *vec) {
    struct { void *a0; union { void *p; float f; s32 w; } a1; s32 a2; s32 a3; } m;
    register void *mp __asm__("$16") = &m; /* DEBT(REG): Keep &m in $s0 across 10f30/11080/10ea0; without pin ee-gcc uses $a0/$v0 and adds 1 insn. */
    register void *t1 __asm__("$5") = vec; /* DEBT(REG): Keep vec in $a1 so lui a1 (p7100) forces sw a1, 4(s0) before p9590->w20 instead of swapping $a1/$v0. */
    ((void **)mp)[1] = t1;
    m.a0 = a0;
    EgoCam_set_screen_offset(mp);
    m.a0 = a0;
    ((float *)mp)[1] = 786.0f;
    m.a2 = 0;
    m.a3 = 0;
    EgoCam_start_depth_ramp(mp);
    m.a0 = a0;
    m.a1.w = 0;
    EgoCam_set_roll(mp);
}
static __inline__ void p6_10ea0(void *a0, s32 a1) {
    struct { void *a0; s32 a1; } m;
    m.a0 = a0; m.a1 = a1;
    EgoCam_set_roll(&m);
}
static __inline__ void p6_11080(void *a0, float a1, s32 a2, s32 a3) {
    struct { void *a0; float a1; s32 a2; s32 a3; } m;
    m.a0 = a0; m.a1 = a1; m.a2 = a2; m.a3 = a3;
    EgoCam_start_depth_ramp(&m);
}
static __inline__ void p6_10cf8_f(void *a0, float a1) {
    struct { void *a0; float a1; } m;
    m.a0 = a0; m.a1 = a1;
    EgoCam_set_eye_damp(&m);
}
static __inline__ void p6_10cf8_p(void *a0, void *a1) {
    struct { void *a0; void *a1; } m;
    m.a0 = a0; m.a1 = a1;
    EgoCam_set_eye_damp(&m);
}
static __inline__ void p6_125c0(void *a0) { void *m = a0; func_01B125C0(&m); }
static __inline__ void p6_11ff0(void *a0) { void *m = a0; func_01B11FF0(&m); }
static __inline__ void p6_11820(void *a0) { void *m = a0; func_01B11820(&m); }
static __inline__ void p6_11220(void *a0) { void *m = a0; func_01B11220(&m); }
static __inline__ void p6_1cfe0(void *a0) { void *m = a0; EgoListItm_unlink(&m); }

void thors_hammer_camera_task(EffectUpdate *update)
{
    float mtx[16];
    float vec[4];
    float vec_pad[8];
    int count;
    Obj9560 *p9560 = &D_01B09560[0];
    Obj9230 *p9230 = &D_01B09230;
    Obj8FE0 *p8fe0 = &D_01B08FE0[0];
    u8 *p8ea0 = D_01B08EA0;
    u8 *p7100 = D_01B07100;
    u8 *p8cc0 = D_01B08CC0;
    Table7240 *p7240 = &D_01B07240;
    u8 *p70c0 = D_01B070C0;
    Obj9560 *p9590 = p9560 + 1;
    u8 *p9140 = (u8 *)p9230 - 0xF0;
    ObjCE38 *obj = update->obj;
    Obj8FE0 *p9030 = p8fe0 + 1;
    u8 *p9da0 = D_01B09DA0;
    u8 *p9ef0 = D_01B09EF0;
    u8 *p8c00 = D_01B08C00;

    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    case 1:
        break;
    case 100: {
        u8 *p;
        int i, j, n;

        p6_13d38(p8ea0, D_01B00D10, D_01B00904, 0);
        ego_task_start_with_arg(D_01B0B9D8, p8ea0);
        p6_17790_a1(p9140, D_01B00D10);
        {
            register u8 *p9160 __asm__("$2") = (u8 *)p9230 - 0xD0; /* DEBT(REG): Keep p9230-0xD0 in $v0 instead of $v1 to match addiu v0, s6, -208. */
            p6_13bb0(p8ea0, p9160);
        }
        *(float *)(p9140 + 0x2C) = 1.0f;
        p6_182f8(p9560, D_01B00D10);
        p6_13cc8(p8ea0, &p9560->w20);
        p6_18fb0_c100(p9da0, D_01B00D10, D_01B09140, p9560, D_01B00A50);
        p6_138d8(p8ea0, 0xB8);
        p6_10380(p7240, D_01B00D10, D_01B00904, 0, 0);

        p = MsGetBattleList(0x10, &count);
        for (i = 0; i < count; p++, i++) {
            s32 id = *p;
            if (id != D_01B00904) {
                n = p7240->count;
                for (j = 0; j < n; j++) {
                    if (id == ((Entry7240 *)((u8 *)p7240 + j * 0x290))->id) {
                        goto next_i; /* goto: search hit: continue outer loop from inner scan */
                    }
                }
                switch (MsGetChrModelID(id)) {
                case 0x106A:
                case 0x10F8:
                case 0x10FA:
                    break;
                default:
                    MsSetChrVisible(*p, 0);
                    break;
                }
            }
        next_i:;
        }
        obj->state++;
    }
    /* fallthrough */
    case 101:
        p6_17790(p9230, D_01B00D10);
        p9230->f20 = -10.0f;
        p9230->f24 = -18.0f;
        p9230->f28 = D_01B1E338;
        p9230->f2C = 1.0f;
        p6_182f8(p9590, D_01B00D10);

        p9590->w20 = 0;
        if (MsGetBattleScene() == 0x024F000A) {
            p9590->w24 = -0x3000;
        } else {
            p9590->w24 = -0x2000;
        }
        p9590->w28 = 0;
        p6_18fb0(p9ef0, D_01B00D10, p9da0, p9230, p9590, D_01B00A50);
        p6_17c60(p9030, D_01B00D10, p9da0);
        p9030->f30 = p9230->f20;
        p9030->f34 = p9230->f24;
        p9030->f38 = p9230->f28;
        p6_17c60(p8fe0, D_01B00D10, p9ef0);

        p8fe0->f30 = 0.0f;
        p8fe0->f34 = 0.0f;
        p8fe0->f38 = -40.0f;
        p6_11110(p7100, D_01B00D10, 600.0f);
        p6_10ce0(p7100, NULL);
        p6_10c40(p7100, p9030);
        p6_10c60(p7100, p8fe0);

        obj->f38 = 0;
        obj->state++;
    /* fallthrough */
    case 102:
        if (obj->f38 >= 16) {
            obj->f1C = p8fe0->f38;
            obj->f24 = 10.0f;
            obj->f20 = 10.0f;
            obj->f38 = 0;
            obj->state++;
        }
        break;
    case 103:
        p9030->f34 -= 1.0f;
        p8fe0->f38 = (obj->f1C - obj->f20) + obj->f24;
        obj->f24 *= 0.9f;
        if (obj->f38 >= 20) {
            obj->f38 = 0;
            obj->state = 104;
        }
        break;
    case 104:
        if (obj->f38 >= 10) {
            obj->f38 = 0;
            obj->state++;
        }
        break;
    case 105:
        p6_11f68(p8cc0, D_01B00D30, D_01B00A20, D_01B00AB0);
        ((Obj8CC0 *)p8cc0)->f28 = 128.0f;
        ((Obj8CC0 *)p8cc0)->f2C = 96.0f;
        ((Obj8CC0 *)p8cc0)->f24 = 128.0f;
        ((Obj8CC0 *)p8cc0)->f20 = 128.0f;
        ((Obj8CC0 *)p8cc0)->f38 = 128.0f;
        ((Obj8CC0 *)p8cc0)->f34 = 128.0f;
        ((Obj8CC0 *)p8cc0)->f30 = 128.0f;
        ((Obj8CC0 *)p8cc0)->f3C = 0.0f;
        ((Obj8CC0 *)p8cc0)->f60 = 1.0f;
        ((Obj8CC0 *)p8cc0)->f64 = 1.0f;
        p6_12628(p8cc0, NULL, 1.0f / 29.0f, 1.0f / 29.0f);

        {
            float z;
            p9230->f20 = 0.0f;
            p9230->f24 = -1.0f;
            p9230->f28 = -10.0f;
            z = p9230->f20;
            p9030->f30 = z;
            p9030->f34 = p9230->f24;
            p9030->f38 = p9230->f28;
            p8fe0->f30 = z;
            p8fe0->f34 = z;
            p8fe0->f38 = p9230->f28;
            obj->f1C = 60.0f;
            obj->f20 = 1.0f;
            vec[0] = z;
            p9590->w24 = -0x1000;
            vec[1] = obj->f1C;
            __asm__("" : "=m"(vec[2]), "+m"(vec[1])); /* DEBT(ORDER): Order vec[1] (obj->f1C) store before vec[2] (0.0f) so sched2 emits sw zero, 40(s8) then vec[1] then vec[2]. */
            vec[2] = z;
            p9590->w28 = 0;
        }
        p6_10f30_105(p7100, vec, p9590);
        obj->state++;
        break;
    case 106:
        vec[0] = 0.0f;
        vec[1] = obj->f1C + (frnd() - 0.99f) * 10.0f * obj->f20;
        vec[2] = 0.0f;
        p6_10f30_a0(p7100, vec);
        obj->f20 *= 0.98f;
        break;
    case 150:
        obj->state = 151;
    /* fallthrough */
    case 151:
        *(s8 *)(p9ef0 + 0x14C) = 1;
        p9030->f30 = 0.0f;
        p9030->f34 = -20.0f;
        p9030->f38 = 0.0f;
        p9230->f20 = 15.0f;
        p9230->f24 = -1.0f;
        p9230->f28 = 0.0f;
        p8fe0->f30 = 0.0f;
        p8fe0->f34 = 0.0f;
        p8fe0->f38 = -50.0f;
        p9590->w20 = 0;
        p9590->w24 = -0x800;
        p9590->w28 = 0;
        obj->f24 = 0.0f;
        vec[0] = 0.0f;
        vec[1] = obj->f24;
        vec[2] = 0.0f;
        p6_10f30(p7100, vec);
        obj->f3C = 0;
        obj->state++;
    /* fallthrough */
    case 152:
        p9590->w20 -= 0x14;
        p9590->w24 += 0x80;
        obj->f3C -= 0x10;
        p8fe0->f38 -= 0.3f;
        p6_10ea0(p7100, obj->f3C);
        vec[0] = 0.0f;
        vec[1] = obj->f24;
        vec[2] = 0.0f;
        p6_10f30(p7100, vec);
        break;
    case 160:
        obj->state = 161;
    /* fallthrough */
    case 161:
        obj->state++;
        break;
    case 162:
        break;
    case 200:
        p9030->f30 = 0.0f;
        p9030->f34 = -25.0f;
        p9030->f38 = 0.0f;
        p9230->f20 = 0.0f;
        p9230->f24 = -4.0f;
        p9230->f28 = 0.0f;
        p8fe0->f30 = 10.0f;
        p8fe0->f34 = -10.0f;
        p9590->w28 = 0;
        p9590->w20 = 0;
        p9590->w24 = 0;
        obj->f3C = 1000;
        {
            register float f4 __asm__("$f4") = 200.0f; /* DEBT(REG): Keep 200.0f in $f4 (and 80.0f in $f5); without pin lreg swaps $f4/$f5. */
            float f5 = 80.0f;
            __asm__("" : "+m"(p9590->w20) : "m"(obj->f3C), "f"(f5), "f"(f4)); /* DEBT(ORDER): Delay p9230->f20 = 0.0f until Cycle 18 after addiu v0, v0, 28928 (Cycle 17) via $f5 latency. */
            obj->f1C = f4;
            obj->f20 = f5;
        }
        vec[0] = 0.0f;
        vec[1] = 100.0f;
        vec[2] = 0.0f;
        p6_10f30(p7100, vec);
        p6_10ea0(p7100, obj->f3C);
        p6_11080(p7100, 786.0f, 0, 0);
        switch (MsGetBattleScene()) {
        case 0x024F000A:
            p8fe0->f38 = 70.0f;
            obj->f28 = 0.15f;
            obj->f2C = 0.4f;
            break;
        case 0x024B0005:
            p8fe0->f38 = 100.0f;
            obj->f28 = 0.15f;
            obj->f2C = 0.5f;
            break;
        default:
            p8fe0->f38 = 100.0f;
            obj->f2C = 0.8f;
            obj->f28 = 0.0f;
            break;
        }
        obj->f38 = 0;
        obj->state++;
        break;
    case 201:
        p9030->f34 -= obj->f28;
        p9030->f38 -= obj->f2C;
        p8fe0->f38 -= obj->f2C;
        break;
    case 202:
        break;
    case 180:
        obj->state = 181;
    /* fallthrough */
    case 181:
        obj->f1C += 1.5f;
        obj->f20 -= 1.0f;
        vec[0] = obj->f1C;
        vec[1] = obj->f20;
        vec[2] = 0.0f;
        obj->f3C -= 0x10;
        p9030->f34 -= obj->f28;
        p9030->f38 -= obj->f2C;
        p9230->f28 -= obj->f2C;
        break;
    case 410:
        *(s8 *)(p9ef0 + 0x14C) = 0;
        p9030->p40 = D_01B00AB0;
        sceVu0CopyVector(&p9030->f30, p70c0 + 0x20);
        p9230->f20 = 0.0f;
        p9230->f24 = -14.0f;
        p9230->f28 = 0.0f;
        {
            register s32 w20 __asm__("$2") = -0x3000; /* DEBT(REG): Keep -0x3000 in $v0 (and 0x1000 in $v1); without pin lreg swaps $v0/$v1. */
            p9590->w20 = w20;
            p9590->w24 = 0x1000;
        }
        p9590->w28 = 0;
        p8fe0->f30 = 0.0f;
        p8fe0->f34 = 0.0f;
        p8fe0->f38 = -40.0f;
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = 0.0f;
        p6_410_seq(p7100, vec);
        obj->state++;
        break;
    case 411:
        obj->f38 = 0;
        obj->state = 412;
    /* fallthrough */
    case 412:
        p8fe0->f38 -= 1.0f;
        if (obj->f38 >= 40) {
            obj->state++;
        }
        break;
    case 413:
        break;
    case 400: {
        int id;
        p9590->w20 = -0x3000;
        p9590->w24 = 0x1000;
        p9590->w28 = 0;
        id = MsGetBattleScene();
        if (id == 0x024B0005 || id == 0x024F000A) {
            p9230->f20 = 0.0f;
            p9230->f24 = -14.0f;
            p9230->f28 = 0.0f;
            p8fe0->f30 = 0.0f;
            p8fe0->f34 = 0.0f;
            p8fe0->f38 = -40.0f;
            p6_11080(p7100, 400.0f, 0, 0);
        } else {
            p9230->f20 = 0.0f;
            p9230->f24 = -14.0f;
            p9230->f28 = 0.0f;
            p8fe0->f30 = 0.0f;
            p8fe0->f34 = 0.0f;
            p8fe0->f38 = -80.0f;
            p6_11080(p7100, 786.0f, 0, 0);
        }
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = 0.0f;
        p6_10f30(p7100, vec);
        p6_10ea0(p7100, 0);
        p6_10c40(p7100, p70c0);
        obj->state++;
        break;
    }
    case 401:
        p6_10cf8_f(p7100, 0.9f);
        obj->state++;
    /* fallthrough */
    case 402:
        ((Obj70C0 *)p70c0)->f34 += 13.0f;
        if (((Obj70C0 *)p70c0)->w38 & 1) {
            p9030->p40 = D_01B00AB0;
            sceVu0CopyVector(&p9030->f30, p70c0 + 0x20);
            p6_10c40(p7100, p9030);
            obj->state++;
        }
        break;
    case 403:
        break;
    case 700:
        p6_10cf8_p(p7100, NULL);
        sceVu0CopyVector(&p9030->f30, p8c00 + 0x20);
        p6_13bb0(p8ea0, vec);
        p9030->f34 = vec[1] - 20.0f;
        sceVu0InversMatrix(mtx, p9ef0 - 0xB0);
        sceVu0ApplyMatrix(&p9230->f20, mtx, &p9030->f30);
        p9030->p40 = p9da0;
        p9030->f30 = 50.0f;
        p9030->f34 = 0.0f;
        p9030->f38 = -400.0f;
        p8fe0->p40 = p9da0;
        p9590->w20 = 0;
        p9590->w24 = 0;
        p9590->w28 = 0;
        switch (MsGetBattleScene()) {
        case 0x02370000:
            p8fe0->f30 = -20.0f; p8fe0->f34 = -100.0f; p8fe0->f38 = 200.0f;
            break;
        case 0x02380000:
            p8fe0->f30 = -200.0f; p8fe0->f34 = -100.0f; p8fe0->f38 = 200.0f;
            break;
        case 0x024F000A:
            p8fe0->f30 = -20.0f; p8fe0->f34 = -50.0f; p8fe0->f38 = 50.0f;
            break;
        default:
            p8fe0->f30 = -20.0f; p8fe0->f34 = -50.0f; p8fe0->f38 = 100.0f;
            break;
        }
        if (MsGetBattleScene() == 0x02380000) {
            p6_10ea0(p7100, 0x800);
        } else {
            p6_10ea0(p7100, 0x200);
        }
        obj->state++;
        break;
    case 701:
        break;
    case 10000:
        p6_125c0(p8cc0);
        p6_11ff0(p8cc0);
        p6_11820(p7100);
        p6_11220(p7100);
        p6_1cfe0(update->node);
        break;
    }
    obj->f38++;
    obj->f34++;
}
