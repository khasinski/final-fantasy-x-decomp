#include "common.h"

#include "ovl_resident.h"
void func_01B0ACA0(int s2)
{
    int cnt;
    int i;
    u8 *s0 = MsGetBattleList(0x10, &cnt);

    for (i = 0; i < cnt; i++) {
        MsSetChrVisible(*s0++, s2);
    }
}
