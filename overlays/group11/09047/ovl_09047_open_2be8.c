/* Effect 09047 (Cheer): the scene task, run every tick by the Ego task queue. It takes the target list of the effect
 * and, one target after the other, 23 ticks apart, starts a particle effect and a positional sound at a fixed height
 * offset from an attach point of the character. The size follows the width of the target. After the last target the
 * task removes itself. */
/* EE Battle-Effect Overlay: group 0x11, file 09047
 * .text: 0x01B02BE8..0x01B02F34 (1 function).
 */
#include "p6_character_group.h"
#include "externs.h"
#include "ovl_msg_types.h"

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
extern void EgoVec_init(void *);
extern void EgoStdMat_init(EgoStdMatInit *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(EgoGroupMotion *);
extern void EgoNdPart_init(EgoPartArg *);
extern void EgoListItm_unlink(EgoListItm **);

void ego_group_effect_task(EgoTaskCall *arg)
{
    union {
        void *p[6];
        EgoTgtsInit grp;
        ArgRotF rot;
        EgoStdMatInit link;
        EgoPartArg part;
        EgoGroupMotion mot;
    } msg;
    EgoGroupEffect *eff = arg->context;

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

            msg.p[0] = pos;
            msg.p[1] = &g_scene_root;
            EgoVec_init(&msg);

            msg.p[0] = P6_GROUP_SLOT(grp, eff->index);
            msg.p[1] = &pos->v;
            EgoChr_get_optpos17_thunk(&msg);
            pos->v.y += 12.5f;

            msg.p[0] = scl;
            msg.p[1] = &g_scene_root;
            EgoVec_init(&msg);

            msg.rot.w00 = P6_GROUP_SLOT(grp, eff->index);
            msg.rot.w04 = &scl->v;
            msg.rot.f08 = 0.0f;
            msg.rot.f0C = 100.0f;
            EgoChr_get_clamped_width_thunk(&msg);
            scl->v.w *= 0.2f;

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
            EgoListItm *link = &arg->task->link;
            EgoListItm_unlink(&link);
        }
        break;
    }
    eff->frame++;
}
