#include "scene.h"

#include "ovl_resident.h"
void particle_mgr_init(ParticleManager *o, void *a1, void *a2, int a3)
{
    _pppInitData(o->cfg, a1);
    pppInitEnv(o, o->cfg, a2, a3);
    effect_list_init(&o->list);
}
