#include "beam.h"
#include "shared/ego/node/attach.h"
#include "shared/battle/resident_api.h"

extern EgoFloat4 g_ego_unit_scale_vec;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoClass g_ego_mov_mat_class; /* EgoMovMat */

void EgoMovMat_init(BeamSpanInit *args)
{
    BeamSpan *n = args->span;
    EgoVec *start;
    EgoVec *scale;

    EgoLinkChild(&n->base.node, args->parent);
    start = args->start;
    n->end = args->end;
    scale = args->scale;
    n->base.n0 = start;
    n->base.n1 = &g_root_rot;
    n->base.n2 = scale;
    n->base.parent = &g_root_mat;
    n->base.order = 0;
    n->blend = 1.0f;
    n->base.mA0[1].x = 0.0f;
    n->base.mA0[1].z = 0.0f;
    n->base.mA0[1].w = 0.0f;
    n->base.mA0[1].y = 1.0f;
    n->base.rot.z = 0;
    n->base.rot.y = 0;
    n->base.rot.x = 0;
    sceVu0UnitMatrix(n->base.m60);
    sceVu0CopyMatrix(n->base.mE0, n->base.m60);
    sceVu0CopyMatrix(n->base.m20, n->base.m60);
    sceVu0CopyVector(&n->base.scale, &g_ego_unit_scale_vec);
    args->span->base.node.klass = &g_ego_mov_mat_class;
}
