#include "shared/ego/math/move_vector.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_move_vec_class; /* EgoMoveVec */

void EgoMoveVec_rebind(EgoMoveVecRebind *args)
{
    EgoMoveVec *move = args->move;

    move->base.node.klass = &g_ego_move_vec_class;
    move->target = args->target;
    move->ratio = 0;
    move->frames = 0;
}

void EgoMoveVec_init(EgoMoveVecInit *args)
{
    EgoMoveVec *move = args->move;

    EgoAttachNode(&move->base.node, args->parent, &g_ego_move_vec_class);
    move->target = args->target;
    move->base.v.w = 1.0f;
    move->progress = 0;
    move->speed = 0;
    move->acceleration = 0;
    move->frames = 0;
    move->ratio = 0;
}
