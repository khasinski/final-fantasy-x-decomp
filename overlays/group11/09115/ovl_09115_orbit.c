#include "vu0.h"
#include "script.h"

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

extern EgoClass D_01B04FE8; /* EgoCirLine */

void func_01B07D70(OrbitInitCommand *command)
{
    float params[4] __attribute__((aligned(16)));
    OrbitNode *node = command->node;
    EgoNode *parent = command->parent;

    node->node.klass = &D_01B04FE8;
    node->node.mark = 0xFF;
    node->node.last = &node->node;
    node->node.first = &node->node;
    node->node.parent = parent;
    node->node.b1B = 0;
    if (parent != 0) {
        node->node.next = parent;
        node->node.prev = parent->last;
        if (parent->last == parent) {
            parent->first = &node->node;
        } else {
            parent->last->next = &node->node;
        }
        parent->last = &node->node;
        parent->count++;
    }
    params[0] = 0.5f;
    params[1] = 20.0f;
    params[2] = 60.0f;
    /* Place the center halfway between the endpoints, save the first semiaxis,
     * then construct the perpendicular semiaxis and clamp its length from below. */
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "lqc2     $vf30, 0(%1)\n"
                     "lqc2     $vf29, 0(%2)\n"
                     "vsub.xyz $vf31, $vf31, $vf30\n"
                     "vmulx.xyz $vf31, $vf31, $vf29x\n"
                     "sqc2     $vf31, 0(%3)\n"
                     "vadd.xyz $vf28, $vf30, $vf31\n"
                     "sqc2     $vf28, 0(%5)\n"
                     "vmove.xz $vf28, $vf0\n"
                     "vsubw.y  $vf28, $vf0, $vf0w\n"
                     "vopmula.xyz ACC, $vf28, $vf31\n"
                     "vopmsub.xyz $vf28, $vf31, $vf28\n"
                     "vmul.xyz $vf31, $vf28, $vf28\n"
                     "vaddy.x  $vf31, $vf31, $vf31y\n"
                     "vaddz.x  $vf31, $vf31, $vf31z\n"
                     "vsqrt    Q, $vf31x\n"
                     "vwaitq\n"
                     "vaddq.x  $vf31, $vf0, Q\n"
                     "vsubx.z  $vf29, $vf29, $vf28x\n"
                     "vmaxy.z  $vf29, $vf29, $vf29y\n"
                     "vdiv     Q, $vf29z, $vf31x\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf28, $vf28, Q\n"
                     "sqc2     $vf28, 0(%4)"
                     :
                     : "r"(command->end), "r"(command->start), "r"(params),
                       "r"(node->axisX), "r"(node->axisY), "r"(node->origin)
                     : "memory");
}
