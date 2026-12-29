/* tu_285 0x265f78-0x266a48: medium; ~Nkz (config/tu_map.tsv) */
/* Game balance values and rules of several systems. Tidus and Lulu overdrive: cursor speed, target width, time limit
 * and the step tables for to_btl_hud.c. Shops: the price of a weapon or armor from its abilities and slots. Sphere
 * Grid: which node a special sphere may be used on, and what it does there (change the node, clear it, activate it,
 * warp the character). Also the material cost of raising an aeon's HP or MP. */
#include "common.h"
#include "ffx/abmap_ids.h"
#include "ffx/battle_ids.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/status_history.h"
#include "ffx/particle_work_ext.h"

int NkzGetTidusLimitCursorSpeed(int level)
{
    IntTab4 tab = g_NkzTidusLimitCursorSpeedTable;

    return tab.v[level];
}

int NkzGetTidusLimitTargetWidth(int level)
{
    IntTab4 tab = g_NkzTidusLimitTargetWidthTable;

    return tab.v[level];
}

float NkzGetLuluLimitTime(int spell)
{
    return 4.0f;
}

/* TOBtl builds these indices by subtracting BTL_CMD_FURY_FIRST. */
enum FurySpell {
    FURY_BLIZZARD, FURY_FIRE, FURY_THUNDER, FURY_WATER,
    FURY_FIRA, FURY_BLIZZARA, FURY_THUNDARA, FURY_WATERA,
    FURY_FIRAGA, FURY_BLIZZAGA, FURY_THUNDAGA, FURY_WATERGA,
    FURY_BIO, FURY_DEMI, FURY_DEATH, FURY_DRAIN, FURY_OSMOSE,
    FURY_FLARE, FURY_ULTIMA
};

int NkzGetLuluLimitMidareCount(int spell)
{
    int count = 3;

    MsGetRamChrMag(BTL_LULU);
    /* Grouping the identical cases removes the spell jump table. */
    switch (spell) {
    case FURY_BLIZZARD:
        count = 2;
        break;
    case FURY_FIRE:
        count = 2;
        break;
    case FURY_THUNDER:
        count = 2;
        break;
    case FURY_WATER:
        count = 2;
        break;
    case FURY_FIRA:
        count = 2;
        break;
    case FURY_BLIZZARA:
        count = 2;
        break;
    case FURY_THUNDARA:
        count = 2;
        break;
    case FURY_WATERA:
        count = 2;
        break;
    case FURY_FIRAGA:
        count = 2;
        break;
    case FURY_BLIZZAGA:
        count = 2;
        break;
    case FURY_THUNDAGA:
        count = 2;
        break;
    case FURY_WATERGA:
        count = 2;
        break;
    case FURY_BIO:
        count = 2;
        break;
    case FURY_DEMI:
        count = 2;
        break;
    case FURY_DEATH:
        count = 2;
        break;
    case FURY_DRAIN:
        count = 2;
        break;
    case FURY_OSMOSE:
        count = 2;
        break;
    case FURY_FLARE:
        count = 4;
        break;
    case FURY_ULTIMA:
        count = 5;
        break;
    }
    return count;
}

void NkzSetLuluLimitTbl(int spell)
{
    int magic = MsGetRamChrMag(BTL_LULU);

    switch (spell) {
    case FURY_BLIZZARD:
    case FURY_FIRE:
    case FURY_THUNDER:
    case FURY_WATER:
        if (magic < 35) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1122333344444444);
        } else if (magic < 60) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111222222233333);
        } else if (magic < 100) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111122222222222);
        } else if (magic < 200) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111122222222);
        } else if (magic < 255) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111111111222);
        } else {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111111111111);
        }
        break;
    case FURY_FIRA:
    case FURY_BLIZZARA:
    case FURY_THUNDARA:
    case FURY_WATERA:
        if (magic < 25) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1123444444445555);
        } else if (magic < 45) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1122333344444444);
        } else if (magic < 90) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111222222233333);
        } else if (magic < 200) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111122222222222);
        } else if (magic < 255) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111122222222);
        } else {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111111111111);
        }
        break;
    case FURY_FIRAGA:
    case FURY_BLIZZAGA:
    case FURY_THUNDAGA:
    case FURY_WATERGA:
    case FURY_BIO:
    case FURY_DEMI:
    case FURY_DEATH:
        if (magic < 40) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1123444444445555);
        } else if (magic < 75) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1122333344444444);
        } else if (magic < 100) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111222222233333);
        } else if (magic < 200) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111122222222222);
        } else if (magic < 255) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111122222222);
        } else {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111122222222);
        }
        break;
    case FURY_DRAIN:
    case FURY_OSMOSE:
        if (magic < 30) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1123334444445555);
        } else if (magic < 50) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1122333344444444);
        } else if (magic < 100) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111222222233333);
        } else if (magic < 200) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111122222222222);
        } else if (magic < 255) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111122222222);
        } else {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111111111111);
        }
        break;
    case FURY_FLARE:
        if (magic < 50) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1346666666666666);
        } else if (magic < 75) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1245555555555555);
        } else if (magic < 100) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1244445555555555);
        } else if (magic < 255) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1233334444555555);
        } else {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1122333344445555);
        }
        break;
    case FURY_ULTIMA:
        if (magic < 40) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1357777777777777);
        } else if (magic < 75) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1356666666666666);
        } else if (magic < 150) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1346666666666666);
        } else if (magic < 255) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1345566666666666);
        } else {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1344555666666666);
        }
        break;
    }
}

typedef struct {
    float v[5];
} FloatTab5;

extern FloatTab5 g_AbmapLevelScale;

/* Both shop price calculations scale the sum independently by total
 * and free slots. A completely empty four-slot piece has a fixed price. */
int AbmapScaledLevelValue(int abilityGil, int slots, int emptySlots)
{
    FloatTab5 slotScale = g_AbmapLevelScale;
    int basePrice = abilityGil + 50;
    FloatTab5 emptyScale = g_AbmapLevelScale;

    if (emptySlots == 4) {
        return 100000;
    }
    return basePrice * slotScale.v[slots] * emptyScale.v[emptySlots];
}

int abmap_special_sphere_select_check(int action, int nodeIndex, AbmNodeParam *param, int player)
{
    int i;

    switch (action) {
    case ABM_SPHERE_KEY_1:
        if (param->icon == ABM_ICON_LOCK_1) {
            return 1;
        }
        break;
    case ABM_SPHERE_KEY_2:
        if (param->icon == ABM_ICON_LOCK_2) {
            return 1;
        }
        break;
    case ABM_SPHERE_KEY_3:
        if (param->icon == ABM_ICON_LOCK_3) {
            return 1;
        }
        break;
    case ABM_SPHERE_KEY_4:
        if (param->icon == ABM_ICON_LOCK_4) {
            return 1;
        }
        break;
    case ABM_SPHERE_SPECIAL:
        if (abmap_check_getpanel(player, nodeIndex) == 0 && param->icon == ABM_ICON_SPECIAL &&
            abmap_check_getpanel_other(player, nodeIndex) != 0) {
            return 1;
        }
        break;
    case ABM_SPHERE_SKILL:
        if (abmap_check_getpanel(player, nodeIndex) == 0 && param->icon == ABM_ICON_SKILL &&
            abmap_check_getpanel_other(player, nodeIndex) != 0) {
            return 1;
        }
        break;
    case ABM_SPHERE_WHITE_MAGIC:
        if (abmap_check_getpanel(player, nodeIndex) == 0 && param->icon == ABM_ICON_WHITE_MAGIC &&
            abmap_check_getpanel_other(player, nodeIndex) != 0) {
            return 1;
        }
        break;
    case ABM_SPHERE_BLACK_MAGIC:
        if (abmap_check_getpanel(player, nodeIndex) == 0 && param->icon == ABM_ICON_BLACK_MAGIC &&
            abmap_check_getpanel_other(player, nodeIndex) != 0) {
            return 1;
        }
        break;
    case ABM_SPHERE_RETURN:
        if (abmap_chr_node(player) != nodeIndex && abmap_check_getpanel(player, nodeIndex) != 0) {
            return 1;
        }
        break;
    case ABM_SPHERE_TELEPORT:
        if (abmap_chr_node(player) != nodeIndex && abmap_check_getpanel_other(player, nodeIndex) != 0) {
            return 1;
        }
        break;
    case ABM_SPHERE_FRIEND:
        if (abmap_chr_node(player) != nodeIndex) {
            for (i = 0; i < BTL_MAIN_PARTY; i++) {
                if (player != i && MsGetSavePlyJoined(i) != 0 && abmap_chr_node(i) == nodeIndex) {
                    return 1;
                }
            }
        }
        break;
    case ABM_SPHERE_WARP:
        if (abmap_chr_node(player) != nodeIndex && !(param->flags & ABM_NODE_LOCKED)) {
            return 1;
        }
        break;
    case ABM_SPHERE_LUCK:
    case ABM_SPHERE_HP:
    case ABM_SPHERE_MP:
    case ABM_SPHERE_STRENGTH:
    case ABM_SPHERE_DEFENSE:
    case ABM_SPHERE_MAGIC:
    case ABM_SPHERE_MAGIC_DEFENSE:
    case ABM_SPHERE_AGILITY:
    case ABM_SPHERE_EVASION:
    case ABM_SPHERE_ACCURACY:
        if (param->icon == ABM_ICON_EMPTY) {
            return 1;
        }
        break;
    case ABM_SPHERE_CLEAR:
        if ((u8)(param->icon - ABM_ICON_STRENGTH) < ABM_STAT_ICON_COUNT) {
            return 1;
        }
        break;
    case ABM_SPHERE_ATTRIBUTE:
        if (abmap_check_getpanel(player, nodeIndex) == 0 &&
            (u8)(param->icon - ABM_ICON_STRENGTH) < ABM_STAT_ICON_COUNT &&
            abmap_check_getpanel_other(player, nodeIndex) != 0) {
            return 1;
        }
        break;
    }
    return 0;
}

int abmap_para_get_special(int action, int nodeIndex, int player)
{
    int i;

    switch (action) {
    case ABM_SPHERE_KEY_1:
    case ABM_SPHERE_KEY_2:
    case ABM_SPHERE_KEY_3:
    case ABM_SPHERE_KEY_4:
        abmap_cheng_panel_thunk(ABM_PARAM_EMPTY, nodeIndex);
        abmap_snd_chg_panel1();
        return 1;
    case ABM_SPHERE_LUCK:
        abmap_cheng_panel_thunk(ABM_PARAM_LUCK_4, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case ABM_SPHERE_HP:
        abmap_cheng_panel_thunk(ABM_PARAM_HP_300, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case ABM_SPHERE_MP:
        abmap_cheng_panel_thunk(ABM_PARAM_MP_40, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case ABM_SPHERE_RETURN:
    case ABM_SPHERE_TELEPORT:
    case ABM_SPHERE_FRIEND:
    case ABM_SPHERE_WARP:
        abmap_set_chr_pos(player, nodeIndex);
        return 1;
    case ABM_SPHERE_STRENGTH:
        abmap_cheng_panel_thunk(ABM_PARAM_STRENGTH_4, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case ABM_SPHERE_DEFENSE:
        abmap_cheng_panel_thunk(ABM_PARAM_DEFENSE_4, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case ABM_SPHERE_MAGIC:
        abmap_cheng_panel_thunk(ABM_PARAM_MAGIC_4, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case ABM_SPHERE_MAGIC_DEFENSE:
        abmap_cheng_panel_thunk(ABM_PARAM_MAGIC_DEFENSE_4, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case ABM_SPHERE_AGILITY:
        abmap_cheng_panel_thunk(ABM_PARAM_AGILITY_4, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case ABM_SPHERE_EVASION:
        abmap_cheng_panel_thunk(ABM_PARAM_EVASION_4, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case ABM_SPHERE_ACCURACY:
        abmap_cheng_panel_thunk(ABM_PARAM_ACCURACY_4, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case ABM_SPHERE_CLEAR:
        abmap_cheng_panel_thunk(ABM_PARAM_EMPTY, nodeIndex);
        for (i = 0; i < BTL_MAIN_PARTY; i++) {
            abmap_lost_panel(i, nodeIndex);
        }
        abmap_snd_chg_panel1();
        return 1;
    case ABM_SPHERE_SPECIAL:
    case ABM_SPHERE_SKILL:
    case ABM_SPHERE_WHITE_MAGIC:
    case ABM_SPHERE_BLACK_MAGIC:
    case ABM_SPHERE_ATTRIBUTE:
        abmap_get_panel(player, nodeIndex);
        return 1;
    }
    return 0;
}

#if defined(FFX_TARGET_OCT26) || defined(FFX_MSG_EARLY)
/* Before the square-root formulas, HP and MP used the same per-aeon
 * switch as the other stats. Separate cases preserve the jump table. */
#define EARLY_AEON_GAIN(result, aeon, gain)     \
    switch (aeon) {                             \
    case BTL_VALEFOR: result = (gain); break;   \
    case BTL_IFRIT: result = (gain); break;     \
    case BTL_IXION: result = (gain); break;     \
    case BTL_SHIVA: result = (gain); break;     \
    case BTL_BAHAMUT: result = (gain); break;   \
    case BTL_ANIMA: result = (gain); break;     \
    case BTL_YOJIMBO: result = (gain); break;   \
    case BTL_CINDY: result = (gain); break;     \
    case BTL_SANDY: result = (gain); break;     \
    case BTL_MINDY: result = (gain); break;     \
    default:                                    \
        printf(g_NkzIllegalPcNumberFmt, aeon);  \
        result = 100;                           \
        break;                                  \
    }
#endif

int NkzAeonGainHp(int aeon, int currentHp)
{
#ifdef EARLY_AEON_GAIN
    int cost;

    EARLY_AEON_GAIN(cost, aeon, currentHp / 50);
#else
    int cost = sqrt(currentHp) * 0.25 + 16.0;
#endif

    if (cost == 0) {
        cost = 1;
    }
    return cost;
}

int NkzAeonGainMp(int aeon, int currentMp)
{
#ifdef EARLY_AEON_GAIN
    int cost;

    EARLY_AEON_GAIN(cost, aeon, currentMp / 10);
#else
    int cost = sqrt(currentMp) * 2.0 / 3.0 + 10.0;
#endif

    if (cost == 0) {
        cost = 1;
    }
    return cost;
}
