#include "particle_node.h"
#include "particle_runtime.h"
#include "particle_node_config.h"
#include "ovl_resident.h"

extern EgoClass D_01B01FC0; /* EgoNdPartL */

typedef struct {
    EffectNode *node;
    void *vec;
    u16 frames;
} Arg4078;

typedef struct {
    EffectNode *node;
    EffectNode *parent;
    Transform *owner;
    ParticleNodeConfig *cfg;
    HeapMgr *mgr;
    s32 idx;
    EffectNode *modulator;
} Arg4128;

typedef struct {
    EffectNode *node;
} Arg4240;

void EgoNdPartL_start_scale_lerp(Arg4078 *arg) {
    EffectNode *o = arg->node;
    /* DEBT(ORDER): store the flags before the two frame counters. */
    volatile EffectNode *ordered = o;
    u16 v;

    o->col30[0] = (float)o->particle.scale[0] * (1.0f / 4096.0f);
    o->col30[1] = (float)o->particle.scale[1] * (1.0f / 4096.0f);
    o->col30[2] = (float)o->particle.scale[2] * (1.0f / 4096.0f);
    o->col30[3] = (float)o->particle.scale[3] * (1.0f / 4096.0f);
    sceVu0CopyVector(o->dst40, arg->vec);
    ordered->flags = o->flags | 1U;
    v = arg->frames;
    ordered->remaining = v;
    ordered->duration = v;
}

void func_01B04120(void) {
}

void EgoNdPartL_init(Arg4128 *arg) {
    EffectNode *node = arg->node;
    EffectNode *parent = arg->parent;
    /* DEBT(ORDER): keep alpha and the callback fields ahead of the RGB stores. */
    volatile EffectNode *ordered = node;

    node->klass = &D_01B01FC0;
    node->tick = 0xFF;
    node->tail = node;
    node->child = node;
    node->parent = parent;
    node->state = 0;
    if (parent != 0) {
        node->next = parent;
        node->prev = parent->tail;
        if (parent->tail == parent) {
            parent->child = node;
        } else {
            parent->tail->next = node;
        }
        parent->tail = node;
        parent->count++;
    }

    node->flags = 0;
    node->delay = 0;
    {
        ParticleNodeConfig *cfg = arg->cfg;
        s32 idx = arg->idx;
        HeapMgr *mgr = arg->mgr;
        PppPdt *part = PARTICLE_PART(cfg->config.parts, idx);
        node->mgr = mgr;
        node->owner = arg->owner;
        g_PppCurrentHeapMgr = mgr;
        _pppStartPart(&node->particle, 0x1000, part, 1);
    }
    {
        s32 idx = arg->idx;
        ParticleNodeConfig *cfg = arg->cfg;
        sceVu0CopyVector(arg->node->pos20, cfg->vecs[idx]);
    }
    ordered->color[3] = 4096.0f;
    ordered->modulator = arg->modulator;
    ordered->parameter = 0;
    ordered->partCallbacks = 0;
    ordered->color[0] = 4096.0f;
    ordered->color[1] = 4096.0f;
    ordered->color[2] = 4096.0f;
}

void EgoNdPartL_cleanup(Arg4240 *arg) {
    EffectNode *o = arg->node;
    if (!(o->flags & 4)) {
        g_PppCurrentHeapMgr = o->mgr;
        _pppAllFreePObject(&o->particle);
        /* DEBT(ORDER): retain the cleanup return path after freeing the slot. */
        __asm__("");
    }
}
