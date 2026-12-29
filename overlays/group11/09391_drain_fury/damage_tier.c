#include "families/fury/fury_packet_globals.h"
/* 09391 rank helper (112 B). */


extern int MsGetDamageInfoNext(int a, int b, int *outA, int *outB, int *outC);

int drain_beam_get_damage_tier(void)
{
    int dmg;

    MsGetDamageInfoNext(g_effect_id, effect_target_get_chr_id(-1), &dmg, 0, 0);
    if (dmg >= 0) {
        return 0;
    }
    dmg = -dmg;
    if (dmg < 100) {
        return 0;
    }
    if (dmg < 500) {
        return 1;
    }
    return 2;
}
