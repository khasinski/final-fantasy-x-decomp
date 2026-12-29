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

    ego_vec_visit(bone->base.n0, visit->mark);
    ego_ivec_visit(bone->base.n1, visit->mark);
    ego_vec_visit(bone->base.n2, visit->mark);
    Ch_ElemGetMatrix((Chr *)bone->chr, bone->bone, boneMatrix);
    ego_mtx_rot_xyz(bone->base.m60, &bone->base.n1->v);
    sceVu0ScaleVector(scale, &bone->base.n2->v, bone->base.n2->v.w * 1000.0f);
    sceVu0ScaleVector(&bone->base.m20[0], &bone->base.m60[0], scale[0]);
    sceVu0ScaleVector(&bone->base.m20[1], &bone->base.m60[1], scale[1]);
    sceVu0ScaleVector(&bone->base.m20[2], &bone->base.m60[2], scale[2]);
    sceVu0CopyVector(&bone->base.m20[3], &bone->base.n0->v);
    bone->base.rot.x = bone->base.n1->v.x;
    bone->base.rot.y = bone->base.n1->v.y;
    bone->base.rot.z = bone->base.n1->v.z;
    sceVu0CopyVector(&bone->base.scale, &bone->base.n2->v);
    bone->base.scale.w *= Ch_GetDataScale((Chr *)bone->chr);
    sceVu0Normalize(rotation[0], boneMatrix[0]);
    sceVu0Normalize(rotation[1], boneMatrix[1]);
    sceVu0Normalize(rotation[2], boneMatrix[2]);
    rotation[3][0] = rotation[3][1] = rotation[3][2] = 0.0f;
    rotation[3][3] = 1.0f;
    sceVu0MulMatrix(bone->base.mE0, rotation, bone->base.m60);
    sceVu0MulMatrix(bone->base.mA0, boneMatrix, bone->base.m20);
    sceVu0ApplyMatrix(&bone->base.mA0[3], boneMatrix, &bone->base.m20[3]);
}
