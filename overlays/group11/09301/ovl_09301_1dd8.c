/* Battle-effect overlay 09301: 0x01B01DD8..0x01B02234 */
#include "common.h"

extern void *g_effect_oef2;
extern u32 g_effect_id;
extern u32 g_caster_id;
extern u8 g_root_pos[];
extern u8 g_root_rot[];
extern u8 g_root_mat[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern u8 g_target_group[];
extern u8 g_caster_ego_chr[];
extern u8 g_start_part_vecs[];
extern u8 g_vanish_part_vecs[];
extern u8 g_start_part_mat[];
extern u8 g_vanish_part_mat[];
extern u8 g_start_part[];
extern u8 g_vanish_part[];
extern u8 g_start_se[];
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;

int MsEffectSetMotion(u32 a0, int a1);
struct Chr;
s32 Ch_EffectGetEffectLevel(struct Chr *chr);
void Ch_EffectSetEffectLevel(struct Chr *a0, s32 a1);

void EgoTgts_init(void *arg);
void EgoChr_set_transparent_thunk(void *arg);
void EgoChr_get_center_pos_thunk(void *arg);
void EgoChr_init(void *arg);
void EgoChr_restore_thunk(void *arg);
void EgoChr_detach_thunk(void *arg);
void EgoVec_init(void *arg);
void EgoStdMat_init(void *arg);
void EgoSe_start_thunk(void *arg);
void EgoSe_init(void *arg);
void EgoNdPart_init(void *arg);
void EgoListItm_unlink(void *arg);

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1C[0x10];
    s32 timer;
} Ovl09301State;

typedef struct {
    void *unk00;
    Ovl09301State *st;
} Ovl09301Arg;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
    void *a4;
    void *a5;
} CallArgs6;

typedef struct {
    void *a0;
    void *a1;
    u32 a2;
    u32 a3;
    u8 a4;
} CallArgs26C0;

typedef struct {
    void *a0;
    void *a1;
    u32 a2;
    u8 a3;
} CallArgs3C70;

typedef struct {
    void *a0;
    void *a1;
    s32 a2;
} CallArgs36F8;

void ego_death_scene_task(Ovl09301Arg *a0)
{
    union {
        CallArgs6 c6;
        CallArgs26C0 c26c0;
        CallArgs3C70 c3c70;
        CallArgs36F8 c36f8;
    } arg;
    void *p32;
    void *p36;
    void *p40;
    Ovl09301State *st = a0->st;

    switch (st->state) {
    case 0:
        arg.c26c0.a0 = g_target_group;
        arg.c26c0.a1 = g_scene_root;
        arg.c26c0.a2 = g_effect_id;
        arg.c26c0.a3 = 0;
        arg.c26c0.a4 = 1;
        EgoTgts_init(&arg);

        {
            u8 *p = g_caster_ego_chr;
            u32 t = g_caster_id;
            arg.c3c70.a0 = p;
            arg.c3c70.a1 = g_scene_root;
            arg.c3c70.a2 = t;
            arg.c3c70.a3 = 0;
            EgoChr_init(&arg);
        }

        st->state = 10;
        /* fallthrough */
    case 10: {
        u8 *s0;
        u8 *s1;
        u8 *s2;
        u8 *s3;
        u8 *s4;
        u8 *s5;

        s5 = g_caster_ego_chr;
        MsEffectSetMotion(g_caster_id, 74);
        s4 = g_scene_root;
        s0 = g_start_part_vecs;
        s2 = g_start_part_mat;
        s3 = g_start_part;
        s1 = s0 + 0x30;

        arg.c6.a0 = s0;
        arg.c6.a1 = s4;
        EgoVec_init(&arg);

        arg.c6.a0 = s5;
        arg.c6.a1 = s0 + 0x20;
        EgoChr_get_center_pos_thunk(&arg);

        *(float *)(s0 + 0x2C) = 1.0f;

        arg.c6.a0 = s1;
        arg.c6.a1 = s4;
        EgoVec_init(&arg);

        *(float *)(s1 + 0x20) = 1.0f;
        *(float *)(s1 + 0x24) = 1.0f;
        *(float *)(s1 + 0x28) = 1.0f;
        *(float *)(s1 + 0x2C) = 0.26f;

        arg.c6.a0 = s2;
        arg.c6.a1 = s4;
        arg.c6.a2 = g_root_mat;
        arg.c6.a3 = s0;
        arg.c6.a4 = g_root_rot;
        arg.c6.a5 = s1;
        EgoStdMat_init(&arg);

        s2[0x14C] = 1;

        arg.c6.a0 = s3;
        arg.c6.a1 = g_effect_root;
        arg.c6.a2 = s2;
        arg.c6.a3 = g_particle_cfg;
        arg.c6.a4 = g_particle_heap_mgr;
        arg.c6.a5 = 0;
        EgoNdPart_init(&arg);

        Ch_EffectSetEffectLevel(*(struct Chr **)(s5 + 0x58), Ch_EffectGetEffectLevel(*(struct Chr **)(s5 + 0x58)) & ~3);

        arg.c6.a0 = g_start_se;
        arg.c6.a1 = s4;
        arg.c6.a2 = s2;
        arg.c6.a3 = g_root_pos;
        arg.c6.a4 = g_effect_oef2;
        arg.c6.a5 = 0;
        EgoSe_init(&arg);

        arg.c6.a0 = g_start_se;
        arg.c6.a1 = 0;
        EgoSe_start_thunk(&arg);

        st->timer = 0;
        st->state = 30;
        break;
    }
    case 30:
        if (st->timer >= 170) {
            arg.c36f8.a0 = g_caster_ego_chr;
            arg.c36f8.a1 = 0;
            arg.c36f8.a2 = 10;
            EgoChr_set_transparent_thunk(&arg);
            st->timer = 0;
            st->state = 60;
        }
        break;
    case 60:
        if (st->timer >= 0) {
            u8 *s0 = g_vanish_part_vecs;
            u8 *s1 = s0 + 0x30;
            u8 *s2 = g_scene_root;
            u8 *s3 = g_vanish_part_mat;
            u8 *s4 = g_vanish_part;

            arg.c6.a0 = s0;
            arg.c6.a1 = s2;
            EgoVec_init(&arg);

            arg.c6.a0 = g_caster_ego_chr;
            arg.c6.a1 = s0 + 0x20;
            EgoChr_get_center_pos_thunk(&arg);

            *(float *)(s0 + 0x24) += 10.0f;
            *(float *)(s0 + 0x2C) = 1.0f;

            arg.c6.a0 = s1;
            arg.c6.a1 = s2;
            EgoVec_init(&arg);

            *(float *)(s1 + 0x20) = 1.0f;
            *(float *)(s1 + 0x24) = 1.0f;
            *(float *)(s1 + 0x28) = 1.0f;
            *(float *)(s1 + 0x2C) = 1.8f;

            arg.c6.a0 = s3;
            arg.c6.a1 = s2;
            arg.c6.a2 = g_root_mat;
            arg.c6.a3 = s0;
            arg.c6.a4 = g_root_rot;
            arg.c6.a5 = s1;
            EgoStdMat_init(&arg);

            s3[0x14C] = 1;

            arg.c6.a0 = s4;
            arg.c6.a1 = g_effect_root;
            arg.c6.a2 = s3;
            arg.c6.a3 = g_particle_cfg;
            arg.c6.a4 = g_particle_heap_mgr;
            arg.c6.a5 = (void *)1;
            EgoNdPart_init(&arg);

            st->timer = 0;
            st->state++;
        }
        break;
    case 61:
        if (st->timer >= 200) {
            st->state = 10000;
        }
        break;
    case 10000:
        p32 = g_caster_ego_chr;
        EgoChr_detach_thunk(&p32);
        p36 = g_caster_ego_chr;
        EgoChr_restore_thunk(&p36);
        p40 = a0->unk00;
        EgoListItm_unlink(&p40);
        break;
    }

    st->timer++;
}
