#include "particle_node.h"

void EgoNdPartL_set_param(EffectNodeParam *a)
{
    a->obj->delay = a->val;
}

void EgoNdPartL_set_visible(EffectNodeParam *a)
{
    EffectNode *o = a->obj;
    if (a->val != 0) {
        o->flags &= 0xFFFFFFFD;
    } else {
        o->flags |= 2;
    }
}
