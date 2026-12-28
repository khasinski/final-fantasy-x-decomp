/* tu_041 0x123844-0x124058: high; ~sg (config/tu_map.tsv) */
/* Sets the tables of positions and normals that the indexed vertex code of sg_1238B0.c reads. The packet builders for
 * character models in sg_10DE98.c, chr_10EA50.c and ch_10AD70.c call this first. A second function, which loads
 * matrices into VU0 registers, is not called. */
#include "common.h"
#include "vu0.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

#if VU0_ASM
INCLUDE_HASM("game/main/sg_vtex_set", Sg_Vu0LoadMatrices);

INCLUDE_HASM("game/main/sg_vtex_set", sg_setvtex_and_normal);
#else
/* Loads the matrices that later code expects in VU0 registers: $vf4-$vf7, $vf17-$vf19, and $vf21-$vf23 with its
 * translation in $vf20. Not called in the game. */
void Sg_Vu0LoadMatrices(const Vec4 *transform, const Vec4 *second, const Vec4 *third)
{
    vu0m_load4(&vu0_regs.vf[4], transform);
    __builtin_memcpy(&vu0_regs.vf[17], second, 3 * sizeof(Vu0Vec));
    __builtin_memcpy(&vu0_regs.vf[21], third, 3 * sizeof(Vu0Vec));
    vu0_regs.vf[20] = vu0m_load(&third[3]);
}

/* Selects the tables that the indexed vertex functions read. The callers ignore the result, which the original does not set. */
int sg_setvtex_and_normal(Vec4 *positions, Vec4 *normals)
{
    g_SgVtexTable = (sptr)positions;
    g_SgNormTable = (sptr)normals;
    return 0;
}
#endif
