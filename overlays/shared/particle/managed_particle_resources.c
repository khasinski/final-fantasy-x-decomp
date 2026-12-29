#include "ffx/types.h"
#include "effect_particle_api.h"

int particle_mgr_free(P8PppMgr *mgr, P8PObj *particle)
{
    if (effect_list_remove(&mgr->list, particle) == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = mgr;
    _pppAllFreePObject((Slot80 *)particle);
    particle->flags &= 0x7FFF;
    return 1;
}

int particle_mgr_free_all(P8PppMgr *mgr)
{
    P8List *list = &mgr->list;
    P8PObj *o;
    int n = 0;

    list->links.iter.cur = list->links.iter.head;
    while ((o = effect_list_iter_get(list)) != 0) {
        g_PppCurrentHeapMgr = mgr;
        _pppAllFreePObject((Slot80 *)o);
        n++;
        o->flags &= 0x7FFF;
        effect_list_remove(list, o);
        if (o == effect_list_iter_get(list)) {
            effect_list_iter_next(list);
        }
    }
    return n;
}

T6_LtRes *particle_mgr_get_resource(P8PppMgr *mgr, int idx)
{
    return &mgr->res[idx];
}

ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *mgr, int idx)
{
    return &mgr->tbl[idx];
}
