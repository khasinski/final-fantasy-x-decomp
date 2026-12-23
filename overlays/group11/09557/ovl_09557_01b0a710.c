#include "common.h"

typedef struct ObjA710 {
    u8 pad00[0x38];
    int f38;
} ObjA710;

typedef struct ArgA710 {
    ObjA710 *obj;
} ArgA710;

extern void EgoNode_attach(ArgA710 *);

void EgoVecGdHit_init(register ArgA710 *s0)
{
    EgoNode_attach(s0);
    s0->obj->f38 = 0;
}
