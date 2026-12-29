/* Each pass starts a particle at the next character, using a fixed scale. */
#include "shared/ego/character/target_types.h"
#include "particle_types.h"
#include "shared/ego/character/character_group.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/math/chr_pos2.h"

extern int g_effect_id;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoEarlyTgts g_target_group;
extern EgoVec g_target_part_scales[3];
extern EgoChrPos2 g_target_part_positions[3];
extern EgoStdMat g_target_part_mats[3];
extern EarlyPart g_target_parts[3];
extern struct HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;

extern void EgoTgts_init(EgoEarlyTgtsInit *);

static __inline__ void ego_tgts_init_group(EgoEarlyTgts *group, EgoNode *parent, int sourceId, int context, u8 flags)
{
    EgoEarlyTgtsInit m;
    m.group = group;
    m.parent = parent;
    m.sourceId = sourceId;
    m.context = context;
    m.flags = flags;
    EgoTgts_init(&m);
}

static __inline__ void ego_chr_pos2_init(EgoChrPos2 *obj, EgoNode *parent, EgoEarlyChr *chr)
{
    struct { EgoChrPos2 *obj; EgoNode *parent; EgoEarlyChr *chr; } m;
    m.obj = obj;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

static __inline__ void early_part_init(EarlyPart *obj, EgoNode *parent, EgoStdMat *transform,
                                       HeapCfg *res, HeapMgr *heap, int idx)
{
    EarlyPartArg m;
    m.obj = obj;
    m.parent = parent;
    m.transform = transform;
    m.res = (EgoPartRes *)res;
    m.heap = heap;
    m.idx = idx;
    EgoNdPart_init(&m);
}

void ego_group_effect_task(EgoTaskCall *arg)
{
    EgoGroupEffect *eff = arg->context;

    eff->elapsed += 1.0f / 30.0f;
    eff->elapsed20 += 1.0f / 30.0f;
    eff->frame++;

    switch (eff->state) {
    case 0:
        ego_tgts_init_group(&g_target_group, &g_scene_root, g_effect_id, 0, 1);
        eff->state = 10;
        /* fallthrough */
    case 10:
        eff->frame = 0;
        eff->state++;
        eff->index = 0;
        /* fallthrough */
    case 11:
        if (eff->frame > 15) {
            int i = eff->index;
            EgoEarlyTgts *grp = &g_target_group;
            EgoChrPos2 *pos = &g_target_part_positions[i];
            EgoStdMat *xf = &g_target_part_mats[i];
            EgoVec *scl = &g_target_part_scales[i];
            EarlyPart *ppp = &g_target_parts[i];

            ego_chr_pos2_init(pos, &g_scene_root, &grp->slots[i]);
            pos->mode = 3;
            pos->offY = -5.0f;

            ego_vec_init(scl, &g_scene_root);
            scl->v.x = 1.0f;
            scl->v.y = 1.0f;
            scl->v.z = 1.0f;
            scl->v.w = 0.048f;

            ego_std_mat_init(xf, &g_scene_root, &g_root_mat, &pos->base, &g_root_rot, scl);
            xf->order = 1;

            early_part_init(ppp, &g_effect_root, xf, g_particle_cfg, &g_particle_heap_mgr, 0);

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
