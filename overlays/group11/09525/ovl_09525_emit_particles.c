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
} Particle;

extern Particle *func_01B02D80(void);
extern int func_0010B948(void *);
extern void func_00107428(void *, int, int, float *);

static inline float random_unit(void)
{
    union { int bits; float value; } r;
    /* DEBT(REG): Keep bits in $2 for the VU0_RAND_UNIT operands. */
    register int bits __asm__("$2");
    VU0_RAND_UNIT(bits);
    r.bits = bits;
    return r.value;
}

void func_01B02DB8(void *model, int count, float bias, float scale)
{
    int points;
    /* DEBT(REG): retain the point count in v0 until the loop constants are ready. */
    /* DEBT(REG): Keep raw in $2 for the assignment to points. */
    register int raw __asm__("$2") = func_0010B948(model);
    /* DEBT(REG): Keep end in $22 for the value -1. */
    register int end __asm__("$22") = -1;
    /* DEBT(REG): Keep life in $21 for the assignment to p->lifetime. */
    register int life __asm__("$21") = 8;
    /* DEBT(REG): Keep one in $f20 for the assignment to p->pos[3]. */
    register float one __asm__("$f20") = 1.0f;
    /* DEBT(REG): Keep half in $19 for the random_unit operands. */
    register double half __asm__("$19") = 0.5;
    /* DEBT(REG): Keep rate in $f23 for the random_unit operands. */
    register float rate __asm__("$f23") = 0.001f;
    /* DEBT(ORDER): Keep end, life live across this point. */
    __asm__("" : "+r"(end), "+r"(life));
    /* DEBT(ORDER): Keep one, half, rate, raw live across this point. */
    __asm__("" : "+f"(one), "+r"(half), "+f"(rate), "+r"(raw));
    points = raw;
    /* Keep the pre-decrement in the loop test, after the particle stores. */
    while (({
        /* DEBT(ORDER): Keep count live across this point. */
        __asm__("" : "+r"(count));
        --count != end;
    })) {
        Particle *p = func_01B02D80();
        double z;
        if (!p)
            break;
        p->lifetime = life;
        p->age = 0;
        p->frame = 0;
        func_00107428(model, (int)(points * random_unit()), 0, p->pos);
        p->pos[3] = one;
        p->rate = (random_unit() + one) * rate;
        p->vel[0] = (random_unit() + bias) * scale;
        z = random_unit() - half;
        p->vel[2] = z + z;
        p->vel[1] = (random_unit() + half) * -3.0;
    }
}
