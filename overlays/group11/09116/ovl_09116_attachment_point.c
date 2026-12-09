#include "vu0.h"

typedef union {
    float vector[4];
    u_long128 quad;
} QuadVector;

typedef struct {
    u8 pad00[0xD0];
    float attachment[4];
} AttachmentEffect;

extern void func_002DD128(float *);
extern void func_002DD270(float *, float *, float);
extern void func_002DD318(float *, float *, float);
extern void func_01B022B8(int, int, void *);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DCE08(void *, void *, void *);

void func_01B01830(AttachmentEffect *effect)
{
    QuadVector rotation[4];
    QuadVector transform[4];
    QuadVector origin;
    QuadVector offset;
    /* DEBT(REG): preserve the EE allocation across matrix operations and the quadword copy. */
    /* DEBT(REG): Keep saved in $19 for the assignment from &origin. */
    register QuadVector *saved __asm__("$19");
    /* DEBT(REG): Keep delta in $17 for the assignment from &offset. */
    register QuadVector *delta __asm__("$17");

    func_002DD128(rotation[0].vector);
    func_002DD270(rotation[0].vector, rotation[0].vector, 0.87266463f);
    func_002DD318(rotation[0].vector, rotation[0].vector, -1.5707964f);
    func_01B022B8(-1, 16, transform);
    func_002DCE38(transform, transform, rotation);
    saved = &origin;
    {
        QuadVector *source = &transform[3];
        /* DEBT(REG): Keep quad in $7 for the update quad = source->quad. */
        register u_long128 quad __asm__("$7");
        /* DEBT(ORDER): Keep saved, source live across this point. */
        __asm__("" : "+r"(saved), "+r"(source));
        quad = source->quad;
        /* DEBT(ORDER): Keep quad live across this point. */
        __asm__("" : "+r"(quad));
        saved->quad = quad;
        /* DEBT(ORDER): Prevent memory operations from moving across this point. */
        __asm__ volatile("" ::: "memory");
    }
    offset.vector[0] = 0.0f;
    offset.vector[1] = 2.0f;
    offset.vector[2] = -2.0f;
    offset.vector[3] = 1.0f;
    transform[3].vector[0] = transform[3].vector[1] = transform[3].vector[2] = offset.vector[0];
    delta = &offset;
    func_002DCE08(delta, transform, delta);
    VU0_LQC2_INPUTS(1, saved, delta, effect->attachment);
    VU0_LQC2(2, 0, delta);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, effect->attachment);
}
