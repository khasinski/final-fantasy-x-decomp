/* tu_285 0x265f78-0x266a48: medium; ~Nkz (config/tu_map.tsv) */
/* Game balance values and rules of several systems. Tidus and Lulu overdrive: cursor speed, target width, time limit
 * and the step tables for to_btl_hud.c. Shops: the price of a weapon or armor from its abilities and slots. Sphere
 * Grid: which node a special sphere may be used on, and what it does there (change the node, clear it, activate it,
 * warp the character). Also two formulas for the HP and MP gain of an aeon. */
#include "common.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/status_history.h"
#include "ffx/particle_work_ext.h"

int NkzGetTidusLimitCursorSpeed(int i)
{
    IntTab4 tab = g_NkzTidusLimitCursorSpeedTable;

    return tab.v[i];
}

int NkzGetTidusLimitTargetWidth(int i)
{
    IntTab4 tab = g_NkzTidusLimitTargetWidthTable;

    return tab.v[i];
}

float NkzGetLuluLimitTime(int i)
{
    return 4.0f;
}

int NkzGetLuluLimitMidareCount(int a)
{
    int r = 3;

    MsGetRamChrMag(5);
    switch (a) {
    case 0:
        r = 2;
        break;
    case 1:
        r = 2;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        r = 2;
        break;
    case 4:
        r = 2;
        break;
    case 5:
        r = 2;
        break;
    case 6:
        r = 2;
        break;
    case 7:
        r = 2;
        break;
    case 8:
        r = 2;
        break;
    case 9:
        r = 2;
        break;
    case 10:
        r = 2;
        break;
    case 11:
        r = 2;
        break;
    case 12:
        r = 2;
        break;
    case 13:
        r = 2;
        break;
    case 14:
        r = 2;
        break;
    case 15:
        r = 2;
        break;
    case 16:
        r = 2;
        break;
    case 17:
        r = 4;
        break;
    case 18:
        r = 5;
        break;
    }
    return r;
}

void NkzSetLuluLimitTbl(int kind)
{
    int lv = MsGetRamChrMag(5);

    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (lv < 35) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1122333344444444);
        } else if (lv < 60) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111222222233333);
        } else if (lv < 100) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111122222222222);
        } else if (lv < 200) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111122222222);
        } else if (lv < 255) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111111111222);
        } else {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111111111111);
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        if (lv < 25) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1123444444445555);
        } else if (lv < 45) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1122333344444444);
        } else if (lv < 90) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111222222233333);
        } else if (lv < 200) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111122222222222);
        } else if (lv < 255) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111122222222);
        } else {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111111111111);
        }
        break;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        if (lv < 40) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1123444444445555);
        } else if (lv < 75) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1122333344444444);
        } else if (lv < 100) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111222222233333);
        } else if (lv < 200) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111122222222222);
        } else if (lv < 255) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111122222222);
        } else {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111122222222);
        }
        break;
    case 15:
    case 16:
        if (lv < 30) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1123334444445555);
        } else if (lv < 50) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1122333344444444);
        } else if (lv < 100) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111222222233333);
        } else if (lv < 200) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111122222222222);
        } else if (lv < 255) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111122222222);
        } else {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1111111111111111);
        }
        break;
    case 17:
        if (lv < 50) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1346666666666666);
        } else if (lv < 75) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1245555555555555);
        } else if (lv < 100) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1244445555555555);
        } else if (lv < 255) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1233334444555555);
        } else {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1122333344445555);
        }
        break;
    case 18:
        if (lv < 40) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1357777777777777);
        } else if (lv < 75) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1356666666666666);
        } else if (lv < 150) {
            TOBtlSetLuluLimitTbl(g_NkzLuluLimitSteps1346666666666666);
        } else if (lv < 255) {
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

int AbmapScaledLevelValue(int a0, int a1, int a2)
{
    FloatTab5 t1 = g_AbmapLevelScale;
    int x = a0 + 50;
    FloatTab5 t2 = g_AbmapLevelScale;

    if (a2 == 4) {
        return 100000;
    }
    return (int)((float)x * t1.v[a1] * t2.v[a2]);
}

int abmap_special_sphere_select_check(int a, int b, AbmNodeParam *o, int ch)
{
    int i;

    switch (a) {
    case 1:
        if (o->icon == 0x12) {
            return 1;
        }
        break;
    case 2:
        if (o->icon == 0x11) {
            return 1;
        }
        break;
    case 3:
        if (o->icon == 0) {
            return 1;
        }
        break;
    case 4:
        if (o->icon == 0x10) {
            return 1;
        }
        break;
    case 8:
        if (abmap_check_getpanel(ch, b) == 0 && o->icon == 0xF && abmap_check_getpanel_other(ch, b) != 0) {
            return 1;
        }
        break;
    case 9:
        if (abmap_check_getpanel(ch, b) == 0 && o->icon == 0xE && abmap_check_getpanel_other(ch, b) != 0) {
            return 1;
        }
        break;
    case 10:
        if (abmap_check_getpanel(ch, b) == 0 && o->icon == 0xC && abmap_check_getpanel_other(ch, b) != 0) {
            return 1;
        }
        break;
    case 11:
        if (abmap_check_getpanel(ch, b) == 0 && o->icon == 0xD && abmap_check_getpanel_other(ch, b) != 0) {
            return 1;
        }
        break;
    case 12:
        if (abmap_chr_node(ch) != b && abmap_check_getpanel(ch, b) != 0) {
            return 1;
        }
        break;
    case 13:
        if (abmap_chr_node(ch) != b && abmap_check_getpanel_other(ch, b) != 0) {
            return 1;
        }
        break;
    case 14:
        if (abmap_chr_node(ch) != b) {
            for (i = 0; i < 7; i++) {
                if (ch != i && MsGetSavePlyJoined(i) != 0 && abmap_chr_node(i) == b) {
                    return 1;
                }
            }
        }
        break;
    case 15:
        if (abmap_chr_node(ch) != b && !(o->flags & 0x8000)) {
            return 1;
        }
        break;
    case 5:
    case 6:
    case 7:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        if (o->icon == 1) {
            return 1;
        }
        break;
    case 23:
        if ((u8)(o->icon - 2) < 10) {
            return 1;
        }
        break;
    case 24:
        if (abmap_check_getpanel(ch, b) == 0 && (u8)(o->icon - 2) < 10 && abmap_check_getpanel_other(ch, b) != 0) {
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
    case 1:
    case 2:
    case 3:
    case 4:
        abmap_cheng_panel_thunk(1, nodeIndex);
        abmap_snd_chg_panel1();
        return 1;
    case 5:
        abmap_cheng_panel_thunk(0x19, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case 6:
        abmap_cheng_panel_thunk(0x23, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case 7:
        abmap_cheng_panel_thunk(0x24, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case 12:
    case 13:
    case 14:
    case 15:
        abmap_set_chr_pos(player, nodeIndex);
        return 1;
    case 16:
        abmap_cheng_panel_thunk(5, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case 17:
        abmap_cheng_panel_thunk(9, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case 18:
        abmap_cheng_panel_thunk(0xD, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case 19:
        abmap_cheng_panel_thunk(0x11, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case 20:
        abmap_cheng_panel_thunk(0x15, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case 21:
        abmap_cheng_panel_thunk(0x1D, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case 22:
        abmap_cheng_panel_thunk(0x21, nodeIndex);
        abmap_snd_chg_panel0();
        return 1;
    case 23:
        abmap_cheng_panel_thunk(1, nodeIndex);
        for (i = 0; i < 7; i++) {
            abmap_lost_panel(i, nodeIndex);
        }
        abmap_snd_chg_panel1();
        return 1;
    case 8:
    case 9:
    case 10:
    case 11:
    case 24:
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
    case 8: result = (gain); break;             \
    case 9: result = (gain); break;             \
    case 10: result = (gain); break;            \
    case 11: result = (gain); break;            \
    case 12: result = (gain); break;            \
    case 13: result = (gain); break;            \
    case 14: result = (gain); break;            \
    case 15: result = (gain); break;            \
    case 16: result = (gain); break;            \
    case 17: result = (gain); break;            \
    default:                                    \
        printf(g_NkzIllegalPcNumberFmt, aeon);  \
        result = 100;                           \
        break;                                  \
    }
#endif

int NkzAeonGainHp(int a, int n)
{
#ifdef EARLY_AEON_GAIN
    int r;

    EARLY_AEON_GAIN(r, a, n / 50);
#else
    int r = sqrt(n) * 0.25 + 16.0;
#endif

    if (r == 0) {
        r = 1;
    }
    return r;
}

int NkzAeonGainMp(int a, int n)
{
#ifdef EARLY_AEON_GAIN
    int r;

    EARLY_AEON_GAIN(r, a, n / 10);
#else
    int r = sqrt(n) * 2.0 / 3.0 + 10.0;
#endif

    if (r == 0) {
        r = 1;
    }
    return r;
}
