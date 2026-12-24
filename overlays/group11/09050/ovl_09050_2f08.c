/* Effect 09050 (Aim): the scene task, run every tick by the Ego task queue. For each target of the effect, 8 ticks
 * apart, it starts a particle effect and a positional sound that follow the centre of the character. The effect is
 * turned to the direction the target faces, and its size follows the width of the target. After the last target the
 * task removes itself. */
/* EE Battle-Effect Overlay: group 0x11, file 09050
 */
#include "p6_character_group.h"
#include "ego_chr_pos2.h"

#include "ovl_msg_types.h"
extern void *g_effect_oef2;
extern int g_effect_id;
extern u8 g_root_pos[];
extern EgoIVec g_target_part_rots[8];
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoTgts g_target_group;
extern EgoVec g_target_part_scales[8];
extern EgoChrPos2 g_target_part_positions[8];
extern EgoStdMat g_target_part_mats[8];
extern EgoNdPart g_target_parts[8];
extern EgoMotionSlot g_target_ses[8];
extern struct HeapMgr g_particle_heap_mgr;
extern void *g_particle_cfg;

extern void EgoTgts_init(EgoTgtsInit *);
extern void EgoChr_get_clamped_width_thunk(void *);
extern void EgoVec_init(void *);
extern void EgoIVec_init(void *);
extern void EgoChr_get_yaw16_thunk(void *);
extern void EgoStdMat_init(EgoStdMatInit *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(EgoGroupMotion *);
extern void EgoNdPart_init(EgoPartArg *);
extern void EgoListItm_unlink(void *);

void aim_scene_task(EgoGroupCallback *arg)
{
    union {
        void *p[6];
        EgoTgtsInit grp;
        EgoChrPos2Init position;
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
        if (eff->frame >= 16) {
            int i = eff->index;
            EgoTgts *grp = &g_target_group;
            EgoChrPos2 *pos = &g_target_part_positions[i];
            u8 *item = (u8 *)grp + i * sizeof(EgoChrSlot);
            EgoStdMat *xf = &g_target_part_mats[i];
            EgoVec *scl = &g_target_part_scales[i];
            EgoIVec *rot = &g_target_part_rots[i];
            u8 *parts = (u8 *)g_target_parts;
            void *ppp = parts + i * sizeof(EgoNdPart);
            void *slot = item + offsetof(EgoTgts, slots);

            msg.position.obj = pos;
            msg.position.parent = &g_scene_root;
            msg.position.chr = slot;
            EgoChrPos2_init(&msg);
            pos->mode = 3;
            pos->offY = -5.0f;

            msg.p[0] = rot;
            msg.p[1] = &g_scene_root;
            EgoIVec_init(&msg);

            msg.p[0] = P6_GROUP_SLOT(grp, eff->index);
            msg.p[1] = &rot->v;
            EgoChr_get_yaw16_thunk(&msg);

            msg.p[0] = scl;
            msg.p[1] = &g_scene_root;
            EgoVec_init(&msg);

            msg.rot.w00 = P6_GROUP_SLOT(grp, eff->index);
            msg.rot.w04 = &scl->v;
            msg.rot.f08 = 1.0f;
            msg.rot.f0C = 18.0f;
            EgoChr_get_clamped_width_thunk(&msg);
            scl->v.w *= 0.008f;

            msg.link.obj = xf;
            msg.link.ringParent = &g_scene_root;
            msg.link.parent = &g_root_mat;
            msg.link.n0 = &pos->base;
            msg.link.n1 = rot;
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
