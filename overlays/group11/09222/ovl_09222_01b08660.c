#include "ego_trw_gd_hit.h"
#include "p6_short_visit.h"
#include "ovl_resident.h"

extern void EgoVec_visit(EgoShortVisit *);
extern void ego_vec3_scale(void *, void *, float);
extern void vu0_vec3_sub(void *, void *, void *);

void EgoTrwGdHit_visit(register EgoShortVisit *s0)
{
    EgoVec_visit(s0);
    if (!(s0->done & 1)) {
        return;
    }
    {
        EgoTrwGdHit *n = (EgoTrwGdHit *)s0->cur;
        EgoVec *p = (EgoVec *)n->base.node.parent;
        float v10[4];
        float v20[4];
        float t30;
        float f34;
        float f38;
        float f3C;

        sceVu0AddVector(v10, &p->v, &n->base.v);
        f38 = v10[1] - n->ground;
        if (0.0f < f38) {
            f34 = n->bounce;
            f3C = f38 * -f34;
            t30 = f38 / n->base.v.y;
            n->base.v.y = n->base.v.y * -f34;
            ego_vec3_scale(v20, &n->base.v, t30);
            vu0_vec3_sub(v10, &n->base.v, v20);
            f34 = n->friction;
            v10[0] = v10[0] + (p->v.x + v20[0] * f34);
            v10[1] = v10[1] + n->ground;
            v10[2] = v10[2] + (p->v.z + v20[2] * f34);
            n->base.v.x = n->base.v.x * f34;
            n->base.v.z = n->base.v.z * f34;
            n->bounceCount++;
        }
        sceVu0CopyVector(&p->v, v10);
        n->base.v.y = n->base.v.y + n->gravity;
        n->ticks++;
        if ((float)(n->ticks + 1) >= n->flightTime) {
            n->arrived = 1;
        }
    }
}
