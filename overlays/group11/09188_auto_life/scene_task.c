/* Effect 09188 (Auto-Life): task that drives the whole scene for one target. It dims the map light to a third and
 * plays the sound, then starts four particle parts one after the other: above the target, at its top, at its center
 * and at its top again. After the last one the light returns and the task ends. The group start code shared with
 * 09047 starts the task. */
/* EE Battle-Effect Overlay: group 0x11, file 09188
 * .text: 0x01B020F8..0x01B02818 (1 function).
 */
#include "shared/ego/character/character_group.h"
#include "shared/ego/objects.h"

extern void *g_effect_oef2;
extern int g_effect_id;
extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoTgts g_target_group;
extern EgoVec g_part3_scale;
extern EgoVec g_part0_scale;
extern EgoVec g_part1_scale;
extern EgoVec g_part2_scale;
extern EgoPosNode50 g_above_target_pos;
extern EgoPosNode50 g_target_top_pos;
extern EgoPosNode50 g_target_center_pos;
extern EgoStdMat g_part3_mat;
extern EgoStdMat g_part0_mat;
extern EgoStdMat g_part1_mat;
extern EgoStdMat g_part2_mat;
extern EgoNdPart g_part3;
extern EgoNdPart g_part0;
extern EgoNdPart g_part1;
extern EgoNdPart g_part2;
extern ModelLight g_bg_light;
extern EgoSe g_auto_life_se;
extern float g_target_top_offset_y;
extern struct HeapMgr g_particle_heap_mgr;
extern void *g_particle_cfg;

extern void EgoTgts_init(EgoTgtsInit *);
extern void EgoChrPos2_init(void *);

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

static __inline__ void ego_pos50_init(EgoPosNode50 *obj, EgoNode *parent, EgoChr *chr)
{
    struct { EgoPosNode50 *obj; EgoNode *parent; EgoChr *chr; } m;
    m.obj = obj;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

void auto_life_scene_task(EgoGroupCallback *arg)
{
    EgoGroupEffect *eff = arg->effect;

    eff->elapsed += 1.0f / 30.0f;
    eff->elapsed20 += 1.0f / 30.0f;
    eff->frame++;

retry:
    switch (eff->state) {
        case 0:
            ego_tgts_init_group(&g_target_group, &g_scene_root, g_effect_id, 0, 1);
            ego_bg_val_init(&g_bg_light, &g_scene_root);
            g_bg_light.currentColor[0] = 1.0f;
            g_bg_light.currentColor[1] = 1.0f;
            g_bg_light.currentColor[2] = 1.0f;
            g_bg_light.currentColor[3] = 1.0f;
            g_bg_light.color[3] = 1.0f / 3.0f;
            g_bg_light.color[2] = 1.0f / 3.0f;
            g_bg_light.color[1] = 1.0f / 3.0f;
            g_bg_light.color[0] = 1.0f / 3.0f;
            ego_bg_val_start_fade(&g_bg_light, 1, 0.03f);
            eff->state = 10;
            /* fallthrough */
        case 10:
            {
                EgoTgts *grp = &g_target_group;
                EgoPosNode50 *pos = &g_above_target_pos;
                EgoStdMat *xf = &g_part3_mat;
                EgoVec *scl = &g_part3_scale;
                EgoNdPart *ppp = &g_part3;

                ego_pos50_init(pos, &g_scene_root, &grp->slots[eff->index].character);
                pos->mode = 0;
                pos->off_y = -26.0f;

                ego_vec_init(scl, &g_scene_root);
                scl->v.x = 1.0f;
                scl->v.y = 1.0f;
                scl->v.z = 1.0f;
                scl->v.w = 1.5f;

                ego_std_mat_init(xf, &g_scene_root, &g_root_mat, &pos->position, &g_root_rot, scl);
                xf->order = 1;

                ego_part_init(ppp, &g_effect_root, xf, g_particle_cfg, &g_particle_heap_mgr, 3);
                ego_se_init(&g_auto_life_se, &g_scene_root, xf, &g_root_pos, g_effect_oef2, 0);
                ego_se_start(&g_auto_life_se, 0);

                eff->frame = 0;
                eff->state++;
            }
            /* fallthrough */
        case 11:
            if (eff->frame > 19) {
                eff->state = 20;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 20:
            {
                EgoTgts *grp = &g_target_group;
                EgoPosNode50 *pos = &g_target_top_pos;
                EgoStdMat *xf = &g_part0_mat;
                EgoVec *scl = &g_part0_scale;
                EgoNdPart *ppp = &g_part0;

                ego_pos50_init(pos, &g_scene_root, &grp->slots[eff->index].character);
                pos->mode = 4;
                pos->off_y = g_target_top_offset_y;

                ego_vec_init(scl, &g_scene_root);
                scl->v.x = 1.0f;
                scl->v.y = 1.0f;
                scl->v.z = 1.0f;
                scl->v.w = 1.0f;

                ego_std_mat_init(xf, &g_scene_root, &g_root_mat, &pos->position, &g_root_rot, scl);
                xf->order = 1;

                ego_part_init(ppp, &g_effect_root, xf, g_particle_cfg, &g_particle_heap_mgr, 0);

                eff->frame = 0;
                eff->state++;
            }
            /* fallthrough */
        case 21:
            if (eff->frame > 24) {
                eff->state = 30;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 30:
            {
                EgoTgts *grp = &g_target_group;
                EgoPosNode50 *pos = &g_target_center_pos;
                EgoStdMat *xf = &g_part1_mat;
                EgoVec *scl = &g_part1_scale;
                EgoNdPart *ppp = &g_part1;

                ego_pos50_init(pos, &g_scene_root, &grp->slots[eff->index].character);
                pos->mode = 3;
                pos->off_y = -1.5f;

                ego_vec_init(scl, &g_scene_root);
                scl->v.x = 1.0f;
                scl->v.y = 1.0f;
                scl->v.z = 1.0f;
                scl->v.w = 1.2f;

                ego_std_mat_init(xf, &g_scene_root, &g_root_mat, &pos->position, &g_root_rot, scl);
                xf->order = 1;

                ego_part_init(ppp, &g_effect_root, xf, g_particle_cfg, &g_particle_heap_mgr, 1);

                eff->frame = 0;
                eff->state++;
            }
            /* fallthrough */
        case 31:
            if (eff->frame > 29) {
                eff->state = 40;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 40:
            {
                EgoVec *scl = &g_part2_scale;
                EgoStdMat *xf = &g_part2_mat;
                EgoPosNode50 *pos = &g_target_top_pos;
                EgoNdPart *ppp = &g_part2;

                ego_vec_init(scl, &g_scene_root);
                scl->v.x = 1.0f;
                scl->v.y = 1.0f;
                scl->v.z = 1.0f;
                scl->v.w = 1.0f;

                ego_std_mat_init(xf, &g_scene_root, &g_root_mat, &pos->position, &g_root_rot, scl);
                xf->order = 1;

                ego_part_init(ppp, &g_effect_root, xf, g_particle_cfg, &g_particle_heap_mgr, 2);

                eff->frame = 0;
                eff->state++;
            }
            /* fallthrough */
        case 41:
            if (eff->frame > 24) {
                g_bg_light.color[0] = 1.0f;
                g_bg_light.color[1] = 1.0f;
                g_bg_light.color[2] = 1.0f;
                g_bg_light.color[3] = 1.0f;
                ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.025f, 1.0f);
                eff->state = 10000;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 42:
            if (eff->frame > 64) {
                eff->state = 10000;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            break;
        case 10000:
            ego_task_unlink(arg->task);
            break;
    }
    eff->frame++;
}
