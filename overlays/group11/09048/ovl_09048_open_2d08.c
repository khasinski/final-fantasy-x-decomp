/* EE Battle-Effect Overlay: group 0x11, file 09048
 * .text: 0x01B02D08..0x01B03054 (1 function).
 */
#include "p6_character_group.h"

#include "ovl_msg_types.h"
extern void *D_01B004D8;
extern int D_01B004DC;
extern u8 D_01B00600[];
extern EgoIVec D_01B00660;
extern EgoStdMat D_01B00690;
extern EgoNode D_01B008B8;
extern EgoNode D_01B008D8;
extern EgoTgts D_01B00900;
extern EgoVec D_01B00E40[8];
extern EgoPosNode50 D_01B00FC0[8];
extern EgoStdMat D_01B01240[8];
extern EgoNdPart D_01B01CC0[8];
extern EgoMotionSlot D_01B024C0[8];
extern struct HeapMgr D_01B0D820;
extern void *D_01B0D84C;

extern void EgoTgts_init(EgoTgtsInit *);
extern void func_01B040D0(void *);
extern void func_01B07730(void *);
extern void func_01B07C00(void *);
extern void func_01B09328(EgoStdMatInit *);
extern void func_01B0ABE0(void *);
extern void func_01B0AC18(EgoGroupMotion *);
extern void func_01B0B488(EgoPartArg *);
extern void EgoListItm_unlink(void *);

void func_01B02D08(EgoGroupCallback *arg)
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
        msg.grp.group = &D_01B00900;
        msg.grp.parent = &D_01B008B8;
        msg.grp.sourceId = D_01B004DC;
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
        if (eff->frame > 15) {
            int i = eff->index;
            EgoTgts *grp = &D_01B00900;
            EgoPosNode50 *pos = &D_01B00FC0[i];
            EgoStdMat *xf = &D_01B01240[i];
            EgoVec *scl = &D_01B00E40[i];
            EgoNdPart *ppp = &D_01B01CC0[i];

            msg.p[0] = pos;
            msg.p[1] = &D_01B008B8;
            msg.p[2] = P6_GROUP_SLOT(grp, i);
            func_01B07C00(&msg);
            pos->mode = 3;
            pos->off_y = -2.5f;

            msg.p[0] = scl;
            msg.p[1] = &D_01B008B8;
            func_01B07730(&msg);

            msg.rot.w00 = P6_GROUP_SLOT(grp, eff->index);
            msg.rot.w04 = &scl->v;
            msg.rot.f08 = 1.0f;
            msg.rot.f0C = 20.0f;
            func_01B040D0(&msg);
            scl->v.w *= 0.135f;

            msg.link.obj = xf;
            msg.link.ringParent = &D_01B008B8;
            msg.link.parent = &D_01B00690;
            msg.link.n0 = &pos->position;
            msg.link.n1 = &D_01B00660;
            msg.link.n2 = scl;
            func_01B09328(&msg.link);
            xf->order = 1;

            msg.part.obj = ppp;
            msg.part.parent = &D_01B008D8;
            msg.part.transform = xf;
            msg.part.res = D_01B0D84C;
            msg.part.heap = &D_01B0D820;
            msg.part.idx = 0;
            func_01B0B488(&msg.part);

            msg.mot.obj = &D_01B024C0[eff->index];
            msg.mot.parent = &D_01B008B8;
            msg.mot.transform = xf;
            msg.mot.data = D_01B00600;
            msg.mot.resource = D_01B004D8;
            msg.mot.mode = 0;
            func_01B0AC18(&msg.mot);

            msg.p[0] = &D_01B024C0[eff->index];
            msg.p[1] = 0;
            func_01B0ABE0(&msg);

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
