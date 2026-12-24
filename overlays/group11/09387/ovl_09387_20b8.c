#include "ego_init.h"

#include "ovl_resident.h"
extern int op_oef2_tex_clut_cue_check(int);
typedef struct {
    u8 pad00[0x18];
    u32 phase;          /* 0x18 */
    u8 pad1C[0x0C];
    int total;          /* 0x28 */
    int timer;          /* 0x2C */
} State20B8;

typedef struct {
    EgoTask *node;      /* 0x00 */
    State20B8 *state;   /* 0x04 */
} Arg20B8;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} ObjA90;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
    u8 a4;
} Call5B;

typedef struct {
    void *a0;
    void *a1;
    float a2;
    float a3;
} Call4F_09387_20b8;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
} Call3P_09387_20b8;

typedef struct {
    void *a0;
    void *a1;
} Call2_09387_20b8;

extern struct Oef2Hdr *g_effect_oef2;
extern void *g_effect_id;
extern int g_caster_id;
extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern ObjA90 g_bg_light;
extern u8 g_target_group[];
extern EgoChr g_caster_ego_chr;
extern EgoVec g_caster_bone_part_vecs_1[2];
extern EgoVec g_caster_bone_part_vecs_2[2];
extern EgoVec g_caster_ground_part_vecs[2];
extern EgoStdMat g_caster_bone_part_mat_1;
extern EgoStdMat g_caster_bone_part_mat_2;
extern EgoStdMat g_caster_ground_part_mat;
extern EgoNdPart g_caster_bone_part_1;
extern EgoNdPart g_caster_bone_part_2;
extern EgoNdPart g_caster_ground_part;
extern EgoSe g_caster_bone_part_se_1;
extern EgoSe g_caster_bone_part_se_2;
extern EgoSe g_caster_ground_part_se;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void EgoTgts_init(void *);
extern void EgoBgVal_init(void *);
extern void EgoChr_play_motion_loop_thunk(void *);
extern void EgoBgVal_start_fade(void *);
extern void func_1B03DB0(void *);
extern void EgoChr_start_lerp_offset_thunk(void *);
extern void func_1B04130(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);

static inline void call_2d08(void *a0, void *a1, void *a2, void *a3, u8 a4) {
    Call5B c; c.a0 = a0; c.a1 = a1; c.a2 = a2; c.a3 = a3; c.a4 = a4; EgoTgts_init(&c);
}
static inline void call_7058(void *a0, void *a1) {
    Call2_09387_20b8 c; c.a0 = a0; c.a1 = a1; EgoBgVal_init(&c);
}
static inline void call_3e90(void *a0, void *a1) {
    Call2_09387_20b8 c; c.a0 = a0; c.a1 = a1; EgoChr_play_motion_loop_thunk(&c);
}
static inline void call_7188(void *a0, void *a1, float a2) {
    Call4F_09387_20b8 c; c.a0 = a0; c.a1 = a1; c.a2 = a2; EgoBgVal_start_fade(&c);
}
static inline void call_3db0(void *a0, void *a1, void *a2) {
    Call3P_09387_20b8 c; c.a0 = a0; c.a1 = a1; c.a2 = a2; func_1B03DB0(&c);
}
static inline void call_3c60(void *a0, void *a1, float a2) {
    Call4F_09387_20b8 c; c.a0 = a0; c.a1 = a1; c.a2 = a2; EgoChr_start_lerp_offset_thunk(&c);
}
static inline void call_4130(void *a0, void *a1) {
    Call2_09387_20b8 c; c.a0 = a0; c.a1 = a1; func_1B04130(&c);
}
static inline void call_7268(void *a0, void *a1, float a2, float a3) {
    Call4F_09387_20b8 c; c.a0 = a0; c.a1 = a1; c.a2 = a2; c.a3 = a3; EgoBgVal_start_fade_with_threshold(&c);
}

void ego_vanish_death_scene_task(Arg20B8 *arg)
{
    State20B8 *s = arg->state;

    switch (s->phase) {
    case 0: {
        void *pb50 = g_target_group;
        EgoNode *pa48 = &g_scene_root;
        EgoChr *p1090;
        call_2d08(pb50, pa48, g_effect_id, 0, 1);
        p1090 = &g_caster_ego_chr;
        ego_chr_init(p1090, pa48, g_caster_id, 0);
        call_7058(&g_bg_light, &g_effect_root);
        call_3e90(p1090, (void *)0x49);
        s->phase = 10;
        break;
    }

    case 10: {
        EgoVec *pa;
        EgoVec *pb;
        EgoNode *pa48;
        EgoStdMat *p1250;
        EgoNdPart *p1640;
        EgoSe *p1940;

        g_bg_light.f6C = 0.5f;
        g_bg_light.f68 = 0.5f;
        g_bg_light.f64 = 0.5f;
        g_bg_light.f60 = 0.5f;
        g_bg_light.f38 = 0.5f;
        g_bg_light.f34 = 0.5f;
        g_bg_light.f30 = 0.5f;
        call_7188(&g_bg_light, 0, 0.02f);

        pa = &g_caster_bone_part_vecs_1[0];
        pb = &g_caster_bone_part_vecs_1[1];
        pa48 = &g_scene_root;
        p1250 = &g_caster_bone_part_mat_1;
        p1640 = &g_caster_bone_part_1;

        ego_vec_init(pa, pa48);
        call_3db0(&g_caster_ego_chr, (void *)1, &pa->v);
        pa->v.w = 1.0f;

        ego_vec_init(pb, pa48);
        pb->v.x = 1.0f;
        pb->v.y = 1.0f;
        pb->v.z = 1.0f;
        pb->v.w = 0.26f;

        ego_std_mat_init(p1250, pa48, &g_root_mat, pa, &g_root_rot, pb);

        p1250->order = 1;
        ego_part_init(p1640, &g_effect_root, p1250, g_particle_cfg, &g_particle_heap_mgr, 1);

        p1940 = &g_caster_bone_part_se_1;
        ego_se_init(p1940, pa48, p1250, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(p1940, 0);

        s->timer = 0;
        s->phase = 30;
        break;
    }

    case 30:
        if (s->timer < 170) {
            break;
        }
        MsEffectSetMotion(g_caster_id, 0x4A);
        op_oef2_tex_clut_cue_multi(g_effect_oef2, 8, 10, 2);
        s->timer = 0;
        s->phase = 60;
        break;

    case 60: {
        EgoVec *pa;
        EgoVec *pb;
        EgoNode *pa48;
        EgoStdMat *p13a0;
        EgoNdPart *p1740;
        EgoSe *p1978;

        if (s->timer < 0) {
            break;
        }
        if (op_oef2_tex_clut_cue_check(2) != 0) {
            break;
        }

        pa = &g_caster_bone_part_vecs_2[0];
        pb = &g_caster_bone_part_vecs_2[1];
        pa48 = &g_scene_root;
        p13a0 = &g_caster_bone_part_mat_2;
        p1740 = &g_caster_bone_part_2;

        ego_vec_init(pa, pa48);
        call_3db0(&g_caster_ego_chr, (void *)1, &pa->v);
        pa->v.w = 1.0f;

        ego_vec_init(pb, pa48);
        pb->v.x = 1.0f;
        pb->v.y = 1.0f;
        pb->v.z = 1.0f;
        pb->v.w = 0.25f;

        ego_std_mat_init(p13a0, pa48, &g_root_mat, pa, &g_root_rot, pb);

        p13a0->order = 1;
        ego_part_init(p1740, &g_effect_root, p13a0, g_particle_cfg, &g_particle_heap_mgr, 0);

        p1978 = &g_caster_bone_part_se_2;
        ego_se_init(p1978, pa48, p13a0, &g_root_pos, g_effect_oef2, 1);
        ego_se_start(p1978, 0);

        s->timer = 0;
        s->phase = 50;
        break;
    }

    case 50: {
        float buf[4];
        if (s->total < 280) {
            break;
        }
        memset(buf, 0, 16);
        buf[1] = 30.0f;
        call_3c60(&g_caster_ego_chr, buf, 0.02f);

        s->phase++;
        s->timer = 0;
        break;
    }

    case 51: {
        EgoVec *pa;
        EgoVec *pb;
        EgoStdMat *p14f0;
        EgoNdPart *p1840;

        if (s->total < 330) {
            break;
        }

        pa = &g_caster_ground_part_vecs[0];
        p14f0 = &g_caster_ground_part_mat;
        p1840 = &g_caster_ground_part;

        ego_vec_init(pa, &g_scene_root);
        call_4130(&g_caster_ego_chr, &pa->v);
        pa->v.w = 1.0f;
        pa->v.y -= 4.0f;

        pb = &g_caster_ground_part_vecs[1];
        ego_vec_init(pb, &g_scene_root);
        pb->v.x = 1.0f;
        pb->v.y = 1.0f;
        pb->v.z = 1.0f;
        pb->v.w = 0.35f;

        ego_std_mat_init(p14f0, &g_scene_root, &g_root_mat, pa, &g_root_rot, pb);

        p14f0->order = 1;
        ego_part_init(p1840, &g_effect_root, p14f0, g_particle_cfg, &g_particle_heap_mgr, 2);

        ego_se_init(&g_caster_ground_part_se, &g_scene_root, p14f0, &g_root_pos, g_effect_oef2, 2);
        ego_se_start(&g_caster_ground_part_se, 0);

        s->phase++;
        s->timer = 0;
        break;
    }

    case 52:
        if (s->timer < 90) {
            break;
        }
        g_bg_light.f6C = 1.0f;
        g_bg_light.f68 = 1.0f;
        g_bg_light.f64 = 1.0f;
        g_bg_light.f60 = 1.0f;
        g_bg_light.f38 = 1.0f;
        g_bg_light.f34 = 1.0f;
        g_bg_light.f30 = 1.0f;
        call_7268(&g_bg_light, 0, 0.01f, 1.0f);

        s->phase++;
        break;

    case 53:
        if (s->timer < 120) {
            break;
        }
        ego_chr_set_transparent(&g_caster_ego_chr, 0.0f, 30);

        s->timer = 0;
        s->phase = 10000;
        break;

    case 10000:
        if (s->timer < 30) {
            break;
        }
        ego_chr_detach(&g_caster_ego_chr);
        ego_chr_restore(&g_caster_ego_chr);
        ego_task_unlink(arg->node);
        break;
    }

    s->total++;
    s->timer++;
}
