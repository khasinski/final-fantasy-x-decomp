#include "opus_runtime.h"

extern T6_PrOps *g_particle_prop_ops_tbl[];
extern HeapCfg *g_particle_cfgs[64];
extern HeapMgr g_particle_heap_mgr;

int opus_ovl_part_find_cfg(void *target);

/* Counterpart of op_part_fp_init for the particles of an overlay. Called through the pool callbacks, which return int;
 * the value is left open after the first test (compare OpusPoolCallbacks in ffx/types_op.h). */
#ifdef FFX_EFFECT_DEBUG_COPY
void opus_ovl_part_init_slot(ScriptSub *o)
#else
int opus_ovl_part_init_slot(ScriptSub *o)
#endif
{
    HeapCfg *c = o->data.particle.config;
#ifndef FFX_EFFECT_DEBUG_COPY
    int slot;
#endif

    BindParticleResources(&g_particle_heap_mgr, c);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
#ifdef FFX_EFFECT_DEBUG_COPY
    opus_ovl_part_find_cfg(o->data.particle.config);
#else
    slot = opus_ovl_part_find_cfg(o->data.particle.config);
    if (slot < 0) {
        return slot;
    }
    if (g_particle_cfgs[slot] == 0) {
        g_particle_cfgs[slot] = o->data.particle.config;
        _pppInitData(o->data.particle.config, g_particle_prop_ops_tbl[slot]);
    }
#endif
}
