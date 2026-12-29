#include "common.h"
#include "ego_ovr_mat.h"

extern void Ch_ModelSetAlpha(struct Chr *chr, s32 i, float v);

static __inline__ struct Chr *set_model_alpha_ret(struct Chr *chr, s32 i, float v)
{
    Ch_ModelSetAlpha(chr, i, v);
    return chr;
}

void EgoOvrMat_cleanup(EgoOvrMat **a0)
{
    EgoOvrMat *v0 = *a0;
    set_model_alpha_ret((struct Chr *)v0->chr, v0->modelPart, 1.0f);
}
