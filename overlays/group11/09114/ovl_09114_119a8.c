#include "particle_node_init.h"

typedef struct {
    ParticleNode *node;
    void *position;
    void *direction;
} EgoThCstAddBp;

extern void KeThCp_AddBp(void *, void *, void *, void *);

/* The caller ignores the result. Returning the node is a guess based on the jal to KeThCp_AddBp. */
static inline ParticleNode *add_bp(ParticleNode *node, void *position, void *direction)
{
    KeThCp_AddBp(&node->pathState, node->pool, position, direction);
    return node;
}

void EgoThCst_add_bp(EgoThCstAddBp *arg)
{
    add_bp(arg->node, arg->position, arg->direction);
}
