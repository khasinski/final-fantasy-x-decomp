/* tu_252 0x227c88-0x228b08: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_aeon.h"
#include "ffx/particle_tables.h"

extern void _tk_TOSeqGetPoint(int, const char *, s32 *, s32 *) __asm__("TOSeqGetPoint");

void TkMn2DrawGillPlate(int p, int x, int y)
{
    s32 v[2];

    _tk_TOSeqGetPoint(1, g_TkMn2GillSeqPosGilshape2, &v[0], &v[1]);
    TkMn2DrawShapeXY(p + 0x60, x, 0xD5);
    TkMn2DrawShapeXY(p + 0x60 + v[0], x, 0xD6);
    TkMn2DrawValueSR(p + g_TkMn2GillPlateValueOfs[0] - g_TkMn2GillPlateBaseOfs[0] + 0x60, x + g_TkMn2GillPlateValueOfs[1] - g_TkMn2GillPlateBaseOfs[1], y, 0x25);
}

void TkMsSetSaveParam(int idx) {
    int cur;
    int cur2;

    MsSetSaveParam(idx);
    cur = TkMenuGetHP(idx);
    if (TkMenuGetMaxHP(idx) < cur) {
        TkMenuSetHP(idx, TkMenuGetMaxHP(idx));
    }
    cur2 = TkMenuGetMP(idx);
    if (TkMenuGetMaxMP(idx) < cur2) {
        TkMenuSetMP(idx, TkMenuGetMaxMP(idx));
    }
}

void TkMsSetSaveParamAll(void) { MsSetSaveParamAll(); }

void SetSummonGrowMax(void)
{
    BattleUpgrade *p;
    s32 n;

    if (g_TkMn2SummonGrowMax == 0) {
        p = TkMn2GetSummonGrow();
        MsGetRomSummonGrow(&n);
        if (n == 0) return;
        if (p->isStat != 0) return;
        /* DEBT(ORDER): the first increment precedes the loop that decrements the count. */
        g_TkMn2SummonGrowMax++;
        p++;
        for (;;) {
            n--;
            if (n == 0) return;
            if (p->isStat != 0) return;
            g_TkMn2SummonGrowMax++;
            p++;
        }
    }
}

BattleUpgrade *TkMn2GetSummonGrow(void) {
    s32 buf;

    return MsGetRomSummonGrow(&buf);
}

int TkMn2GetSummonGrowMax(void)
{
    SetSummonGrowMax();
    return g_TkMn2SummonGrowMax;
}

BattleUpgrade *TkMn2GetKaizou(void) {
    s32 buf;

    return MsGetRomKaizou(&buf);
}

int TkMn2GetKaizouMax(void) {
    int v;

    MsGetRomKaizou(&v);
    return v;
}

extern char g_TkLegendWeaponFoundFmt[];
extern char g_TkLegendWeaponNotFoundFmt[];

SaveEquipment *TkFindLegendWeapon(int id)
{
    s32 count;
    u8 *idx;
    u16 *list;
    SaveEquipment *w;

    list = MsGetSaveWeaponList(id, -1, 0, &count);
    for (; count > 0; count--, list++) {
        w = MsGetSaveWeapon(*list, &idx);
        if (((w->flags >> 2) & 1) && w->owner == id) {
            func_002EF240(g_TkLegendWeaponFoundFmt, id);
            return w;
        }
    }
    func_002EF240(g_TkLegendWeaponNotFoundFmt, id);
    return 0;
}

int TkSetLegendAbility(int id, int sel)
{
    u16 *src;
    u16 *dst;
    SaveEquipment *rec;
    int ok;
    int i;

    sel--;
    switch (id) {
    case 0:
        src = g_TkLegendAbilitySetsChr0[sel];
        break;
    case 1:
        src = g_TkLegendAbilitySetsChr1[sel];
        break;
    case 2:
        src = g_TkLegendAbilitySetsChr2[sel];
        break;
    case 3:
        src = g_TkLegendAbilitySetsChr3[sel];
        break;
    case 4:
        src = g_TkLegendAbilitySetsChr4[sel];
        break;
    case 5:
        src = g_TkLegendAbilitySetsChr5[sel];
        break;
    case 6:
        src = g_TkLegendAbilitySetsChr6[sel];
        break;
    case 7:
        src = g_TkLegendAbilitySetsChr7[sel];
        break;
    case 8:
        src = g_TkLegendAbilitySetsChr8[sel];
        break;
    case 9:
        src = g_TkLegendAbilitySetsChr9[sel];
        break;
    case 10:
        src = g_TkLegendAbilitySetsChr10[sel];
        break;
    case 11:
        src = g_TkLegendAbilitySetsChr11[sel];
        break;
    case 12:
        src = g_TkLegendAbilitySetsChr12[sel];
        break;
    case 13:
        src = g_TkLegendAbilitySetsChr13[sel];
        break;
    case 14:
        src = g_TkLegendAbilitySetsChr14[sel];
        break;
    case 15:
        src = g_TkLegendAbilitySetsChr15[sel];
        break;
    case 16:
        src = g_TkLegendAbilitySetsChr16[sel];
        break;
    case 17:
        src = g_TkLegendAbilitySetsChr17[sel];
        break;
    default:
        src = 0;
        break;
    }
    ok = 0;
    rec = TkFindLegendWeapon(id);
    if (rec != 0) {
        if (src != 0) {
            dst = rec->abilities;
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

extern void _tk_TkMn2DrawMenuItem(int, int, int, int) __asm__("TkMn2DrawMenuItem"); /* DEBT(TYPE): funcs.h declares int */

void TkMn2BuySellWindow(int x, int y, int item, int count, int max_count, int unit_price, int gil)
{
    FlagRec plate;
    s32 pt0;
    s32 pt1;
    int px;
    int py;
    int rem;

    unit_price *= count;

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
    _tk_TkMn2DrawMenuItem(item, px, py, 0);

    px = x + g_TkMn2IShopBuySellItemPlate.rect[0] - g_TkMn2IShopBuySellPlate.rect[0] + g_TkMn2IShopBuySellCountIconOfs[0];
    py = y + g_TkMn2IShopBuySellItemPlate.rect[1] - g_TkMn2IShopBuySellPlate.rect[1] + g_TkMn2IShopBuySellCountIconOfs[1];
    TkMn2DrawShapeXY(px + 0x10, py, 0xFF);
    TkMn2DrawValueMR(px + g_TkMn2IShopBuySellCountOfs[0], py + g_TkMn2IShopBuySellCountOfs[1], count, 0);
    TkMn2DrawValueMR(px + g_TkMn2IShopBuySellMaxCountOfs[0], py + g_TkMn2IShopBuySellMaxCountOfs[1], max_count, 0);

    px = x + g_TkMn2IShopBuySellGilPlateRect[0] - g_TkMn2IShopBuySellPlate.rect[0];
    py = y + g_TkMn2IShopBuySellGilPlateRect[1] - g_TkMn2IShopBuySellPlate.rect[1];
    TkMn2DrawSheetCellPlate(px, py, 0x14);
    _tk_TOSeqGetPoint(1, g_TkMn2GillSeqPosGilshape2, &pt0, &pt1);
    TkMn2DrawShapeXY(px + g_TkMn2IShopBuySellGilShapeOfs1[0] + 0x60, py + g_TkMn2IShopBuySellGilShapeOfs1[1], 0xD5);
    TkMn2DrawShapeXY(px + g_TkMn2IShopBuySellGilShapeOfs1[0] + 0x60 + pt0, py + g_TkMn2IShopBuySellGilShapeOfs1[1], 0xD6);
    TkMn2DrawShapeXY(px + g_TkMn2IShopBuySellGilShapeOfs2[0] + 0x60, py + g_TkMn2IShopBuySellGilShapeOfs2[1], 0xD5);
    TkMn2DrawShapeXY(px + g_TkMn2IShopBuySellGilShapeOfs2[0] + 0x60 + pt0, py + g_TkMn2IShopBuySellGilShapeOfs2[1], 0xD6);

    TkMn2DrawValueSR(
        x + g_TkMn2IShopBuySellGilPlateRect[0] - g_TkMn2IShopBuySellPlate.rect[0] + g_TkMn2IShopBuySellGilShapeOfs1[0] + g_TkMn2IShopBuySellPriceOfs[0],
        y + g_TkMn2IShopBuySellGilPlateRect[1] - g_TkMn2IShopBuySellPlate.rect[1] + g_TkMn2IShopBuySellGilShapeOfs1[1] + g_TkMn2IShopBuySellPriceOfs[1],
        unit_price < 0 ? -unit_price : unit_price,
        0x25);

    rem = gil - unit_price;
    TkMn2DrawValueSR(
        x + g_TkMn2IShopBuySellGilPlateRect[0] - g_TkMn2IShopBuySellPlate.rect[0] + g_TkMn2IShopBuySellGilShapeOfs2[0] + g_TkMn2IShopBuySellRemainGilOfs[0],
        y + g_TkMn2IShopBuySellGilPlateRect[1] - g_TkMn2IShopBuySellPlate.rect[1] + g_TkMn2IShopBuySellGilShapeOfs2[1] + g_TkMn2IShopBuySellRemainGilOfs[1],
        rem > 999999999 ? 999999999 : rem,
        0x25);
}

void TkMn2WeaponBuySellWindow(int x, int y, sptr item, int price, int gil)
{
    FlagRec plate;
    s32 pt0;
    s32 pt1;
    int px;
    int py;
    int rem;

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
    _tk_TOSeqGetPoint(1, g_TkMn2GillSeqPosGilshape2, &pt0, &pt1);
    TkMn2DrawShapeXY(px + g_TkMn2WShopBuySellGilShapeOfs1[0] + 0x60, py + g_TkMn2WShopBuySellGilShapeOfs1[1], 0xD5);
    TkMn2DrawShapeXY(px + g_TkMn2WShopBuySellGilShapeOfs1[0] + 0x60 + pt0, py + g_TkMn2WShopBuySellGilShapeOfs1[1], 0xD6);
    TkMn2DrawShapeXY(px + g_TkMn2WShopBuySellGilShapeOfs2[0] + 0x60, py + g_TkMn2WShopBuySellGilShapeOfs2[1], 0xD5);
    TkMn2DrawShapeXY(px + g_TkMn2WShopBuySellGilShapeOfs2[0] + 0x60 + pt0, py + g_TkMn2WShopBuySellGilShapeOfs2[1], 0xD6);

    TkMn2DrawValueSR(
        x + g_TkMn2WShopBuySellGilPlateRect[0] - g_TkMn2WShopBuySellPlate.rect[0] + g_TkMn2IShopBuySellGilShapeOfs1[0] + g_TkMn2WShopBuySellPriceOfs[0],
        y + g_TkMn2WShopBuySellGilPlateRect[1] - g_TkMn2WShopBuySellPlate.rect[1] + g_TkMn2IShopBuySellGilShapeOfs1[1] + g_TkMn2WShopBuySellPriceOfs[1],
        price < 0 ? -price : price,
        0x25);

    rem = gil - price;
    TkMn2DrawValueSR(
        x + g_TkMn2WShopBuySellGilPlateRect[0] - g_TkMn2WShopBuySellPlate.rect[0] + g_TkMn2IShopBuySellGilShapeOfs2[0] + g_TkMn2WShopBuySellRemainGilOfs[0],
        y + g_TkMn2WShopBuySellGilPlateRect[1] - g_TkMn2WShopBuySellPlate.rect[1] + g_TkMn2IShopBuySellGilShapeOfs2[1] + g_TkMn2WShopBuySellRemainGilOfs[1],
        rem > 999999999 ? 999999999 : rem,
        0x25);
}

void TkMn2InitWork(void)
{
    g_TkMn2DrawEndMax = 0;
    g_TkMn2DrawUsedMax = 0;
    g_TkMn2SummonGrowMax = 0;
    g_TkMn2ListMax = 0;
    g_TkMn2ListCount = 1;
}
