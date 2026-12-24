#include "particle_runtime.h"
#include "ovl_09468_node.h"
#include "ovl_resident.h"

extern EgoClass g_ego_wot_part_class; /* EgoWotPart */
extern void EgoWotPart_draw_cb(void *arg0, void *arg1);

void EgoWotPart_init(Msg2AC8 *m) {
    Ovl9468Node *o = m->obj;
    Ovl9468Node *p = m->parent;
    o->klass = &g_ego_wot_part_class;
    o->b1A = 0xFF;
    o->head = o;
    o->tail = o;
    o->parent = p;
    o->b1B = 0;
    if (p != 0) {
        o->prev = p;
        o->next = p->head;
        if (p->head == p) { p->tail = o; } else { p->head->prev = o; }
        p->head = o;
        p->child_cnt++;
    }
    o->flags = 0;
    o->delay = 0;
    {
        ParticleNodeConfig *cfg = m->cfg;
        int idx = m->idx;
        HeapMgr *mgr = m->mgr;
        PppPdt *part = PARTICLE_PART(cfg->config.parts, idx);
        o->mgr = mgr;
        o->owner = m->owner;
        g_PppCurrentHeapMgr = mgr;
        _pppStartPart(&o->particle, 0x1000, part, 1);
    }
    {
        /* DEBT(ORDER): Reload the message in index, node and configuration order after starting the particle. */
        volatile Msg2AC8 *msg = m;
        int idx = msg->idx;
        Ovl9468Node *node = msg->obj;
        ParticleNodeConfig *cfg = msg->cfg;
        sceVu0CopyVector(node->pos20, cfg->vecs[idx]);
    }
    o->wF8 = 0;
    o->partCallbacks = 0;
    o->callbackId = op_func_before_wot_set(EgoWotPart_draw_cb, o, 0, 0);
}
