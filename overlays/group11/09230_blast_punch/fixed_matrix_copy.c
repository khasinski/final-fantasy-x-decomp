#include "shared/ego/node/node.h"

#include "shared/battle/resident_api.h"
extern EgoClass g_ego_fix_mat_class; /* EgoFixMat */

static __inline__ void *copy_vec_ret(void *dst, void *src)
{
    sceVu0CopyVector(dst, src);
    return dst;
}

void EgoFixMat_copy_from(u8 **s1)
{
    u8 *s0 = s1[0];

    ((EgoNode *)s0)->klass = &g_ego_fix_mat_class;
    sceVu0CopyMatrix(s0 + 0x60, s1[1] + 0x60);
    sceVu0CopyMatrix(s0 + 0xA0, s1[1] + 0xA0);
    sceVu0CopyMatrix(s0 + 0xE0, s1[1] + 0xE0);
    copy_vec_ret(s0 + 0x130, s1[1] + 0x130);
}
