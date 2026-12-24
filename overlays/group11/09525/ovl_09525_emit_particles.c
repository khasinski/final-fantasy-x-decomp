#include "common.h"
#include "vu0.h"
#include "debris.h"

extern unsigned short Ch_GetNbElem(void *);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

void salvage_sin_debris_emit(void *model, int count, float bias, float scale)
{
    int points = Ch_GetNbElem(model);

    while (count--) {
        SalvageDebris *p = salvage_sin_particle_alloc();
        float r;
        double z;

        if (!p)
            break;
        p->life = 8;
        p->shapeFrame = 0;
        p->frame = 0;
        VU0_RAND_UNIT(r);
        Ch_ElemGetPos(model, points * r, 0, (struct Vec4 *)p->pos);
        p->pos[3] = 1.0f;
        VU0_RAND_UNIT(r);
        p->scale = (r + 1.0f) * 0.001f;
        VU0_RAND_UNIT(r);
        p->vel[0] = (r + bias) * scale;
        VU0_RAND_UNIT(r);
        z = r - 0.5;
        p->vel[2] = z + z;
        VU0_RAND_UNIT(r);
        p->vel[1] = (r + 0.5) * -3.0;
    }
}
