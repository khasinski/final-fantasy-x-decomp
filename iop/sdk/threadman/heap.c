/* THREADMAN: kernel object allocation */
#include "thcommon.h"

void *heap_alloc(int tag, u32 bytes)
{
    struct object *obj;

    obj = AllocHeapMemory(thctx.heap, bytes);
    if (obj) {
        memset(obj, 0, bytes);
        obj->tag = tag;
    }
    return obj;
}

int heap_free(void *obj)
{
    ((struct object *)obj)->tag = 0;
    return FreeHeapMemory(thctx.heap, obj);
}
