#include "p6_overlay.h"

#include "ovl_resident.h"
#include "externs.h"
extern void seed_burst_seed_start(void *, void *, void *, s32);


typedef struct {
    u8 pad00[0x18];
    float unk18;
    float unk1C;
    u16 unk20;
    u8 pad22[0x0E];
    EgoNdPart arr30[8];
    u8 pad830[0x20];
    u8 unk850[0x40];
    EgoStdMat unk890;
    u8 unk9E0[0x10];
    u8 arr9F0[8][0x4A0];
} Sub4768;

typedef struct {
    EgoListItm *unk00;
    Sub4768 *unk04;
} Arg4768;

static __inline__ void start_particle(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg p;
    p.obj = obj;
    p.parent = parent;
    p.transform = transform;
    p.res = res;
    p.heap = heap;
    p.idx = idx;
    func_01B0AE10(&p);
}

void seed_burst_volley_task(Arg4768 *a0) {
    float vec[4];
    EgoListItm *p2;
    Sub4768 *s0 = a0->unk04;

    s0->unk18 += 1.0f / 30.0f;
    if (s0->unk18 >= s0->unk1C) {
        start_particle(&s0->arr30[s0->unk20], (EgoNode *)D_01B008E8, &s0->unk890, (EgoPartRes *)D_01B0D1F4, (struct HeapMgr *)D_01B0D1C8, 1);

        sceVu0CopyVector(vec, s0->unk9E0);
        vec[0] += (frnd() - 1.0f) * 4.0f - 2.0f;
        vec[1] += (frnd() - 1.0f) * 4.0f - 2.0f;
        vec[2] += (frnd() - 1.0f) * 4.0f - 2.0f;
        seed_burst_seed_start(s0->arr9F0[s0->unk20], s0->unk850, vec, s0->unk20 >= 7);
        if (++s0->unk20 >= 8) {
            p2 = a0->unk00;
            EgoListItm_unlink(&p2);
        }
        s0->unk1C += 0.2f;
    }
}
