#include "particle_types.h"

extern EgoClass g_ego_part_class;
extern void *g_ego_packet_ptr;
extern EgoFloat4 g_pppWorldMatrix[4];
extern EgoFloat4 g_pppWorldViewMatrix[4];
extern EgoFloat4 g_pppWorldScreenMatrix[4];
extern EgoFloat4 g_pppChrScale;
extern void *g_pppPacketPtr;

extern void ego_part_bind_transform(EgoStdMat *);
extern void ego_vec3_scale(EgoFloat4 *dst, EgoFloat4 *src, float s);
extern int ego_ppp_run_part(HeapMgr *mgr, Slot80 *pobj, int flags);
extern void ego_part_free(EarlyPart *o);

void EgoNdPart_init(EarlyPartArg *arg)
{
    EarlyPart *o = arg->obj;
    EgoNode *node = &arg->obj->node;
    EgoNode *parent = arg->parent;

    node->mark = 0xff;
    node->first = node->last = node;
    node->parent = parent;
    if (parent) {
        node->next = parent;
        node->prev = parent->last;
        parent->last->next = node;
        parent->last = node;
        parent->count++;
    }
    ego_part_bind_transform(arg->transform);
    o->transform = arg->transform;
    o->heap = arg->heap;
    g_PppCurrentHeapMgr = o->heap;
    _pppStartPart(&o->particle.slot, 0x1000, PARTICLE_PART(arg->res->config.parts, arg->idx), 1);
    sceVu0CopyVector(&arg->obj->scale, &arg->res->scale[arg->idx]);
    o->context = 0;
    o->partCallbacks = 0;
    arg->obj->node.klass = &g_ego_part_class;
}

void ego_free_stub(void *arg)
{
}

void EgoNdPart_visit(EgoIter *it)
{
    EarlyPart *o = (EarlyPart *)it->cur;
    Slot80 *pobj = &o->particle.slot;
    EgoFloat4 scl;
    EgoNode *root = it->cur;
    EgoNode *n;

    if (root->mark == it->mark) {
        it->done = 0;
        return;
    }
    n = root->last;
    while (n != root) {
        it->cur = n;
        n = n->prev;
        it->cur->klass->methods[EGO_NODE_VISIT].visit(it);
    }
    it->cur = root;
    root->mark = it->mark;
    it->done = 1;
    if ((it->done & 1) == 0) {
        return;
    }

#include "shared/ego/math/part_transform.inc.c"
    if (ego_ppp_run_part(o->heap, pobj, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = o->heap;
        _pppAllFreePObject(pobj);
        ego_part_free(o);
    }
    g_ego_packet_ptr = g_pppPacketPtr;
    if (o->partCallbacks != 0) {
        pppCallObjectCallbacks(pobj, o->partCallbacks, o->context);
    }
}
