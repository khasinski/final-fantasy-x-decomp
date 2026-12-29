#include "effect_particle_api.h"

void particle_mgr_init(P8PppMgr *mgr, void *data, void *buf, int size)
{
    _pppInitData(mgr->cfg, data);
    pppInitEnv(mgr, mgr->cfg, buf, size);
    effect_list_init(&mgr->list);
}
