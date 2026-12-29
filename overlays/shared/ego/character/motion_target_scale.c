#include "shared/ego/math/mov_mat.h"

/* The move itself happens in EgoMovMat_visit. */
void EgoMovMat_set_target_scale(EgoMovMatMove *move)
{
    EgoMovMat *mat = move->mat;
    EgoStdMat *parent = move->parent;

    EGO_MOV_MAT_MOVING(mat) = 1;
    mat->newParent = parent;
    mat->newScaleFactor = move->scaleFactor;
}
