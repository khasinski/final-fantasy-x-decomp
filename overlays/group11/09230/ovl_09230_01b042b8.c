#include "common.h"

struct Chr;
extern void Ch_ModelSetAlpha(struct Chr *chr, s32 i, float v);

static __inline__ struct Chr *set_model_alpha_ret(struct Chr *chr, s32 i, float v)
{
    Ch_ModelSetAlpha(chr, i, v);
    return chr;
}

void EgoOvrMat_cleanup(u8 **a0)
{
    u8 *v0 = *a0;
    set_model_alpha_ret(*(struct Chr **)(v0 + 0x1EC), *(s32 *)(v0 + 0x1F8), 1.0f);
}
