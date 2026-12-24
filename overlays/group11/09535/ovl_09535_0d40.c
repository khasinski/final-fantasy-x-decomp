/* Effect 09535 (Osmose Fury): tells how much MP the caster gets back from the next hit, in three steps (below 100,
 * below 500, more). The burst at the caster uses it to choose its particles. The scene comes from 09391 (Drain Fury):
 * for every hit a light flies on a curve from a target to the caster, 25 frames apart, over a darkened map. */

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
