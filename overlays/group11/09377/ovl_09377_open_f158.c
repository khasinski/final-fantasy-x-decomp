/* EE Battle-Effect Overlay: group 0x11, file 09377
 * .text: 0x01B0F158..0x01B0F550 (1 function).
 */
#include "p6_character_group.h"
#include "ovl_resident.h"

typedef struct {
    void *w00;
    void *w04;
    int w08;
} ArgPos;

extern void *D_01B00488;
extern int D_01B0048C;
extern u8 D_01B005B0[];
extern EgoIVec D_01B00610;
extern EgoStdMat D_01B00640;
extern EgoNode D_01B00868;
extern EgoNode D_01B00888;
extern EgoTgts64 D_01B008B0;
extern EgoGroupNodes64 D_01B030F0;
extern EgoStdMat D_01B048F0[64];
extern EgoNdPart D_01B09CF0[64];
extern EgoMotionSlot D_01B0DCF0[64];
extern struct HeapMgr D_01B192B0;
extern void *D_01B192DC;

extern int ego_chr_is_flying(int);
extern void EgoTgts64_init_random(EgoTgtsInit64 *);
extern void func_01B10BE8(void *);
extern void func_01B13C28(void *);
extern void func_01B14DB0(EgoStdMatInit *);
extern void func_01B16668(void *);
extern void func_01B166A0(EgoGroupMotion64 *);
extern void func_01B16F10(EgoPartArg *);
extern void EgoListItm_unlink(void *);

void boss_water_scene_task(EgoGroupCallback *arg)
{
    union {
        void *p[6];
        EgoTgtsInit64 grp;
        ArgPos pos;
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
        msg.grp.group = &D_01B008B0;
        msg.grp.parent = &D_01B00868;
        msg.grp.sourceId = D_01B0048C;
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
            EgoStdMat *xf = &D_01B048F0[i];
            EgoVec *pos = &D_01B030F0.pos[i];
            EgoVec *scl = &D_01B030F0.scl[i];
            EgoNdPart *ppp = &D_01B09CF0[i];
            EgoTgts64 *grp = &D_01B008B0;

            msg.p[0] = pos;
            msg.p[1] = &D_01B00868;
            func_01B13C28(&msg);

            msg.p[0] = scl;
            msg.p[1] = &D_01B00868;
            func_01B13C28(&msg);

            scl->v.x = 1.0f;
            scl->v.y = 1.0f;
            scl->v.z = 1.0f;
            scl->v.w = 1.0f;

            msg.link.obj = xf;
            msg.link.ringParent = &D_01B00868;
            msg.link.parent = &D_01B00640;
            msg.link.n0 = pos;
            msg.link.n1 = &D_01B00610;
            msg.link.n2 = scl;
            func_01B14DB0(&msg.link);
            xf->order = 1;

            if (ego_chr_is_flying(P6_GROUP_SLOT(grp, eff->index)->character.id) != 0) {
                msg.pos.w00 = P6_GROUP_SLOT(grp, eff->index);
                msg.pos.w04 = &pos->v;
                msg.pos.w08 = 0;
                func_01B10BE8(&msg);

                msg.part.obj = ppp;
                msg.part.parent = &D_01B00888;
                msg.part.transform = xf;
                msg.part.res = D_01B192DC;
                msg.part.heap = &D_01B192B0;
                msg.part.idx = 1;
                func_01B16F10(&msg.part);
            } else {
                msg.pos.w00 = P6_GROUP_SLOT(grp, eff->index);
                msg.pos.w04 = &pos->v;
                msg.pos.w08 = 1;
                func_01B10BE8(&msg);
                pos->v.y -= 0.2f;

                msg.part.obj = ppp;
                msg.part.parent = &D_01B00888;
                msg.part.transform = xf;
                msg.part.res = D_01B192DC;
                msg.part.heap = &D_01B192B0;
                msg.part.idx = 0;
                func_01B16F10(&msg.part);
            }

            msg.mot.obj = &D_01B0DCF0[eff->index];
            msg.mot.parent = &D_01B00868;
            msg.mot.data = D_01B005B0;
            msg.mot.transform = xf;
            msg.mot.resource = D_01B00488;
            msg.mot.mode = 0;
            func_01B166A0(&msg.mot);

            msg.p[0] = &D_01B0DCF0[eff->index];
            msg.p[1] = 0;
            func_01B16668(&msg);

            eff->frame = 0;
            eff->state++;
        }
        break;
    case 12:
        if (eff->frame > 20) {
            EgoTgts64 *grp = &D_01B008B0;
            MsSetDamage(D_01B0048C, P6_GROUP_SLOT(grp, eff->index)->character.id, 0);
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
