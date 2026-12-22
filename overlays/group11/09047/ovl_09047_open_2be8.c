/* EE Battle-Effect Overlay: group 0x11, file 09047
 * .text: 0x01B02BE8..0x01B02F34 (1 function).
 */
#include "p6_character_group.h"
#include "externs.h"

typedef struct {
    void *w00;
    void *w04;
    int w08;
    float f0C;
} ArgRot;

extern u8 D_01B00600[];
extern EgoIVec D_01B00660;
extern EgoStdMat D_01B00690;
extern EgoNode D_01B008B8;
extern EgoNode D_01B008D8;
extern EgoTgts D_01B00900;
extern EgoGroupNodes D_01B00E40;
extern EgoStdMat D_01B01140[8];
extern EgoNdPart D_01B01BC0[8];
extern EgoMotionSlot D_01B023C0[8];
extern struct HeapMgr D_01B0CC90;
extern void *D_01B0CCBC;

extern void EgoTgts_init(EgoTgtsInit *);
extern void func_01B03FB0(void *);
extern void func_01B04598(void *);
extern void func_01B07610(void *);
extern void func_01B08798(EgoStdMatInit *);
extern void func_01B0A050(void *);
extern void func_01B0A088(EgoGroupMotion *);
extern void func_01B0A8F8(EgoPartArg *);
extern void EgoListItm_unlink(EgoListItm **);

void func_01B02BE8(EgoTaskCall *arg)
{
    union {
        void *p[6];
        EgoTgtsInit grp;
        ArgRot rot;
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
        msg.grp.group = &D_01B00900;
        msg.grp.parent = &D_01B008B8;
        msg.grp.sourceId = D_01B004DC;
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
            EgoVec *pos = &D_01B00E40.pos[i];
            EgoVec *scl = &D_01B00E40.scl[i];
            EgoStdMat *xf = &D_01B01140[i];
            EgoNdPart *ppp = &D_01B01BC0[i];
            EgoTgts *grp = &D_01B00900;

            msg.p[0] = pos;
            msg.p[1] = &D_01B008B8;
            func_01B07610(&msg);

            msg.p[0] = P6_GROUP_SLOT(grp, eff->index);
            msg.p[1] = &pos->v;
            func_01B04598(&msg);
            pos->v.y += 12.5f;

            msg.p[0] = scl;
            msg.p[1] = &D_01B008B8;
            func_01B07610(&msg);

            msg.rot.w00 = P6_GROUP_SLOT(grp, eff->index);
            msg.rot.w04 = &scl->v;
            msg.rot.w08 = 0;
            msg.rot.f0C = 100.0f;
            func_01B03FB0(&msg);
            scl->v.w *= 0.2f;

            msg.link.obj = xf;
            msg.link.ringParent = &D_01B008B8;
            msg.link.parent = &D_01B00690;
            msg.link.n0 = pos;
            msg.link.n1 = &D_01B00660;
            msg.link.n2 = scl;
            func_01B08798(&msg.link);
            xf->order = 1;

            msg.part.obj = ppp;
            msg.part.parent = &D_01B008D8;
            msg.part.transform = xf;
            msg.part.res = D_01B0CCBC;
            msg.part.heap = &D_01B0CC90;
            msg.part.idx = 0;
            func_01B0A8F8(&msg.part);

            msg.mot.obj = &D_01B023C0[eff->index];
            msg.mot.parent = &D_01B008B8;
            msg.mot.transform = xf;
            msg.mot.data = D_01B00600;
            msg.mot.resource = D_01B004D8;
            msg.mot.mode = 0;
            func_01B0A088(&msg.mot);

            msg.p[0] = &D_01B023C0[eff->index];
            msg.p[1] = 0;
            func_01B0A050(&msg);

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
