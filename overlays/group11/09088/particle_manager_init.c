#include "shared/target/target_list_scene.h"

#include "shared/battle/resident_api.h"
struct HeapMgr;
extern void _pppInitData(void *, void *);
extern void pppInitEnv(struct HeapMgr *, void *, void *, int);
void particle_mgr_init(ParticleManager *mgr, void *data, void *buf, int size)
{
    _pppInitData(mgr->cfg, data);
    pppInitEnv(mgr, mgr->cfg, buf, size);
    effect_list_init(&mgr->list);
}
