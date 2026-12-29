#include "common.h"
#include "shared/battle/resident_api.h"


s32 effect_chr_get_team_side(s32 chr_id) {
    s32 cnt1;
    s32 cnt2;
    s8 *p1;
    s8 *p2;
    s32 i;

    p1 = (s8 *)MsGetBattleList(9, &cnt1);
    for (i = 0; i < cnt1; i++) {
        if (chr_id == p1[i]) {
            return 1;
        }
    }
    p2 = (s8 *)MsGetBattleList(11, &cnt2);
    for (i = 0; i < cnt2; i++) {
        if (chr_id == p2[i]) {
            return 0;
        }
    }
    return -1;
}
