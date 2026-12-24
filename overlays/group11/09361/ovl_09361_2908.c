/* EE Battle-Effect Overlay: group 0x11, file 09361
 * .text: 0x01B02908..0x01B03378 (1 function, 2668B).
 */
#include "p6_overlay.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x18];
    unsigned int state;     /* 0x18 */
    u8 pad1C[0x0C];
    int w28;                /* 0x28 */
    int frame;              /* 0x2C */
    int flags[8];           /* 0x30 */
} Ovl9361Ctx;

typedef struct {
    u8 pad00[0x20];
    u8 obj[0x54];           /* 0x20 */
    int p74;                /* 0x74 */
    u8 pad78[0x28];
} Ovl9361Item;

typedef struct {
    Ovl9361Item items[8];   /* 0x000 */
    u8 pad500[0x20];        /* 0x500 */
    int count;              /* 0x520 */
} Ovl9361B00;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
    float f68;
    float f6C;
} Ovl9361Fade;


typedef struct {
    void *a0;
    void *a1;
} Msg2_09361_2908;

typedef struct {
    void *a0;
    int a1;
} Msg2I;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
} Msg3_09361_2908;

typedef struct {
    void *a0;
    void *a1;
    float a2;
} Msg3F;

typedef struct {
    void *a0;
    void *a1;
    int a2;
    u8 a3;
} Msg4B_09361_2908;

typedef struct {
    void *a0;
    void *a1;
    float a2;
    float a3;
} Msg4F_09361_2908;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
    u8 a4;
} Msg5B;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
    void *a4;
    void *a5;
} Msg6_09361_2908;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
    void *a4;
    int a5;
} Msg6I_09361_2908;

extern void *g_effect_oef2;
extern void *g_effect_id;
extern int g_caster_id;
extern u8 g_root_pos[];
extern u8 g_ego_unit_scale[];
extern u8 g_root_mat[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern Ovl9361B00 g_target_group;
extern EgoIVec g_hit_sweep_rot;
extern EgoIVec g_caster_rot;
extern EgoIVec g_slash_rots[2];
extern EgoIVec g_target_hit_rots[3];
extern u8 g_caster_ego_chr[];
extern EgoVec g_caster_pos_vecs[2];
extern EgoVec g_slash_vecs[2][2];
extern EgoVec g_target_hit_pos_vecs[3];
extern EgoVec g_target_hit_scales[3];
extern EgoStdMat g_scene_mats[4];
extern EgoStdMat g_target_hit_mats[3];
extern u8 g_slash_parts[2][0x100];
extern u8 g_target_hit_parts[3][0x100];
extern Ovl9361Fade g_bg_light;
extern EgoSe g_motion_start_se;
extern EgoSe g_pre_slash_se;
extern EgoSe g_slash_ses[2];
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;

extern float sceVu0InnerProduct(float *, float *);

extern void EgoTgts_init(void *);
extern void EgoChr_check_motion_thunk(void *);
extern void EgoChr_play_motion_thunk(void *);
extern void EgoChr_get_pos_thunk(void *);
extern void EgoChr_get_center_pos_thunk(void *);
extern void EgoChr_get_ground_pos_thunk(void *);
extern void EgoChr_get_yaw16_thunk(void *);
extern void EgoChr_get_yaw16_to_pos_thunk(void *);
extern void EgoChr_init(void *);
extern void EgoChr_restore_thunk(void *);
extern void EgoChr_detach_thunk(void *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoVec_init(void *);
extern void EgoIVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoListItm_unlink(void *);

static __inline__ void call_3820(void *a0, void *a1, void *a2, void *a3, u8 a4) {
    Msg5B m;
    m.a1 = a1;
    m.a0 = a0;
    m.a2 = a2;
    m.a4 = a4;
    m.a3 = a3;
    EgoTgts_init(&m);
}

static __inline__ void call_4dd0(void *a0, void *a1, int a2, u8 a3) {
    Msg4B_09361_2908 m;
    m.a1 = a1;
    m.a2 = a2;
    m.a0 = a0;
    m.a3 = a3;
    EgoChr_init(&m);
}

static __inline__ void call_7b70(void *a0, void *a1) {
    Msg2_09361_2908 m;
    m.a1 = a1;
    m.a0 = a0;
    EgoBgVal_init(&m);
}

static __inline__ void call_8828(void *a0, void *a1) {
    Msg2_09361_2908 m;
    m.a1 = a1;
    m.a0 = a0;
    EgoVec_init(&m);
}

static __inline__ void call_8828_01(void *a0, void *a1) {
    Msg2_09361_2908 m;
    m.a0 = a0;
    m.a1 = a1;
    EgoVec_init(&m);
}

static __inline__ void call_4c48_0(void *a0, void *a1) {
    Msg2_09361_2908 m;
    void *t1 = a1;
    do {} while (0);
    m.a0 = a0;
    m.a1 = t1;
    EgoChr_get_ground_pos_thunk(&m);
}

static __inline__ void call_4c48(void *a0, void *a1) {
    Msg2_09361_2908 m;
    m.a0 = a0;
    m.a1 = a1;
    EgoChr_get_ground_pos_thunk(&m);
}

static __inline__ void call_8cf8(void *a0, void *a1) {
    Msg2_09361_2908 m;
    m.a0 = a0;
    m.a1 = a1;
    EgoIVec_init(&m);
}

static __inline__ void call_4d60(void *a0, void *a1) {
    Msg2_09361_2908 m;
    void *t1 = a1;
    do {} while (0);
    m.a0 = a0;
    m.a1 = t1;
    EgoChr_get_yaw16_thunk(&m);
}

static __inline__ void call_99b0(EgoStdMat *a0, EgoNode *a1, EgoStdMat *a2, EgoVec *a3, EgoIVec *a4, EgoVec *a5) {
    struct { EgoStdMat *a0; EgoNode *a1; EgoStdMat *a2; EgoVec *a3; EgoIVec *a4; EgoVec *a5; } m;
    m.a0 = a0; m.a1 = a1; m.a2 = a2; m.a3 = a3; m.a4 = a4; m.a5 = a5;
    EgoStdMat_init(&m);
}

static __inline__ void call_7ca0(void *a0, void *a1, float a2) {
    Msg3F m;
    m.a0 = a0;
    m.a2 = a2;
    m.a1 = a1;
    EgoBgVal_start_fade(&m);
}

static __inline__ void call_4970(void *a0, int a1) {
    Msg2I m;
    m.a1 = a1;
    m.a0 = a0;
    EgoChr_play_motion_thunk(&m);
}

static __inline__ void call_4a18(void *a0, void *a1) {
    Msg2_09361_2908 m;
    void *t1 = a1;
    do {} while (0);
    m.a0 = a0;
    m.a1 = t1;
    EgoChr_get_pos_thunk(&m);
}

static __inline__ void call_b2a0(EgoSe *a0, EgoNode *a1, EgoStdMat *a2, EgoVec *a3, void *a4, int a5) {
    struct { EgoSe *a0; EgoNode *a1; EgoStdMat *a2; EgoVec *a3; void *a4; int a5; } m;
    m.a0 = a0; m.a1 = a1; m.a2 = a2; m.a3 = a3; m.a4 = a4; m.a5 = a5;
    EgoSe_init(&m);
}

static __inline__ void call_b268(void *a0, int a1) {
    Msg2I m;
    m.a0 = a0;
    m.a1 = a1;
    EgoSe_start_thunk(&m);
}

static __inline__ void call_bb10(void *a0, void *a1, void *a2, void *a3, void *a4, int a5) {
    Msg6I_09361_2908 m;
    m.a0 = a0;
    m.a1 = a1;
    m.a2 = a2;
    m.a3 = a3;
    m.a4 = a4;
    m.a5 = a5;
    EgoNdPart_init(&m);
}

static __inline__ void call_4d98(void *a0, void *a1, void *a2) {
    Msg3_09361_2908 m;
    m.a2 = a2;
    m.a0 = a0;
    m.a1 = a1;
    EgoChr_get_yaw16_to_pos_thunk(&m);
}

static __inline__ void call_4ac0(void *a0, void *a1) {
    Msg2_09361_2908 m;
    m.a1 = a1;
    m.a0 = a0;
    EgoChr_get_center_pos_thunk(&m);
}

static __inline__ void call_7d80(void *a0, void *a1, float a2, float a3) {
    Msg4F_09361_2908 m;
    m.a0 = a0;
    m.a2 = a2;
    m.a3 = a3;
    m.a1 = a1;
    EgoBgVal_start_fade_with_threshold(&m);
}

static __inline__ int call_4890(void *a0) {
    Msg2I m;
    m.a0 = a0;
    EgoChr_check_motion_thunk(&m);
    return m.a1;
}

static __inline__ void call_4f78(void *a0) {
    void *m = a0;
    EgoChr_detach_thunk(&m);
}

static __inline__ void call_4e70(void *a0) {
    void *m = a0;
    EgoChr_restore_thunk(&m);
}

static __inline__ void call_cb68(void *a0) {
    void *m = a0;
    EgoListItm_unlink(&m);
}

void cross_cleave_scene_task(void **arg)
{
    Ovl9361Ctx *ctx = (Ovl9361Ctx *)arg[1];
    Ovl9361B00 *b00 = &g_target_group;
    EgoIVec *f00 = g_target_hit_rots;
    EgoVec *p1150 = g_target_hit_pos_vecs;
    EgoVec *p11e0 = g_target_hit_scales;
    EgoStdMat *o17b0 = g_target_hit_mats;
    u8 (*p1da0)[0x100] = g_target_hit_parts;
    float *mA0 = (float *)&g_scene_mats[0].mA0[0];
    float v0[4];
    float v1[4];
    int i;

top:
    switch (ctx->state) {
    case 0: {
        float one = 1.0f;
        call_3820(&g_target_group, g_scene_root, g_effect_id, 0, 1);
        call_4dd0(g_caster_ego_chr, g_scene_root, g_caster_id, 0);
        call_7b70(&g_bg_light, g_effect_root);
        call_8828(&g_caster_pos_vecs[1], g_scene_root);
        call_4c48_0(g_caster_ego_chr, &g_caster_pos_vecs[1].v);
        g_caster_pos_vecs[1].v.y -= 0.2f;
        g_caster_pos_vecs[1].v.w = one;
        call_8cf8(&g_caster_rot, g_scene_root);
        call_4d60(g_caster_ego_chr, &g_caster_rot.v);
        call_99b0(&g_scene_mats[1], (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat, &g_caster_pos_vecs[1], &g_caster_rot, (EgoVec *)g_ego_unit_scale);
        g_bg_light.f60 = g_bg_light.f34 = g_bg_light.f38 = g_bg_light.f64 = g_bg_light.f68 = 0.5f;
        g_bg_light.f30 = 0.5f;
        g_bg_light.f3C = g_bg_light.f6C = one;
        call_7ca0(&g_bg_light, 0, 0.03f);
        ctx->state = 10;
        break;
    }

    case 10: {
        EgoSe *se10;
        call_4970(g_caster_ego_chr, 0xB2);
        se10 = &g_motion_start_se;
        call_8828_01(&g_caster_pos_vecs[0], g_scene_root);
        call_4a18(g_caster_ego_chr, &g_caster_pos_vecs[0].v);
        g_caster_pos_vecs[0].v.w = 1.0f;
        call_b2a0(se10, (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat, &g_caster_pos_vecs[0], g_effect_oef2, 0);
        call_b268(se10, 0);
        ctx->frame = 0;
        ctx->state++;
        break;
    }

    case 11:
        if (ctx->frame < 190) {
            break;
        }
        call_b2a0(&g_pre_slash_se, (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat, (EgoVec *)g_root_pos, g_effect_oef2, 1);
        call_b268(&g_pre_slash_se, 0);
        ctx->state++;
        break;

    case 12:
        if (ctx->frame < 200) {
            break;
        }
        {
            u8 (*p1ba0)[0x100] = g_slash_parts;
            EgoStdMat *o1510 = &g_scene_mats[2];
            EgoVec (*p1090)[2] = g_slash_vecs;
            EgoIVec *r = g_slash_rots;
            for (i = 0; i < 2; i++) {
                EgoSe *se;
                call_8828(&p1090[0][i], g_scene_root);
                p1090[0][i].v.x = 50.0f - (float)i * 100.0f;
                p1090[0][i].v.y = -5.0f;
                p1090[0][i].v.z = -50.0f;
                p1090[0][i].v.w = 1.0f;
                call_8828(&p1090[1][i], g_scene_root);
                p1090[1][i].v.x = 1.0f;
                p1090[1][i].v.y = 1.0f;
                p1090[1][i].v.z = -1.0f;
                p1090[1][i].v.w = 0.15f;
                call_8cf8(&r[i], g_scene_root);
                r[i].v.x = 0;
                r[i].v.y = 0x4000;
                r[i].v.z = 0;
                call_99b0(&o1510[i], (EgoNode *)g_scene_root, &g_scene_mats[1], &p1090[0][i], &r[i], &p1090[1][i]);
                o1510[i].order = 1;
                call_bb10(p1ba0[i], g_effect_root, &o1510[i], g_particle_cfg, g_particle_heap_mgr, 1);
                se = &g_slash_ses[i];
                call_b2a0(se, (EgoNode *)g_scene_root, &o1510[i], (EgoVec *)g_root_pos, g_effect_oef2, 2);
                call_b268(se, 0);
            }
            r[0].v.y += 0x2000;
            r[1].v.y -= 0x2000;
            for (i = 0; i < b00->count; i++) {
                ctx->flags[i] = 1;
            }
        }
        call_8cf8(&g_hit_sweep_rot, g_scene_root);
        g_hit_sweep_rot.v.x = 0;
        g_hit_sweep_rot.v.y = 0;
        g_hit_sweep_rot.v.z = 0;
        call_99b0(&g_scene_mats[0], (EgoNode *)g_scene_root, &g_scene_mats[1], (EgoVec *)g_root_pos, &g_hit_sweep_rot, (EgoVec *)g_ego_unit_scale);
        g_scene_mats[0].order = 1;
        ctx->frame = 0;
        ctx->state++;
        break;

    case 13:
        if (ctx->frame < 10) {
            break;
        }
        ctx->w28 = 0;
        ctx->state++;
        ctx->frame = 0;
        break;

    case 14: {
        int any_alive = 0;
        {
            Ovl9361B00 *b14 = b00;
            register int cnt14 __asm__("$3") = b14->count; /* DEBT(REG): pin to match ee-gcc register allocation */
            i = 0;
            if (cnt14 > 0) {
                do {
                    call_4c48(b00->items[i].obj, v0);
                    sceVu0SubVector(v0, v0, (float *)&g_caster_pos_vecs[1].v);
                    sceVu0Normalize(v0, v0);
                    sceVu0Normalize(v1, mA0);
                    if (ctx->flags[i] != 0) {
                        if (sceVu0InnerProduct(v0, v1) <= -0.9f) {
                            call_8cf8(&f00[i], g_scene_root);
                            call_4d98(b00->items[i].obj, &f00[i].v, &g_caster_pos_vecs[1].v);
                            f00[i].v.y -= 0x2000;
                            call_8828(&p1150[i], g_scene_root);
                            call_4ac0(b00->items[i].obj, &p1150[i].v);
                            p1150[i].v.w = 1.0f;
                            call_8828_01(&p11e0[i], g_scene_root);
                            p11e0[i].v.x = 1.0f;
                            p11e0[i].v.y = 1.0f;
                            p11e0[i].v.z = 1.0f;
                            p11e0[i].v.w = 0.1f;
                            call_99b0(&o17b0[i], (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat, &p1150[i], &f00[i], &p11e0[i]);
                            o17b0[i].order = 1;
                            call_bb10(p1da0[i], g_effect_root, &o17b0[i], g_particle_cfg, g_particle_heap_mgr, 0);
                            MsSetDamage(g_caster_id, b00->items[i].p74, 0);
                            ctx->flags[i] = 0;
                        }
                    }
                    any_alive |= ctx->flags[i];
                    i++;
                } while (i < b00->count);
            }
        }
        if (any_alive == 0 || ctx->frame >= 30) {
            g_bg_light.f68 = 1.0f;
            g_bg_light.f64 = 1.0f;
            g_bg_light.f60 = 1.0f;
            g_bg_light.f38 = 1.0f;
            g_bg_light.f34 = 1.0f;
            g_bg_light.f30 = 1.0f;
            call_7d80(&g_bg_light, 0, 0.02f, 1.0f);
            ctx->state++;
        }
        {
            u8 *h = (u8 *)0x01B00000;
            EgoIVec *p;
            __asm__("" : "+r"(h)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p = (EgoIVec *)(h + 0x0E40);
            p->v.y -= 0x1000;
        }
        break;
    }

    case 15:
        if (call_4890(g_caster_ego_chr) != 0) {
            ctx->state = 10000;
            goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        call_4f78(g_caster_ego_chr);
        call_4e70(g_caster_ego_chr);
        call_cb68(arg[0]);
        break;
    }

    ctx->frame++;
}
