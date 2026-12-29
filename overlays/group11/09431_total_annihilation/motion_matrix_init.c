#include "scene.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_mov_mat_class; /* EgoMovMat */

void EgoMovMat_init(EgoMovMatInit *init)
{
    EgoMovMat *mat = init->mat;

    EgoLinkChild(&mat->base.node, init->parent);
    mat->base.scaleNode = &g_ego_unit_scale;
    mat->base.positionNode = init->position;
    mat->velocity = init->velocity;
    mat->base.rotationNode = &g_root_rot;
    mat->base.parent = &g_root_mat;
    mat->base.order = 0;
    mat->blend = 0.0f;
    mat->base.worldMatrix[1].x = 0.0f;
    mat->base.worldMatrix[1].z = 0.0f;
    mat->base.worldMatrix[1].w = 0.0f;
    mat->base.rot.z = 0;
    mat->base.rot.y = 0;
    mat->base.rot.x = 0;
    mat->base.worldMatrix[1].y = 1.0f;
    sceVu0UnitMatrix(mat->base.localRotation);
    sceVu0CopyMatrix(mat->base.worldRotation, mat->base.localRotation);
    sceVu0CopyMatrix(mat->base.localMatrix, mat->base.localRotation);
    sceVu0CopyVector(&mat->base.scale, &g_ego_unit_scale.v);
    init->mat->base.node.klass = &g_ego_mov_mat_class;
}

void EgoMovMat_free(void *msg)
{
}
