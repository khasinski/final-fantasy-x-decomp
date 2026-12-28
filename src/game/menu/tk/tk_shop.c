/* tu_252 0x227c88-0x228b08: low; ~Tk (config/tu_map.tsv) */
/* Helpers for several menu screens. For the shops it draws the gil plate and the buy or sell panels with price and
 * remaining gil. It recalculates the stats of a character and cuts HP and MP to the new maximum, and gives access to
 * the tables for aeon abilities and Customize. It also finds the celestial weapon (legend weapon) of a character and
 * writes its four abilities for level 1 or 2; event scripts call this. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_aeon.h"
#include "ffx/particle_tables.h"

enum { GIL_MAX = 999999999 };

#if !defined(FFX_MSG_LEGACY) && !defined(FFX_TARGET_JP_INTL)
#define TK_ANIMATED_GIL
#endif

void TkMn2DrawGillPlate(int x, int y, int gil)
{
#ifdef TK_ANIMATED_GIL
    s32 step[2];

    TOSeqGetPoint(1, g_TkMn2GillSeqPosGilshape2, &step[0], &step[1]);
    TkMn2DrawShapeXY(x + 0x60, y, 0xD5);
    TkMn2DrawShapeXY(x + 0x60 + step[0], y, 0xD6);
#else
    TkMn2DrawShapeXY(x + 0x60, y, 0xD5);
    TkMn2DrawShapeXY(x + 0x60, y, 0xD6);
#endif
    TkMn2DrawValueSR(x + g_TkMn2GillPlateValueOfs[0] - g_TkMn2GillPlateBaseOfs[0] + 0x60, y + g_TkMn2GillPlateValueOfs[1] - g_TkMn2GillPlateBaseOfs[1], gil, 0x25);
}

void TkMsSetSaveParam(int chr) {
    int hp;
    int mp;

    MsSetSaveParam(chr);
    hp = TkMenuGetHP(chr);
    if (TkMenuGetMaxHP(chr) < hp) {
        TkMenuSetHP(chr, TkMenuGetMaxHP(chr));
    }
    mp = TkMenuGetMP(chr);
    if (TkMenuGetMaxMP(chr) < mp) {
        TkMenuSetMP(chr, TkMenuGetMaxMP(chr));
    }
}

void TkMsSetSaveParamAll(void) { MsSetSaveParamAll(); }

void SetSummonGrowMax(void)
{
    BattleUpgrade *upgrade;
    s32 count;

    if (g_TkMn2SummonGrowMax == 0) {
        upgrade = TkMn2GetSummonGrow();
        MsGetRomSummonGrow(&count);
        if (count == 0) return;
        if (upgrade->isStat != 0) return;
        /* DEBT(ORDER): the first increment precedes the loop that decrements the count. */
        g_TkMn2SummonGrowMax++;
        upgrade++;
        for (;;) {
            count--;
            if (count == 0) return;
            if (upgrade->isStat != 0) return;
            g_TkMn2SummonGrowMax++;
            upgrade++;
        }
    }
}

BattleUpgrade *TkMn2GetSummonGrow(void) {
    s32 count;

    return MsGetRomSummonGrow(&count);
}

int TkMn2GetSummonGrowMax(void)
{
    SetSummonGrowMax();
    return g_TkMn2SummonGrowMax;
}

BattleUpgrade *TkMn2GetKaizou(void) {
    s32 count;

    return MsGetRomKaizou(&count);
}

int TkMn2GetKaizouMax(void) {
    int count;

    MsGetRomKaizou(&count);
    return count;
}

extern char g_TkLegendWeaponFoundFmt[];
extern char g_TkLegendWeaponNotFoundFmt[];

SaveEquipment *TkFindLegendWeapon(int chr)
{
    s32 count;
    u8 *name;
    u16 *list;
    SaveEquipment *weapon;

    list = MsGetSaveWeaponList(chr, -1, 0, &count);
    for (; count > 0; count--, list++) {
        weapon = MsGetSaveWeapon(*list, &name);
        if (((weapon->flags >> 2) & 1) && weapon->owner == chr) {
            printf(g_TkLegendWeaponFoundFmt, chr);
            return weapon;
        }
    }
    printf(g_TkLegendWeaponNotFoundFmt, chr);
    return 0;
}

int TkSetLegendAbility(int chr, int set)
{
    u16 *src;
    u16 *dst;
    SaveEquipment *weapon;
    int ok;
    int i;

    set--;
    switch (chr) {
    case 0:
        src = g_TkLegendAbilitySetsChr0[set];
        break;
    case 1:
        src = g_TkLegendAbilitySetsChr1[set];
        break;
    case 2:
        src = g_TkLegendAbilitySetsChr2[set];
        break;
    case 3:
        src = g_TkLegendAbilitySetsChr3[set];
        break;
    case 4:
        src = g_TkLegendAbilitySetsChr4[set];
        break;
    case 5:
        src = g_TkLegendAbilitySetsChr5[set];
        break;
    case 6:
        src = g_TkLegendAbilitySetsChr6[set];
        break;
    case 7:
        src = g_TkLegendAbilitySetsChr7[set];
        break;
    case 8:
        src = g_TkLegendAbilitySetsChr8[set];
        break;
    case 9:
        src = g_TkLegendAbilitySetsChr9[set];
        break;
    case 10:
        src = g_TkLegendAbilitySetsChr10[set];
        break;
    case 11:
        src = g_TkLegendAbilitySetsChr11[set];
        break;
    case 12:
        src = g_TkLegendAbilitySetsChr12[set];
        break;
    case 13:
        src = g_TkLegendAbilitySetsChr13[set];
        break;
    case 14:
        src = g_TkLegendAbilitySetsChr14[set];
        break;
    case 15:
        src = g_TkLegendAbilitySetsChr15[set];
        break;
    case 16:
        src = g_TkLegendAbilitySetsChr16[set];
        break;
    case 17:
        src = g_TkLegendAbilitySetsChr17[set];
        break;
    default:
        src = 0;
        break;
    }
    ok = 0;
    weapon = TkFindLegendWeapon(chr);
    if (weapon != 0) {
        if (src != 0) {
            dst = weapon->abilities;
            for (i = 0; i < 4; i++) {
                *dst++ = *src++;
            }
            TkMsSetSaveParamAll();
            ok = 1;
        }
    }
    return ok;
}

void *TOMenuGetAbilitymapWorkAdrs_thunk(void) { return (void *)TOMenuGetAbilitymapWorkAdrs(); }

int TOMenuGetAbilitymapWorkSize_thunk(void) { return TOMenuGetAbilitymapWorkSize(); }

void *TkMn2GetExcelData(int id, ExcelTable *table) {
    u8 *text;

    return MsGetExcelData(id, table, &text);
}

void TkMn2BuySellWindow(int x, int y, int item, int count, int maxCount, int price, int gil)
{
    FlagRec plate;
#ifdef TK_ANIMATED_GIL
    s32 stepX;
    s32 stepY;
#else
    s32 stepX = 0;
#endif
    int px;
    int py;
    int remaining;

    price *= count;

    plate = g_TkMn2IShopBuySellPlate;
    plate.rect[0] = x;
    plate.rect[1] = y;
    TkMn2DrawCommonWindow(&plate);

    plate = g_TkMn2IShopBuySellGokeiwPlate;
    plate.rect[0] = g_TkMn2IShopBuySellGokeiwPlate.rect[0] + x - g_TkMn2IShopBuySellPlate.rect[0];
    plate.rect[1] = g_TkMn2IShopBuySellGokeiwPlate.rect[1] + y - g_TkMn2IShopBuySellPlate.rect[1];
    TkMn2DrawCommonWindow(&plate);

    plate = g_TkMn2IShopBuySellItemPlate;
    plate.rect[0] = g_TkMn2IShopBuySellItemPlate.rect[0] + x - g_TkMn2IShopBuySellPlate.rect[0];
    plate.rect[1] = g_TkMn2IShopBuySellItemPlate.rect[1] + y - g_TkMn2IShopBuySellPlate.rect[1];
    TkMn2DrawCommonWindow(&plate);

    px = x + g_TkMn2IShopBuySellItemPlate.rect[0] - g_TkMn2IShopBuySellPlate.rect[0] + g_TkMn2IShopBuySellItemOfs[0];
    py = y + g_TkMn2IShopBuySellItemPlate.rect[1] - g_TkMn2IShopBuySellPlate.rect[1] + g_TkMn2IShopBuySellItemOfs[1];
    TkMn2DrawShapeByKind(px, py, 8);
    TkMn2DrawShapeXY(px + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, py + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
    TkMn2DrawMenuItem(item, px, py, 0);

    px = x + g_TkMn2IShopBuySellItemPlate.rect[0] - g_TkMn2IShopBuySellPlate.rect[0] + g_TkMn2IShopBuySellCountIconOfs[0];
    py = y + g_TkMn2IShopBuySellItemPlate.rect[1] - g_TkMn2IShopBuySellPlate.rect[1] + g_TkMn2IShopBuySellCountIconOfs[1];
    TkMn2DrawShapeXY(px + 0x10, py, 0xFF);
    TkMn2DrawValueMR(px + g_TkMn2IShopBuySellCountOfs[0], py + g_TkMn2IShopBuySellCountOfs[1], count, 0);
    TkMn2DrawValueMR(px + g_TkMn2IShopBuySellMaxCountOfs[0], py + g_TkMn2IShopBuySellMaxCountOfs[1], maxCount, 0);

    px = x + g_TkMn2IShopBuySellGilPlateRect[0] - g_TkMn2IShopBuySellPlate.rect[0];
    py = y + g_TkMn2IShopBuySellGilPlateRect[1] - g_TkMn2IShopBuySellPlate.rect[1];
    TkMn2DrawSheetCellPlate(px, py, 0x14);
#ifdef TK_ANIMATED_GIL
    TOSeqGetPoint(1, g_TkMn2GillSeqPosGilshape2, &stepX, &stepY);
#endif
    TkMn2DrawShapeXY(px + g_TkMn2IShopBuySellGilShapeOfs1[0] + 0x60, py + g_TkMn2IShopBuySellGilShapeOfs1[1], 0xD5);
    TkMn2DrawShapeXY(px + g_TkMn2IShopBuySellGilShapeOfs1[0] + 0x60 + stepX, py + g_TkMn2IShopBuySellGilShapeOfs1[1], 0xD6);
    TkMn2DrawShapeXY(px + g_TkMn2IShopBuySellGilShapeOfs2[0] + 0x60, py + g_TkMn2IShopBuySellGilShapeOfs2[1], 0xD5);
    TkMn2DrawShapeXY(px + g_TkMn2IShopBuySellGilShapeOfs2[0] + 0x60 + stepX, py + g_TkMn2IShopBuySellGilShapeOfs2[1], 0xD6);

    TkMn2DrawValueSR(
        x + g_TkMn2IShopBuySellGilPlateRect[0] - g_TkMn2IShopBuySellPlate.rect[0] + g_TkMn2IShopBuySellGilShapeOfs1[0] + g_TkMn2IShopBuySellPriceOfs[0],
        y + g_TkMn2IShopBuySellGilPlateRect[1] - g_TkMn2IShopBuySellPlate.rect[1] + g_TkMn2IShopBuySellGilShapeOfs1[1] + g_TkMn2IShopBuySellPriceOfs[1],
        price < 0 ? -price : price,
        0x25);

    remaining = gil - price;
    TkMn2DrawValueSR(
        x + g_TkMn2IShopBuySellGilPlateRect[0] - g_TkMn2IShopBuySellPlate.rect[0] + g_TkMn2IShopBuySellGilShapeOfs2[0] + g_TkMn2IShopBuySellRemainGilOfs[0],
        y + g_TkMn2IShopBuySellGilPlateRect[1] - g_TkMn2IShopBuySellPlate.rect[1] + g_TkMn2IShopBuySellGilShapeOfs2[1] + g_TkMn2IShopBuySellRemainGilOfs[1],
        remaining > GIL_MAX ? GIL_MAX : remaining,
        0x25);
}

void TkMn2WeaponBuySellWindow(int x, int y, sptr item, int price, int gil)
{
    FlagRec plate;
#ifdef TK_ANIMATED_GIL
    s32 stepX;
    s32 stepY;
#else
    s32 stepX = 0;
#endif
    int px;
    int py;
    int remaining;

    plate = g_TkMn2WShopBuySellPlate;
    plate.rect[0] = x;
    plate.rect[1] = y;
    TkMn2DrawCommonWindow(&plate);

    plate = g_TkMn2WShopBuySellItemPlate;
    plate.rect[0] = g_TkMn2WShopBuySellItemPlate.rect[0] + x - g_TkMn2WShopBuySellPlate.rect[0];
    plate.rect[1] = g_TkMn2WShopBuySellItemPlate.rect[1] + y - g_TkMn2WShopBuySellPlate.rect[1];
    TkMn2DrawCommonWindow(&plate);

    px = x + g_TkMn2WShopBuySellItemPlate.rect[0] - g_TkMn2WShopBuySellPlate.rect[0] + g_TkMn2WShopBuySellWeaponOfs[0];
    py = y + g_TkMn2WShopBuySellItemPlate.rect[1] - g_TkMn2WShopBuySellPlate.rect[1] + g_TkMn2WShopBuySellWeaponOfs[1];
    TkMn2DrawShapeByKind(px, py, 8);
    TkMn2DrawShapeXY(px + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, py + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
    TkMn2DrawMenuWeapon2((SaveEquipment *)item, px, py, 0);

    px = x + g_TkMn2WShopBuySellGilPlateRect[0] - g_TkMn2WShopBuySellPlate.rect[0];
    py = y + g_TkMn2WShopBuySellGilPlateRect[1] - g_TkMn2WShopBuySellPlate.rect[1];
    TkMn2DrawSheetCellPlate(px, py, 0x14);
#ifdef TK_ANIMATED_GIL
    TOSeqGetPoint(1, g_TkMn2GillSeqPosGilshape2, &stepX, &stepY);
#endif
    TkMn2DrawShapeXY(px + g_TkMn2WShopBuySellGilShapeOfs1[0] + 0x60, py + g_TkMn2WShopBuySellGilShapeOfs1[1], 0xD5);
    TkMn2DrawShapeXY(px + g_TkMn2WShopBuySellGilShapeOfs1[0] + 0x60 + stepX, py + g_TkMn2WShopBuySellGilShapeOfs1[1], 0xD6);
    TkMn2DrawShapeXY(px + g_TkMn2WShopBuySellGilShapeOfs2[0] + 0x60, py + g_TkMn2WShopBuySellGilShapeOfs2[1], 0xD5);
    TkMn2DrawShapeXY(px + g_TkMn2WShopBuySellGilShapeOfs2[0] + 0x60 + stepX, py + g_TkMn2WShopBuySellGilShapeOfs2[1], 0xD6);

    TkMn2DrawValueSR(
        x + g_TkMn2WShopBuySellGilPlateRect[0] - g_TkMn2WShopBuySellPlate.rect[0] + g_TkMn2IShopBuySellGilShapeOfs1[0] + g_TkMn2WShopBuySellPriceOfs[0],
        y + g_TkMn2WShopBuySellGilPlateRect[1] - g_TkMn2WShopBuySellPlate.rect[1] + g_TkMn2IShopBuySellGilShapeOfs1[1] + g_TkMn2WShopBuySellPriceOfs[1],
        price < 0 ? -price : price,
        0x25);

    remaining = gil - price;
    TkMn2DrawValueSR(
        x + g_TkMn2WShopBuySellGilPlateRect[0] - g_TkMn2WShopBuySellPlate.rect[0] + g_TkMn2IShopBuySellGilShapeOfs2[0] + g_TkMn2WShopBuySellRemainGilOfs[0],
        y + g_TkMn2WShopBuySellGilPlateRect[1] - g_TkMn2WShopBuySellPlate.rect[1] + g_TkMn2IShopBuySellGilShapeOfs2[1] + g_TkMn2WShopBuySellRemainGilOfs[1],
        remaining > GIL_MAX ? GIL_MAX : remaining,
        0x25);
}

void TkMn2InitWork(void)
{
    g_TkMn2DrawEndMax = 0;
    g_TkMn2DrawUsedMax = 0;
#if defined(FFX_TARGET_SEP28) || defined(FFX_TARGET_EUDEMO) || defined(FFX_TARGET_EUBETA)
    {
        extern const char g_TkTraceSummonGrowMax[];
        printf(g_TkTraceSummonGrowMax, &g_TkMn2SummonGrowMax);
    }
#endif
    g_TkMn2SummonGrowMax = 0;
    g_TkMn2ListMax = 0;
    g_TkMn2ListCount = 1;
}

#ifndef FFX_PARTIAL_EE
/* TkSetLegendAbility copies four equipment ability IDs from the row for
 * upgrade 1 or 2. A slot with 0x00ff stays empty. The two rows for slots
 * 8 through 17 are identical at both upgrade levels. */
enum { LEGEND_EMPTY = 0x00ff };
#define LEGEND_FIRST { 0x8014, 0x800e, LEGEND_EMPTY, LEGEND_EMPTY }
#define LEGEND_FIXED { 0x800b, 0x807b, 0x8019, LEGEND_EMPTY }

u16 g_TkLegendAbilitySetsChr0[2][4] PAL_DATA("legend0") = {
    LEGEND_FIRST, { 0x8019, 0x800f, 0x8004, 0x8005 }
};
u16 g_TkLegendAbilitySetsChr1[2][4] PAL_DATA("legend1") = {
    LEGEND_FIRST, { 0x8019, 0x800f, 0x8012, 0x800d }
};
u16 g_TkLegendAbilitySetsChr3[2][4] PAL_DATA("legend3") = {
    LEGEND_FIRST, { 0x8019, 0x800f, 0x8012, 0x8004 }
};
u16 g_TkLegendAbilitySetsChr4[2][4] PAL_DATA("legend4") = {
    LEGEND_FIRST, { 0x8019, 0x800f, 0x8012, 0x8004 }
};
u16 g_TkLegendAbilitySetsChr5[2][4] PAL_DATA("legend5") = {
    LEGEND_FIRST, { 0x8019, 0x800f, 0x8006, 0x800d }
};
u16 g_TkLegendAbilitySetsChr6[2][4] PAL_DATA("legend6") = {
    LEGEND_FIRST, { 0x8019, 0x800f, 0x8012, 0x801a }
};
u16 g_TkLegendAbilitySetsChr2[2][4] PAL_DATA("legend2") = {
    LEGEND_FIRST, { 0x8019, 0x800f, 0x8001, 0x8003 }
};
u16 g_TkLegendAbilitySetsChr7[2][4] PAL_DATA("legend7") = {
    LEGEND_FIRST, { 0x8019, 0x800f, 0x8001, 0x8003 }
};
u16 g_TkLegendAbilitySetsChr8[2][4] PAL_DATA("legend8") = {
    { 0x807b, 0x8019, LEGEND_EMPTY, LEGEND_EMPTY },
    { 0x807b, 0x8019, LEGEND_EMPTY, LEGEND_EMPTY }
};
u16 g_TkLegendAbilitySetsChr9[2][4] PAL_DATA("legend9") = { LEGEND_FIXED, LEGEND_FIXED };
u16 g_TkLegendAbilitySetsChr10[2][4] PAL_DATA("legend10") = { LEGEND_FIXED, LEGEND_FIXED };
u16 g_TkLegendAbilitySetsChr11[2][4] PAL_DATA("legend11") = { LEGEND_FIXED, LEGEND_FIXED };
u16 g_TkLegendAbilitySetsChr12[2][4] PAL_DATA("legend12") = { LEGEND_FIXED, LEGEND_FIXED };
u16 g_TkLegendAbilitySetsChr14[2][4] PAL_DATA("legend14") = { LEGEND_FIXED, LEGEND_FIXED };
u16 g_TkLegendAbilitySetsChr13[2][4] PAL_DATA("legend13") = { LEGEND_FIXED, LEGEND_FIXED };
u16 g_TkLegendAbilitySetsChr15[2][4] PAL_DATA("legend15") = { LEGEND_FIXED, LEGEND_FIXED };
u16 g_TkLegendAbilitySetsChr16[2][4] PAL_DATA("legend16") = { LEGEND_FIXED, LEGEND_FIXED };
u16 g_TkLegendAbilitySetsChr17[2][4] PAL_DATA("legend17") = { LEGEND_FIXED, LEGEND_FIXED };

#undef LEGEND_FIXED
#undef LEGEND_FIRST
#endif
