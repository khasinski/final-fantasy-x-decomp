/* Shared 09053-family helper (TU rank 29, 221 containers): start ppp particle object. */
#include "effect_particle_api.h"
#include "ffx/types.h"

extern void particle_obj_init(P8PObj *, int, int, P8PObjFn);

P8PObj *particle_mgr_start(P8PppMgr *mgr, P8PObj *particle, int idx, float scale, int delay, int trigger, P8PObjFn on_frame)
{
    /* EE GCC changes store scheduling with indexed union members. */
    *particle->position.f = *(particle->position.f + 1) = *(particle->position.f + 2) = 0.0f;
    *(particle->position.f + 3) = 1.0f;
    particle->rotation[0] = particle->rotation[1] = particle->rotation[2] = particle->rotation[3] = 0;
    *particle->scale.f = *(particle->scale.f + 1) = *(particle->scale.f + 2) = *(particle->scale.f + 3) = scale;
    g_PppCurrentHeapMgr = mgr;
    _pppStartPart(particle, 0x1000, PARTICLE_PART(mgr->cfg->parts, idx), 1);
    particle_obj_init(particle, delay, trigger, on_frame);
    effect_list_push_back(&mgr->list, particle);
    return particle;
}
