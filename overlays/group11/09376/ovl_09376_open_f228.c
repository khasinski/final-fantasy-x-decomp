/* EE Battle-Effect Overlay: group 0x11, file 09376
 * .text: 0x01B0F228..0x01B0F558 (1 function).
 */
#include "p6_character_group.h"
#include "ovl_resident.h"

extern void *D_01B00550;
extern int D_01B00554;
extern u8 D_01B00680[];
extern EgoIVec D_01B006E0;
extern EgoStdMat D_01B00710;
extern EgoNode D_01B00938;
extern EgoNode D_01B00958;
extern EgoTgts64 D_01B00980;
extern EgoGroupNodes64 D_01B031C0;
extern EgoStdMat D_01B049C0[64];
extern EgoNdPart D_01B09DC0[64];
extern EgoMotionSlot D_01B0DDC0[64];
extern struct HeapMgr D_01B192B0;
extern void *D_01B192DC;

extern void EgoTgts64_init_random(EgoTgtsInit64 *);
extern void func_01B10BB8(void *);
extern void func_01B13C30(void *);
extern void func_01B14DB8(EgoStdMatInit *);
extern void func_01B16670(void *);
extern void func_01B166A8(EgoGroupMotion64 *);
extern void func_01B16F18(EgoPartArg *);
extern void EgoListItm_unlink(void *);

void boss_thunder_scene_task(EgoGroupCallback *arg)
{
    union {
        void *p[6];
        EgoTgtsInit64 grp;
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
        msg.grp.group = &D_01B00980;
        msg.grp.parent = &D_01B00938;
        msg.grp.sourceId = D_01B00554;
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
            EgoTgts64 *grp = &D_01B00980;
            EgoStdMat *xf = &D_01B049C0[i];
            EgoVec *pos = &D_01B031C0.pos[i];
            EgoVec *scl = &D_01B031C0.scl[i];
            EgoNdPart *ppp = &D_01B09DC0[i];

            MsSetDamage(D_01B00554, P6_GROUP_SLOT(grp, i)->character.id, 0);

            msg.p[0] = pos;
            msg.p[1] = &D_01B00938;
            func_01B13C30(&msg);

            msg.p[0] = P6_GROUP_SLOT(grp, eff->index);
            msg.p[1] = &pos->v;
            func_01B10BB8(&msg);

            msg.p[0] = scl;
            msg.p[1] = &D_01B00938;
            func_01B13C30(&msg);

            scl->v.x = 1.0f;
            scl->v.y = 1.0f;
            scl->v.z = 1.0f;
            scl->v.w = 0.3f;

            msg.link.obj = xf;
            msg.link.ringParent = &D_01B00938;
            msg.link.parent = &D_01B00710;
            msg.link.n0 = pos;
            msg.link.n1 = &D_01B006E0;
            msg.link.n2 = scl;
            func_01B14DB8(&msg.link);
            xf->order = 1;

            msg.part.obj = ppp;
            msg.part.parent = &D_01B00958;
            msg.part.transform = xf;
            msg.part.res = D_01B192DC;
            msg.part.heap = &D_01B192B0;
            msg.part.idx = 0;
            func_01B16F18(&msg.part);

            msg.mot.obj = &D_01B0DDC0[eff->index];
            msg.mot.parent = &D_01B00938;
            msg.mot.data = D_01B00680;
            msg.mot.transform = xf;
            msg.mot.resource = D_01B00550;
            msg.mot.mode = 0;
            func_01B166A8(&msg.mot);

            msg.p[0] = &D_01B0DDC0[eff->index];
            msg.p[1] = 0;
            func_01B16670(&msg);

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
