#include "common.h"
#include "vu0.h"

typedef struct {
    float pos[4];
    float vel[4];
    float rate;
    u16 frame;
    u16 age;
    u16 lifetime;
    u8 pad2A[6];
} Particle_09525;

extern Particle_09525 *salvage_sin_particle_alloc(void);
extern unsigned short Ch_GetNbElem(void *);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

void salvage_sin_debris_emit(void *model, int count, float bias, float scale)
{
    int points = Ch_GetNbElem(model);

    while (count--) {
        Particle_09525 *p = salvage_sin_particle_alloc();
        float r;
        double z;

        if (!p)
            break;
        p->lifetime = 8;
        p->age = 0;
        p->frame = 0;
        VU0_RAND_UNIT(r);
        Ch_ElemGetPos(model, points * r, 0, (struct Vec4 *)p->pos);
        p->pos[3] = 1.0f;
        VU0_RAND_UNIT(r);
        p->rate = (r + 1.0f) * 0.001f;
        VU0_RAND_UNIT(r);
        p->vel[0] = (r + bias) * scale;
        VU0_RAND_UNIT(r);
        z = r - 0.5;
        p->vel[2] = z + z;
        VU0_RAND_UNIT(r);
        p->vel[1] = (r + 0.5) * -3.0;
    }
}
