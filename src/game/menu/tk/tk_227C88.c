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

    _tk_TOSeqGetPoint(1, D_005713D0, &v[0], &v[1]);
    func_00226E10(p + 0x60, x, 0xD5);
    func_00226E10(p + 0x60 + v[0], x, 0xD6);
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

extern char D_005713E0[];
extern char D_00571400[];

SaveEquipment *TkSetLegendAbility(int id)
{
    s32 count;
    s32 idx;
    u16 *list;
    SaveEquipment *w;

    list = MsGetSaveWeaponList(id, -1, 0, &count);
    for (; count > 0; count--, list++) {
        w = MsGetSaveWeapon(*list, &idx);
        if (((w->flags >> 2) & 1) && w->owner == id) {
            func_002EF240(D_005713E0, id);
            return w;
        }
    }
    func_002EF240(D_00571400, id);
    return 0;
}

int func_00227FD8(int id, int sel)
{
    u16 *src;
    u16 *dst;
    SaveEquipment *rec;
    int ok;
    int i;

    sel--;
    switch (id) {
    case 0:
        src = D_0036E878[sel];
        break;
    case 1:
        src = D_0036E888[sel];
        break;
    case 2:
        src = D_0036E8D8[sel];
        break;
    case 3:
        src = D_0036E898[sel];
        break;
    case 4:
        src = D_0036E8A8[sel];
        break;
    case 5:
        src = D_0036E8B8[sel];
        break;
    case 6:
        src = D_0036E8C8[sel];
        break;
    case 7:
        src = D_0036E8E8[sel];
        break;
    case 8:
        src = D_0036E8F8[sel];
        break;
    case 9:
        src = D_0036E908[sel];
        break;
    case 10:
        src = D_0036E918[sel];
        break;
    case 11:
        src = D_0036E928[sel];
        break;
    case 12:
        src = D_0036E938[sel];
        break;
    case 13:
        src = D_0036E958[sel];
        break;
    case 14:
        src = D_0036E948[sel];
        break;
    case 15:
        src = D_0036E968[sel];
        break;
    case 16:
        src = D_0036E978[sel];
        break;
    case 17:
        src = D_0036E988[sel];
        break;
    default:
        src = 0;
        break;
    }
    ok = 0;
    rec = TkSetLegendAbility(id);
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

int func_00228200(void) { return func_00220828(); }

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

    plate = D_00326200;
    plate.rect[0] = D_00326200.rect[0] + x - g_TkMn2IShopBuySellPlate.rect[0];
    plate.rect[1] = D_00326200.rect[1] + y - g_TkMn2IShopBuySellPlate.rect[1];
    TkMn2DrawCommonWindow(&plate);

    plate = D_00326218;
    plate.rect[0] = D_00326218.rect[0] + x - g_TkMn2IShopBuySellPlate.rect[0];
    plate.rect[1] = D_00326218.rect[1] + y - g_TkMn2IShopBuySellPlate.rect[1];
    TkMn2DrawCommonWindow(&plate);

    px = x + D_00326218.rect[0] - g_TkMn2IShopBuySellPlate.rect[0] + D_003261C0[0];
    py = y + D_00326218.rect[1] - g_TkMn2IShopBuySellPlate.rect[1] + D_003261C0[1];
    func_00226D88(px, py, 8);
    func_00226E10(px + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, py + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
    _tk_TkMn2DrawMenuItem(item, px, py, 0);

    px = x + D_00326218.rect[0] - g_TkMn2IShopBuySellPlate.rect[0] + D_00326230[0];
    py = y + D_00326218.rect[1] - g_TkMn2IShopBuySellPlate.rect[1] + D_00326230[1];
    func_00226E10(px + 0x10, py, 0xFF);
    TkMn2DrawValueMR(px + g_TkMn2IShopBuySellCountOfs[0], py + g_TkMn2IShopBuySellCountOfs[1], count, 0);
    TkMn2DrawValueMR(px + g_TkMn2IShopBuySellMaxCountOfs[0], py + g_TkMn2IShopBuySellMaxCountOfs[1], max_count, 0);

    px = x + D_00326240[0] - g_TkMn2IShopBuySellPlate.rect[0];
    py = y + D_00326240[1] - g_TkMn2IShopBuySellPlate.rect[1];
    func_00226210(px, py, 0x14);
    _tk_TOSeqGetPoint(1, D_005713D0, &pt0, &pt1);
    func_00226E10(px + D_00326248[0] + 0x60, py + D_00326248[1], 0xD5);
    func_00226E10(px + D_00326248[0] + 0x60 + pt0, py + D_00326248[1], 0xD6);
    func_00226E10(px + D_00326250[0] + 0x60, py + D_00326250[1], 0xD5);
    func_00226E10(px + D_00326250[0] + 0x60 + pt0, py + D_00326250[1], 0xD6);

    TkMn2DrawValueSR(
        x + D_00326240[0] - g_TkMn2IShopBuySellPlate.rect[0] + D_00326248[0] + D_00326268[0],
        y + D_00326240[1] - g_TkMn2IShopBuySellPlate.rect[1] + D_00326248[1] + D_00326268[1],
        unit_price < 0 ? -unit_price : unit_price,
        0x25);

    rem = gil - unit_price;
    TkMn2DrawValueSR(
        x + D_00326240[0] - g_TkMn2IShopBuySellPlate.rect[0] + D_00326250[0] + D_00326270[0],
        y + D_00326240[1] - g_TkMn2IShopBuySellPlate.rect[1] + D_00326250[1] + D_00326270[1],
        rem > 999999999 ? 999999999 : rem,
        0x25);
}

void TkMn2WeaponBuySellWindow(int x, int y, int item, int price, int gil)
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

    plate = D_00326130;
    plate.rect[0] = D_00326130.rect[0] + x - g_TkMn2WShopBuySellPlate.rect[0];
    plate.rect[1] = D_00326130.rect[1] + y - g_TkMn2WShopBuySellPlate.rect[1];
    TkMn2DrawCommonWindow(&plate);

    px = x + D_00326130.rect[0] - g_TkMn2WShopBuySellPlate.rect[0] + D_00326100[0];
    py = y + D_00326130.rect[1] - g_TkMn2WShopBuySellPlate.rect[1] + D_00326100[1];
    func_00226D88(px, py, 8);
    func_00226E10(px + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, py + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
    TkMn2DrawMenuWeapon2(item, px, py, 0);

    px = x + D_003260E8[0] - g_TkMn2WShopBuySellPlate.rect[0];
    py = y + D_003260E8[1] - g_TkMn2WShopBuySellPlate.rect[1];
    func_00226210(px, py, 0x14);
    _tk_TOSeqGetPoint(1, D_005713D0, &pt0, &pt1);
    func_00226E10(px + D_003260D0[0] + 0x60, py + D_003260D0[1], 0xD5);
    func_00226E10(px + D_003260D0[0] + 0x60 + pt0, py + D_003260D0[1], 0xD6);
    func_00226E10(px + D_003260D8[0] + 0x60, py + D_003260D8[1], 0xD5);
    func_00226E10(px + D_003260D8[0] + 0x60 + pt0, py + D_003260D8[1], 0xD6);

    TkMn2DrawValueSR(
        x + D_003260E8[0] - g_TkMn2WShopBuySellPlate.rect[0] + D_00326248[0] + D_003260F0[0],
        y + D_003260E8[1] - g_TkMn2WShopBuySellPlate.rect[1] + D_00326248[1] + D_003260F0[1],
        price < 0 ? -price : price,
        0x25);

    rem = gil - price;
    TkMn2DrawValueSR(
        x + D_003260E8[0] - g_TkMn2WShopBuySellPlate.rect[0] + D_00326250[0] + D_003260F8[0],
        y + D_003260E8[1] - g_TkMn2WShopBuySellPlate.rect[1] + D_00326250[1] + D_003260F8[1],
        rem > 999999999 ? 999999999 : rem,
        0x25);
}

void TkMn2InitWork(void)
{
    g_TkMn2DrawEndMax = 0;
    g_TkMn2DrawUsedMax = 0;
    g_TkMn2SummonGrowMax = 0;
    D_00693858 = 0;
    D_0069385C = 1;
}
