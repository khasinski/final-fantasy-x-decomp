/* Effect 09377 (Water 603C): the scene task, run once per frame. It takes the hits of the command in random order and
 * handles them one after another: start a particle and a sound at the target, wait a moment, apply the damage. Flying
 * targets get a different particle at their own height; for the others it stands on the ground. */
/* EE Battle-Effect Overlay: group 0x11, file 09377
 * .text: 0x01B0F158..0x01B0F550 (1 function).
 */
#include "shared/ego/character/character_group.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/api.h"
#include "shared/ego/task_and_control_init.h"

extern void *g_effect_oef2;
extern int g_effect_id;
extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoTgts64 g_target_group;
extern EgoGroupNodes64 g_target_part_vecs;
extern EgoStdMat g_target_part_mats[64];
extern EgoNdPart g_target_parts[64];
extern EgoSe g_target_ses[64];
extern struct HeapMgr g_particle_heap_mgr;
extern void *g_particle_cfg;

extern int ego_chr_is_flying(int);

static __inline__ void ego_tgts64_init_random(EgoTgts64 *group, EgoNode *parent, int sourceId, int context, u8 flags)
{
    EgoTgtsInit64 m;
    m.group = group;
    m.parent = parent;
    m.sourceId = sourceId;
    m.context = context;
    m.flags = flags;
    EgoTgts64_init_random(&m);
}

static __inline__ void ego_se64_init(EgoSe *se, EgoNode *parent, EgoVec *pos, EgoStdMat *frame, void *res, int mode)
{
    struct { EgoSe *se; EgoNode *parent; EgoVec *pos; EgoStdMat *frame; void *res; int mode; } m;
    m.se = se;
    m.parent = parent;
    m.pos = pos;
    m.frame = frame;
    m.res = res;
    m.mode = mode;
    EgoSe_init(&m);
}

void boss_water_scene_task(EgoGroupCallback *arg)
{
    EgoGroupEffect *eff = arg->effect;

    eff->elapsed += 1.0f / 30.0f;
    eff->elapsed20 += 1.0f / 30.0f;
    eff->frame++;

    switch (eff->state) {
    case 0:
        ego_tgts64_init_random(&g_target_group, &g_scene_root, g_effect_id, 0, 1);
        eff->state = 10;
        /* fallthrough */
    case 10:
        eff->frame = 25;
        eff->state++;
        eff->index = 0;
        /* fallthrough */
    case 11:
        if (eff->frame > 25) {
            int i = eff->index;
            EgoStdMat *xf = &g_target_part_mats[i];
            EgoVec *pos = &g_target_part_vecs.pos[i];
            EgoVec *scl = &g_target_part_vecs.scl[i];
            EgoNdPart *ppp = &g_target_parts[i];
            EgoTgts64 *grp = &g_target_group;

            ego_vec_init(pos, &g_scene_root);
            ego_vec_init(scl, &g_scene_root);

            scl->v.x = 1.0f;
            scl->v.y = 1.0f;
            scl->v.z = 1.0f;
            scl->v.w = 1.0f;

            ego_std_mat_init(xf, &g_scene_root, &g_root_mat, pos, &g_root_rot, scl);
            xf->order = 1;

            if (ego_chr_is_flying(grp->slots[eff->index].character.id) != 0) {
                ego_chr_get_optpos17_grounded(&grp->slots[eff->index].character, &pos->v, 0);
                ego_part_init(ppp, &g_effect_root, xf, g_particle_cfg, &g_particle_heap_mgr, 1);
            } else {
                ego_chr_get_optpos17_grounded(&grp->slots[eff->index].character, &pos->v, 1);
                pos->v.y -= 0.2f;
                ego_part_init(ppp, &g_effect_root, xf, g_particle_cfg, &g_particle_heap_mgr, 0);
            }

            ego_se64_init(&g_target_ses[eff->index], &g_scene_root, &g_root_pos, xf, g_effect_oef2, 0);
            ego_se_start(&g_target_ses[eff->index], 0);

            eff->frame = 0;
            eff->state++;
        }
        break;
    case 12:
        if (eff->frame > 20) {
            EgoTgts64 *grp = &g_target_group;
            MsSetDamage(g_effect_id, grp->slots[eff->index].character.id, 0);
            {
                int next = eff->index + 1;
                eff->index = next;
                if (next >= grp->count) {
                    ego_task_unlink(arg->task);
                }
            }
            eff->state--;
        }
        break;
    }
    eff->frame++;
}
