#include "attack_objects.h"
#include "shared/battle/resident_api.h"

extern void func_01B0AB78(EgoIter *);
extern void ego_vec3_scale(void *, void *, float);
extern void vu0_vec3_sub(void *, void *, void *);

/* Adds the velocity to the position in its parent. Below the ground (y points down) the position is thrown back. */
void EgoVecGdHit_visit(register EgoIter *s0)
{
    float position[4];
    float rest[4];
    EgoVecGdHit *velocity;
    EgoVec *target;
    float part;
    float k;

    func_01B0AB78(s0);
    if (!((u8)(s0->done & 1))) {
        return;
    }
    velocity = (EgoVecGdHit *)s0->cur;
    target = (EgoVec *)velocity->base.node.parent;
    sceVu0AddVector(position, &target->v, &velocity->base.v);
    if (position[1] > velocity->ground) {
        position[1] = position[1] - velocity->ground;
        part = position[1] / velocity->base.v.y;
        ego_vec3_scale(rest, &velocity->base.v, part);
        vu0_vec3_sub(position, &velocity->base.v, rest);
        k = -velocity->bounce;
        velocity->base.v.y = rest[1] * k;
        position[1] = velocity->ground + rest[1] * k;
        k = velocity->friction;
        velocity->base.v.x = rest[0] * k;
        velocity->base.v.z = rest[2] * k;
        position[0] = position[0] + (target->v.x + rest[0] * k);
        position[2] = position[2] + (target->v.z + rest[2] * k);
    }
    sceVu0CopyVector(&target->v, position);
}
