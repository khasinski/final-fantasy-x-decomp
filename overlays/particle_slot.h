#ifndef OVL_PARTICLE_SLOT_H
#define OVL_PARTICLE_SLOT_H

#include "v6_runtime.h"

/* The V6 controllers store configurations and particle callbacks in parallel tables.
 * Each overlay has its own tables, lookup routine and active heap record. */
#define PARTICLE_SLOT(table, offset) (*(typeof(*(table)) *)((char *)(table) + (offset)))
#define INIT_PARTICLE_SLOT(owner, heap, lookup, configs, callbacks) { \
    HeapCfg *cfg; \
    /* DEBT(REG): keep the signed lookup in v1 across the offset calculation. */ \
    register int slot __asm__("$3"); \
    unsigned offset; \
    cfg = (owner)->u.cfg; \
    BindParticleResources(&(heap), cfg); \
    g_PppCurrentHeapMgr = &(heap); \
    slot = lookup((owner)->u.cfg); \
    offset = (unsigned)slot * sizeof(*(configs)); \
    if (slot >= 0 && PARTICLE_SLOT(configs, offset) == 0) { \
        PARTICLE_SLOT(configs, offset) = (owner)->u.cfg; \
        _pppInitData((owner)->u.cfg, PARTICLE_SLOT(callbacks, offset)); \
        __asm__(""); /* DEBT(ORDER): keep the shared epilogue after the call. */ \
    } \
}

#endif
