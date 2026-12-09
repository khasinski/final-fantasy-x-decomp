#include "vu0.h"

typedef union {
    float v[4];
    u_long128 quad;
} Vector;

typedef struct {
    u8 pad[0x80];
    u8 color0[4];
    u8 color1[4];
    int duration;
    u8 gap[0xC];
    u8 mode;
    u8 flags;
    u8 tail[6];
} Emitter;

typedef struct {
    u8 pad[BASIS_OFFSET];
    Vector basis[3];
    u8 beforePosition[POSITION_OFFSET - BASIS_OFFSET - 3 * sizeof(Vector)];
    Vector position;
    u8 beforeDestination[DESTINATION_OFFSET - POSITION_OFFSET - sizeof(Vector)];
    Vector destination;
    Vector source;
    u8 beforeEmitter[0xA0];
    Emitter emitter;
    int timer[4];
    u8 beforeAngle[0x98];
    float angle;
} Effect;

extern Effect *EFFECT_STATE;
extern void APPLY_OFFSET(float *, float *, float *);
extern void SET_EMITTER(Emitter *, int);
extern void SET_TIMER(int *, int);

/* Scale all four components of a basis vector in place. */
#define SCALE_BASIS(p, factor) \
    __asm__ volatile ("lqc2 $vf1, 0(%0)\n\t" \
                      "qmtc2 %1, $vf2\n\t" \
                      "vmulx.xyzw $vf1, $vf1, $vf2x\n\t" \
                      "sqc2 $vf1, 0(%0)" : : "r"(p), "r"(factor) : "memory")

void INIT_EMITTER(void)
{
    float angle[4], offset[4];
    Effect *s = EFFECT_STATE;
    /* DEBT(REG): retain the aligned copy and timer register allocation. */
    /* DEBT(REG): Keep dst in $5 for the assignment from quad. */
    register Vector *dst __asm__("$5") = &s->position;
    Vector *src = &s->source;
    /* DEBT(REG): Keep quad in $7 for the update quad = src->quad. */
    register u_long128 quad __asm__("$7");
    Emitter *emitter;
    int *timer;
    float y, delta;
    /* DEBT(REG): Keep duration in $3 for the assignment from 150. */
    register int duration __asm__("$3");
    /* DEBT(REG): Keep start in $4 for the assignment from 50. */
    register int start __asm__("$4");

    /* DEBT(ORDER): Keep dst, src live across this point. */
    __asm__("" : "+r"(dst), "+r"(src));
    quad = src->quad;
    dst->quad = quad;
    /* DEBT(ORDER): Prevent memory operations from moving across this point. */
    __asm__ volatile("" ::: "memory");
    angle[0] = 0.0f;
    angle[1] = s->angle;
    angle[2] = 0.0f;
    angle[3] = 0.0f;
    offset[0] = -20.0f;
    offset[2] = -20.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;
    APPLY_OFFSET(angle, dst->v, offset);

    emitter = &s->emitter;
    emitter->color1[3] = 128;
    emitter->duration = 150;
    emitter->mode = 68;
    emitter->color0[0] = emitter->color0[1] = emitter->color0[2] = emitter->color0[3] = 0;
    emitter->color1[0] = 0;
    emitter->color1[1] = 0;
    emitter->color1[2] = 0;
    emitter->flags = 0;
    SET_EMITTER(emitter, 11);

    SCALE_BASIS(&s->basis[0], 0.7f);
    SCALE_BASIS(&s->basis[1], 0.7f);
    SCALE_BASIS(&s->basis[2], 0.7f);

    y = s->position.v[1];
    timer = s->timer;
    /* DEBT(ORDER): Require y, timer at this point to constrain instruction scheduling. */
    __asm__ volatile("" : : "f"(y), "r"(timer));
    delta = 10.0f;
    start = 50;
    /* DEBT(ORDER): Keep start live across this point with delta available. */
    __asm__("" : "+r"(start) : "f"(delta));
    timer[0] = 0;
    duration = 100;
    y -= delta;
    /* DEBT(ORDER): Keep y live across this point. */
    __asm__("" : "+f"(y));
    timer[1] = start;
    timer[2] = duration;
    timer[3] = 0;
    s->destination.v[1] = y;
    SET_TIMER(timer, 158);
}
