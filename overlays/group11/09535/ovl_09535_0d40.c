/* 09535 rank helper (112 B). */

extern int g_effect_id;

extern int MsGetDamageInfoNext(int a, int b, int *outA, int *outB, int *outC);
extern int effect_target_get_chr_id(int);

int osmose_beam_get_damage_tier(void)
{
    int dmg;

    MsGetDamageInfoNext(g_effect_id, effect_target_get_chr_id(-1), 0, &dmg, 0);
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
