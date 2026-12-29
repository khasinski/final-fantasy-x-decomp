/* Effect 09050 (Aim): the scene task, run every tick by the Ego task queue. For each target of the effect, 8 ticks
 * apart, it starts a particle effect and a positional sound that follow the centre of the character. The effect is
 * turned to the direction the target faces, and its size follows the width of the target. After the last target the
 * task removes itself. */
/* EE Battle-Effect Overlay: group 0x11, file 09050
 */
#include "shared/ego/character/character_group.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/math/chr_pos2.h"

extern void *g_effect_oef2;
extern int g_effect_id;
extern EgoVec g_root_pos;
extern EgoIVec g_target_part_rots[8];
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoTgts g_target_group;
extern EgoVec g_target_part_scales[8];
extern EgoChrPos2 g_target_part_positions[8];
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

static __inline__ void ego_chr_pos2_init(EgoChrPos2 *obj, EgoNode *parent, EgoChr *chr)
{
    EgoChrPos2Init m;
    m.obj = obj;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

void aim_scene_task(EgoGroupCallback *arg)
{
    EgoGroupEffect *eff = arg->effect;

    eff->elapsed += 1.0f / 30.0f;
    eff->elapsed20 += 1.0f / 30.0f;
    eff->frame++;

    switch (eff->state) {
    case 0:
        ego_tgts_init_group(&g_target_group, &g_scene_root, g_effect_id, 0, 0);
        eff->state = 10;
        /* fallthrough */
    case 10:
        eff->frame = 100;
        eff->state++;
        eff->index = 0;
        /* fallthrough */
    case 11:
        if (eff->frame >= 16) {
            int i = eff->index;
            EgoTgts *grp = &g_target_group;
            EgoChrPos2 *pos = &g_target_part_positions[i];
            EgoStdMat *xf = &g_target_part_mats[i];
            EgoVec *scl = &g_target_part_scales[i];
            EgoIVec *rot = &g_target_part_rots[i];
            EgoNdPart *ppp = &g_target_parts[i];

            ego_chr_pos2_init(pos, &g_scene_root, &grp->slots[i].character);
            pos->mode = 3;
            pos->offY = -5.0f;

            ego_ivec_init(rot, &g_scene_root);
            ego_chr_get_yaw16(&grp->slots[eff->index].character, &rot->v);

            ego_vec_init(scl, &g_scene_root);
            ego_chr_get_clamped_width(&grp->slots[eff->index].character, &scl->v, 1.0f, 18.0f);
            scl->v.w *= 0.008f;

            ego_std_mat_init(xf, &g_scene_root, &g_root_mat, &pos->base, rot, scl);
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
