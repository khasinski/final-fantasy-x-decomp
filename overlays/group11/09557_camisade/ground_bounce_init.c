#include "attack_objects.h"

extern void EgoNode_attach(EgoVecGdHitInit *);

void EgoVecGdHit_init_base(register EgoVecGdHitInit *s0)
{
    EgoNode_attach(s0);
    s0->vec->ground = 0.0f;
}
