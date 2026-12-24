/* Effect 09052 (Jinx): the scene task, run every tick by the Ego task queue. For each target of the effect, 16 ticks
 * apart, it starts a particle effect and a positional sound at the top of the character. The size follows the width
 * of the target within fixed limits, and five character models have their own position correction. After the last
 * target the task removes itself. */
/* EE Battle-Effect Overlay: group 0x11, file 09052
 * .text: 0x01B02BE8..0x01B030BC (1 function).
 */
#include "p6_character_group.h"

#include "ovl_msg_types.h"
extern void *g_effect_oef2;
extern int g_effect_id;
extern u8 g_root_pos[];
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoTgts g_target_group;
extern EgoGroupNodes g_target_part_vecs;
extern EgoStdMat g_target_part_mats[8];
extern EgoNdPart g_target_parts[8];
extern EgoMotionSlot g_target_ses[8];
extern struct HeapMgr g_particle_heap_mgr;
extern void *g_particle_cfg;

extern void EgoTgts_init(EgoTgtsInit *);
extern void EgoChr_get_clamped_width_thunk(void *);
extern void EgoChr_get_optpos17_thunk(void *);
extern void EgoChr_get_top_pos_thunk(void *);
extern void EgoVec_init(void *);
extern void EgoStdMat_init(EgoStdMatInit *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(EgoGroupMotion *);
extern void EgoNdPart_init(EgoPartArg *);
extern void EgoListItm_unlink(void *);

void jinx_scene_task(EgoGroupCallback *arg)
{
    union {
        void *p[6];
        EgoTgtsInit grp;
        ArgRotF rot;
        EgoStdMatInit link;
        EgoPartArg part;
        EgoGroupMotion mot;
    } msg;
    EgoGroupEffect *eff = arg->effect;

    eff->elapsed += 1.0f / 30.0f;
    eff->elapsed20 += 1.0f / 30.0f;
    eff->frame++;

    switch (eff->state) {
    case 0:
        msg.grp.group = &g_target_group;
        msg.grp.parent = &g_scene_root;
        msg.grp.sourceId = g_effect_id;
        msg.grp.context = 0;
        msg.grp.flags = 0;
        EgoTgts_init(&msg.grp);
        eff->state = 10;
        /* fallthrough */
    case 10:
        eff->frame = 100;
        eff->state++;
        eff->index = 0;
        /* fallthrough */
    case 11:
        if (eff->frame > 30) {
            EgoVec *pos = &g_target_part_vecs.pos[eff->index];
            EgoStdMat *xf = &g_target_part_mats[eff->index];
            EgoVec *scl = &g_target_part_vecs.scl[eff->index];
            EgoNdPart *ppp = &g_target_parts[eff->index];
            EgoTgts *grp = &g_target_group;

            msg.p[0] = pos;
            msg.p[1] = &g_scene_root;
            EgoVec_init(&msg);

            msg.p[0] = P6_GROUP_SLOT(grp, eff->index);
            msg.p[1] = &pos->v;
            EgoChr_get_top_pos_thunk(&msg);

            msg.p[0] = scl;
            msg.p[1] = &g_scene_root;
            EgoVec_init(&msg);

            msg.rot.w00 = P6_GROUP_SLOT(grp, eff->index);
            msg.rot.w04 = &scl->v;
            msg.rot.f08 = 1.0f;
            msg.rot.f0C = 18.0f;
            EgoChr_get_clamped_width_thunk(&msg);

            switch (MsGetChrModelID(P6_GROUP_SLOT(grp, eff->index)->character.id)) {
            case 0x3003:
                pos->v.y -= 3.0f;
                scl->v.w *= 0.0098f;
                break;
            case 0x3002:
                pos->v.y += 4.0f;
                scl->v.w *= 0.014f;
                break;
            case 0x3006:
                pos->v.y += 5.0f;
                scl->v.w *= 0.014f;
                break;
            case 0x3007:
                pos->v.y += 2.5f;
                scl->v.w *= 0.014f;
                break;
            case 0x108C:
                msg.p[0] = P6_GROUP_SLOT(grp, eff->index);
                msg.p[1] = &pos->v;
                EgoChr_get_optpos17_thunk(&msg);
                pos->v.y += 2.5f;
                scl->v.w *= 0.014f;
                break;
            default:
                scl->v.w *= 0.014f;
                break;
            }

            if (scl->v.w < 0.1f) {
                scl->v.w = 0.1f;
            } else if (scl->v.w > 0.5f) {
                scl->v.w = 0.5f;
            }

            msg.link.obj = xf;
            msg.link.ringParent = &g_scene_root;
            msg.link.parent = &g_root_mat;
            msg.link.n0 = pos;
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

            msg.mot.obj = &g_target_ses[eff->index];
            msg.mot.parent = &g_scene_root;
            msg.mot.transform = xf;
            msg.mot.data = g_root_pos;
            msg.mot.resource = g_effect_oef2;
            msg.mot.mode = 0;
            EgoSe_init(&msg.mot);

            msg.p[0] = &g_target_ses[eff->index];
            msg.p[1] = 0;
            EgoSe_start_thunk(&msg);

            eff->index++;
            if (eff->index >= grp->count) {
                eff->state = 10000;
            }
            eff->frame = 0;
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
