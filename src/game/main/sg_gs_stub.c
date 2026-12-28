/* Graphics setup stub immediately after the EE runtime exit stub. */
#include "common.h"
#include "ffx/types.h"

void sceGsSetDefDBuff(SgDBuff *db, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm, s16 clear);
int sceGsSwapDBuff(SgDBuff *base, int side);

void func_001000C8(void)
{
    sceGsSetDefDBuff(0, 0, 0, 0, 0, 0, 0);
    sceGsSwapDBuff(0, 0);
}
