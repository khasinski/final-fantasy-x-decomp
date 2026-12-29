#include "common.h"

#include "shared/battle/resident_api.h"
void scan_set_party_visible(int visible)
{
    int cnt;
    int i;
    u8 *party = MsGetBattleList(0x10, &cnt);

    for (i = 0; i < cnt; i++) {
        MsSetChrVisible(*party++, visible);
    }
}
