#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    float f1C;
    float f20;
    int w24;
    int w28;
} State2F08;

typedef struct {
    void *p00;
    State2F08 *p04;
} Task2F08;

typedef struct {
    u8 raw[0xA0];
} ElemA0;

typedef struct {
    u8 pad00[0x34];
    float f34;
    u8 pad38[0x0C];
    u8 b44;
    u8 pad45[0x0B];
} Elem50;

typedef struct {
    u8 pad00[0x20];
    u8 sub20[0x0C];
    float f2C;
} Elem30;

typedef struct {
    u8 pad00[0x14C];
    u8 b14C;
    u8 pad14D[0x03];
} Elem150;

typedef struct {
    u8 pad00[0x100];
} Elem100;

typedef struct {
    u8 pad00[0x38];
} Elem38;

typedef struct {
    ElemA0 items[8];
    u8 pad500[0x20];
    int count;
} Table980;

typedef union {
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        u8 b10;
    } a5;
    struct {
        void *p0;
        void *p4;
        float f8;
        float fC;
    } a4f;
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
    } a6;
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        int w14;
    } a6i;
} Arg2F08;

extern void *g_effect_oef2;
extern void *g_effect_id;
extern u8 g_root_pos[];
extern u8 g_root_mat[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern Table980 g_target_group;
extern Elem30 g_target_part_scales[];
extern Elem30 g_target_part_rots[];
extern Elem50 g_target_part_positions[];
extern Elem150 g_target_part_mats[];
extern Elem100 g_target_parts[];
extern Elem38 g_target_ses[];
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;

extern void EgoTgts_init(void *);
extern void EgoChrPos2_init(void *);
extern void EgoIVec_init(void *);
extern void EgoChr_get_yaw16_thunk(void *);
extern void EgoVec_init(void *);
extern void EgoChr_get_clamped_width_thunk(void *);
extern void EgoStdMat_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoSe_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoListItm_unlink(void *);

void aim_scene_task(Task2F08 *a0)
{
    Arg2F08 arg;
    void *p20;
    State2F08 *st = a0->p04;

    st->f1C += 1.0f / 30.0f;
    st->f20 += 1.0f / 30.0f;
    st->w28++;

    switch (st->state) {
    case 0:
        arg.a5.p0 = &g_target_group;
        arg.a5.p4 = g_scene_root;
        arg.a5.p8 = g_effect_id;
        arg.a5.pC = 0;
        arg.a5.b10 = 0;
        EgoTgts_init(&arg);
        st->state = 10;
    case 10:
        st->w28 = 100;
        st->state++;
        st->w24 = 0;
    case 11:
        if (st->w28 >= 16) {
            int idx = st->w24;
            u8 *tbl = (u8 *)&g_target_group;
            Elem50 *e50 = &g_target_part_positions[idx];
            u8 *item = tbl + idx * 0xA0;
            Elem150 *e150 = &g_target_part_mats[idx];
            Elem30 *e30a = &g_target_part_scales[idx];
            Elem30 *e30b = &g_target_part_rots[idx];
            u8 *b100 = (u8 *)g_target_parts;
            u8 *e100 = b100 + (idx << 8);

            arg.a6.p0 = e50;
            arg.a6.p4 = g_scene_root;
            arg.a6.p8 = item + 0x20;
            EgoChrPos2_init(&arg);

            e50->b44 = 3;
            e50->f34 = -5.0f;

            arg.a6.p0 = e30b;
            arg.a6.p4 = g_scene_root;
            EgoIVec_init(&arg);

            arg.a6.p0 = (tbl + st->w24 * 0xA0) + 0x20;
            arg.a6.p4 = e30b->sub20;
            EgoChr_get_yaw16_thunk(&arg);

            arg.a6.p0 = e30a;
            arg.a6.p4 = g_scene_root;
            EgoVec_init(&arg);

            arg.a4f.p0 = (tbl + st->w24 * 0xA0) + 0x20;
            arg.a4f.p4 = e30a->sub20;
            arg.a4f.f8 = 1.0f;
            arg.a4f.fC = 18.0f;
            EgoChr_get_clamped_width_thunk(&arg);

            e30a->f2C *= 0.008f;

            arg.a6.p0 = e150;
            arg.a6.p4 = g_scene_root;
            arg.a6.p8 = g_root_mat;
            arg.a6.pC = e50;
            arg.a6.p10 = e30b;
            arg.a6.p14 = e30a;
            EgoStdMat_init(&arg);

            e150->b14C = 1;

            arg.a6i.p0 = e100;
            arg.a6i.p4 = g_effect_root;
            arg.a6i.p8 = e150;
            arg.a6i.pC = g_particle_cfg;
            arg.a6i.p10 = g_particle_heap_mgr;
            arg.a6i.w14 = 0;
            EgoNdPart_init(&arg);

            arg.a6i.p0 = &g_target_ses[st->w24];
            arg.a6i.p4 = g_scene_root;
            arg.a6i.p8 = e150;
            arg.a6i.pC = g_root_pos;
            arg.a6i.p10 = g_effect_oef2;
            arg.a6i.w14 = 0;
            EgoSe_init(&arg);

            arg.a6i.p0 = &g_target_ses[st->w24];
            arg.a6i.p4 = 0;
            EgoSe_start_thunk(&arg);

            st->w24++;
            if (st->w24 >= g_target_group.count) {
                st->state = 10000;
            }
            st->w28 = 0;
        }
        break;
    case 10000:
        p20 = a0->p00;
        EgoListItm_unlink(&p20);
        break;
    }

    st->w28++;
}
