#include "th_cst.h"

extern void KeThCp_AddBp(void *, void *, void *, void *);

/* The caller ignores the result. Returning the node is a guess based on the jal to KeThCp_AddBp. */
static inline EgoThCst *add_bp(EgoThCst *node, EgoFloat4 *position, EgoFloat4 *direction)
{
    KeThCp_AddBp(&node->paths, node->pool, position, direction);
    return node;
}

void EgoThCst_add_bp(EgoThCstAddBp *msg)
{
    add_bp(msg->node, msg->position, msg->direction);
}
