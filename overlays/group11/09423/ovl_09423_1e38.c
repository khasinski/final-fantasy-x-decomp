#include "externs.h"
typedef unsigned char u8;
typedef struct {
    u8 pad00[24];
    unsigned int state;
    u8 pad1c[16];
    int frame;
} Ovl9423Ctx;

typedef struct { void *a, *b, *c, *d; u8 e; u8 pad[3]; } Msg2758;
typedef struct { void *a, *b; } Msg2_09423;
typedef struct { void *a, *b, *c; } Msg3_09423;
typedef struct { void *a, *b, *c, *d, *e, *f; } Msg6_09423;
typedef struct { void *a, *b; float c; } Msg6bd8;
typedef struct { void *a, *b; float c, d; } Msg6cb8;

extern void EgoTgts_init(void *);
extern void EgoChrAng_init(void *);
extern void EgoChrScl_init(void *);
extern void EgoBgVal_init(void *);
extern void EgoVec_init(void *);
extern void EgoChr_get_center_pos_thunk(void *);
extern void EgoStdMat_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoSe_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoChrPos2_init(void *);
extern void EgoMulVec_init(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoChr_set_transparent_thunk(void *);
extern void EgoListItm_unlink(void *);
extern int fn_sys_1ce050(void *, int);
extern int fn_sys_1ce1a8(void *);

extern void *g_effect_id;
extern u8 g_caster_id;
extern u8 g_root_pos[];
extern u8 g_root_rot[];
extern u8 g_root_mat[];
extern u8 g_bg_val[];
extern u8 g_target_group[];
extern u8 g_caster_back_angle[];
extern u8 g_chr_scale[];
extern u8 g_ground_part_scale[];
extern u8 g_ground_part_pos[];
extern u8 g_center_part_vecs[];
extern u8 g_ground_part_mat[];
extern u8 g_center_part_mat[];
extern u8 g_ground_part[];
extern u8 g_center_part[];
extern u8 g_center_se[];
extern u8 g_ground_se[];

static __inline__ void call_2758(void *a, void *b, void *c, void *d, u8 e) { Msg2758 m; m.a=a; m.b=b; m.c=c; m.d=d; m.e=e; EgoTgts_init(&m); }
static __inline__ void call_98f0(void *a, void *b) { Msg2_09423 m; m.a=a; m.b=b; EgoChrAng_init(&m); }
static __inline__ void call_86a0(void *a, void *b) { Msg2_09423 m; m.a=a; m.b=b; EgoChrScl_init(&m); }
static __inline__ void call_6aa8(void *a, void *b) { Msg2_09423 m; m.a=a; m.b=b; EgoBgVal_init(&m); }
static __inline__ void call_7760(void *a, void *b) { Msg2_09423 m; m.a=a; m.b=b; EgoVec_init(&m); }
static __inline__ void call_39f8(void *a, void *b) { Msg2_09423 m; m.a=a; m.b=b; EgoChr_get_center_pos_thunk(&m); }
static __inline__ void call_a858(void *a, void *b, void *c, void *d, void *e, void *f) { Msg6_09423 m; m.a=a; m.b=b; m.c=c; m.d=d; m.e=e; m.f=f; EgoStdMat_init(&m); }
static __inline__ void call_c9b8(void *a, void *b, void *c, void *d, void *e, void *f) { Msg6_09423 m; m.a=a; m.b=b; m.c=c; m.d=d; m.e=e; m.f=f; EgoNdPart_init(&m); }
static __inline__ void call_c148(void *a, void *b, void *c, void *d, void *e, void *f) { Msg6_09423 m; m.a=a; m.b=b; m.c=c; m.d=d; m.e=e; m.f=f; EgoSe_init(&m); }
static __inline__ void call_c110(void *a, void *b) { Msg2_09423 m; m.a=a; m.b=b; EgoSe_start_thunk(&m); }
static __inline__ void call_6bd8(void *a, void *b, float c) { Msg6bd8 m; m.a=a; m.b=b; m.c=c; EgoBgVal_start_fade(&m); }
static __inline__ void call_7c30(void *a, void *b, void *c) { Msg3_09423 m; m.a=a; m.b=b; m.c=c; EgoChrPos2_init(&m); }
static __inline__ void call_8d78(void *a, void *b, void *c) { Msg3_09423 m; m.a=a; m.b=b; m.c=c; EgoMulVec_init(&m); }
static __inline__ void call_6cb8(void *a, void *b, float c, float d) { Msg6cb8 m; m.a=a; m.b=b; m.c=c; m.d=d; EgoBgVal_start_fade_with_threshold(&m); }
static __inline__ void call_3790(void *a, void *b, void *c) { Msg3_09423 m; m.a=a; m.b=b; m.c=c; EgoChr_set_transparent_thunk(&m); }

void banish_scene_task(void **arg) {
    Ovl9423Ctx *ctx = (Ovl9423Ctx *)arg[1];
    void *m_end;

retry:
    switch (ctx->state) {
    case 0: {
        u8 *pb50 = g_target_group;
        u8 *pa48 = g_scene_root;
        u8 *p1090 = g_caster_back_angle;
        u8 *p10d0 = g_chr_scale;
        call_2758(pb50, pa48, g_effect_id, 0, 1);
        call_98f0(p1090, pa48);
        *(int *)(p1090 + 48) = 0x8000;
        *(u8 *)(p1090 + 52) = g_caster_id;
        call_86a0(p10d0, pa48);
        *(u8 *)(p10d0 + 52) = g_caster_id;
        call_6aa8(g_bg_val, g_effect_root);
        ctx->state = 10;
        break;
    }

    case 10: {
        u8 *p11c0 = g_center_part_vecs;
        u8 *pa48 = g_scene_root;
        u8 *pb50 = g_target_group;
        u8 *p1370 = g_center_part_mat;
        u8 *p15c0 = g_center_part;
        u8 *p1090 = g_caster_back_angle;
        u8 *p11f0 = p11c0 + 48;
        call_7760(p11c0, pa48);
        call_39f8(pb50 + 32, p11c0 + 32);
        call_7760(p11f0, pa48);
        *(float *)(p11f0 + 32) = 1.0f;
        *(float *)(p11f0 + 36) = 1.0f;
        *(float *)(p11f0 + 40) = 1.0f;
        *(float *)(p11f0 + 44) = 2.3f;
        call_a858(p1370, pa48, g_root_mat, p11c0, p1090, p11f0);
        *(u8 *)(p1370 + 332) = 1;
        call_c9b8(p15c0, g_effect_root, p1370, g_particle_cfg, g_particle_heap_mgr, 0);
        fn_sys_1ce050(*(void **)(pb50 + 116), 64);
        call_c148(g_center_se, pa48, p1370, g_root_pos, g_effect_oef2, 0);
        call_c110(g_center_se, 0);
        {
            u8 *pa90 = g_bg_val;
            *(float *)(pa90 + 108) = 0.1f;
            *(float *)(pa90 + 104) = 0.1f;
            *(float *)(pa90 + 100) = 0.1f;
            *(float *)(pa90 + 96) = 0.1f;
            *(float *)(pa90 + 56) = 0.1f;
            *(float *)(pa90 + 52) = 0.1f;
            *(float *)(pa90 + 48) = 0.1f;
            call_6bd8(pa90, 0, 0.07f);
        }
        ctx->state += 1;
        break;
    }

    case 11:
        if (fn_sys_1ce1a8(*(void **)(g_target_group + 116)) != 0) {
            ctx->state = 20;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20:
        fn_sys_1ce050(*(void **)(g_target_group + 116), 24);
        ctx->state += 1;
        break;

    case 21: {
        u8 *pb50 = g_target_group;
        if (fn_sys_1ce1a8(*(void **)(pb50 + 116)) == 0) {
            break;
        }
        {
            u8 *p1170 = g_ground_part_pos;
            u8 *pa48 = g_scene_root;
            u8 *p1220 = g_ground_part_mat;
            u8 *p1120 = g_ground_part_scale;
            u8 *p10d0 = g_chr_scale;
            u8 *p14c0 = g_ground_part;
            call_7c30(p1170, pa48, pb50 + 32);
            *(u8 *)(p1170 + 68) = 6;
            *(float *)(p1170 + 52) = -0.1f;
            call_8d78(p1120, pa48, p10d0);
            *(float *)(p1120 + 52) = 1.2f;
            *(float *)(p1120 + 60) = 0.1f;
            call_a858(p1220, pa48, g_root_mat, p1170, g_root_rot, p1120);
            *(u8 *)(p1220 + 332) = 1;
            call_c9b8(p14c0, g_effect_root, p1220, g_particle_cfg, g_particle_heap_mgr, (void *)1);
            fn_sys_1ce050(*(void **)(pb50 + 116), 25);
            call_c148(g_ground_se, pa48, p1220, g_root_pos, g_effect_oef2, (void *)1);
        call_c110(g_ground_se, 0);
        {
            u8 *pa90 = g_bg_val;
            *(float *)(pa90 + 108) = 1.0f;
            *(float *)(pa90 + 104) = 1.0f;
            *(float *)(pa90 + 100) = 1.0f;
            *(float *)(pa90 + 96) = 1.0f;
            *(float *)(pa90 + 56) = 1.0f;
            *(float *)(pa90 + 52) = 1.0f;
            *(float *)(pa90 + 48) = 1.0f;
            call_6cb8(pa90, 0, 0.02f, 1.0f);
        }
        ctx->frame = 0;
        ctx->state += 1;
        break;
        }
    }

    case 22:
        if (ctx->frame < 30) {
            break;
        }
        call_3790(g_target_group + 32, 0, (void *)20);
        ctx->frame = 0;
        ctx->state += 1;
        break;

    case 23:
        if (ctx->frame < 30) {
            break;
        }
        ctx->state = 10000;
        goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10000:
        m_end = arg[0];
        EgoListItm_unlink(&m_end);
        break;
    }
    ctx->frame += 1;
}
