/* Effect 09339 (Contamination, Venom): the whole attack of the enemy in the first enemy slot (character 20), as one
 * task that steps through its states. The enemy moves to the target and turns to it, plays motions 0xB0 to 0xB5,
 * shows one particle part at its attach point 13 and one at the target, plays two sounds, applies the damage and then
 * moves a second time. */
#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x18];
    u32 state;
    float t1;
    float t2;
    u32 pad24;
    int frame;
} Ovl09339State;

typedef struct {
    void *w00;
    Ovl09339State *st;
} Ovl09339Ctx;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2c;
} Obj8A0;

extern void *g_effect_oef2;
extern int g_caster_id;
extern u8 g_target_ids;
extern u8 g_root_pos[];
extern u8 g_root_rot[];
extern u8 g_root_mat[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern u8 g_unused_rot[];
extern Obj8A0 g_scene_vecs[3];
extern u8 g_caster_part_mat[];
extern u8 *g_caster_part_mat_pos;
extern u8 g_target_part_mat[];
extern u8 g_caster_optpos[];
extern u8 g_caster_optpos_vec[];
extern u8 g_target_pos[];
extern u8 g_caster_part[];
extern u8 g_target_part[];
extern struct Chr *g_caster_chr;
extern u8 g_scene_ses[];
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;

struct Chr;
extern struct Chr *MsGetChrHandle(int arg);
extern void MsSetMove(int, int, int, int, int, int, float, float, float, float, float);
extern int MsSetChrDirTarget(int, int, int, int, int, int);
extern void MsEffectEndMotion(int, int);

extern void EgoChrPos_init(void *);
extern void EgoOptpos_init(void *);
extern void EgoIVec_init(void *);
extern void EgoVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoSe_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoOptpos_free(void *);
extern void EgoListItm_unlink(void *);

typedef union {
    void *p;
    u32 u;
} Slot1498;

void contamination_scene_task(Ovl09339Ctx *a0)
{
    Ovl09339State *st = a0->st;
    union {
        Slot1498 buf0[6];
        struct {
            Slot1498 pad[4];
            void *buf1[6];
        } s;
    } u;
    void *arg30;
    void *arg34;
#define buf0 (u.buf0)
#define buf1 (u.s.buf1)

    st->t1 += 1.0f / 30.0f;
    st->t2 += 1.0f / 30.0f;
    st->frame++;

    switch (st->state) {
    case 0:
        buf0[0].p = g_target_pos;
        buf0[1].p = g_scene_root;
        EgoChrPos_init(buf0);
        g_target_pos[0x30] = g_target_ids;
        g_target_pos[0x31] |= 1;
        g_caster_chr = MsGetChrHandle(20);
        buf0[0].p = g_caster_optpos;
        buf0[1].p = g_scene_root;
        buf0[2].p = g_caster_chr;
        buf0[3].u = 13;
        EgoOptpos_init(buf0);
        st->state = 10;
        /* fallthrough */

    case 10:
        MsEffectSetMotion(20, 0xB0);
        MsSetMove(20, 11, g_target_ids, 30, 64, 16, 0.0f, 70.0f, 1.0f, 0.0f, 0.0f);
        MsSetChrDirTarget(20, 2, 0, g_target_ids, 5, 15);
        st->state = 20;
        /* fallthrough */

    case 20:
        if (MsEffectCheckMotion(20) == 0) {
            break;
        }
        MsEffectSetMotion(20, 0xB1);
        st->t2 = 0.0f;
        st->state = 30;
        /* fallthrough */

    case 30:
        if (st->t2 < 1.0f) {
            break;
        }
        buf0[0].p = g_unused_rot;
        buf0[1].p = g_scene_root;
        EgoIVec_init(buf0);
        buf0[0].p = &g_scene_vecs[0];
        buf0[1].p = g_scene_root;
        EgoVec_init(buf0);
        g_scene_vecs[0].f20 = 1.1f;
        g_scene_vecs[0].f24 = 1.3f;
        g_scene_vecs[0].f28 = 1.1f;
        g_scene_vecs[0].f2c = 0.17f;
        {
            void **p = buf1;
            buf1[0] = g_caster_part_mat;
            p[1] = g_scene_root;
            p[2] = g_root_mat;
            p[3] = g_caster_optpos;
            p[4] = g_root_rot;
            p[5] = &g_scene_vecs[0];
            EgoStdMat_init(p);
        }
        g_caster_part_mat[0x14C] = 1;
        buf0[0].p = g_caster_part;
        buf0[1].p = g_effect_root;
        buf0[2].p = g_caster_part_mat;
        buf0[3].p = g_particle_cfg;
        buf0[4].p = g_particle_heap_mgr;
        buf0[5].u = 1;
        EgoNdPart_init(buf0);
        buf0[0].p = g_scene_ses;
        buf0[1].p = g_scene_root;
        buf0[2].p = g_caster_part_mat;
        buf0[3].p = g_root_pos;
        buf0[4].p = g_effect_oef2;
        buf0[5].u = 0;
        EgoSe_init(buf0);
        buf0[0].p = g_scene_ses;
        buf0[1].u = 0;
        EgoSe_start_thunk(buf0);
        buf0[0].p = g_scene_ses + 0x38;
        buf0[1].p = g_scene_root;
        buf0[2].p = g_caster_part_mat;
        buf0[3].p = g_root_pos;
        buf0[4].p = g_effect_oef2;
        buf0[5].u = 1;
        EgoSe_init(buf0);
        buf0[0].p = g_scene_ses + 0x38;
        buf0[1].u = 0;
        EgoSe_start_thunk(buf0);
        st->t2 = 0.0f;
        st->state = 40;
        /* fallthrough */

    case 40:
        if (MsEffectCheckMotion(20) == 0) {
            break;
        }
        MsEffectSetMotion(20, 0xB2);
        buf0[0].p = &g_scene_vecs[2];
        buf0[1].p = g_scene_root;
        EgoVec_init(buf0);
        sceVu0CopyVector(&g_scene_vecs[2].f20, g_caster_optpos_vec);
        g_caster_part_mat_pos = (u8 *)&g_scene_vecs[2];
        arg30 = g_caster_optpos_vec - 0x20;
        EgoOptpos_free(&arg30);
        st->state = 50;
        /* fallthrough */

    case 41:
    case 50:
        if (st->t2 < 0.4f) {
            break;
        }
        buf0[0].p = &g_scene_vecs[1];
        buf0[1].p = g_scene_root;
        EgoVec_init(buf0);
        g_scene_vecs[1].f20 = 1.0f;
        g_scene_vecs[1].f24 = 1.0f;
        g_scene_vecs[1].f28 = 1.0f;
        g_scene_vecs[1].f2c = 0.16f;
        buf0[0].p = g_target_part_mat;
        buf0[1].p = g_scene_root;
        buf0[2].p = g_root_mat;
        buf0[3].p = g_target_pos;
        buf0[4].p = g_root_rot;
        buf0[5].p = &g_scene_vecs[1];
        EgoStdMat_init(buf0);
        g_target_part_mat[0x14C] = 1;
        buf0[0].p = g_target_part;
        buf0[1].p = g_effect_root;
        buf0[2].p = g_target_part_mat;
        buf0[3].p = g_particle_cfg;
        buf0[4].p = g_particle_heap_mgr;
        buf0[5].u = 0;
        EgoNdPart_init(buf0);
        MsSetDamage(g_caster_id, -5, 0);
        st->t2 = 0.0f;
        st->state++;
        /* fallthrough */

    case 51:
        if (st->t2 < 1.0f) {
            break;
        }
        MsEffectSetMotion(20, 0xB3);
        st->state = 60;
        /* fallthrough */

    case 60:
        if (MsEffectCheckMotion(20) == 0) {
            break;
        }
        MsEffectSetMotion(20, 0xB4);
        MsSetMove(20, 1, g_target_ids, 28, 64, 16, 0.0f, 0.0f, 0.7f, 0.0f, 0.0f);
        st->state++;
        /* fallthrough */

    case 61:
        if (MsEffectCheckMotion(20) == 0) {
            break;
        }
        MsEffectSetMotion(20, 0xB5);
        st->state++;
        /* fallthrough */

    case 62:
        if (MsEffectCheckMotion(20) == 0) {
            break;
        }
        st->state = 10000;
        /* fallthrough */

    case 10000:
        MsEffectEndMotion(20, 0);
        arg34 = a0->w00;
        EgoListItm_unlink(&arg34);
        break;
    }
}
