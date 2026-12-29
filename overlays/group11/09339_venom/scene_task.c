/* Effect 09339 (Contamination, Venom): the whole attack of the enemy in the first enemy slot (character 20), as one
 * task that steps through its states. The enemy moves to the target and turns to it, plays motions 0xB0 to 0xB5,
 * shows one particle part at its attach point 13 and one at the target, plays two sounds, applies the damage and then
 * moves a second time. */
#include "common.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/paired_beams.h"

typedef struct {
    EgoTask task;
    u32 state;
    float t1;
    float t2;
    u32 pad24;
    int frame;
} ContaminationScene;

extern struct Oef2Hdr *g_effect_oef2;
extern int g_caster_id;
extern u8 g_target_ids;
extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoIVec g_unused_rot;
extern EgoVec g_scene_vecs[3];
extern EgoStdMat g_caster_part_mat;
extern EgoStdMat g_target_part_mat;
extern EgoVec g_caster_optpos;
extern EgoChrPos g_target_pos;
extern EgoNdPart g_caster_part;
extern EgoNdPart g_target_part;
extern struct Chr *g_caster_chr;
extern EgoSe g_scene_ses[2];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

struct Chr;
extern void MsSetMove(int, int, int, float, int, int, int, float, float, float, float);
extern int MsSetChrDirTarget(int, int, int, int, int, int);

extern void EgoOptpos_free(void *);

static __inline__ void ego_optpos_free(EgoVec *pos)
{
    EgoVec *m = pos;
    EgoOptpos_free(&m);
}

void contamination_scene_task(EgoTaskCall *call)
{
    ContaminationScene *st = (ContaminationScene *)call->context;

    st->t1 += 1.0f / 30.0f;
    st->t2 += 1.0f / 30.0f;
    st->frame++;

    switch (st->state) {
    case 0:
        ego_chr_pos_init(&g_target_pos, &g_scene_root);
        g_target_pos.chrId = g_target_ids;
        g_target_pos.flags |= EGO_CHR_POS_CENTER;
        g_caster_chr = MsGetChrHandle(20);
        ego_optpos_init(&g_caster_optpos, &g_scene_root, g_caster_chr, 13);
        st->state = 10;
        /* fallthrough */

    case 10:
        MsEffectSetMotion(20, 0xB0);
        MsSetMove(20, 11, g_target_ids, 0.0f, 30, 64, 16, 70.0f, 1.0f, 0.0f, 0.0f);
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
        ego_ivec_init(&g_unused_rot, &g_scene_root);
        ego_vec_init(&g_scene_vecs[0], &g_scene_root);
        g_scene_vecs[0].v.x = 1.1f;
        g_scene_vecs[0].v.y = 1.3f;
        g_scene_vecs[0].v.z = 1.1f;
        g_scene_vecs[0].v.w = 0.17f;
        ego_std_mat_init(&g_caster_part_mat, &g_scene_root, &g_root_mat, &g_caster_optpos, &g_root_rot, &g_scene_vecs[0]);
        g_caster_part_mat.order = 1;
        ego_part_init(&g_caster_part, &g_effect_root, &g_caster_part_mat, g_particle_cfg, &g_particle_heap_mgr, 1);
        ego_se_init(&g_scene_ses[0], &g_scene_root, &g_caster_part_mat, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(&g_scene_ses[0], 0);
        ego_se_init(&g_scene_ses[1], &g_scene_root, &g_caster_part_mat, &g_root_pos, g_effect_oef2, 1);
        ego_se_start(&g_scene_ses[1], 0);
        st->t2 = 0.0f;
        st->state = 40;
        /* fallthrough */

    case 40:
        if (MsEffectCheckMotion(20) == 0) {
            break;
        }
        MsEffectSetMotion(20, 0xB2);
        ego_vec_init(&g_scene_vecs[2], &g_scene_root);
        sceVu0CopyVector(&g_scene_vecs[2].v, &g_caster_optpos.v);
        g_caster_part_mat.positionNode = &g_scene_vecs[2];
        ego_optpos_free(&g_caster_optpos);
        st->state = 50;
        /* fallthrough */

    case 41:
    case 50:
        if (st->t2 < 0.4f) {
            break;
        }
        ego_vec_init(&g_scene_vecs[1], &g_scene_root);
        g_scene_vecs[1].v.x = 1.0f;
        g_scene_vecs[1].v.y = 1.0f;
        g_scene_vecs[1].v.z = 1.0f;
        g_scene_vecs[1].v.w = 0.16f;
        ego_std_mat_init(&g_target_part_mat, &g_scene_root, &g_root_mat, &g_target_pos.base, &g_root_rot, &g_scene_vecs[1]);
        g_target_part_mat.order = 1;
        ego_part_init(&g_target_part, &g_effect_root, &g_target_part_mat, g_particle_cfg, &g_particle_heap_mgr, 0);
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
        MsSetMove(20, 1, g_target_ids, 0.0f, 28, 64, 16, 0.0f, 0.7f, 0.0f, 0.0f);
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
        ego_task_unlink(call->task);
        break;
    }
}
