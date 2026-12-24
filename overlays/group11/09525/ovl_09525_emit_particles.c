#include "common.h"
#include "vu0.h"
#include "debris.h"

static inline float random_unit(void)
{
    float value;

    VU0_RAND_UNIT(value);
    return value;
}

extern unsigned short Ch_GetNbElem(void *);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

void salvage_sin_debris_emit(void *model, int count, float bias, float scale)
{
    float r;
    int points = Ch_GetNbElem(model);

    while (--count != -1) {
        SalvageDebris *p = salvage_sin_particle_alloc();

        if (!p) {
            break;
        }
        p->life = 8;
        p->shapeFrame = 0;
        p->frame = 0;
        VU0_RAND_UNIT(r);
        Ch_ElemGetPos(model, (int)(points * r), 0, (struct Vec4 *)p->pos);
        p->pos[3] = 1.0f;
        VU0_RAND_UNIT(r);
        p->scale = (r + 1.0f) * 0.001f;
        VU0_RAND_UNIT(r);
        p->vel[0] = (r + bias) * scale;
        p->vel[2] = (random_unit() - 0.5) * 2.0;
        p->vel[1] = (random_unit() + 0.5) * -3.0;
    }
}
