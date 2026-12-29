#ifndef OVL_PARTICLE_SLOT_H
#define OVL_PARTICLE_SLOT_H

#include "shared/script/opus/runtime.h"

/* Prepares the programs of a configuration with their operators; returns the configuration. */
static inline HeapCfg *InitSlotData(HeapCfg *cfg, T6_PrOps *ops)
{
    _pppInitData(cfg, ops);
    return cfg;
}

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
        InitSlotData((owner)->u.cfg, PARTICLE_SLOT(callbacks, offset)); \
    } \
}

#endif
