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
    n->base.mA0[1].x = 0.0f;
    horizontal = args->horizontal;
    n->base.mA0[1].z = 0.0f;
    n->base.mA0[1].w = 0.0f;
    n->base.rot.z = 0;
    n->base.rot.y = 0;
    n->base.rot.x = 0;
    n->base.n0 = start;
    n->base.n1 = &g_root_rot;
    n->base.n2 = width;
    n->base.parent = &g_root_mat;
    n->horizontal = horizontal;
    n->blend = 1.0f;
    n->base.mA0[1].y = 1.0f;
    sceVu0UnitMatrix(n->base.m60);
    sceVu0CopyMatrix(n->base.mE0, n->base.m60);
    sceVu0CopyMatrix(n->base.m20, n->base.m60);
    sceVu0CopyVector(&n->base.scale, &g_ego_unit_scale_vec);
    args->span->base.node.klass = &g_ego_mov_mat_class;
}
