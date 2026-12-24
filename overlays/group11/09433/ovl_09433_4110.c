#include "p6_attach.h"

extern EgoClass g_ego_anc_bld_class; /* EgoAncBld */

typedef struct {
    EgoRing ring;
    u8 pad38[0x18];
    EgoNode *source; /* 0x50 */
    u8 pad54[0x0C];
    u32 w60; /* 0x60 */
    u32 w64; /* 0x64 */
    u8 pad68[0x08];
    u8 storage[1]; /* 0x70 */
} Obj4110;

typedef struct {
    Obj4110 *obj; /* 0x00 */
    EgoNode *parent; /* 0x04 */
    u8 *storage; /* 0x08 */
    u16 capacity; /* 0x0C */
    u16 stride; /* 0x0E */
    EgoNode *source; /* 0x10 */
} Arg4110;

void EgoAncBld_init_source(Arg4110 *a)
{
    Obj4110 *o = a->obj;
    EgoNode *p = a->parent;

    o->ring.node.klass = &g_ego_anc_bld_class;
    a->capacity = 0x80;
    a->storage = o->storage;
    a->stride = 0x40;

    EgoLinkChild(&o->ring.node, p);
    a->obj->ring.capacity = a->capacity;
    a->obj->ring.storage = a->storage;
    a->obj->ring.stride = a->stride;
    a->obj->ring.readIndex = 0;
    a->obj->ring.usedCount = 0;
    a->obj->ring.writeIndex = 0;

    o->source = a->source;
    o->w60 = 0;
    o->w64 = 0;
}
