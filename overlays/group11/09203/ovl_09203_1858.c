#include "ovl_resident.h"
typedef unsigned char u8;

typedef struct {
    int w00;
    void *p04;
} OvlTask_09203_1858;

typedef struct {
    u8 pad00[0x18];
    unsigned int state;
    u8 pad1C[0x0C];
    int w28;
    int w2C;
} Ovl09203State;

typedef struct {
    u8 pad00[0x20];
    float v[4];
} OvlVec30;

typedef struct {
    u8 pad00[0x14C];
    u8 b14C;
    u8 pad14D[3];
} OvlSub150;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
} OvlArgs4;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    OvlVec30 *p0C;
    OvlVec30 *p10;
    void *p14;
} OvlStdMatArgs_09203;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    void *p10;
    void *p14;
} OvlArgs6_09203_1858;

typedef struct {
    void *p00;
    void *p04;
    int w08;
    u8 b0C;
} OvlArgs33D8;

typedef struct {
    void *p00;
    u8 pad04;
    u8 b05;
} OvlArgs7388;

typedef struct {
    void *p00;
    int w04;
    int w08;
} OvlArgs2E60;

extern void *g_effect_oef2;
extern int g_caster_id;
extern u8 g_root_pos[];
extern u8 g_ego_unit_scale[];
extern u8 g_root_rot[];
extern u8 g_root_mat[];
extern u8 g_ego_visit_mark;
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern u8 g_caster_ego_chr[];
extern OvlVec30 g_caster_rot;
extern OvlVec30 g_part_vecs[2];
extern OvlVec30 g_caster_vecs[3];
extern OvlSub150 g_scene_mats[2];
extern OvlSub150 g_caster_move_mat;
extern u8 g_caster_part[];
extern u8 g_caster_se[];
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;

extern void EgoChr_init(void *);
extern void EgoVec_init(void *);
extern void EgoChr_get_ground_pos_thunk(void *);
extern void EgoIVec_init(void *);
extern void EgoChr_get_yaw16_thunk(void *);
extern void EgoStdMat_init(void *);
extern void EgoStdMat_visit_thunk(void *);
struct Chr;
extern float Ch_GetDataScale(struct Chr *chr);
extern void EgoChr_set_org_mtx_thunk(void *);
extern void EgoChr_get_bone_pos_thunk(void *);
extern void EgoNdPart_init(void *);
extern void EgoSe_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoChr_set_transparent_thunk(void *);
extern void op_et_bindeff_off(void *);
extern void EgoChr_set_hide_thunk(void *);
extern void EgoChr_detach_thunk(void *);
extern void EgoChr_restore_thunk(void *);
extern void EgoListItm_unlink(void *);

void ego_effect_scene_task(OvlTask_09203_1858 *task)
{
    union {
        OvlArgs4 a4;
        OvlArgs33D8 a33d8;
        OvlArgs7388 a7388;
        OvlArgs2E60 a2e60;
    } args;
    OvlStdMatArgs_09203 args10;
    void *a30;
    void *a34;
    int a38;
    Ovl09203State *st;
    u8 *caster_ego_chr;
    OvlVec30 *caster_rot;
    OvlSub150 *caster_mat;

    caster_ego_chr = g_caster_ego_chr;
    caster_rot = &g_caster_rot;
    caster_mat = &g_scene_mats[1];
    st = (Ovl09203State *)task->p04;
    switch (st->state) {
    case 0:
        st->state = 10;
        /* fallthrough */
    case 10:
        {
            OvlVec30 *pC70 = &g_caster_vecs[2];
            OvlVec30 *pC10 = &g_caster_vecs[0];
            OvlVec30 *pC40 = &g_caster_vecs[1];

            args.a33d8.p00 = caster_ego_chr;
            args.a33d8.p04 = g_scene_root;
            args.a33d8.w08 = g_caster_id;
            args.a33d8.b0C = 0;
            EgoChr_init(&args);

            args.a4.p00 = pC70;
            args.a4.p04 = g_scene_root;
            EgoVec_init(&args);

            args.a4.p00 = caster_ego_chr;
            args.a4.p04 = pC70->v;
            EgoChr_get_ground_pos_thunk(&args);
            pC70->v[3] = 1.0f;

            args.a4.p00 = caster_rot;
            args.a4.p04 = g_scene_root;
            EgoIVec_init(&args);

            args.a4.p00 = caster_ego_chr;
            args.a4.p04 = caster_rot->v;
            EgoChr_get_yaw16_thunk(&args);

            {
                OvlStdMatArgs_09203 *a10 = &args10;
                args10.p0C = pC70;
                args10.p00 = caster_mat;
                a10->p08 = g_root_mat;
                args10.p10 = caster_rot;
                a10->p14 = g_ego_unit_scale;
                a10->p04 = g_scene_root;
                EgoStdMat_init(a10);
            }

            args.a7388.p00 = caster_mat;
            args.a7388.b05 = g_ego_visit_mark;
            EgoStdMat_visit_thunk(&args);

            {
                OvlSub150 *pF40 = &g_caster_move_mat;
                args.a4.p00 = pC10;
                args.a4.p04 = g_scene_root;
                EgoVec_init(&args);
                pC10->v[0] = 0.0f;
                pC10->v[1] = 0.0f;
                pC10->v[2] = 0.0f;
                pC10->v[3] = 1.0f;

                args.a4.p00 = pC40;
                args.a4.p04 = g_scene_root;
                EgoVec_init(&args);
                pC40->v[0] = 1.0f;
                pC40->v[1] = 1.0f;
                pC40->v[2] = 1.0f;
                pC40->v[3] = Ch_GetDataScale(MsGetChrHandle(g_caster_id)) * 0.001f;

                {
                    OvlArgs6_09203_1858 *a6 = (OvlArgs6_09203_1858 *)&args;
                    a6->p00 = pF40;
                    a6->p04 = g_scene_root;
                    a6->p08 = caster_mat;
                    a6->p0C = pC10;
                    a6->p10 = g_root_rot;
                    a6->p14 = pC40;
                    EgoStdMat_init(a6);
                }

                args.a4.p00 = caster_ego_chr;
                args.a4.p04 = pF40;
                EgoChr_set_org_mtx_thunk(&args);
            }

            MsEffectSetMotion(g_caster_id, 0x98);
            st->w2C = 0;
            {
                unsigned int s = st->state + 1;
                st->state = s;
            }
        }
        break;
    case 11:
        if (st->w2C < 15) {
            break;
        }
        {
            OvlVec30 *pBB0 = &g_part_vecs[0];
            OvlVec30 *pBE0 = &g_part_vecs[1];
            u8 *p1090 = g_caster_part;

            args.a4.p00 = pBB0;
            args.a4.p04 = g_scene_root;
            EgoVec_init(&args);

            args.a4.p00 = caster_ego_chr;
            args.a4.p04 = 0;
            args.a4.p08 = pBB0->v;
            EgoChr_get_bone_pos_thunk(&args);
            pBB0->v[3] = 1.0f;
            pBB0->v[1] -= 0.2f;

            args.a4.p00 = pBE0;
            args.a4.p04 = g_scene_root;
            EgoVec_init(&args);
            pBE0->v[0] = 1.0f;
            pBE0->v[1] = 1.0f;
            pBE0->v[2] = 1.0f;
            pBE0->v[3] = 1.0f;

            {
                OvlArgs6_09203_1858 *a6 = (OvlArgs6_09203_1858 *)&args;
                a6->p00 = &g_scene_mats[0];
                a6->p04 = g_scene_root;
                a6->p08 = g_root_mat;
                a6->p0C = pBB0;
                a6->p10 = g_root_rot;
                a6->p14 = pBE0;
                EgoStdMat_init(a6);
            }

            g_scene_mats[0].b14C = 1;
            {
                OvlArgs6_09203_1858 *a6 = (OvlArgs6_09203_1858 *)&args;
                a6->p00 = p1090;
                a6->p04 = g_effect_root;
                a6->p08 = &g_scene_mats[0];
                a6->p0C = g_particle_cfg;
                a6->p10 = g_particle_heap_mgr;
                a6->p14 = 0;
                EgoNdPart_init(a6);
            }

            {
                OvlArgs6_09203_1858 *a6 = (OvlArgs6_09203_1858 *)&args;
                a6->p00 = g_caster_se;
                a6->p04 = g_scene_root;
                a6->p08 = &g_scene_mats[0];
                a6->p0C = g_root_pos;
                a6->p10 = g_effect_oef2;
                a6->p14 = 0;
                EgoSe_init(a6);
            }

            args.a4.p00 = g_caster_se;
            args.a4.p04 = 0;
            EgoSe_start_thunk(&args);

            st->w2C = 0;
            st->state++;
        }
        break;
    case 12:
        if (st->w2C >= 5) {
            args.a2e60.p00 = caster_ego_chr;
            args.a2e60.w04 = 0;
            args.a2e60.w08 = 8;
            EgoChr_set_transparent_thunk(&args);
            st->state++;
        }
        /* fallthrough */
    case 13:
        g_caster_vecs[0].v[2] += 5.0f;
        if (MsEffectCheckMotion(g_caster_id)) {
            st->state = 10000;
        }
        break;
    case 10000:
        op_et_bindeff_off(*(void **)(caster_ego_chr + 0x58));
        *(int *)(caster_ego_chr + 0x70) = 2;
        args.a2e60.p00 = caster_ego_chr;
        args.a2e60.w04 = 1;
        EgoChr_set_hide_thunk(&args);
        a30 = caster_ego_chr;
        EgoChr_detach_thunk(&a30);
        a34 = caster_ego_chr;
        EgoChr_restore_thunk(&a34);
        a38 = task->w00;
        EgoListItm_unlink(&a38);
        break;
    }
    st->w2C++;
    st->w28++;
}
