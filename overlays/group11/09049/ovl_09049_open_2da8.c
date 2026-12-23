/* EE Battle-Effect Overlay: group 0x11, file 09049
 * .text: 0x01B02DA8..0x01B030F8 (1 function).
 */
#include "p6_character_group.h"

#include "ovl_msg_types.h"
extern void *D_01B00578;
extern int D_01B0057C;
extern u8 D_01B006A0[];
extern EgoIVec D_01B00700;
extern EgoStdMat D_01B00730;
extern EgoNode D_01B00958;
extern EgoNode D_01B00978;
extern EgoTgts D_01B009A0;
extern EgoVec D_01B00EE0[8];
extern EgoPosNode50 D_01B01060[8];
extern EgoStdMat D_01B012E0[8];
extern EgoNdPart D_01B01D60[8];
extern EgoMotionSlot D_01B02560[8];
extern struct HeapMgr D_01B0D8C0;
extern void *D_01B0D8EC;

extern void EgoTgts_init(EgoTgtsInit *);
extern void func_01B04170(void *);
extern void func_01B077D0(void *);
extern void func_01B07CA0(void *);
extern void func_01B093C8(EgoStdMatInit *);
extern void func_01B0AC80(void *);
extern void func_01B0ACB8(EgoGroupMotion *);
extern void func_01B0B528(EgoPartArg *);
extern void EgoListItm_unlink(void *);

void reflex_scene_task(EgoGroupCallback *arg)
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
        msg.grp.group = &D_01B009A0;
        msg.grp.parent = &D_01B00958;
        msg.grp.sourceId = D_01B0057C;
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
            int i = eff->index;
            EgoTgts *grp = &D_01B009A0;
            EgoPosNode50 *pos = &D_01B01060[i];
            EgoStdMat *xf = &D_01B012E0[i];
            EgoVec *scl = &D_01B00EE0[i];
            EgoNdPart *ppp = &D_01B01D60[i];

            msg.p[0] = pos;
            msg.p[1] = &D_01B00958;
            msg.p[2] = P6_GROUP_SLOT(grp, i);
            func_01B07CA0(&msg);
            pos->mode = 3;
            pos->off_y = -3.7f;

            msg.p[0] = scl;
            msg.p[1] = &D_01B00958;
            func_01B077D0(&msg);

            msg.rot.w00 = P6_GROUP_SLOT(grp, eff->index);
            msg.rot.w04 = &scl->v;
            msg.rot.f08 = 1.0f;
            msg.rot.f0C = 20.0f;
            func_01B04170(&msg);
            scl->v.w *= 0.135f;

            msg.link.obj = xf;
            msg.link.ringParent = &D_01B00958;
            msg.link.parent = &D_01B00730;
            msg.link.n0 = &pos->position;
            msg.link.n1 = &D_01B00700;
            msg.link.n2 = scl;
            func_01B093C8(&msg.link);
            xf->order = 1;

            msg.part.obj = ppp;
            msg.part.parent = &D_01B00978;
            msg.part.transform = xf;
            msg.part.res = D_01B0D8EC;
            msg.part.heap = &D_01B0D8C0;
            msg.part.idx = 0;
            func_01B0B528(&msg.part);

            msg.mot.obj = &D_01B02560[eff->index];
            msg.mot.parent = &D_01B00958;
            msg.mot.transform = xf;
            msg.mot.data = D_01B006A0;
            msg.mot.resource = D_01B00578;
            msg.mot.mode = 0;
            func_01B0ACB8(&msg.mot);

            msg.p[0] = &D_01B02560[eff->index];
            msg.p[1] = 0;
            func_01B0AC80(&msg);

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
