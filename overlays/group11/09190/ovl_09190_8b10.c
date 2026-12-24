#include "common.h"

typedef struct {
    u8 pad00[0x2C];
    float f2C;
    u8 pad30[0xC];
    void *p3C;
} Obj8B10;

typedef struct {
    Obj8B10 *obj;
    void *p4;
    void *p8;
} Arg8B10;

extern void EgoNode_attach(Arg8B10 *);

void EgoOfsVec_init_base(register Arg8B10 *a)
{
    EgoNode_attach(a);
    a->obj->p3C = a->p8;
    a->obj->f2C = 1.0f;
}
