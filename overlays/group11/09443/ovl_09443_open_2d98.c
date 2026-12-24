/* EE Battle-Effect Overlay: group 0x11, file 09443
 * .text: 0x01B02D98..0x01B0327C (1 function).
 */
#include "p6_character_group.h"
#include "model_light_fade.h"
#include "ovl_resident.h"

extern void *g_effect_oef2;
extern int g_effect_id;
extern int g_caster_id;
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
extern ModelLight g_bg_light;
extern struct HeapMgr g_particle_heap_mgr;
extern void *g_particle_cfg;

extern int ego_chr_is_flying(int);
extern void EgoTgts_init(EgoTgtsInit *);
extern void EgoChr_get_optpos17_thunk(void *);
extern void EgoChr_get_optpos17_grounded_thunk(void *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoVec_init(void *);
extern void EgoStdMat_init(EgoStdMatInit *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(EgoGroupMotion *);
extern void EgoNdPart_init(EgoPartArg *);
extern void EgoListItm_unlink(void *);

void panacea_scene_task(EgoGroupCallback *callback)
{
    union {
        void *p[6];
        EgoTgtsInit grp;
        EgoGroupFade fade;
        EgoStdMatInit link;
        EgoPartArg part;
        EgoGroupMotion mot;
    } msg;
    EgoGroupEffect *eff = callback->effect;
    ModelLight *light = &g_bg_light;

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

        msg.p[0] = light;
        msg.p[1] = &g_effect_root;
        EgoBgVal_init(&msg);
        light->factors[3] = 0.5f;
        light->factors[2] = 0.5f;
        light->factors[1] = 0.5f;
        light->factors[0] = 0.5f;
        light->color[2] = 0.5f;
        light->color[1] = 0.5f;
        light->color[0] = 0.5f;
        msg.fade.obj = light;
        msg.fade.mode = 0;
        msg.fade.step = 0.1f;
        EgoBgVal_start_fade(&msg);

        eff->state = 10;
        /* fallthrough */
    case 10:
        eff->frame = 100;
        eff->state++;
        eff->index = 0;
        /* fallthrough */
    case 11:
        if (eff->frame > 25) {
            int i = eff->index;
            EgoTgts *grp = &g_target_group;
            EgoVec *pos = &g_target_part_vecs.pos[i];
            EgoVec *scl = &g_target_part_vecs.scl[i];
            EgoStdMat *xf = &g_target_part_mats[i];
            EgoNdPart *ppp = &g_target_parts[i];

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

            if (ego_chr_is_flying(P6_GROUP_SLOT(grp, eff->index)->character.id)) {
                msg.p[0] = P6_GROUP_SLOT(grp, eff->index);
                msg.p[1] = &pos->v;
                EgoChr_get_optpos17_thunk(&msg);
                pos->v.w = 1.0f;

                msg.part.obj = ppp;
                msg.part.parent = &g_effect_root;
                msg.part.transform = xf;
                msg.part.res = g_particle_cfg;
                msg.part.heap = &g_particle_heap_mgr;
                msg.part.idx = 1;
                EgoNdPart_init(&msg.part);
            } else {
                msg.p[0] = P6_GROUP_SLOT(grp, eff->index);
                msg.p[1] = &pos->v;
                msg.p[2] = (void *)1;
                EgoChr_get_optpos17_grounded_thunk(&msg);
                pos->v.y -= 0.2f;
                pos->v.w = 1.0f;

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
            msg.mot.transform = xf;
            msg.mot.data = g_root_pos;
            msg.mot.resource = g_effect_oef2;
            msg.mot.mode = 0;
            EgoSe_init(&msg.mot);

            msg.p[0] = &g_target_ses[eff->index];
            msg.p[1] = 0;
            EgoSe_start_thunk(&msg);

            eff->state++;
            eff->frame = 0;
        }
        break;
    case 12:
        if (eff->frame > 20) {
            EgoTgts *grp = &g_target_group;
            MsSetDamage(g_caster_id, P6_GROUP_SLOT(grp, eff->index)->character.id, 0);
            eff->index++;
            if (eff->index >= grp->count) {
                eff->state++;
            } else {
                eff->state--;
            }
        }
        break;
    case 13:
        if (eff->frame > 80) {
            light->factors[3] = 1.0f;
            light->factors[2] = 1.0f;
            light->factors[1] = 1.0f;
            light->factors[0] = 1.0f;
            light->color[2] = 1.0f;
            light->color[1] = 1.0f;
            light->color[0] = 1.0f;
            msg.fade.obj = light;
            msg.fade.mode = 0;
            msg.fade.step = 0.025f;
            msg.fade.value = 1.0f;
            EgoBgVal_start_fade_with_threshold(&msg);
            eff->state = 10000;
        }
        break;
    case 10000:
        {
            void *end_msg[1];
            end_msg[0] = callback->task;
            EgoListItm_unlink(end_msg);
        }
        break;
    }
    eff->frame++;
}
