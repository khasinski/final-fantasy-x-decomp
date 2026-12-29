/* Effect 09047 (Cheer): the scene task, run every tick by the Ego task queue. It takes the target list of the effect
 * and, one target after the other, 23 ticks apart, starts a particle effect and a positional sound at a fixed height
 * offset from an attach point of the character. The size follows the width of the target. After the last target the
 * task removes itself. */
/* EE Battle-Effect Overlay: group 0x11, file 09047
 * .text: 0x01B02BE8..0x01B02F34 (1 function).
 */
#include "shared/ego/character/character_group.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/scene_globals.h"

extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoTgts g_target_group;
extern EgoGroupNodes g_target_part_vecs;
extern EgoStdMat g_target_part_mats[8];
extern EgoNdPart g_target_parts[8];
extern EgoSe g_target_ses[8];
extern struct HeapMgr g_particle_heap_mgr;
extern void *g_particle_cfg;

extern void EgoTgts_init(EgoTgtsInit *);

static __inline__ void ego_tgts_init_group(EgoTgts *group, EgoNode *parent, int sourceId, int context, u8 flags)
{
    EgoTgtsInit m;
    m.group = group;
    m.parent = parent;
    m.sourceId = sourceId;
    m.context = context;
    m.flags = flags;
    EgoTgts_init(&m);
}

void ego_group_effect_task(EgoTaskCall *arg)
{
    EgoGroupEffect *eff = arg->context;

    eff->elapsed += 1.0f / 30.0f;
    eff->elapsed20 += 1.0f / 30.0f;
    eff->frame++;

    switch (eff->state) {
    case 0:
        ego_tgts_init_group(&g_target_group, &g_scene_root, g_effect_id, 0, 0);
        eff->state = 10;
        /* fallthrough */
    case 10:
        eff->frame = 45;
        eff->state++;
        eff->index = 0;
        /* fallthrough */
    case 11:
        if (eff->frame > 45) {
            int i = eff->index;
            EgoVec *pos = &g_target_part_vecs.pos[i];
            EgoVec *scl = &g_target_part_vecs.scl[i];
            EgoStdMat *xf = &g_target_part_mats[i];
            EgoNdPart *ppp = &g_target_parts[i];
            EgoTgts *grp = &g_target_group;

            ego_vec_init(pos, &g_scene_root);
            ego_chr_get_optpos17(&grp->slots[eff->index].character, &pos->v);
            pos->v.y += 12.5f;

            ego_vec_init(scl, &g_scene_root);
            ego_chr_get_clamped_width(&grp->slots[eff->index].character, &scl->v, 0.0f, 100.0f);
            scl->v.w *= 0.2f;

            ego_std_mat_init(xf, &g_scene_root, &g_root_mat, pos, &g_root_rot, scl);
            xf->order = 1;

            ego_part_init(ppp, &g_effect_root, xf, g_particle_cfg, &g_particle_heap_mgr, 0);
            ego_se_init(&g_target_ses[eff->index], &g_scene_root, xf, &g_root_pos, g_effect_oef2, 0);
            ego_se_start(&g_target_ses[eff->index], 0);

            eff->index++;
            if (eff->index >= grp->count) {
                eff->state = 10000;
            }
            eff->frame = 0;
        }
        break;
    case 10000:
        ego_task_unlink(arg->task);
        break;
    }
    eff->frame++;
}
