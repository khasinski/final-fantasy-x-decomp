#ifndef FFX_PARTICLE_RUNTIME_H
#define FFX_PARTICLE_RUNTIME_H

#include "ffx/types.h"

/* Switching a particle set preserves both allocation lists. */
static inline void BindParticleResources(HeapMgr *heap, HeapCfg *config)
{
    heap->res = DISC_PTR(struct T6_LtRes, config->res);
    heap->tbl = DISC_PTR(DISC_WORD(ShapeAnimation), config->tbl);
    heap->grp = DISC_PTR(struct T6_LtGrp, config->grp);
}

extern HeapMgr *g_PppCurrentHeapMgr;

static inline void SelectParticleHeap(HeapMgr *heap)
{
    HeapMgr **active = &g_PppCurrentHeapMgr;
    *active = heap;
}

/* The colour channels use 4.12 fixed point. Fades test the signed
 * result so that a step past zero also ends the effect. */
static inline s16 FadeParticleAlpha(Slot80 *slot, int step)
{
    *(s16 *)&slot->scale[3] -= step;
    return (s16)slot->scale[3];
}

void pppInitEnv(HeapMgr *m, HeapCfg *cfg, void *buf, int size);
void _pppAllFreePObject(Slot80 *s);
void _pppStartPart(Slot80 *s, int a, PppPdt *part, int c);
void _pppInitData(HeapCfg *cfg, T6_PrOps *ops);
int _pppRunPart(Slot80 *slot, int flags);

void pppSetMatrix(Slot80 *slot);

/* Some overlay symbol tables still use the address names for
 * _pppStartPart, _pppInitData and pppInitEnv respectively. */
void _pppStartPart(Slot80 *slot, int mode, PppPdt *part, int flags);
void _pppInitData(HeapCfg *cfg, T6_PrOps *ops);
void pppInitEnv(HeapMgr *heap, HeapCfg *cfg, void *base, int size);

#endif
