#include "shared/particle/particle_resource_bindings.h"
#include "particle_node.h"
#include "shared/battle/resident_api.h"

extern EgoClass g_ego_wot_part_class; /* EgoWotPart */
extern void EgoWotPart_draw_cb(void *part, void *context);

void EgoWotPart_init(EgoWotPartInit *m) {
    EgoWotPart *o = m->part;
    EgoNode *parent = m->parent;
    o->node.klass = &g_ego_wot_part_class;
    o->node.mark = 0xFF;
    o->node.last = &o->node;
    o->node.first = &o->node;
    o->node.parent = parent;
    o->node.pausable = 0;
    if (parent != 0) {
        o->node.next = parent;
        o->node.prev = parent->last;
        if (parent->last == parent) { parent->first = &o->node; } else { parent->last->next = &o->node; }
        parent->last = &o->node;
        parent->count++;
    }
    o->flags = 0;
    o->delay = 0;
    {
        EgoPartRes *res = m->res;
        int index = m->index;
        HeapMgr *heap = m->heap;
        PppPdt *part = PARTICLE_PART(res->config.parts, index);
        o->transform = m->transform;
        o->heap = heap;
        g_PppCurrentHeapMgr = heap;
        _pppStartPart(&o->particle, 0x1000, part, 1);
    }
    {
        EgoFloat4 *scale = &m->res->scale[m->index];
        sceVu0CopyVector(&m->part->scale, scale);
    }
    o->context = 0;
    o->partCallbacks = 0;
    o->callbackId = op_func_before_wot_set(EgoWotPart_draw_cb, o, 0, 0);
}
