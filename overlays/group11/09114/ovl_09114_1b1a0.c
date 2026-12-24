#include "../../transform_node_init.h"

typedef struct { u8 pad[300]; int f12c; u8 pad2[16]; void *f140; void *f144; void *f148; u8 f14c; } Obj_09114_1b1a0;
extern void EgoMat_init_base(void *);
extern void ego_stub_return_arg(void *);
void EgoBoneMat_init_base(register TransformNodeInit *a0) {
    Obj_09114_1b1a0 *p = (Obj_09114_1b1a0 *)a0->object;
    EgoMat_init_base(a0);
    ego_stub_return_arg(a0->position);
    ego_stub_return_arg(a0->rotation);
    ego_stub_return_arg(a0->scale);
    p->f140 = a0->position;
    p->f148 = a0->rotation;
    p->f144 = a0->scale;
    p->f12c = 0;
    p->f14c = 0;
}
