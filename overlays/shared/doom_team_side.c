#include "common.h"

extern signed char *MsGetBattleList(int, int *);

int effect_chr_get_team_side(int chr_id)
{
    int party_count;
    int enemy_count;
    signed char *p;
    int i;

    p = MsGetBattleList(9, &party_count);
    for (i = 0; i < party_count; i++) {
        if (chr_id == p[i]) {
            return 1;
        }
    }
    p = MsGetBattleList(11, &enemy_count);
    for (i = 0; i < enemy_count; i++) {
        if (chr_id == p[i]) {
            return 0;
        }
    }
    return -1;
}
