#include "vu0.h"

typedef struct OrbitNode {
    void *vt;
    struct OrbitNode *prev;
    struct OrbitNode *next;
    struct OrbitNode *tail;
    struct OrbitNode *head;
    struct OrbitNode *parent;
    u16 count;
    u8 flag1A;
    u8 flag1B;
    u8 pad1C[4];
    float origin[4];
    float axisX[4];
    float axisY[4];
} OrbitNode;

typedef struct {
    OrbitNode *basis;
    float *point;
    float angle;
} OrbitCommand;

extern float eff_sin_t[];

/* Evaluate origin + axisX * cosine + axisY * sine with homogeneous w = 1. */
#define ORBIT_POINT(point, origin, axisX, axisY, weights) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%2)\n\t" \
        "lqc2 $vf30, 0(%3)\n\t" \
        "lqc2 $vf29, 0(%4)\n\t" \
        "lqc2 $vf28, 0(%1)\n\t" \
        "vmulax.xyz ACC, $vf31, $vf29x\n\t" \
        "vmadday.xyz ACC, $vf30, $vf29y\n\t" \
        "vmaddw.xyz $vf31, $vf28, $vf0w\n\t" \
        "vmove.w $vf31, $vf0\n\t" \
        "sqc2 $vf31, 0(%0)" \
        : : "r"(point), "r"(origin), "r"(axisX), "r"(axisY), "r"(weights) : "memory")

void func_01B07CE0(OrbitCommand *command)
{
    float weights[4] __attribute__((aligned(16)));
    OrbitNode *basis = command->basis;
    unsigned angle = (int)(command->angle * 32768.0f);

    weights[1] = eff_sin_t[(angle >> 4) & 0xFFF];
    weights[0] = eff_sin_t[((angle + 0x4000) >> 4) & 0xFFF];
    ORBIT_POINT(command->point, basis->origin, basis->axisX, basis->axisY, weights);
}

typedef struct OrbitInitCommand {
    OrbitNode *node;
    OrbitNode *parent;
    const float *end;
    const float *start;
} OrbitInitCommand;

extern u8 D_01B04FE8[];

void func_01B07D70(OrbitInitCommand *command)
{
    float params[4] __attribute__((aligned(16)));
    /* DEBT(REG): retain the original EE allocation around the VU0 basis calculation. */
    /* DEBT(REG): Keep input in $7 for the assignment to OrbitNode *parent. */
    register OrbitInitCommand *input __asm__("$7") = command;
    /* DEBT(REG): Keep node in $4 for the assignment from D_01B04FE8. */
    register OrbitNode *node __asm__("$4") = input->node;
    OrbitNode *parent = input->parent;

    node->vt = D_01B04FE8;
    node->flag1A = 0xFF;
    node->head = node;
    node->tail = node;
    node->parent = parent;
    node->flag1B = 0;
    if (parent != 0) {
        node->prev = parent;
        node->next = parent->head;
        if (parent->head == parent) {
            parent->tail = node;
        } else {
            parent->head->prev = node;
        }
        parent->head = node;
        parent->count += 1;
    }
    {
        /* DEBT(REG): Keep origin in $6 for the VU0_LQC2_INPUTS operands. */
        register float *origin __asm__("$6") = node->origin;
        /* DEBT(REG): Keep axisX in $5 for the VU0_SQC2 operands. */
        register float *axisX __asm__("$5") = node->axisX;
        /* DEBT(REG): Keep axisY in $4 for the VU0_SQC2 operands. */
        register float *axisY __asm__("$4") = node->axisY;
        /* DEBT(REG): Keep end in $2 for the update end = ((volatile OrbitInitCommand *)input)->end. */
        register const float *end __asm__("$2");
        /* DEBT(REG): Keep start in $3 for the update start = ((volatile OrbitInitCommand *)input)->start. */
        register const float *start __asm__("$3");
        /* DEBT(REG): Keep half in $f2 for the assignment to params[0]. */
        register float half __asm__("$f2") = 0.5f;
        /* DEBT(REG): Keep minimum in $f1 for the assignment to params[1]. */
        register float minimum __asm__("$f1") = 20.0f;
        /* DEBT(REG): Keep height in $f0 for the assignment to params[2]. */
        register float height __asm__("$f0") = 60.0f;

        /* DEBT(ORDER): Keep half, minimum, height live across this point. */
        __asm__("" : "+f"(half), "+f"(minimum), "+f"(height));
        params[0] = half;
        params[1] = minimum;
        params[2] = height;
        /* DEBT(ORDER): params are committed before reading the two endpoints. */
        /* DEBT(ORDER): Prevent memory operations from moving across this point. */
        __asm__ volatile("" ::: "memory");
        start = ((volatile OrbitInitCommand *)input)->start;
        end = ((volatile OrbitInitCommand *)input)->end;
        VU0_LQC2_INPUTS(31, end, start, origin);
        VU0_LQC2(30, 0, start);
        VU0_LQC2(29, 0, params);

        /* Place the center halfway between the endpoints and save the first semiaxis. */
        VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf29x");
        VU0_SQC2(31, 0, axisX);
        VU0_OP("vadd.xyz $vf28, $vf30, $vf31");
        VU0_SQC2(28, 0, origin);

        /* Construct the perpendicular semiaxis and clamp its length from below. */
        VU0_OP("vmove.xz $vf28, $vf0");
        VU0_OP("vsubw.y $vf28, $vf0, $vf0w");
        VU0_OP("vopmula.xyz ACC, $vf28, $vf31");
        VU0_OP("vopmsub.xyz $vf28, $vf31, $vf28");
        VU0_OP("vmul.xyz $vf31, $vf28, $vf28");
        VU0_OP("vaddy.x $vf31, $vf31, $vf31y");
        VU0_OP("vaddz.x $vf31, $vf31, $vf31z");
        VU0_OP("vsqrt Q, $vf31x");
        VU0_OP("vwaitq");
        VU0_OP("vaddq.x $vf31, $vf0, Q");
        VU0_OP("vsubx.z $vf29, $vf29, $vf28x");
        VU0_OP("vmaxy.z $vf29, $vf29, $vf29y");
        VU0_OP("vdiv Q, $vf29z, $vf31x");
        VU0_OP("vwaitq");
        VU0_OP("vmulq.xyz $vf28, $vf28, Q");
        VU0_SQC2(28, 0, axisY);
    }
}
