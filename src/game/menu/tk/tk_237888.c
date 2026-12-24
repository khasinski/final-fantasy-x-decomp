/* tu_263 0x237888-0x23a450: low; ~Tk (config/tu_map.tsv) */
/* Weapon shop. It loads the ability prices, the stock of all shops and the shop weapons from disc, and runs the buy
 * and sell lists, the comparison with the gear now worn by the owner, and the yes/no windows. The buy price comes
 * from the abilities and slots and is scaled by the shop price ratio; the sell price is a quarter of the unscaled
 * value. After a purchase the player can equip the piece at once. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_transition.h"
#include "ffx/status_history.h"
#include "ffx/menu_popup.h"
#include "ffx/globals.h"

void MenuWShop_OpenCommandWindow(void)
{
    u8 *labels[4];
    u8 *help[4];

    labels[0] = TkMenuMainMes(0x16);
    labels[1] = TkMenuMainMes(0x17);
    labels[2] = TkMenuMainMes(0x18);
    help[0] = TkMenuMainHelp(0x16);
    help[1] = TkMenuMainHelp(0x17);
    help[2] = TkMenuMainHelp(0x18);
    g_MenuWShopListWindow = 0;
    g_MenuWShopSubWindow1 = 0;
    TkMenuOpenSubCmdWindowRect(0, labels, help, 3, 2, g_TkMn2IShopChoPlateWidth);
    MenuWShop_OpenSubWindow4();
}

void TkMn2GetWShopPos(void)
{
    TkMn2SeqGetRect(g_TkMn2WShopSeqRectWshplt, g_TkMn2WShopComparePlateRect);
    TkMn2SeqGetRect(g_TkMn2WShopSeqRectWshscrol, g_TkMn2WShopScrollBarRect);
    TkMn2SeqGetRect(g_TkMn2WShopSeqRectWgokei, &g_TkMn2WShopPanelPos);
    TkMn2SeqGetRect(g_TkMn2WShopSeqRectWgokeiw, g_TkMn2WShopBuySellItemPlateRect);
    TkMn2SeqGetRect(g_TkMn2WShopSeqRectGomojiplt2, g_TkMn2WShopBuySellGilPlateRect);
    TkMn2SeqGetRect(g_TkMn2WShopSeqRectWmojiplt1, g_TkMn2WShopCompareIcon0Pos);
    TkMn2SeqGetRect(g_TkMn2WShopSeqRectWmojiplt2, g_TkMn2WShopCompareIcon1Pos);
    TkMn2SeqGetPos(g_TkMn2WShopSeqPosWshnmplt, &g_TkMn2WShopOwnerFacePos);
    TkMn2SeqGetPos(g_TkMn2WShopSeqPosWshnm, g_TkMn2WShopCompareWeaponOfs);
    TkMn2SeqGetPos(g_TkMn2WShopSeqPosWsobipplt, &g_TkMn2WShopListOfs);
    TkMn2SeqGetPos(g_TkMn2WShopSeqPosWabplt, g_TkMn2WShopCompareAbilitiesPos0);
    TkMn2SeqGetPos(g_TkMn2WShopSeqPosWshabplt, g_TkMn2WShopCompareAbilitiesPos1);
    TkMn2SeqGetPos(g_TkMn2WShopSeqPosWgokeiw, g_TkMn2WShopGokeiwPos);
    TkMn2SeqGetPos(g_TkMn2WShopSeqPosWsobiplt, g_TkMn2WShopBuySellWeaponOfs);
    TkMn2SeqGetPos(g_TkMn2WShopSeqPosGomojiplt2, g_TkMn2WShopBuySellGilPlatePos);
    TkMn2SeqGetPos(g_TkMn2WShopSeqPosWgilshape1, g_TkMn2WShopBuySellGilShapeOfs1);
    TkMn2SeqGetPos(g_TkMn2WShopSeqPosWgilshape2, g_TkMn2WShopBuySellGilShapeOfs2);
    TkMn2SeqGetPos(g_TkMn2WShopSeqPosWgil1, g_TkMn2WShopBuySellPriceOfs);
    TkMn2SeqGetPos(g_TkMn2WShopSeqPosWgil2, g_TkMn2WShopBuySellRemainGilOfs);
    g_TkMn2WShopGokeiwColor = TkMn2SeqGetColor(g_TkMn2WShopSeqColWgokeiw);
    g_TkMn2WShopGilShapeColor1 = TkMn2SeqGetColor(g_TkMn2WShopSeqColWgilshape1);
    g_TkMn2WShopGilShapeColor2 = TkMn2SeqGetColor(g_TkMn2WShopSeqColWgilshape2);
    g_TkMn2WShopPlateColor0 = TkMn2SeqGetColor(g_TkMn2WShopSeqColWshplt1);
    g_TkMn2WShopPlateColor1 = TkMn2SeqGetColor(g_TkMn2WShopSeqColWshplt2);
    TkMn2GetCommonPlate(&g_TkMn2WShopComparePlate, g_TkMn2WShopSeqRectWshplt, g_TkMn2WShopSeqColWshplt1, g_TkMn2WShopSeqColWshplt2, 0xd8, 0xd9);
    TkMn2GetCommonPlate(&g_TkMn2WShopBuySellPlate, g_TkMn2WShopSeqRectWgokei, g_TkMn2WShopSeqColMssgwind0, g_TkMn2WShopSeqColMssgwind1, 0, 0);
    TkMn2GetCommonPlate(&g_TkMn2WShopBuySellItemPlate, g_TkMn2WShopSeqRectWgokeiw, g_TkMn2WShopSeqColWgokeiw, g_TkMn2WShopSeqColWgokeiw, 0, 0);
    g_TkMn2WShopPanelPos.y += 0x30;
}

void MenuWShop_InitCursor(Task *t)
{
    int i = 0;
    MenuListRow *e = SYS_TBL;

    for (; i < (u16)t->itemCount; i++, e++) {
        if (e->b3 != 0) {
            break;
        }
    }
    if (i == (u16)t->itemCount) {
        i = 0;
    }
    t->selection = i;
    t->firstRow = i - t->extent / 2;
    if (t->firstRow >= (u16)t->itemCount - t->extent) {
        t->firstRow = (u16)t->itemCount - t->extent;
    }
    if (t->firstRow < 0) {
        t->firstRow = 0;
    }
    t->targetRow = t->firstRow;
}

int MenuWShop_EquipLoss(int id) {
    u8 *buf;
    SaveEquipment *weapon = MsGetSaveWeapon(id, &buf);
    int owner = weapon->owner;
    int kind = weapon->kind;
    int oldHP = TkMenuGetHP(owner);
    int oldMP = TkMenuGetMP(owner);
    int oldGear;
    int loss = 0;

    if (kind != 0) {
        oldGear = TkMenuGetArmor(owner);
    } else {
        oldGear = TkMenuGetWeapon(owner);
    }
    MsEquipSaveWeapon(owner, kind, id);
    TkMsSetSaveParam(owner);
    if (TkMenuGetHP(owner) < oldHP) {
        loss |= 1;
    }
    if (TkMenuGetMP(owner) < oldMP) {
        loss |= 2;
    }
    MsEquipSaveWeapon(owner, kind, oldGear);
    TkMsSetSaveParam(owner);
    TkMenuSetHP(owner, oldHP);
    TkMenuSetMP(owner, oldMP);
    return loss;
}

void MenuWShop_EquipBought(int id) {
    u8 *buf;
    SaveEquipment *weapon = MsGetSaveWeapon(id, &buf);
    int kind = weapon->kind;
    int owner = weapon->owner;

    if (kind != 0) {
        TkMenuGetArmor(owner);
    } else {
        TkMenuGetWeapon(owner);
    }
    MsEquipSaveWeapon(owner, kind, id);
    TkMsSetSaveParam(owner);
}

SaveEquipment *MenuWShop_GetRecord(int id)
{
    return TkMn2GetExcelData(id & 0xFFF, g_MenuWShopWeaponTable);
}

int AbmapScaledLevelValue(int a, int b, int c);
int NkzGetWeaponSellPrice(int a, int b);

void Menu_DrawWeaponAbilities(int x, int y, SaveEquipment *weapon)
{
    int i = 0;
    int cy = y;

    for (; i < weapon->slots; i++) {
        TkMn2DrawShapeByKind(x, cy, 0x10);
        TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, cy + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
        cy += 0x20;
    }
    cy = y;
    for (i = 0; i < 4; i++, cy += 0x20) {
        u16 ability = weapon->abilities[i];
        if (ability != 0 && ability != 0xFF) {
            TkMenuDrawMenuAbility(ability, x, cy, 0);
        }
    }
}

void MenuWShop_DrawCompare(Task *t, int is_buy)
{
    int x;
    int y;
    u8 *buf0;
    u8 *buf1;
    SaveEquipment *cur;
    SaveEquipment *eq;
    ShopStock *list;
    int eq_idx;

    if ((u32)g_MenuWShopStockOwner >= 7) {
        return;
    }
    list = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);
    if (is_buy != 0) {
        cur = MenuWShop_GetRecord(list->ids[t->selection]);
    } else {
        MenuListRow *row = SYS_TBL;

        row += t->selection;
        cur = MsGetSaveWeapon(row->id, &buf0);
    }
    if (cur->kind != 0) {
        eq_idx = TkMenuGetArmor(g_MenuWShopStockOwner);
    } else {
        eq_idx = TkMenuGetWeapon(g_MenuWShopStockOwner);
    }
    if (eq_idx != 0xFF) {
        eq = MsGetSaveWeapon(eq_idx, &buf1);
    } else {
        eq = 0;
    }
    if (is_buy != 0) {
        TkMn2DrawCommonPlateL(&g_TkMn2WShopComparePlate);
        TkMn2DrawSheetCellPlate(g_TkMn2WShopCompareIcon0Pos[0], g_TkMn2WShopCompareIcon0Pos[1], 0x12);
        if (eq != 0) {
            Menu_DrawWeaponAbilities(g_TkMn2WShopCompareAbilitiesPos0[0], g_TkMn2WShopCompareAbilitiesPos0[1], eq);
            TkMn2DrawMenuWeapon2(eq, g_TkMn2WShopCompareWeaponOfs[0] + g_TkMn2WShopComparePlate.rect[0], g_TkMn2WShopCompareWeaponOfs[1] + g_TkMn2WShopComparePlate.rect[1], 0);
        } else {
            int bx = g_TkMn2WShopComparePlate.rect[0] + 0x1D;
            int by = g_TkMn2WShopComparePlate.rect[1] + 1;

            x = g_TkMn2WShopCompareWeaponOfs[0] + bx;
            y = g_TkMn2WShopCompareWeaponOfs[1] + by;
            TkMn2DrawMesL(x, y, TOMenuGetStatusMes(0x17), 0);
        }
        TkMn2DrawSheetCellPlate(g_TkMn2WShopCompareIcon1Pos[0], g_TkMn2WShopCompareIcon1Pos[1], 0x13);
        Menu_DrawWeaponAbilities(g_TkMn2WShopCompareAbilitiesPos1[0], g_TkMn2WShopCompareAbilitiesPos1[1], cur);
    } else {
        TkMn2DrawCommonPlateL(&g_TkMn2WShopComparePlate);
        TkMn2DrawSheetCellPlate(g_TkMn2WShopCompareIcon0Pos[0], g_TkMn2WShopCompareIcon0Pos[1], 0x12);
        if (eq != 0) {
            Menu_DrawWeaponAbilities(g_TkMn2WShopCompareAbilitiesPos0[0], g_TkMn2WShopCompareAbilitiesPos0[1], eq);
            TkMn2DrawMenuWeapon2(eq, g_TkMn2WShopCompareWeaponOfs[0] + g_TkMn2WShopComparePlate.rect[0], g_TkMn2WShopCompareWeaponOfs[1] + g_TkMn2WShopComparePlate.rect[1], 0);
        } else {
            int bx = g_TkMn2WShopComparePlate.rect[0] + 0x1D;
            int by = g_TkMn2WShopComparePlate.rect[1] + 1;

            x = g_TkMn2WShopCompareWeaponOfs[0] + bx;
            y = g_TkMn2WShopCompareWeaponOfs[1] + by;
            TkMn2DrawMesL(x, y, TOMenuGetStatusMes(0x17), 0);
        }
        TkMn2DrawSheetCellPlate(g_TkMn2WShopCompareIcon1Pos[0], g_TkMn2WShopCompareIcon1Pos[1], 0x13);
        Menu_DrawWeaponAbilities(g_TkMn2WShopCompareAbilitiesPos1[0], g_TkMn2WShopCompareAbilitiesPos1[1], cur);
    }
}

int MenuShop_WeaponPrice(SaveEquipment *weapon)
{
    int empty = weapon->slots;
    int slots = weapon->slots;
    int sum = 0;
    int i;
    int price;

    for (i = 0; i < slots; i++) {
        u16 ability = weapon->abilities[i];

        if (ability != 0xFF && ability != 0) {
            ShopPrice *e = TkMn2GetExcelData(ability & 0xFFF, g_MenuWShopAbilityPriceTable);

            empty--;
            sum += e->gil;
        }
    }
    if (empty < 0) {
        empty = 0;
    }
    price = AbmapScaledLevelValue(sum, slots, empty);
    price = (price * Get_g_AtelShopRatio()) / 100;
    if (price == 0) {
        price = 1;
    }
    return price;
}

int MenuShop_WeaponSellPrice(SaveEquipment *weapon)
{
    int slots = weapon->slots;
    int empty = slots;
    int sum = 0;
    int i;
    int price;
    int flags;

    for (i = 0; i < slots; i++) {
        u16 ability = weapon->abilities[i];

        if (ability != 0xFF && ability != 0) {
            ShopPrice *e = TkMn2GetExcelData(ability & 0xFFF, g_MenuWShopAbilityPriceTable);

            empty--;
            sum += e->gil;
        }
    }
    empty = AbmapScaledLevelValue(sum, slots, empty < 0 ? 0 : empty);
    price = NkzGetWeaponSellPrice(g_TkMenuWShopShopId, empty);
    flags = weapon->flags;
    if ((((u8)flags >> 2) & 1) || (((u8)flags >> 3) & 1) || (flags & 1)) {
        price = 0;
    }
    return price;
}

s32 MenuWShop_CanAfford(SaveEquipment *weapon) {
    s32 price;
    if (g_MenuWShopHasEmptyWeapon == 0) {
        return 0;
    }
    price = MenuShop_WeaponPrice(weapon);
    return MsGetGIL() >= price;
}

void MenuWShop_StockWindowCtrl(Task *t)
{
    g_MenuWShopStockOwner = -1;
    if (g_TkMenuSubCmdWindow0->selectionStep > 0 && g_TkMenuSubCmdWindow0->selection != 2) {
        /* EE_PROTO in this file: the original probably had no prototype here: the code keeps $v0 free for an int result. */
        EE_PROTO(s32 (*)(Task *), TkMenuCtrlSelFileWindow)(t);
        if (t->selection >= 0) {
            ShopStock *l = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);

            g_MenuWShopStockOwner = MenuWShop_GetRecord(l->ids[t->selection])->owner;
        }
    }
}


void MenuWShop_DrawBuyRow(Task *list, int x, int y, int index, int mode, ShopStock *stock)
{
    FlagRec rect;
    SaveEquipment *weapon;
    int value;
    if (!mode) y -= list->transition / 128;
    if (index >= 0 && index < (u16)list->itemCount) {
        weapon = MenuWShop_GetRecord(stock->ids[index]);
        value=MenuShop_WeaponPrice(weapon);
        rect=g_TkMn2IShopRowPlate;
        rect.rect[0]=x;
        rect.rect[1]=y;
        TkMn2DrawCommonPlateL(&rect);
        TkMn2DrawShapeXY(x+g_TkMn2IShopRowIconOfs[0]+96,y+g_TkMn2IShopRowIconOfs[1],0xD4);
        TkMn2DrawValueSR(x+g_TkMn2IShopRowWidth-g_TkMn2IShopRowPriceOfs[0],y+g_TkMn2IShopRowPriceOfs[1],value,0x25);
        TkMn2DrawMenuWeapon2(weapon,x,y,!MenuWShop_CanAfford(weapon));
        TkMn2DrawKickSyncPacket2();
    }
}

void MenuWShop_DrawBuyRows(Task *list, int mode, int firstRow, int x, int y, ShopStock *stock)
{
    int i;

    x += g_TkMn2WShopListOfs.x;
    y += g_TkMn2WShopListOfs.y;
    for (i = -1; i < 10; i++) {
        MenuWShop_DrawBuyRow(list, x, y, i + firstRow, mode, stock);
        TkMn2DrawKickSyncPacket2();
        y += 32;
    }
}

void MenuWShop_DrawBuyListCursor(Task *t, int x, int y) {
    x += 0xC;
    y += 1;
    TkMn2DrawHandCursor(x + g_TkMn2WShopListOfs.x, y + g_TkMn2WShopListOfs.y + ((t->selection - t->firstRow) << 5), 0);
}

void MenuWShop_DrawBuyList(Task *t)
{
    s16 y;
    ShopStock *ids;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    ids = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);
    y = g_TkMn2WShopListOfs.y;
    if (t->firstRow == t->targetRow) {
        TkMn2DrawScissorWipeY(y, 0x120, 0, t->transition);
        MenuWShop_DrawBuyRows(t, 0, t->firstRow, 0, -0x20, ids);
    } else {
        TkMn2DrawScissorWipeY(y, 0x120, 1, t->transition);
        MenuWShop_DrawBuyRows(t, 1, t->firstRow, 0, -0x20, ids);
        TkMn2DrawScissorWipeY(y, 0x120, 2, t->transition);
        MenuWShop_DrawBuyRows(t, 2, t->targetRow, 0, -(t->transition * 0x120) / 0x1000 - 0x20, ids);
    }
    TkMn2DrawScissorClear();
    if (g_TkMenuSubCmdWindow0->selectionStep > 0) {
        MenuWShop_DrawBuyListCursor(t, 0, 0);
    }
    TkMn2DrawVertBar(g_TkMn2WShopScrollBarRect[0], g_TkMn2WShopScrollBarRect[1], g_TkMn2WShopScrollBarRect[2], g_TkMn2WShopScrollBarRect[3], t->firstRow, t->extent, (u16)t->itemCount);
    TkMn2DrawKickSyncPacket();
}

int MenuWShop_ListWindowCanClose(Task *window) { return 1; }

Task *MenuWShop_OpenListWindow(void)
{
    Task *t = TkMenuMainAllocWindow();
    u16 count;

    t->layer = 3;
    t->requiredSelections = 1;
    count = g_TkMenuWShopCount.low;
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->update = MenuWShop_StockWindowCtrl;
    t->draw = MenuWShop_DrawBuyList;
    t->canClose = MenuWShop_ListWindowCanClose;
    t->itemCount = count;
    t->playSound = 0;
    t->selectionStep = -1;
    t->state = 0;
    t->extent = 9;
    g_MenuWShopListWindow = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void MenuWShop_CloseSubWindow0(void) {
    Task *t;

    if (g_MenuWShopListWindow) {
        g_MenuWShopListWindow->closeRequested = 1;
        t = g_MenuWShopListWindow;
        g_MenuWShopListWindow = 0;
        t->draw = 0;
    }
}

void MenuWShop_SubWindow1Ctrl(Task *t)
{
    u8 *buf[4];
    SaveEquipment *r;
    MenuListRow *tbl;

    g_MenuWShopStockOwner = -1;
    if (g_TkMenuSubCmdWindow0->selectionStep > 0 && g_TkMenuSubCmdWindow0->selection != 2) {
        TkMenuCtrlSelFileWindow(t);
        tbl = SYS_TBL;
        if (t->selection >= 0) {
            tbl += t->selection;
            if (tbl->id != 0) {
                r = MsGetSaveWeapon(tbl->id, buf);
                if (r->occupied != 0) {
                    g_MenuWShopStockOwner = r->owner;
                }
            }
        }
    }
}

void MenuWShop_DrawSellRow(Task *list, int x, int y, int index, int mode, ShopStock *unused)
{
    FlagRec rect;
    u8 *count;
    SaveEquipment *weapon;
    MenuListRow *entry = SYS_TBL;
    if (!mode) y -= list->transition / 128;
    if (index >= 0 && index < (u16)list->itemCount) {
        entry+=index;
        rect=g_TkMn2IShopRowPlate;
        rect.rect[0]=x;
        rect.rect[1]=y;
        TkMn2DrawCommonPlateL(&rect);
        TkMn2DrawShapeXY(x+g_TkMn2IShopRowIconOfs[0]+96,y+g_TkMn2IShopRowIconOfs[1],0xD4);
        if(entry->id) {
            int value;
            weapon=MsGetSaveWeapon(entry->id,&count);
            value=MenuShop_WeaponSellPrice(weapon);
            TkMn2DrawValueSR(x+g_TkMn2IShopRowWidth-g_TkMn2IShopRowPriceOfs[0],y+g_TkMn2IShopRowPriceOfs[1],value,0x25);
            TkMn2DrawMenuWeapon2(weapon,x,y,!entry->b3);
        }
    }
}

void MenuWShop_DrawSellRows(Task *list, int mode, int firstRow, int x, int y, ShopStock *stock)
{
    int i;

    x += g_TkMn2WShopListOfs.x;
    y += g_TkMn2WShopListOfs.y;
    for (i = -1; i < 10; i++) {
        MenuWShop_DrawSellRow(list, x, y, i + firstRow, mode, stock);
        TkMn2DrawKickSyncPacket2();
        y += 32;
    }
}

void MenuWShop_DrawSellListCursor(Task *t, int x, int y) {
    x += 0xC;
    y += 1;
    TkMn2DrawHandCursor(x + g_TkMn2WShopListOfs.x, y + g_TkMn2WShopListOfs.y + ((t->selection - t->firstRow) << 5), 0);
}

void MenuWShop_DrawSellList(Task *t)
{
    s16 y;
    ShopStock *ids;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    ids = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);
    y = g_TkMn2WShopListOfs.y;
    if (t->firstRow == t->targetRow) {
        TkMn2DrawScissorWipeY(y, 0x120, 0, t->transition);
        MenuWShop_DrawSellRows(t, 0, t->firstRow, 0, -0x20, ids);
    } else {
        TkMn2DrawScissorWipeY(y, 0x120, 1, t->transition);
        MenuWShop_DrawSellRows(t, 1, t->firstRow, 0, -0x20, ids);
        TkMn2DrawScissorWipeY(y, 0x120, 2, t->transition);
        MenuWShop_DrawSellRows(t, 2, t->targetRow, 0, -(t->transition * 0x120) / 0x1000 - 0x20, ids);
    }
    TkMn2DrawScissorClear();
    if (g_TkMenuSubCmdWindow0->selectionStep > 0) {
        MenuWShop_DrawSellListCursor(t, 0, 0);
    }
    TkMn2DrawVertBar(g_TkMn2WShopScrollBarRect[0], g_TkMn2WShopScrollBarRect[1], g_TkMn2WShopScrollBarRect[2], g_TkMn2WShopScrollBarRect[3], t->firstRow, t->extent, (u16)t->itemCount);
    TkMn2DrawKickSyncPacket();
}

int MenuWShop_SubWindow1CanClose(Task *window) { return 1; }

int MenuWShop_SubWindow1SelectionCheck(Task *window, int idx, int action)
{
    MenuListRow *e = SYS_TBL;

    e += idx;
    return e->id != 0;
}
static __inline__ void TkMenuInitCheckedWindow(Task *t, MenuWindowCallback update, MenuWindowCallback draw, MenuWindowCloseCheck canClose, MenuSelectionCheck check, int layer)
{
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->update = update;
    t->draw = draw;
    t->canClose = canClose;
    t->control.check = check;
    t->layer = layer;
}

void MenuWShop_OpenSubWindow1(void)
{
    Task *t = TkMenuMainAllocWindow();

    TkMenuInitCheckedWindow(t, MenuWShop_SubWindow1Ctrl, MenuWShop_DrawSellList, MenuWShop_SubWindow1CanClose, MenuWShop_SubWindow1SelectionCheck, 3);
    t->requiredSelections = 1;
    t->itemCount = TkMn2GetListCount();
    t->playSound = 0;
    t->selectionStep = -1;
    t->state = 0;
    t->extent = 9;
    g_MenuWShopSubWindow1 = t;
    TkMenuMainRegistWindow(t);
    MenuWShop_InitCursor(t);
}

void MenuWShop_CloseSubWindow1(void) {
    Task *t;

    if (g_MenuWShopSubWindow1) {
        g_MenuWShopSubWindow1->closeRequested = 1;
        t = g_MenuWShopSubWindow1;
        g_MenuWShopSubWindow1 = 0;
        t->draw = 0;
    }
}

/* One step of the window. A step that goes on at once calls the function again; the compiler makes a jump of it. */
static inline void MenuWShop_BuyConfirmStep(Task *window, int step, int price)
{
    s32 *state = &window->state;
    Task *yesNo;
    Task *cur;
    u8 *message;
    u8 *yes;
    int y;
    s16 choice;

    switch (step) {
    case 0:
        *state = 1;
    case 1:
        MenuWShop_BuyConfirmStep(window, 2, price);
        return;
    case 2:
        message = TkMenuMainMes(0x1B);
        yes = TkMenuMainMes(0x1C);
        TkMenuOpenSubCmdWindow(message, yes, TkMenuMainMes(0x1D));
        yesNo = TOMenuGetYesNoWindow();
        yesNo->playSound = 0;
        yesNo->layer = 5;
        y = TkMenuGetYesNoWindowHeight(yesNo);
        y = -y / 2 - 0xD4;
        MENU_SHOP(yesNo)->price = y + g_TkMn2WShopPanelPosY;
        *state = 3;
    case 3:
        cur = TOMenuGetYesNoWindow();
        if (cur->selectionStep < 0) {
            TOMenuCloseYesNoWindow();
            MenuWShop_BuyConfirmStep(window, 6, price);
            return;
        } else if (cur->selectionStep == 0) {
            return;
        } else {
            choice = cur->selection;
            TOMenuCloseYesNoWindow();
            if (choice == 0) {
                MenuWShop_BuyConfirmStep(window, 4, price);
                return;
            } else {
                SndSepPlaySimple(0x80000001);
                MenuWShop_BuyConfirmStep(window, 6, price);
                return;
            }
        }
    case 4:
        SndSepPlaySimple(0x8000000E);
        g_TkMenuWShopBoughtSlot = MsAddEquipment((SaveEquipment *)MENU_SHOP(window)->item);
        MsPayGIL(MENU_SHOP(window)->price);
        window->selectionStep = 1;
        *state = 5;
        return;
    case 6:
        window->selectionStep = -1;
        *state = 7;
        return;
    case 5:
    case 7:
    default:
        return;
    }
}

void MenuWShop_BuyConfirmCtrl(Task *window)
{
    int price;
    int affordable;

    price = MENU_SHOP(window)->price;
    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    affordable = MsGetGIL() / price;
    MenuWShop_BuyConfirmStep(window, window->state, price);
}
void MenuWShop_DrawBuyPanel(Task *t) {
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2WeaponBuySellWindow(g_TkMn2WShopPanelPos.x, g_TkMn2WShopPanelPos.y, MENU_SHOP(t)->item, MENU_SHOP(t)->price, MENU_SHOP(t)->gil);
    TkMn2DrawKickSyncPacket();
}

int MenuWShop_SubWindow2CanClose(Task *window) { return 1; }

Task *MenuWShop_OpenSubWindow2(Task *src)
{
    Task *t = TkMenuMainAllocWindow();
    ShopStock *tbl = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);

    t->update = MenuWShop_BuyConfirmCtrl;
    t->draw = MenuWShop_DrawBuyPanel;
    t->layer = 4;
    MENU_SHOP(t)->source = src;
    t->canClose = MenuWShop_SubWindow2CanClose;
    MENU_SHOP(t)->item = (sptr)MenuWShop_GetRecord(tbl->ids[src->selection]);
    MENU_SHOP(t)->price = MenuShop_WeaponPrice((SaveEquipment *)MENU_SHOP(t)->item);
    MENU_SHOP(t)->owned = 1;
    MENU_SHOP(t)->gil = MsGetGIL();
    t->selection = 1;
    g_MenuWShopBuyWindow = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void MenuWShop_CloseSubWindow2(void) {
    Task *t;

    if (g_MenuWShopBuyWindow) {
        g_MenuWShopBuyWindow->closeRequested = 1;
        t = g_MenuWShopBuyWindow;
        g_MenuWShopBuyWindow = 0;
        t->draw = 0;
    }
}

void MenuWShop_SellConfirmCtrl(Task *window)
{
    s32 *state = &window->state;
    u8 *buf;
    Task *yesNo;
    Task *cur;
    u8 *message, *yes;
    int st;
    int y;
    s16 choice;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    st = window->state;
    for (;;) {
        switch (st) {
        case 0:
            *state = 1;
            return;
        case 1:
            st = 2;
            continue;
        case 2:
            MsGetSaveWeapon(MENU_SHOP(window)->inventoryIndex, &buf);
            strcpy(g_TkMenuWShopSellNameBuf, (char *)buf);
            TkMn2SetMacroParam(0, 0, (sptr)g_TkMenuWShopSellNameBuf);
            message = TkMenuMainMes(0x29);
            yes = TkMenuMainMes(0x1C);
            TkMenuOpenSubCmdWindow(message, yes, TkMenuMainMes(0x1D));
            yesNo = TOMenuGetYesNoWindow();
            yesNo->playSound = 0;
            yesNo->layer = 5;
            y = TkMenuGetYesNoWindowHeight(yesNo);
            y = -y / 2 - 0xD4;
            MENU_SHOP(yesNo)->price = y + g_TkMn2WShopPanelPosY;
            *state = 3;
        case 3:
            cur = TOMenuGetYesNoWindow();
            if (cur->selectionStep < 0) {
                TOMenuCloseYesNoWindow();
                st = 6;
                continue;
            }
            if (cur->selectionStep == 0) {
                return;
            }
            choice = cur->selection;
            TOMenuCloseYesNoWindow();
            st = 4;
            if (choice != 0) {
                SndSepPlaySimple(0x80000001);
                st = 6;
            }
            continue;
        case 4:
            window->selectionStep = 1;
            *state = 5;
            return;
        case 6:
            window->selectionStep = -1;
            *state = 7;
            return;
        case 5:
        case 7:
        default:
            return;
        }
    }
}

void MenuWShop_DrawSellPanel(Task *t) {
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2WeaponBuySellWindow(g_TkMn2WShopPanelPos.x, g_TkMn2WShopPanelPos.y, MENU_SHOP(t)->item, -MENU_SHOP(t)->price, MENU_SHOP(t)->gil);
    TkMn2DrawKickSyncPacket();
}

int MenuWShop_SubWindow3CanClose(Task *window) { return 1; }

Task *MenuWShop_OpenSubWindow3(Task *src)
{
    Task *t = TkMenuMainAllocWindow();
    u8 *pos;
    int id;

    TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);
    id = SYS_TBL[src->selection].id;
    MENU_SHOP(t)->source = src;
    t->update = MenuWShop_SellConfirmCtrl;
    t->draw = MenuWShop_DrawSellPanel;
    t->canClose = MenuWShop_SubWindow3CanClose;
    t->layer = 4;
    MENU_SHOP(t)->item = (sptr)MsGetSaveWeapon(id, &pos);
    MENU_SHOP(t)->price = MenuShop_WeaponSellPrice((SaveEquipment *)MENU_SHOP(t)->item);
    MENU_SHOP(t)->owned = 1;
    MENU_SHOP(t)->gil = MsGetGIL();
    MENU_SHOP(t)->inventoryIndex = id;
    t->selection = 1;
    g_MenuWShopSellWindow = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void MenuWShop_CloseSubWindow3(void) {
    Task *t;

    if (g_MenuWShopSellWindow) {
        g_MenuWShopSellWindow->closeRequested = 1;
        t = g_MenuWShopSellWindow;
        g_MenuWShopSellWindow = 0;
        t->draw = 0;
    }
}

void TkMn2RefreshWeaponShopSell(void) { TkMn2RefreshList(0x13); }

void TkMn2RefreshWeaponShopSell2(void) { TkMn2RefreshList(0x15); }

void MenuWShop_InitList(void)
{
    ShopStock *list = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);
    s32 count;
    u8 *buf;
    u16 *ids;
    int i;

    ids = MsGetSaveWeaponList(-1, -1, 0, &count);
    g_MenuWShopHasEmptyWeapon = 0;
    for (i = 0; i < count; i++, ids++) {
        if (MsGetSaveWeapon(*ids, &buf)->occupied == 0) {
            g_MenuWShopHasEmptyWeapon = 1;
            break;
        }
    }
    for (i = 0; i < 16; i++) {
        int id = list->ids[i];

        if (id != 0) {
            SaveEquipment *weapon = MenuWShop_GetRecord(id);

            weapon->equippedBy = 0xFF;
            MsSetWeaponName(weapon);
        } else {
            break;
        }
    }
    g_TkMenuWShopCount.value = i;
}

void MenuWShop_RestartListWindow(void)
{
    Task *t;

    if (g_MenuWShopListWindow != 0) {
        TkMenuRestartSelFileWindow(g_MenuWShopListWindow);
        t = g_MenuWShopListWindow;
        t->state = 0;
        t->selectionStep = 0;
    }
}

void MenuWShop_ClampSubWindow1(void)
{
    if (g_MenuWShopSubWindow1 != 0) {
        if (g_MenuWShopSubWindow1->selection >= (u16)g_MenuWShopSubWindow1->itemCount) {
            g_MenuWShopSubWindow1->selection = (u16)g_MenuWShopSubWindow1->itemCount - 1;
        }
        if (g_MenuWShopSubWindow1->selection < g_MenuWShopSubWindow1->firstRow) {
            g_MenuWShopSubWindow1->firstRow = g_MenuWShopSubWindow1->selection;
        }
        if (g_MenuWShopSubWindow1->selection >= g_MenuWShopSubWindow1->firstRow + g_MenuWShopSubWindow1->extent) {
            g_MenuWShopSubWindow1->firstRow = g_MenuWShopSubWindow1->selection - g_MenuWShopSubWindow1->extent - 1;
            if (g_MenuWShopSubWindow1->firstRow < 0) {
                g_MenuWShopSubWindow1->firstRow = 0;
            }
        }
        g_MenuWShopSubWindow1->targetRow = g_MenuWShopSubWindow1->firstRow;
        TkMenuRestartSelFileWindow(g_MenuWShopSubWindow1);
        g_MenuWShopSubWindow1->state = 0;
        g_MenuWShopSubWindow1->selectionStep = 0;
    }
}

void MenuWShop_SubWindow4CtrlNop(Task *window) {
}

void MenuWShop_SubWindow4Draw(Task *window)
{
    int gil = MsGetGIL();

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2DrawChrSmallPlate(g_TkMn2WShopOwnerFacePos.x, g_TkMn2WShopOwnerFacePos.y, g_MenuWShopStockOwner);
    if (g_MenuWShopListWindow != 0) {
        MenuWShop_DrawCompare(g_MenuWShopListWindow, 1);
    } else if (g_MenuWShopSubWindow1 != 0) {
        MenuWShop_DrawCompare(g_MenuWShopSubWindow1, 0);
    }
    TkMn2DrawGillPlate(g_TkMn2IShopGilPlatePos[0], g_TkMn2IShopGilPlatePos[1], gil);
    TkMn2DrawKickSyncPacket();
}

int MenuWShop_SubWindow4CanClose(Task *window) { return 1; }

void MenuWShop_CloseSubWindow4(void) {
    Task *t;

    if (g_TkMenuWShopSubWindow4) {
        g_TkMenuWShopSubWindow4->closeRequested = 1;
        t = g_TkMenuWShopSubWindow4;
        g_TkMenuWShopSubWindow4 = 0;
        t->draw = 0;
    }
}

Task *MenuWShop_OpenSubWindow4(void) {
    Task *t = TkMenuMainAllocWindow();

    t->layer = 1;
    t->update = MenuWShop_SubWindow4CtrlNop;
    t->draw = MenuWShop_SubWindow4Draw;
    t->canClose = MenuWShop_SubWindow4CanClose;
    g_TkMenuWShopSubWindow4 = t;
    TkMenuMainRegistWindow(t);
    return t;
}

extern char g_TkMn2WShopModelQueueName[];
extern s32 g_TkMenuWShopPart0Size, g_TkMenuWShopPart4Size, g_TkMenuWShopPart2Size;

/* One step of the menu. A step that goes on at once calls the function again; the compiler makes a jump of it. */
static inline void MenuWShop_Step(V5Proc *task, int step)
{
    s32 *state = &task->state;

    switch (step) {
        case 0: {
            s32 sz2;
            g_TkMenuWShopPart0Size = TkCdSize(0x2F, 0);
            g_TkMenuWShopPart2Size = TkCdSize(0x2F, 2);
            g_TkMenuWShopPart4Size = TkCdSize(0x2F, 4);
            g_MenuWShopAbilityPriceTable = TOMenuGetAbilitymapWorkAdrs_thunk();
            sz2 = g_TkMenuWShopPart2Size;
            g_MenuWShopStockTable = (ExcelTable *)((u8 *)g_MenuWShopAbilityPriceTable + ((g_TkMenuWShopPart0Size + 0x3F) / 64) * 64);
            g_MenuWShopWeaponTable = (ExcelTable *)((u8 *)g_MenuWShopStockTable + ((sz2 + 0x3F) / 64) * 64);
            *state = 1;
            return;
        }
        case 1:
            if (TkCdReadSync(1) != 0) {
                return;
            }
            MENU_READ_AND_SET_STATE(0x2F, 0, g_MenuWShopAbilityPriceTable, state, 2);
            return;
        case 2:
            if (TkCdReadSync(1) != 0) {
                return;
            }
            *state = 3;
            MenuWShop_Step(task, 3);
            return;
        case 3:
            MENU_READ_AND_SET_STATE(0x2F, 2, g_MenuWShopStockTable, state, 4);
            return;
        case 4:
            if (TkCdReadSync(1) != 0) {
                return;
            }
            *state = 5;
            MenuWShop_Step(task, 5);
            return;
        case 5:
            MENU_READ_AND_SET_STATE(0x2F, 4, g_MenuWShopWeaponTable, state, 6);
            return;
        case 6:
            if (TkCdReadSync(1) != 0) {
                return;
            }
            MenuWShop_InitList();
            TkMn2RefreshWeaponShopSell();
            TkMn2SetMainFrameRatioDiff(-0x10);
            MenuWShop_OpenCommandWindow();
            *state = 7;
            MenuWShop_Step(task, 7);
            return;
        case 7:
            if (TkMn2GetMainFrameRatio() > 0) {
                return;
            }
            *state = 9;
            MenuWShop_Step(task, 9);
            return;
        case 8:
            EE_PROTO(int (*)(void), TkMenuRestartSubCmdWindow2)();
            *state = 9;
            MenuWShop_Step(task, 9);
            return;
        case 9:
            switch (g_TkMenuSubCmdWindow0->selection) {
            case 0:
                if (g_MenuWShopListWindow == 0) {
                    MenuWShop_OpenListWindow();
                }
                MenuWShop_CloseSubWindow1();
                break;
            case 1:
                if (g_MenuWShopSubWindow1 == 0) {
                    MenuWShop_OpenSubWindow1();
                }
                MenuWShop_CloseSubWindow0();
                break;
            case 2:
                break;
            }
            if (g_TkMenuSubCmdWindow0->selectionStep < 0) {
                *state = 0x22;
                MenuWShop_Step(task, 0x22);
                return;
            } else if (g_TkMenuSubCmdWindow0->selectionStep != 0) {
                switch (g_TkMenuSubCmdWindow0->selection) {
                case 0:
                    *state = 0xA;
                    return;
                case 1:
                    *state = 0x17;
                    return;
                case 2:
                    *state = 0x22;
                    MenuWShop_Step(task, 0x22);
                    return;
                default:
                    *state = 8;
                    return;
                }
            } else {
                return;
            }
        case 0xA:
        case 0xB:
            MenuWShop_RestartListWindow();
            *state = 0xC;
            return;
        case 0xC:
            if (g_MenuWShopListWindow->selectionStep < 0) {
                *state = 0xE;
                return;
            }
            if (g_MenuWShopListWindow->selectionStep != 0) {
                ShopStock *stock = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);

            if (MenuWShop_CanAfford(MenuWShop_GetRecord(stock->ids[g_MenuWShopListWindow->selection])) != 0) {
                SndSepPlaySimple(0x80000001);
                MenuWShop_Step(task, 0xD);
                return;
            }
            SndSepPlaySimple(0x80000003);
            MenuWShop_Step(task, 0xF);
            return;
            }
            return;
        case 0xD:
            *state = 0x11;
            return;
        case 0xF: {
            u8 *msg;
            if (g_MenuWShopHasEmptyWeapon != 0) {
                msg = TkMenuMainMes(0x1A);
            } else {
                msg = TkMenuMainMes(0x19);
            }
            TkMenuOpenSubCmdWindow(msg, 0, 0);
            TOMenuGetYesNoWindow()->layer = 4;
            *state = 0x10;
            return;
        }
        case 0x10: {
            Task *yn = TOMenuGetYesNoWindow();
            if (yn != 0 && yn->selectionStep != 0) {
                EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
                *state = 0xB;
            }
            return;
        }
        case 0x11:
            MenuWShop_OpenSubWindow2(g_MenuWShopListWindow);
            *state = 0x12;
            return;
        case 0x12:
            if (g_MenuWShopBuyWindow->selectionStep < 0) {
                MenuWShop_Step(task, 0x14);
                return;
            } else if (g_MenuWShopBuyWindow->selectionStep != 0) {
                MenuWShop_Step(task, 0x13);
                return;
            } else {
                return;
            }
        case 0x13:
            MenuWShop_CloseSubWindow2();
            MenuWShop_InitList();
            TkMn2RefreshWeaponShopSell();
            *state = 0x15;
            return;
        case 0x14:
            MenuWShop_CloseSubWindow2();
            *state = 0xB;
            return;
        case 0x15: {
            int r = MenuWShop_EquipLoss(g_TkMenuWShopBoughtSlot);
            u8 *m1 = TkMenuMainMes(0x1C);
            u8 *m2 = TkMenuMainMes(0x1D);
            u8 *msg;
            switch (r) {
            case 1:
                msg = TkMenuMainMes(0x31);
                break;
            case 2:
                msg = TkMenuMainMes(0x32);
                break;
            case 3:
                msg = TkMenuMainMes(0x33);
                break;
            case 0:
            default:
                msg = TkMenuMainMes(0x28);
                break;
            }
            TkMenuOpenSubCmdWindow(msg, m1, m2);
            {
                Task *yn = TOMenuGetYesNoWindow();
                yn->layer = 5;
                yn->playSound = 0;
            }
            *state = 0x16;
            return;
        }
        case 0x16: {
            Task *yn = TOMenuGetYesNoWindow();
            if (yn->selectionStep < 0) {
                MenuWShop_InitList();
                TkMn2RefreshWeaponShopSell();
                EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
                *state = 0xB;
                return;
            }
            if (yn->selectionStep != 0) {
                int sel = yn->selection;
                TOMenuCloseYesNoWindow();
                if (sel == 0) {
                    EE_PROTO(s32 (*)(int), SndSepPlaySimple)(0x80000038);
                    MenuWShop_EquipBought(g_TkMenuWShopBoughtSlot);
                } else {
                    SndSepPlaySimple(0x80000001);
                }
                MenuWShop_InitList();
                TkMn2RefreshWeaponShopSell();
                *state = 0xB;
            }
            return;
        }
        case 0x18:
            MenuWShop_InitList();
            TkMn2RefreshWeaponShopSell();
        case 0x17:
            MenuWShop_ClampSubWindow1();
            *state = 0x19;
            return;
        case 0x19:
            if (g_MenuWShopSubWindow1->selectionStep < 0) {
                *state = 0x1B;
                return;
            }
            if (g_MenuWShopSubWindow1->selectionStep != 0) {
                MenuWShop_Step(task, 0x1A);
                return;
            }
            return;
        case 0x1A: {
            MenuListRow *tbl = SYS_TBL;
            u32 canSell;
            tbl = &tbl[g_MenuWShopSubWindow1->selection];
            canSell = tbl->b3;
            if (canSell == 0) {
                MENU_CALL_AND_SET_STATE(EE_PROTO(s32 (*)(int), SndSepPlaySimple)(0x80000003), state, 0x1C);
            } else {
                MENU_CALL_AND_SET_STATE(EE_PROTO(s32 (*)(int), SndSepPlaySimple)(0x80000001), state, 0x1E);
            }
            return;
        }
        case 0xE:
        case 0x1B:
            *state = 8;
            return;
        case 0x1C: {
            u16 id = SYS_TBL[g_MenuWShopSubWindow1->selection].id;
            u8 *msg;
            if (id != 0) {
                u8 *buf;
                SaveEquipment *w = MsGetSaveWeapon(id, &buf);
                if (((w->flags >> 2) & 1) || ((w->flags >> 3) & 1) || (w->flags & 1)) {
                    msg = TkMenuMainMes(0x36);
                } else if (w->kind != 0) {
                    msg = TkMenuMainMes(0x35);
                } else {
                    msg = TkMenuMainMes(0x34);
                }
            } else {
                msg = TkMenuMainMes(0x36);
            }
            TkMenuOpenSubCmdWindow(msg, 0, 0);
            TOMenuGetYesNoWindow()->layer = 4;
            *state = 0x1D;
            return;
        }
        case 0x1D: {
            Task *yn = TOMenuGetYesNoWindow();
            if (yn != 0 && yn->selectionStep != 0) {
                EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
                *state = 0x18;
            }
            return;
        }
        case 0x1E:
            MenuWShop_OpenSubWindow3(g_MenuWShopSubWindow1);
            *state = 0x1F;
            return;
        case 0x1F:
            if (g_MenuWShopSellWindow->selectionStep < 0) {
                MenuWShop_Step(task, 0x21);
                return;
            } else if (g_MenuWShopSellWindow->selectionStep != 0) {
                MenuWShop_Step(task, 0x20);
                return;
            } else {
                return;
            }
        case 0x20: {
            u8 *buf;
            u16 id;
            int price;
            MenuListRow *tbl;
            EE_PROTO(s32 (*)(int), SndSepPlaySimple)(0x8000000E);
            tbl = SYS_TBL;
            id = tbl[g_MenuWShopSubWindow1->selection].id;
            price = MenuShop_WeaponSellPrice(MsGetSaveWeapon(id, &buf));
            MsRemoveSaveWeapon(id);
            MsPayGIL(-price);
        }
        case 0x21:
            MenuWShop_CloseSubWindow3();
            *state = 0x18;
            return;
        case 0x22:
            AtelRegistCallbackQue2(0, TkMn2ArmsRefreshArms, g_TkMn2WShopModelQueueName);
            MenuWShop_CloseSubWindow1();
            MenuWShop_CloseSubWindow0();
            TkMn2SetMainFrameRatioDiff(0x10);
            *state = 0x23;
            return;
        case 0x23:
            if (TkMn2GetMainFrameRatio() >= 0x80) {
                *state = 0x24;
            }
            return;
        case 0x24:
            TkMenuCloseSubCmdWindow();
            TkMenuMainSleepMenu(0xC);
            return;
        default:
            return;
    }
}

void TkMenuCtrlWShop(V5Proc *task)
{
    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    MenuWShop_Step(task, task->state);
}
void TkMenuWShopDrawDebug(void) {
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2DrawKickSyncPacket();
    TkMenuWShopDebugDraw();
}

void TkMenuWShopLoadLayout(void) { TkMn2GetIShopPos(); TkMn2GetWShopPos(); TkMn2GetStatusPos(); }

void TkMenuWShopActivate(int unused, int shopId) {
    g_TkMenuWShopShopId = shopId;
    g_MenuWShopStockOwner = -1;
    TkMn2SeqStartScene(g_TkMn2WShopSeqScene0);
    TkMn2SeqStartScene(g_TkMn2WShopSeqScene19);
}

void TkMenuWShopCloseAll(void) {
    MenuWShop_CloseSubWindow4();
    TkMsSetSaveParamAll();
    TkMn2SeqStopScene(g_TkMn2WShopSeqScene0);
    TkMn2SeqStopScene(g_TkMn2WShopSeqScene19);
}

void TkMenuWShopRemoveNop(void) {
}

void TkMenuDebugPrintTaskState(char *label, Task *t)
{
    char buf[32];
    char *s;

    if (t != 0) {
        sprintf(buf, g_TkMenuDebugStateFmt, t->state);
        s = buf;
    } else {
        s = g_TkMenuDebugNoTaskStr;
    }
    TODapsPrintf(g_TkMenuDebugLabelStateFmt, label, s);
}

void TkMenuDebugPrintProcState(char *label, V5Proc *p)
{
    char buf[0x20];

    sprintf(buf, g_TkMenuDebugStateFmt, p->state);
    TODapsPrintf(g_TkMenuDebugLabelStateFmt, label, buf);
}

void TkMenuWShopDebugDraw(void)
{
    s32 pad;
    s32 rep;
    s32 trg;

    pad = TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    if (TODebugGetPadPrintFlag() != 0) {
        TODapsSetPos(0x138, 0xB0);
        TODapsPrintf(g_TkMenuWShopDebugNewlineStr);
        TODapsPrintf(g_TkMenuWShopDebugMaxFmt, TkMn2GetDrawEndMax());
        TODapsPrintf(g_TkMenuWShopDebugFreeFmt, TkMenuMainCountFreeWindows());
        TODapsPrintf(g_TkMenuWShopDebugTimerFmt, TkMenuGetFrameCount());
        TODapsPrintf(g_TkMenuWShopDebugShopIdFmt, g_TkMenuWShopShopId);
        TODapsPrintf(g_TkMenuWShopDebugRatioFmt, Get_g_AtelShopRatio());
        TODapsPrintf(g_TkMenuWShopDebugPadFmt, pad);
        TODapsPrintf(g_TkMenuWShopDebugPadRepeatFmt, rep);
        TODapsPrintf(g_TkMenuWShopDebugPadTriggerFmt, trg);
        TkMenuDebugPrintTaskState(g_TkMenuWShopDebugSubLabel, g_TkMenuSubCmdWindow0);
        TkMenuDebugPrintTaskState(g_TkMenuWShopDebugBuyLabel, g_MenuWShopListWindow);
        TkMenuDebugPrintTaskState(g_TkMenuWShopDebugSellLabel, g_MenuWShopSubWindow1);
        TkMenuDebugPrintTaskState(g_TkMenuWShopDebugBuyNumLabel, g_MenuWShopBuyWindow);
        TkMenuDebugPrintTaskState(g_TkMenuWShopDebugSellNumLabel, g_MenuWShopSellWindow);
        TkMenuDebugPrintTaskState(g_TkMenuWShopDebugShopLabel, g_TkMenuWShopSubWindow4);
        TkMenuDebugPrintProcState(g_TkMenuWShopDebugCtrlLabel, &g_TkMenuWShopProcs);
    }
}
