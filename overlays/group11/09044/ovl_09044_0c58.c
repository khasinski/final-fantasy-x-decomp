#include "particle_bindings.h"
#include "v6_runtime.h"

extern PartPointers D_01B00260;
extern HeapMgr D_01B0BEB0;

void func_01B00C58(OvlR6Obj *o)
{
    HeapMgr *m = &D_01B0BEB0;

    if (m->res == 0) {
        pppInitEnv(m, 0, o->heapBuffer, o->heapSize);
        if (g_OpDebugMode != 0) {
            op_heap_display_set_heap((int)m, 0x8003);
        }
    }
}

void func_01B00CC0(ScriptWork *work, void *context)
{
    bindPartData(&D_01B00260, work, context);
}
