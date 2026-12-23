#include "ego_init.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad000[0x2C8];
    u8 u2C8[0x27];
    u8 u2EF;
    u8 pad2F0[0x210];
    u8 pad500[0x20];
    float f520;
    float f524;
    float f528;
    u8 pad52C[0x18];
    u16 u544;
    u16 pad546;
    u16 u548;
    u8 pad54A[0x16];
    s16 s560;
    u8 pad562[0xE];
    EgoNdPart u570;     /* 0x570 */
    EgoVec u670;        /* 0x670 */
    EgoIVec u6A0;       /* 0x6A0 */
    EgoStdMat u6D0;     /* 0x6D0 */
    float f820;         /* 0x820 */
} Work09222;

typedef struct {
    EgoListItm *p00;
    Work09222 *p04;
} Arg8_09222_1f00;

extern struct Oef2Hdr *g_effect_oef2;
extern EgoIVec g_caster_ang;
extern u_long128 g_target_pos_vec;
extern EgoVec g_hit_effect_scale;
extern EgoSe g_hit_se;

extern void EgoOmd_detach_thunk(void *);

static __inline__ void copy_vec(void *dst, u_long128 *src) {
    *(u_long128 *)dst = *src;
}

void seed_cannon_shot_task(Arg8_09222_1f00 *ctx)
{
    u32 pad00[12];
    void *m60;
    EgoListItm *m64;
    Work09222 *w = ctx->p04;
    float *sub = (float *)((u8 *)w + 0x500);

    w->f820 += (1.0f / 30.0f);
    if (w->f820 >= 3.0f) {
        w->s560 = 2;
    }

    switch (w->s560) {
    case 0:
        if (w->u548 == 0) {
            break;
        }
        /* fallthrough */
    case 1:
        ego_vec_init(&w->u670, (EgoNode *)g_scene_root);
        copy_vec(&w->u670.v, &g_target_pos_vec);

        ego_ivec_init(&w->u6A0, (EgoNode *)g_scene_root);
        w->u6A0.v.x = g_caster_ang.v.x;
        w->u6A0.v.y = g_caster_ang.v.y + 0x8000;
        w->u6A0.v.z = g_caster_ang.v.z;

        ego_std_mat_init(&w->u6D0, (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat, &w->u670, &w->u6A0, &g_hit_effect_scale);
        ego_part_init(&w->u570, (EgoNode *)g_effect_root, &w->u6D0, (EgoPartRes *)g_particle_cfg, (struct HeapMgr *)g_particle_heap_mgr, 0);

        sub[8] *= -0.2f;
        sub[10] *= -0.2f;

        ego_se_init(&g_hit_se, (EgoNode *)g_scene_root, (EgoStdMat *)g_target_mat, (EgoVec *)g_root_pos, g_effect_oef2, 1);
        ego_se_start(&g_hit_se, 0);

        MsSetDamage(g_caster_id, -5, 0);
        w->s560 = 2;
        break;
    case 2:
        if (w->u544 != 0) {
            w->u2EF -= 0x10;
            if (w->u2EF == 0) {
                m60 = w->u2C8;
                EgoOmd_detach_thunk(&m60);
                m64 = ctx->p00;
                EgoListItm_unlink(&m64);
            }
        }
        break;
    }
}
