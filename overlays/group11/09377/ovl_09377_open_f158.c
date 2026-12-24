/* Effect 09377 (Water 603C): the scene task, run once per frame. It takes the hits of the command in random order and
 * handles them one after another: start a particle and a sound at the target, wait a moment, apply the damage. Flying
 * targets get a different particle at their own height; for the others it stands on the ground. */
/* EE Battle-Effect Overlay: group 0x11, file 09377
 * .text: 0x01B0F158..0x01B0F550 (1 function).
 */
#include "p6_character_group.h"
#include "ovl_resident.h"

extern void *g_effect_oef2;
extern int g_effect_id;
extern u8 g_root_pos[];
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoTgts64 g_target_group;
extern EgoGroupNodes64 g_target_part_vecs;
extern EgoStdMat g_target_part_mats[64];
extern EgoNdPart g_target_parts[64];
extern EgoMotionSlot g_target_ses[64];
extern struct HeapMgr g_particle_heap_mgr;
extern void *g_particle_cfg;

extern int ego_chr_is_flying(int);
extern void EgoTgts64_init_random(EgoTgtsInit64 *);
extern void EgoChr_get_optpos17_grounded_thunk(void *);
extern void EgoVec_init(void *);
extern void EgoStdMat_init(EgoStdMatInit *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(EgoGroupMotion64 *);
extern void EgoNdPart_init(EgoPartArg *);
extern void EgoListItm_unlink(void *);

void boss_water_scene_task(EgoGroupCallback *arg)
{
    union {
        void *p[6];
        EgoTgtsInit64 grp;
        struct {
            void *w00;
            void *w04;
            int w08;
        } pos;
        EgoStdMatInit link;
        EgoPartArg part;
        EgoGroupMotion64 mot;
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
        msg.grp.flags = 1;
        EgoTgts64_init_random(&msg.grp);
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

            msg.p[0] = pos;
            msg.p[1] = &g_scene_root;
            EgoVec_init(&msg);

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
            msg.link.n0 = pos;
            msg.link.n1 = &g_root_rot;
            msg.link.n2 = scl;
            EgoStdMat_init(&msg.link);
            xf->order = 1;

            if (ego_chr_is_flying(P6_GROUP_SLOT(grp, eff->index)->character.id) != 0) {
                msg.pos.w00 = P6_GROUP_SLOT(grp, eff->index);
                msg.pos.w04 = &pos->v;
                msg.pos.w08 = 0;
                EgoChr_get_optpos17_grounded_thunk(&msg);

                msg.part.obj = ppp;
                msg.part.parent = &g_effect_root;
                msg.part.transform = xf;
                msg.part.res = g_particle_cfg;
                msg.part.heap = &g_particle_heap_mgr;
                msg.part.idx = 1;
                EgoNdPart_init(&msg.part);
            } else {
                msg.pos.w00 = P6_GROUP_SLOT(grp, eff->index);
                msg.pos.w04 = &pos->v;
                msg.pos.w08 = 1;
                EgoChr_get_optpos17_grounded_thunk(&msg);
                pos->v.y -= 0.2f;

                msg.part.obj = ppp;
                msg.part.parent = &g_effect_root;
                msg.part.transform = xf;
                msg.part.res = g_particle_cfg;
                msg.part.heap = &g_particle_heap_mgr;
                msg.part.idx = 0;
                EgoNdPart_init(&msg.part);
            }

            msg.mot.obj = &g_target_ses[eff->index];
            msg.mot.parent = &g_scene_root;
            msg.mot.data = g_root_pos;
            msg.mot.transform = xf;
            msg.mot.resource = g_effect_oef2;
            msg.mot.mode = 0;
            EgoSe_init(&msg.mot);

            msg.p[0] = &g_target_ses[eff->index];
            msg.p[1] = 0;
            EgoSe_start_thunk(&msg);

            eff->frame = 0;
            eff->state++;
        }
        break;
    case 12:
        if (eff->frame > 20) {
            EgoTgts64 *grp = &g_target_group;
            MsSetDamage(g_effect_id, P6_GROUP_SLOT(grp, eff->index)->character.id, 0);
            {
                int next = eff->index + 1;
                eff->index = next;
                if (next >= grp->count) {
                    void *end_msg[1];
                    end_msg[0] = arg->task;
                    EgoListItm_unlink(end_msg);
                }
            }
            eff->state--;
        }
        break;
    }
    eff->frame++;
}
