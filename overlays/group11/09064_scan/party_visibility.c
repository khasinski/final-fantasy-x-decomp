#include "common.h"

#include "shared/battle/resident_api.h"
void scan_set_party_visible(int s2)
{
    int cnt;
    int i;
    u8 *s0 = MsGetBattleList(0x10, &cnt);

    for (i = 0; i < cnt; i++) {
        MsSetChrVisible(*s0++, s2);
    }
}
