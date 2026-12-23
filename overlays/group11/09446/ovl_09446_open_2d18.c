/* EE Battle-Effect Overlay: group 0x11, file 09446
 * .text: 0x01B02D18..0x01B0315C (1 function).
 */
#include "p6_character_group.h"
#include "ovl_resident.h"

extern void *D_01B00528;
extern int D_01B0052C;
extern int D_01B00530;
extern u8 D_01B00650[];
extern EgoIVec D_01B006B0;
extern EgoStdMat D_01B006E0;
extern EgoNode D_01B00908;
extern EgoNode D_01B00928;
extern EgoTgts D_01B00950;
extern EgoGroupNodes D_01B00E90;
extern EgoStdMat D_01B01190[8];
extern EgoNdPart D_01B01C10[8];
extern EgoMotionSlot D_01B02410[8];
extern EgoFadeObj D_01B025D0;
extern struct HeapMgr D_01B0DB70;
extern void *D_01B0DB9C;

extern void EgoTgts_init(EgoTgtsInit *);
extern void func_01B047C0(void *);
extern void func_01B07838(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void func_01B084F0(void *);
extern void func_01B09678(EgoStdMatInit *);
extern void func_01B0AF30(void *);
extern void func_01B0AF68(EgoGroupMotion *);
extern void func_01B0B7D8(EgoPartArg *);
extern void EgoListItm_unlink(void *);

void nul_all_scene_task(EgoGroupCallback *arg)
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
    EgoFadeObj *fade = &D_01B025D0;

    eff->elapsed += 1.0f / 30.0f;
    eff->elapsed20 += 1.0f / 30.0f;
    eff->frame++;

    switch (eff->state) {
    case 0:
        msg.grp.group = &D_01B00950;
        msg.grp.parent = &D_01B00908;
        msg.grp.sourceId = D_01B0052C;
        msg.grp.context = 0;
        msg.grp.flags = 0;
        EgoTgts_init(&msg.grp);

        msg.p[0] = fade;
        msg.p[1] = &D_01B00928;
        func_01B07838(&msg);
        fade->f6C = 0.5f;
        fade->f68 = 0.5f;
        fade->f64 = 0.5f;
        fade->f60 = 0.5f;
        fade->f38 = 0.5f;
        fade->f34 = 0.5f;
        fade->f30 = 0.5f;
        msg.fade.obj = fade;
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
            EgoTgts *grp = &D_01B00950;
            EgoVec *pos = &D_01B00E90.pos[i];
            EgoVec *scl = &D_01B00E90.scl[i];
            EgoStdMat *xf = &D_01B01190[i];
            EgoNdPart *ppp = &D_01B01C10[i];

            msg.p[0] = pos;
            msg.p[1] = &D_01B00908;
            func_01B084F0(&msg);

            msg.p[0] = P6_GROUP_SLOT(grp, eff->index);
            msg.p[1] = &pos->v;
            func_01B047C0(&msg);
            pos->v.w = 1.0f;

            msg.p[0] = scl;
            msg.p[1] = &D_01B00908;
            func_01B084F0(&msg);
            scl->v.x = 1.0f;
            scl->v.y = 1.0f;
            scl->v.z = 1.0f;
            scl->v.w = 0.17f;

            msg.link.obj = xf;
            msg.link.ringParent = &D_01B00908;
            msg.link.parent = &D_01B006E0;
            msg.link.n0 = pos;
            msg.link.n1 = &D_01B006B0;
            msg.link.n2 = scl;
            func_01B09678(&msg.link);
            xf->order = 1;

            msg.part.obj = ppp;
            msg.part.parent = &D_01B00928;
            msg.part.transform = xf;
            msg.part.res = D_01B0DB9C;
            msg.part.heap = &D_01B0DB70;
            msg.part.idx = 0;
            func_01B0B7D8(&msg.part);

            msg.mot.obj = &D_01B02410[eff->index];
            msg.mot.parent = &D_01B00908;
            msg.mot.transform = xf;
            msg.mot.data = D_01B00650;
            msg.mot.resource = D_01B00528;
            msg.mot.mode = 0;
            func_01B0AF68(&msg.mot);

            msg.p[0] = &D_01B02410[eff->index];
            msg.p[1] = 0;
            func_01B0AF30(&msg);

            eff->state++;
            eff->frame = 0;
        }
        break;
    case 12:
        if (eff->frame > 20) {
            EgoTgts *grp = &D_01B00950;
            MsSetDamage(D_01B00530, P6_GROUP_SLOT(grp, eff->index)->character.id, 0);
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
            fade->f6C = 1.0f;
            fade->f68 = 1.0f;
            fade->f64 = 1.0f;
            fade->f60 = 1.0f;
            fade->f38 = 1.0f;
            fade->f34 = 1.0f;
            fade->f30 = 1.0f;
            msg.fade.obj = fade;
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
            end_msg[0] = arg->task;
            EgoListItm_unlink(end_msg);
        }
        break;
    }
    eff->frame++;
}
