/* tu_041 0x123844-0x124058: high; ~sg (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

#if VU0_ASM
INCLUDE_HASM("game/main/sg_123844", func_00123844);

INCLUDE_HASM("game/main/sg_123844", func_00123878);
#else
/* Loads the matrices that later code expects in VU0 registers: $vf4-$vf7, $vf17-$vf19, and $vf21-$vf23 with its
 * translation in $vf20. Not called in the game. */
void func_00123844(const Vec4 *transform, const Vec4 *second, const Vec4 *third)
{
    vu0m_load4(&vu0_regs.vf[4], transform);
    __builtin_memcpy(&vu0_regs.vf[17], second, 3 * sizeof(Vu0Vec));
    __builtin_memcpy(&vu0_regs.vf[21], third, 3 * sizeof(Vu0Vec));
    vu0_regs.vf[20] = vu0m_load(&third[3]);
}

/* Selects the tables that the indexed vertex functions read. The callers ignore the result, which the original does not set. */
int func_00123878(Vec4 *positions, Vec4 *normals)
{
    D_00580E00 = (sptr)positions;
    D_00580E04 = (sptr)normals;
    return 0;
}
#endif
