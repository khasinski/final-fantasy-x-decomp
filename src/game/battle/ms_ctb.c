/* tu_192 0x1c0720-0x1c0c98: low; ~Ms (config/tu_map.tsv) */
/* Turn timing (CTB) and weak state of the battle characters. At the start of a battle it rolls for a preemptive
 * attack by the party or an ambush and sets the first CTB value of everyone; later it computes the CTB until a
 * character's next turn from agility, Haste and Slow. The rest grades HP into four levels and picks the matching weak
 * state, with sleep, silence, darkness, death and being underwater taken into account. */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"

#ifdef FFX_TARGET_SEP28
extern char g_MsPlayerFirstAttackFmt[], g_MsMonsterFirstAttackFmt[];
#endif

int MsGetFirstAttack(int rate) {
    int r = 0;
    int rnd = (u8)brnd(1);
    int i;

    for (i = 0; i < 0x12; i++) {
        if (MsGetChr(i)->participation.bytes.active != 0 && ((MsGetSavePlayerPtr(i)->abilityFlags[0] >> BTL_AB0_INITIATIVE) & 1)) {
            int t = rnd - 1;
            rnd = t - rate;
            break;
        }
    }
    if (rnd < rate) {
        r = 1;
#ifdef FFX_TARGET_SEP28
        printf(g_MsPlayerFirstAttackFmt);
#endif
    }
    if (rnd >= 0xFF - rate) {
        r = 2;
#ifdef FFX_TARGET_SEP28
        printf(g_MsMonsterFirstAttackFmt);
#endif
    }
    return r;
}

int MsSetFirstCTB(int mode)
{
    BtlChr *c;
    BattleCtbEntry *base;
    int i;
    int min;
    int v;

    min = -1;
    for (i = 0; i < 0x1F; i++) {
        c = MsGetChr(i);
        c->params.baseCtb = MsGetRomCTBcount(c->params.agility) * 3;
    }
    for (i = 0; i < 0x12; i++) {
        c = MsGetChr(i);
        switch (mode) {
        case 1:
            v = 0;
            break;
        case 2:
            v = c->params.baseCtb;
            break;
        default:
            base = MsGetRomCTBbase(c->params.agility);
            v = c->params.baseCtb - brnd(MsGetRndChr(i, 0)) % (base->initialVariance + 1);
            break;
        }
        c->params.ctb = MsAdjustCTB(c, !((c->params.abilityFlags[0] >> BTL_AB0_FIRST_STRIKE) & 1) ? v : 0, c->params.statusTurns[BTL_HASTE], c->params.statusTurns[BTL_SLOW]);
        if (c->participation.bytes.active != 0) {
            if (min < 0 || c->params.ctb < min) {
                min = c->params.ctb;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        c = MsGetMon(i);
        switch (mode) {
        case 1:
            v = c->params.baseCtb;
            break;
        case 2:
            v = 0;
            break;
        default:
            v = c->params.baseCtb * 100 / (100 - brnd(MsGetRndChr(i + 0x14, 0)) % 11);
            v = v > -1 ? v : 0;
            break;
        }
        if ((c->params.abilityFlags[0] >> BTL_AB0_FIRST_STRIKE) & 1) {
            v = 0;
        }
        c->params.ctb = MsAdjustCTB(c, v, c->params.statusTurns[BTL_HASTE], c->params.statusTurns[BTL_SLOW]);
        if (c->participation.bytes.active != 0) {
            if (min < 0 || c->params.ctb < min) {
                min = c->params.ctb;
            }
        }
    }
    for (i = 0; i < 0x1F; i++) {
        c = MsGetChr(i);
        if (c->participation.bytes.active != 0) {
            c->params.ctb -= min;
        }
    }
    return min;
}

int MsGetNextCTB(BtlChr *c, int a, int b, int d) {
    int m = a > 0 ? a : 1;
    return MsAdjustCTB(c, MsGetRomCTBcount(c->params.agility) * m, b, d);
}

int MsAdjustCTB(BtlChr *c, int b, int half, int dbl) {
    int v = b;
    if (half != 0) {
        v = b / 2;
    }
    return MsCheckRange(dbl ? v * 2 : v, 0, 255);
}

int MsCalcWeakLevel(int a, int b) {
    int q = 0;
    if (b != 0) {
        q = a * 4 / b;
    }
    if (a <= 0) {
        return 3;
    }
    if (q <= 0) {
        return 2;
    }
    return q < 2;
}

int MsSetChrWeak(int id, int mode) {
    BtlChr *c = MsGetChr(id);
    int s = MsCalcWeakLevel(c->params.currentHp, c->params.maxHp);
    int t;

    if (c->weakMotionOff != 0) {
        mode = 0;
    } else if (mode == -1) {
        mode = s;
        t = 0;
        if (mode == 0) {
            if (c->params.statusTurns[BTL_SLEEP] != 0 || c->params.statusTurns[BTL_SILENCE] != 0 || c->params.statusTurns[BTL_DARKNESS] != 0) {
                mode = 1;
            }
        }
        if (mode == 3) {
            if (MsCheckDeathMotion(id, c) == 0) {
                t = 1;
                mode = 2;
            }
            if (c->condition.bytes.death == 0) {
                mode = 2;
            }
        }
        if (mode == 2) {
            if (g_BtlUnderwater != 0) {
                mode = 1;
            }
            if (MsGetRamChrSummon(id) != 0) {
                t ^= 1;
                mode = t;
            }
        }
    }
    c->params.weakLevel = s;
    c->params.weakState = mode;
    return mode;
}

int MsGetChrVigor(int id) {
    BtlChr *c = MsGetChr(id);
    if (MsCalcWeakLevel(c->params.currentHp, c->params.maxHp) == 0 && MsGetChrStatDeath(id) == 0) {
        if (MsGetChrStatStone(id) == 0) {
            return 1;
        }
    }
    return 0;
}
