#include "shared/target/target_list_scene.h"

#include "shared/battle/resident_api.h"
struct HeapMgr;
extern void _pppInitData(void *, void *);
extern void pppInitEnv(struct HeapMgr *, void *, void *, int);
void particle_mgr_init(ParticleManager *o, void *a1, void *a2, int a3)
{
    _pppInitData(o->cfg, a1);
    pppInitEnv(o, o->cfg, a2, a3);
    effect_list_init(&o->list);
}
