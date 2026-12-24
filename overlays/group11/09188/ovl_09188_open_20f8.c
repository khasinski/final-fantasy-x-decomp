/* Effect 09188 (Auto-Life): task that drives the whole scene for one target. It dims the map light to a third and
 * plays the sound, then starts four particle parts one after the other: above the target, at its top, at its center
 * and at its top again. After the last one the light returns and the task ends. The group start code shared with
 * 09047 starts the task. */
/* EE Battle-Effect Overlay: group 0x11, file 09188
 * .text: 0x01B020F8..0x01B02818 (1 function).
 */
#include "p6_character_group.h"
#include "model_light_fade.h"

extern void *g_effect_oef2;
extern int g_effect_id;
extern u8 g_root_pos[];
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
extern EgoMotionSlot g_auto_life_se;
extern float g_target_top_offset_y;
extern struct HeapMgr g_particle_heap_mgr;
extern void *g_particle_cfg;

extern void EgoTgts_init(EgoTgtsInit *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoVec_init(void *);
extern void EgoChrPos2_init(void *);
extern void EgoStdMat_init(EgoStdMatInit *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(EgoGroupMotion *);
extern void EgoNdPart_init(EgoPartArg *);
extern void EgoListItm_unlink(void *);

void auto_life_scene_task(EgoGroupCallback *arg)
{
    union {
        void *p[6];
        EgoTgtsInit grp;
        EgoGroupFade fade;
        EgoStdMatInit link;
        EgoPartArg part;
        EgoGroupMotion mot;
    } msg;
    EgoGroupEffect *eff = arg->effect;

    eff->elapsed += 1.0f / 30.0f;
    eff->elapsed20 += 1.0f / 30.0f;
    eff->frame++;

retry:
    switch (eff->state) {
        case 0:
            {
                int one;
            msg.grp.group = &g_target_group;
            msg.grp.parent = &g_scene_root;
            msg.grp.sourceId = g_effect_id;
            msg.grp.context = 0;
            one = 1;
            msg.grp.flags = one;
            EgoTgts_init(&msg.grp);

            msg.p[0] = &g_bg_light;
            msg.p[1] = &g_scene_root;
            EgoBgVal_init(&msg);
            g_bg_light.currentColor[0] = 1.0f;
            g_bg_light.currentColor[1] = 1.0f;
            g_bg_light.currentColor[2] = 1.0f;
            g_bg_light.currentColor[3] = 1.0f;
            g_bg_light.color[3] = 1.0f / 3.0f;
            g_bg_light.color[2] = 1.0f / 3.0f;
            g_bg_light.color[1] = 1.0f / 3.0f;
            g_bg_light.color[0] = 1.0f / 3.0f;
            msg.fade.obj = &g_bg_light;
            msg.fade.mode = one;
            msg.fade.step = 0.03f;
            EgoBgVal_start_fade(&msg);

            eff->state = 10;
            }
            /* fallthrough */
        case 10:
            {
                EgoTgts *grp = &g_target_group;
                EgoPosNode50 *pos = &g_above_target_pos;
                EgoStdMat *xf = &g_part3_mat;
                EgoVec *scl = &g_part3_scale;
                EgoNdPart *ppp = &g_part3;

                void *slot = P6_GROUP_SLOT(grp, eff->index);

                msg.p[0] = pos;
                msg.p[1] = &g_scene_root;
                msg.p[2] = slot;
                EgoChrPos2_init(&msg);
                pos->mode = 0;
                pos->off_y = -26.0f;

                msg.p[0] = scl;
                msg.p[1] = &g_scene_root;
                EgoVec_init(&msg);
                scl->v.x = 1.0f;
                scl->v.y = 1.0f;
                scl->v.z = 1.0f;
                scl->v.w = 1.5f;

                msg.link.obj = xf;
                msg.link.ringParent = &g_scene_root;
                msg.link.parent = &g_root_mat;
                msg.link.n0 = &pos->position;
                msg.link.n1 = &g_root_rot;
                msg.link.n2 = scl;
                EgoStdMat_init(&msg.link);
                xf->order = 1;

                msg.part.obj = ppp;
                msg.part.parent = &g_effect_root;
                msg.part.transform = xf;
                msg.part.res = g_particle_cfg;
                msg.part.heap = &g_particle_heap_mgr;
                msg.part.idx = 3;
                EgoNdPart_init(&msg.part);

                msg.mot.obj = &g_auto_life_se;
                msg.mot.parent = &g_scene_root;
                msg.mot.transform = xf;
                msg.mot.data = g_root_pos;
                msg.mot.resource = g_effect_oef2;
                msg.mot.mode = 0;
                EgoSe_init(&msg.mot);

                msg.p[0] = &g_auto_life_se;
                msg.p[1] = 0;
                EgoSe_start_thunk(&msg);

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

                void *slot = P6_GROUP_SLOT(grp, eff->index);

                msg.p[0] = pos;
                msg.p[1] = &g_scene_root;
                msg.p[2] = slot;
                EgoChrPos2_init(&msg);
                pos->mode = 4;
                pos->off_y = g_target_top_offset_y;

                msg.p[0] = scl;
                msg.p[1] = &g_scene_root;
                EgoVec_init(&msg);
                scl->v.x = 1.0f;
                scl->v.y = 1.0f;
                scl->v.z = 1.0f;
                scl->v.w = 1.0f;

                msg.link.obj = xf;
                msg.link.ringParent = &g_scene_root;
                msg.link.parent = &g_root_mat;
                msg.link.n0 = &pos->position;
                msg.link.n1 = &g_root_rot;
                msg.link.n2 = scl;
                EgoStdMat_init(&msg.link);
                xf->order = 1;

                msg.part.obj = ppp;
                msg.part.parent = &g_effect_root;
                msg.part.transform = xf;
                msg.part.res = g_particle_cfg;
                msg.part.heap = &g_particle_heap_mgr;
                msg.part.idx = 0;
                EgoNdPart_init(&msg.part);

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

                void *slot = P6_GROUP_SLOT(grp, eff->index);

                msg.p[0] = pos;
                msg.p[1] = &g_scene_root;
                msg.p[2] = slot;
                EgoChrPos2_init(&msg);
                pos->mode = 3;
                pos->off_y = -1.5f;

                msg.p[0] = scl;
                msg.p[1] = &g_scene_root;
                EgoVec_init(&msg);
                scl->v.x = 1.0f;
                scl->v.y = 1.0f;
                scl->v.z = 1.0f;
                scl->v.w = 1.2f;

                msg.link.obj = xf;
                msg.link.ringParent = &g_scene_root;
                msg.link.parent = &g_root_mat;
                msg.link.n0 = &pos->position;
                msg.link.n1 = &g_root_rot;
                msg.link.n2 = scl;
                EgoStdMat_init(&msg.link);
                xf->order = 1;

                msg.part.obj = ppp;
                msg.part.parent = &g_effect_root;
                msg.part.transform = xf;
                msg.part.res = g_particle_cfg;
                msg.part.heap = &g_particle_heap_mgr;
                msg.part.idx = 1;
                EgoNdPart_init(&msg.part);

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

                msg.p[0] = scl;
                msg.p[1] = &g_scene_root;
                EgoVec_init(&msg);
                scl->v.x = 1.0f;
                scl->v.y = 1.0f;
                scl->v.z = 1.0f;
                scl->v.w = 1.0f;

                msg.link.obj = xf;
                msg.link.ringParent = &g_scene_root;
                msg.link.parent = &g_root_mat;
                msg.link.n0 = &pos->position;
                msg.link.n1 = &g_root_rot;
                msg.link.n2 = scl;
                EgoStdMat_init(&msg.link);
                xf->order = 1;

                msg.part.obj = ppp;
                msg.part.parent = &g_effect_root;
                msg.part.transform = xf;
                msg.part.res = g_particle_cfg;
                msg.part.heap = &g_particle_heap_mgr;
                msg.part.idx = 2;
                EgoNdPart_init(&msg.part);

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
                msg.fade.obj = &g_bg_light;
                msg.fade.mode = 0;
                msg.fade.step = 0.025f;
                msg.fade.value = 1.0f;
                EgoBgVal_start_fade_with_threshold(&msg);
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
            {
                void *end_msg[1];
                end_msg[0] = arg->task;
                EgoListItm_unlink(end_msg);
            }
            break;
    }
    eff->frame++;
}
