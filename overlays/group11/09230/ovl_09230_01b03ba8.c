#include "p6_node.h"

#include "ovl_resident.h"
extern EgoClass g_ego_fix_mat_class; /* EgoFixMat */

void EgoFixMat_copy_from(u8 **s1)
{
    u8 *s0 = s1[0];

    ((EgoNode *)s0)->klass = &g_ego_fix_mat_class;
    sceVu0CopyMatrix(s0 + 0x60, s1[1] + 0x60);
    sceVu0CopyMatrix(s0 + 0xA0, s1[1] + 0xA0);
    sceVu0CopyMatrix(s0 + 0xE0, s1[1] + 0xE0);
    sceVu0CopyVector(s0 + 0x130, s1[1] + 0x130);
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
}
