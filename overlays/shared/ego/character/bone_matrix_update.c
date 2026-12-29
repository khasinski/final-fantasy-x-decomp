#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/ixion_visit.h"

extern void EgoMat_visit(IxionVisit *);
extern void ego_vec_visit(EgoVec *, u32);
extern void ego_ivec_visit(EgoIVec *, u8);
extern void ego_mtx_rot_xyz(EgoFloat4 *, EgoInt4 *);
extern float Ch_GetDataScale(Chr *);

void EgoBoneMat_visit(register IxionVisit *visit)
{
    EgoBoneMat *bone = visit->node;
    float boneMatrix[4][4];
    float rotation[4][4];
    float scale[4];
    float unused_a0[4];

    EgoMat_visit(visit);
    if (!(visit->done & 1)) {
        return;
    }

    ego_vec_visit(bone->base.positionNode, visit->mark);
    ego_ivec_visit(bone->base.rotationNode, visit->mark);
    ego_vec_visit(bone->base.scaleNode, visit->mark);
    Ch_ElemGetMatrix((Chr *)bone->chr, bone->bone, boneMatrix);
    ego_mtx_rot_xyz(bone->base.localRotation, &bone->base.rotationNode->v);
    sceVu0ScaleVector(scale, &bone->base.scaleNode->v, bone->base.scaleNode->v.w * 1000.0f);
    sceVu0ScaleVector(&bone->base.localMatrix[0], &bone->base.localRotation[0], scale[0]);
    sceVu0ScaleVector(&bone->base.localMatrix[1], &bone->base.localRotation[1], scale[1]);
    sceVu0ScaleVector(&bone->base.localMatrix[2], &bone->base.localRotation[2], scale[2]);
    sceVu0CopyVector(&bone->base.localMatrix[3], &bone->base.positionNode->v);
    bone->base.rot.x = bone->base.rotationNode->v.x;
    bone->base.rot.y = bone->base.rotationNode->v.y;
    bone->base.rot.z = bone->base.rotationNode->v.z;
    sceVu0CopyVector(&bone->base.scale, &bone->base.scaleNode->v);
    bone->base.scale.w *= Ch_GetDataScale((Chr *)bone->chr);
    sceVu0Normalize(rotation[0], boneMatrix[0]);
    sceVu0Normalize(rotation[1], boneMatrix[1]);
    sceVu0Normalize(rotation[2], boneMatrix[2]);
    rotation[3][0] = rotation[3][1] = rotation[3][2] = 0.0f;
    rotation[3][3] = 1.0f;
    sceVu0MulMatrix(bone->base.worldRotation, rotation, bone->base.localRotation);
    sceVu0MulMatrix(bone->base.worldMatrix, boneMatrix, bone->base.localMatrix);
    sceVu0ApplyMatrix(&bone->base.worldMatrix[3], boneMatrix, &bone->base.localMatrix[3]);
}
