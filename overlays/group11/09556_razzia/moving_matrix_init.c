#include "attack_objects.h"
#include "shared/ego/node/attach.h"
#include "scene_resources.h"
#include "shared/battle/resident_api.h"

extern EgoFloat4 g_ego_unit_scale_vec;
extern EgoIVec g_root_rot;
extern EgoClass g_ego_mov_mat_class; /* EgoMovMat */

void EgoMovMat_init(RazziaSpanInit *args)
{
    RazziaSpan *n = args->span;
    EgoVec *start;
    EgoVec *width;
    int horizontal;

    EgoLinkChild(&n->base.node, args->parent);
    start = args->start;
    n->end = args->end;
    width = args->width;
    n->base.order = 0;
    n->base.worldMatrix[1].x = 0.0f;
    horizontal = args->horizontal;
    n->base.worldMatrix[1].z = 0.0f;
    n->base.worldMatrix[1].w = 0.0f;
    n->base.rot.z = 0;
    n->base.rot.y = 0;
    n->base.rot.x = 0;
    n->base.positionNode = start;
    n->base.rotationNode = &g_root_rot;
    n->base.scaleNode = width;
    n->base.parent = &g_root_mat;
    n->horizontal = horizontal;
    n->blend = 1.0f;
    n->base.worldMatrix[1].y = 1.0f;
    sceVu0UnitMatrix(n->base.localRotation);
    sceVu0CopyMatrix(n->base.worldRotation, n->base.localRotation);
    sceVu0CopyMatrix(n->base.localMatrix, n->base.localRotation);
    sceVu0CopyVector(&n->base.scale, &g_ego_unit_scale_vec);
    args->span->base.node.klass = &g_ego_mov_mat_class;
}
