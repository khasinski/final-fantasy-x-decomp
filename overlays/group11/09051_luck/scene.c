/* Effect 09051 (Luck): the scene task, run every tick by the Ego task queue. For each target of the effect, 16 ticks
 * apart, it starts a particle effect and a positional sound, placed from the top of the character. Size and height
 * follow the width of the target, and four character models have their own height correction. After the last target
 * the task removes itself. */
/* EE Battle-Effect Overlay: group 0x11, file 09051
 * .text: 0x01B02BE8..0x01B030E4 (1 function).
 */
#include "shared/ego/character/character_group.h"
#include "shared/ego/task_and_control_init.h"

extern void *g_effect_oef2;
extern int g_effect_id;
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
extern void EgoChr_get_top_pos_thunk(void *);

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

static __inline__ void ego_chr_get_top_pos(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_top_pos_thunk(&m);
}

void ego_group_effect_task(EgoGroupCallback *arg)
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
        if (eff->frame > 30) {
            EgoStdMat *xf = &g_target_part_mats[eff->index];
            EgoVec *pos = &g_target_part_vecs.pos[eff->index];
            EgoVec *scl = &g_target_part_vecs.scl[eff->index];
            EgoNdPart *ppp = &g_target_parts[eff->index];
            EgoTgts *grp = &g_target_group;

            ego_vec_init(pos, &g_scene_root);
            ego_chr_get_top_pos(&grp->slots[eff->index].character, &pos->v);

            ego_vec_init(scl, &g_scene_root);
            ego_chr_get_clamped_width(&grp->slots[eff->index].character, &scl->v, 1.0f, 18.0f);

            switch (MsGetChrModelID(grp->slots[eff->index].character.id)) {
            case 0x3003:
                pos->v.y += scl->v.w * 10.5f / 5.0f;
                pos->v.y -= 3.0f;
                scl->v.w *= 0.008f * 0.7f;
                break;
            case 0x3002:
                pos->v.y += scl->v.w * 10.5f / 5.0f;
                pos->v.y += 4.0f;
                scl->v.w *= 0.008f;
                break;
            case 0x3006:
                pos->v.y += scl->v.w * 10.5f / 5.0f;
                pos->v.y += 5.0f;
                scl->v.w *= 0.008f;
                break;
            case 0x3007:
                pos->v.y += scl->v.w * 10.5f / 5.0f;
                pos->v.y += 2.5f;
                scl->v.w *= 0.008f;
                break;
            default:
                pos->v.y += scl->v.w * 10.5f / 5.0f;
                scl->v.w *= 0.008f;
                break;
            }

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
