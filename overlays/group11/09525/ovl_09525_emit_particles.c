#include "common.h"
#include "vu0.h"

static inline float random_unit(void)
{
    union { int bits; float value; } r;
    /* DEBT(REG): Keep bits in $2 for the VU0_RAND_UNIT operands. */
    register int bits __asm__("$2");
    VU0_RAND_UNIT(bits);
    r.bits = bits;
    return r.value;
}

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
    int end = -1;
    int life = 8;
    float one = 1.0f;
    /* DEBT(REG): Keep half in $19 for the random_unit operands. */
    register double half __asm__("$19") = 0.5;
    float rate = 0.001f;
    /* Keep the pre-decrement in the loop test, after the particle stores. */
    while (--count != end) {
        Particle_09525 *p = salvage_sin_particle_alloc();
        double z;
        if (!p)
            break;
        p->lifetime = life;
        p->age = 0;
        p->frame = 0;
        Ch_ElemGetPos(model, (int)(points * random_unit()), 0, (struct Vec4 *)p->pos);
        p->pos[3] = one;
        p->rate = (random_unit() + one) * rate;
        p->vel[0] = (random_unit() + bias) * scale;
        z = random_unit() - half;
        p->vel[2] = z + z;
        p->vel[1] = (random_unit() + half) * -3.0;
    }
}
