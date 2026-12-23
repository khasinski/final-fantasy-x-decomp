#include "common.h"

extern void func_01B07578(void *);
extern void ego_vec3_add(void *, void *, void *);

typedef struct {
    u8 pad00[0x20];
    float unk20[4];
} Sub71D8B;

typedef struct {
    u8 pad00[0x14];
    Sub71D8B *unk14;
    u8 pad18[0x08];
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
} Sub71D8A;

typedef struct {
    Sub71D8A *unk00;
    u8 unk04;
} Arg71D8;

void EgoVecThrow_visit(register Arg71D8 *a0) {
    func_01B07578(a0);
    if (!(a0->unk04 & 1)) {
        return;
    }
    {
        Sub71D8A *p0 = a0->unk00;
        Sub71D8B *p1 = p0->unk14;
        ego_vec3_add(p1->unk20, p1->unk20, &p0->unk20);
        p0->unk24 = p0->unk24 + p0->unk30;
    }
}
