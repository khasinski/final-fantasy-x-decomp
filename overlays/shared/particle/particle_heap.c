#include "particle_bindings.h"
#include "shared/script/opus/runtime.h"

extern PartPointers g_part_pointers;
extern HeapMgr g_particle_heap_mgr;

void opus_ovl_part_init_heap(OpusPool *pool)
{
    HeapMgr *m = &g_particle_heap_mgr;

    if (m->res == 0) {
        pppInitEnv(m, 0, pool->buffer, pool->bufferSize);
        if (g_OpDebugMode != 0) {
            op_heap_display_set_heap(m, 0x8003);
        }
    }
}

void opus_ovl_part_bind_data(ScriptWork *work, void *context)
{
    bindPartData(&g_part_pointers, work, context);
}
