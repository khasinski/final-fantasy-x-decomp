#include "vu0.h"
#include "orbit.h"
#include "shared/draw/vu0_overlay.h"

extern float eff_sin_t[];

/* Evaluate origin + axisX * cosine + axisY * sine with homogeneous w = 1. */
#define ORBIT_POINT(point, origin, axisX, axisY, weights) \
    OVL_PLANE_POINT(point, origin, axisX, axisY, weights)

void EgoCirLine_eval_point(OrbitCommand *command)
{
    float weights[4] __attribute__((aligned(16)));
    OrbitNode *basis = command->basis;
    unsigned angle = (int)(command->angle * 32768.0f);

    weights[1] = eff_sin_t[(angle >> 4) & 0xFFF];
    weights[0] = eff_sin_t[((angle + 0x4000) >> 4) & 0xFFF];
    ORBIT_POINT(command->point, basis->origin, basis->axisX, basis->axisY, weights);
}

extern EgoClass g_ego_cir_line_class; /* EgoCirLine */

void EgoCirLine_init(OrbitInitCommand *command)
{
    float params[4] __attribute__((aligned(16)));
    OrbitNode *node = command->node;
    EgoNode *parent = command->parent;

    node->node.klass = &g_ego_cir_line_class;
    node->node.mark = 0xFF;
    node->node.last = &node->node;
    node->node.first = &node->node;
    node->node.parent = parent;
    node->node.pausable = 0;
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
    OVL_ORBIT_AXES(command->end, command->start, params, node->axisX, node->axisY, node->origin);
}
