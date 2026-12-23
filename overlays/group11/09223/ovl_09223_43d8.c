#include "common.h"
#include "p6_overlay.h"
#include "ovl_resident.h"
#include "externs.h"

extern s32 D_01B004DC;
extern s32 D_01B004E0[];

typedef struct {
    u8 pad00[0x18];
    float f18;          /* 0x018 */
    s16 state;          /* 0x01C */
    s16 flag;           /* 0x01E */
    u8 pad20[0x1D0];
    float f1F0;         /* 0x1F0 */
    float f1F4;         /* 0x1F4 */
    float f1F8;         /* 0x1F8 */
    u8 pad1FC[0x14];
    float f210[4];      /* 0x210 */
    EgoNdPart part;     /* 0x220 */
    EgoVec pos;         /* 0x320 (v at 0x340) */
    EgoStdMat mat;      /* 0x350 */
} Obj43D8;

typedef struct {
    EgoTask *unk00;
    Obj43D8 *unk04;
} Arg43D8;

static __inline__ void call_EgoVec_init(EgoVec *obj, EgoNode *parent) {
    struct {
        EgoVec *obj;
        EgoNode *parent;
    } m;
    m.obj = obj;
    m.parent = parent;
    func_01B05C60(&m);
}

static __inline__ void call_EgoStdMat_init(
    EgoStdMat *obj, EgoNode *ring, EgoStdMat *parent,
    EgoVec *pos, EgoIVec *rot, EgoVec *scl
) {
    struct {
        EgoStdMat *obj;
        EgoNode *ring;
        EgoStdMat *parent;
        EgoVec *pos;
        EgoIVec *rot;
        EgoVec *scl;
    } m;
    m.obj = obj;
    m.ring = ring;
    m.parent = parent;
    m.pos = pos;
    m.rot = rot;
    m.scl = scl;
    func_01B08CB0(&m);
}

static __inline__ void call_EgoNdPart_init(
    EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform,
    EgoPartRes *res, struct HeapMgr *heap, int idx
) {
    EgoPartArg m;
    m.obj = obj;
    m.parent = parent;
    m.transform = transform;
    m.res = res;
    m.heap = heap;
    m.idx = idx;
    func_01B0AE10(&m);
}

static __inline__ void call_EgoListItm_unlink(EgoTask *obj) {
    EgoTask *m = obj;
    EgoListItm_unlink(&m);
}

void seed_burst_seed_task(Arg43D8 *a0) {
    u8 pad[0x30];
    Obj43D8 *s4 = a0->unk04;
    (void)pad;

    s4->f18 += 1.0f / 30.0f;
    if (s4->f18 >= 1.0f) {
        s4->state = 1;
    }
    switch (s4->state) {
        case 0:
            if (s4->f18 < 0.02f) {
                break;
            }
            if (s4->flag != 0) {
                if (D_01B00E14 == 0) {
                    MsSetDamage(D_01B004EC, -5, 0);
                }
            } else if (D_01B00E14 != 0) {
                if (D_01B004DC == 0) {
                    MsSetDamage(D_01B004EC, -5, 0);
                    D_01B004DC++;
                }
            } else {
                MsDamageSetMotion(D_01B004F8, D_01B004E0[MsRnd() & 1], 1);
            }
            if (D_01B00E14 == 0) {
                call_EgoVec_init(&s4->pos, (EgoNode *)D_01B008C8);
                sceVu0CopyVector(&s4->pos.v.x, s4->f210);
                call_EgoStdMat_init(
                    &s4->mat, (EgoNode *)D_01B008C8, (EgoStdMat *)D_01B006A0,
                    &s4->pos, (EgoIVec *)D_01B00DE0, (EgoVec *)D_01B00DB0
                );
                call_EgoNdPart_init(
                    &s4->part, (EgoNode *)D_01B008E8, &s4->mat,
                    (EgoPartRes *)D_01B0D1F4, (struct HeapMgr *)D_01B0D1C8, 0
                );
            }
            s4->f1F0 *= -0.01f;
            s4->f1F8 *= -0.01f;
            s4->state = 1;
            /* fallthrough */
        case 1:
            call_EgoListItm_unlink(a0->unk00);
            break;
    }
}
