#include "../../transform_node_init.h"

typedef struct { u8 pad[300]; int f12c; u8 pad2[16]; void *f140; void *f144; void *f148; u8 f14c; } Obj_09114_1b1a0;
extern void fn_ovl_1b640(void *);
extern void fn_ovl_1b618(void *);
void EgoBoneMat_init(register TransformNodeInit *a0) {
    Obj_09114_1b1a0 *p = (Obj_09114_1b1a0 *)a0->object;
    fn_ovl_1b640(a0);
    fn_ovl_1b618(a0->position);
    fn_ovl_1b618(a0->rotation);
    fn_ovl_1b618(a0->scale);
    p->f140 = a0->position;
    p->f148 = a0->rotation;
    p->f144 = a0->scale;
    p->f12c = 0;
    p->f14c = 0;
}
