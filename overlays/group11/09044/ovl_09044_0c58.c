#include "particle_bindings.h"
#include "v6_runtime.h"

extern PartPointers D_01B00260;
extern HeapMgr D_01B0BEB0;

void opus_ovl_part_init_heap(OvlR6Obj *o)
{
    HeapMgr *m = &D_01B0BEB0;

    if (m->res == 0) {
        pppInitEnv(m, 0, o->heapBuffer, o->heapSize);
        if (g_OpDebugMode != 0) {
            op_heap_display_set_heap(m, 0x8003);
        }
    }
}

void opus_ovl_part_bind_data(ScriptWork *work, void *context)
{
    bindPartData(&D_01B00260, work, context);
}
