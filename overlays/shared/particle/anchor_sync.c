#include "shared/battle/effect_types.h"

/* Polymorphic 8-byte tail-call thunk shared across 24 containers (calls different targets). */
extern void effect_get_anchor_pos(float *);

void effect_anchor_sync_pobj_pos(P8PObj *obj) {
    effect_get_anchor_pos(obj->trans.f);
}
