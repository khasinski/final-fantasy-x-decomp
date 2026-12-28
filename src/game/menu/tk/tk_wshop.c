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
#include "ffx/menu_screens.h"
#include "ffx/menu_transition.h"
#include "ffx/status_history.h"
#include "ffx/menu_popup.h"
#include "ffx/globals.h"

#if defined(FFX_TARGET_SEP28) || defined(FFX_TARGET_EUDEMO) || defined(FFX_TARGET_EUBETA)
#define WSHOP_TRACE
extern char g_TkMenuWShopPricesAddrFmt[];
extern char g_TkMenuWShopStockAddrFmt[];
extern char g_TkMenuWShopWeaponsAddrFmt[];
extern char g_TkMenuWShopPricesStart[];
extern char g_TkMenuWShopPricesDone[];
extern char g_TkMenuWShopStockStart[];
extern char g_TkMenuWShopStockDone[];
extern char g_TkMenuWShopWeaponsStart[];
extern char g_TkMenuWShopWeaponsDone[];
extern char g_TkMenuWShopWeaponNameFmt[];
extern char g_TkMenuWShopWeaponClearFmt[];
extern char g_TkMenuWShopWeaponClearResultFmt[];
#endif

/* Texts of the shop for TkMenuMainMes and TkMenuMainHelp, named after their use here */
enum {
    WSHOP_TEXT_BUY = 0x16, WSHOP_TEXT_SELL = 0x17, WSHOP_TEXT_EXIT = 0x18, WSHOP_TEXT_NO_ROOM = 0x19, WSHOP_TEXT_NO_GIL = 0x1A,
    WSHOP_TEXT_ASK_BUY = 0x1B, WSHOP_TEXT_YES = 0x1C, WSHOP_TEXT_NO = 0x1D, WSHOP_TEXT_ASK_EQUIP = 0x28, WSHOP_TEXT_ASK_SELL = 0x29,
    WSHOP_TEXT_EQUIP_LOSES_HP = 0x31, WSHOP_TEXT_EQUIP_LOSES_MP = 0x32, WSHOP_TEXT_EQUIP_LOSES_BOTH = 0x33,
    WSHOP_TEXT_WEAPON_IN_USE = 0x34, WSHOP_TEXT_ARMOR_IN_USE = 0x35, WSHOP_TEXT_NOT_FOR_SALE = 0x36
};

/* Lines of the command window */
enum { WSHOP_LINE_BUY, WSHOP_LINE_SELL, WSHOP_LINE_EXIT };

/* Result of MenuWShop_EquipLoss */
enum { EQUIP_LOSES_HP = 1, EQUIP_LOSES_MP = 2 };

void MenuWShop_OpenCommandWindow(void)
{
    u8 *labels[4];
    u8 *help[4];

    labels[0] = TkMenuMainMes(WSHOP_TEXT_BUY);
    labels[1] = TkMenuMainMes(WSHOP_TEXT_SELL);
    labels[2] = TkMenuMainMes(WSHOP_TEXT_EXIT);
    help[0] = TkMenuMainHelp(WSHOP_TEXT_BUY);
    help[1] = TkMenuMainHelp(WSHOP_TEXT_SELL);
    help[2] = TkMenuMainHelp(WSHOP_TEXT_EXIT);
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

void MenuWShop_InitCursor(Task *window)
{
    int i = 0;
    MenuListRow *row = SYS_TBL;

    for (; i < (u16)window->itemCount; i++, row++) {
        if (row->b3 != 0) {
            break;
        }
    }
    if (i == (u16)window->itemCount) {
        i = 0;
    }
    window->selection = i;
    window->firstRow = i - window->extent / 2;
    if (window->firstRow >= (u16)window->itemCount - window->extent) {
        window->firstRow = (u16)window->itemCount - window->extent;
    }
    if (window->firstRow < 0) {
        window->firstRow = 0;
    }
    window->targetRow = window->firstRow;
}

int MenuWShop_EquipLoss(int id) {
    u8 *name;
    SaveEquipment *weapon = MsGetSaveWeapon(id, &name);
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
        loss |= EQUIP_LOSES_HP;
    }
    if (TkMenuGetMP(owner) < oldMP) {
        loss |= EQUIP_LOSES_MP;
    }
    MsEquipSaveWeapon(owner, kind, oldGear);
    TkMsSetSaveParam(owner);
    TkMenuSetHP(owner, oldHP);
    TkMenuSetMP(owner, oldMP);
    return loss;
}

void MenuWShop_EquipBought(int id) {
    u8 *name;
    SaveEquipment *weapon = MsGetSaveWeapon(id, &name);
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

void MenuWShop_DrawCompare(Task *window, int buying)
{
    int x;
    int y;
    u8 *name;
    u8 *equippedName;
    SaveEquipment *weapon;
    SaveEquipment *equipped;
    ShopStock *list;
    int equippedId;

    if ((u32)g_MenuWShopStockOwner >= 7) {
        return;
    }
    list = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);
    if (buying != 0) {
        weapon = MenuWShop_GetRecord(list->ids[window->selection]);
    } else {
        MenuListRow *row = SYS_TBL;

        row += window->selection;
        weapon = MsGetSaveWeapon(row->id, &name);
    }
    if (weapon->kind != 0) {
        equippedId = TkMenuGetArmor(g_MenuWShopStockOwner);
    } else {
        equippedId = TkMenuGetWeapon(g_MenuWShopStockOwner);
    }
    if (equippedId != 0xFF) {
        equipped = MsGetSaveWeapon(equippedId, &equippedName);
    } else {
        equipped = 0;
    }
    if (buying != 0) {
        TkMn2DrawCommonPlateL(&g_TkMn2WShopComparePlate);
        TkMn2DrawSheetCellPlate(g_TkMn2WShopCompareIcon0Pos[0], g_TkMn2WShopCompareIcon0Pos[1], 0x12);
        if (equipped != 0) {
            Menu_DrawWeaponAbilities(g_TkMn2WShopCompareAbilitiesPos0[0], g_TkMn2WShopCompareAbilitiesPos0[1], equipped);
            TkMn2DrawMenuWeapon2(equipped, g_TkMn2WShopCompareWeaponOfs[0] + g_TkMn2WShopComparePlate.rect[0], g_TkMn2WShopCompareWeaponOfs[1] + g_TkMn2WShopComparePlate.rect[1], 0);
        } else {
            int plateX = g_TkMn2WShopComparePlate.rect[0] + 0x1D;
            int plateY = g_TkMn2WShopComparePlate.rect[1] + 1;

            x = g_TkMn2WShopCompareWeaponOfs[0] + plateX;
            y = g_TkMn2WShopCompareWeaponOfs[1] + plateY;
            TkMn2DrawMesL(x, y, TOMenuGetStatusMes(0x17), 0);
        }
        TkMn2DrawSheetCellPlate(g_TkMn2WShopCompareIcon1Pos[0], g_TkMn2WShopCompareIcon1Pos[1], 0x13);
        Menu_DrawWeaponAbilities(g_TkMn2WShopCompareAbilitiesPos1[0], g_TkMn2WShopCompareAbilitiesPos1[1], weapon);
    } else {
        TkMn2DrawCommonPlateL(&g_TkMn2WShopComparePlate);
        TkMn2DrawSheetCellPlate(g_TkMn2WShopCompareIcon0Pos[0], g_TkMn2WShopCompareIcon0Pos[1], 0x12);
        if (equipped != 0) {
            Menu_DrawWeaponAbilities(g_TkMn2WShopCompareAbilitiesPos0[0], g_TkMn2WShopCompareAbilitiesPos0[1], equipped);
            TkMn2DrawMenuWeapon2(equipped, g_TkMn2WShopCompareWeaponOfs[0] + g_TkMn2WShopComparePlate.rect[0], g_TkMn2WShopCompareWeaponOfs[1] + g_TkMn2WShopComparePlate.rect[1], 0);
        } else {
            int plateX = g_TkMn2WShopComparePlate.rect[0] + 0x1D;
            int plateY = g_TkMn2WShopComparePlate.rect[1] + 1;

            x = g_TkMn2WShopCompareWeaponOfs[0] + plateX;
            y = g_TkMn2WShopCompareWeaponOfs[1] + plateY;
            TkMn2DrawMesL(x, y, TOMenuGetStatusMes(0x17), 0);
        }
        TkMn2DrawSheetCellPlate(g_TkMn2WShopCompareIcon1Pos[0], g_TkMn2WShopCompareIcon1Pos[1], 0x13);
        Menu_DrawWeaponAbilities(g_TkMn2WShopCompareAbilitiesPos1[0], g_TkMn2WShopCompareAbilitiesPos1[1], weapon);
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
            ShopPrice *abilityPrice = TkMn2GetExcelData(ability & 0xFFF, g_MenuWShopAbilityPriceTable);

            empty--;
            sum += abilityPrice->gil;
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
            ShopPrice *abilityPrice = TkMn2GetExcelData(ability & 0xFFF, g_MenuWShopAbilityPriceTable);

            empty--;
            sum += abilityPrice->gil;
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

void MenuWShop_StockWindowCtrl(Task *window)
{
    g_MenuWShopStockOwner = -1;
    if (g_TkMenuSubCmdWindow0->selectionStep > 0 && g_TkMenuSubCmdWindow0->selection != WSHOP_LINE_EXIT) {
        /* EE_PROTO in this file: the original probably had no prototype here: the code keeps $v0 free for an int result. */
        EE_PROTO(s32 (*)(Task *), TkMenuCtrlSelFileWindow)(window);
        if (window->selection >= 0) {
            ShopStock *stock = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);

            g_MenuWShopStockOwner = MenuWShop_GetRecord(stock->ids[window->selection])->owner;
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

void MenuWShop_DrawBuyListCursor(Task *window, int x, int y) {
    x += 0xC;
    y += 1;
    TkMn2DrawHandCursor(x + g_TkMn2WShopListOfs.x, y + g_TkMn2WShopListOfs.y + ((window->selection - window->firstRow) << 5), 0);
}

void MenuWShop_DrawBuyList(Task *window)
{
    s16 y;
    ShopStock *stock;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    stock = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);
    y = g_TkMn2WShopListOfs.y;
    if (window->firstRow == window->targetRow) {
        TkMn2DrawScissorWipeY(y, 0x120, 0, window->transition);
        MenuWShop_DrawBuyRows(window, 0, window->firstRow, 0, -0x20, stock);
    } else {
        TkMn2DrawScissorWipeY(y, 0x120, 1, window->transition);
        MenuWShop_DrawBuyRows(window, 1, window->firstRow, 0, -0x20, stock);
        TkMn2DrawScissorWipeY(y, 0x120, 2, window->transition);
        MenuWShop_DrawBuyRows(window, 2, window->targetRow, 0, -(window->transition * 0x120) / 0x1000 - 0x20, stock);
    }
    TkMn2DrawScissorClear();
    if (g_TkMenuSubCmdWindow0->selectionStep > 0) {
        MenuWShop_DrawBuyListCursor(window, 0, 0);
    }
    TkMn2DrawVertBar(g_TkMn2WShopScrollBarRect[0], g_TkMn2WShopScrollBarRect[1], g_TkMn2WShopScrollBarRect[2], g_TkMn2WShopScrollBarRect[3], window->firstRow, window->extent, (u16)window->itemCount);
    TkMn2DrawKickSyncPacket();
}

int MenuWShop_ListWindowCanClose(Task *window) { return 1; }

Task *MenuWShop_OpenListWindow(void)
{
    Task *window = TkMenuMainAllocWindow();
    u16 count;

    window->layer = 3;
    window->requiredSelections = 1;
    count = g_TkMenuWShopCount.low;
    window->selection = 0;
    window->firstRow = 0;
    window->targetRow = 0;
    window->update = MenuWShop_StockWindowCtrl;
    window->draw = MenuWShop_DrawBuyList;
    window->canClose = MenuWShop_ListWindowCanClose;
    window->itemCount = count;
    window->playSound = 0;
    window->selectionStep = -1;
    window->state = 0;
    window->extent = 9;
    g_MenuWShopListWindow = window;
    TkMenuMainRegistWindow(window);
    return window;
}

void MenuWShop_CloseSubWindow0(void) {
    Task *window;

    if (g_MenuWShopListWindow) {
        g_MenuWShopListWindow->closeRequested = 1;
        window = g_MenuWShopListWindow;
        g_MenuWShopListWindow = 0;
        window->draw = 0;
    }
}

void MenuWShop_SubWindow1Ctrl(Task *window)
{
    u8 *names[4];
    SaveEquipment *weapon;
    MenuListRow *row;

    g_MenuWShopStockOwner = -1;
    if (g_TkMenuSubCmdWindow0->selectionStep > 0 && g_TkMenuSubCmdWindow0->selection != WSHOP_LINE_EXIT) {
        TkMenuCtrlSelFileWindow(window);
        row = SYS_TBL;
        if (window->selection >= 0) {
            row += window->selection;
            if (row->id != 0) {
                weapon = MsGetSaveWeapon(row->id, names);
                if (weapon->occupied != 0) {
                    g_MenuWShopStockOwner = weapon->owner;
                }
            }
        }
    }
}

void MenuWShop_DrawSellRow(Task *list, int x, int y, int index, int mode, ShopStock *unused)
{
    FlagRec rect;
    u8 *name;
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
            weapon=MsGetSaveWeapon(entry->id,&name);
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

void MenuWShop_DrawSellListCursor(Task *window, int x, int y) {
    x += 0xC;
    y += 1;
    TkMn2DrawHandCursor(x + g_TkMn2WShopListOfs.x, y + g_TkMn2WShopListOfs.y + ((window->selection - window->firstRow) << 5), 0);
}

void MenuWShop_DrawSellList(Task *window)
{
    s16 y;
    ShopStock *stock;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    stock = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);
    y = g_TkMn2WShopListOfs.y;
    if (window->firstRow == window->targetRow) {
        TkMn2DrawScissorWipeY(y, 0x120, 0, window->transition);
        MenuWShop_DrawSellRows(window, 0, window->firstRow, 0, -0x20, stock);
    } else {
        TkMn2DrawScissorWipeY(y, 0x120, 1, window->transition);
        MenuWShop_DrawSellRows(window, 1, window->firstRow, 0, -0x20, stock);
        TkMn2DrawScissorWipeY(y, 0x120, 2, window->transition);
        MenuWShop_DrawSellRows(window, 2, window->targetRow, 0, -(window->transition * 0x120) / 0x1000 - 0x20, stock);
    }
    TkMn2DrawScissorClear();
    if (g_TkMenuSubCmdWindow0->selectionStep > 0) {
        MenuWShop_DrawSellListCursor(window, 0, 0);
    }
    TkMn2DrawVertBar(g_TkMn2WShopScrollBarRect[0], g_TkMn2WShopScrollBarRect[1], g_TkMn2WShopScrollBarRect[2], g_TkMn2WShopScrollBarRect[3], window->firstRow, window->extent, (u16)window->itemCount);
    TkMn2DrawKickSyncPacket();
}

int MenuWShop_SubWindow1CanClose(Task *window) { return 1; }

int MenuWShop_SubWindow1SelectionCheck(Task *window, int index, int action)
{
    MenuListRow *row = SYS_TBL;

    row += index;
    return row->id != 0;
}
static __inline__ void TkMenuInitCheckedWindow(Task *window, MenuWindowCallback update, MenuWindowCallback draw, MenuWindowCloseCheck canClose, MenuSelectionCheck check, int layer)
{
    window->selection = 0;
    window->firstRow = 0;
    window->targetRow = 0;
    window->update = update;
    window->draw = draw;
    window->canClose = canClose;
    window->control.check = check;
    window->layer = layer;
}

void MenuWShop_OpenSubWindow1(void)
{
    Task *window = TkMenuMainAllocWindow();

    TkMenuInitCheckedWindow(window, MenuWShop_SubWindow1Ctrl, MenuWShop_DrawSellList, MenuWShop_SubWindow1CanClose, MenuWShop_SubWindow1SelectionCheck, 3);
    window->requiredSelections = 1;
    window->itemCount = TkMn2GetListCount();
    window->playSound = 0;
    window->selectionStep = -1;
    window->state = 0;
    window->extent = 9;
    g_MenuWShopSubWindow1 = window;
    TkMenuMainRegistWindow(window);
    MenuWShop_InitCursor(window);
}

void MenuWShop_CloseSubWindow1(void) {
    Task *window;

    if (g_MenuWShopSubWindow1) {
        g_MenuWShopSubWindow1->closeRequested = 1;
        window = g_MenuWShopSubWindow1;
        g_MenuWShopSubWindow1 = 0;
        window->draw = 0;
    }
}

/* Steps of the question before buying and selling */
enum {
    WSHOP_CONFIRM_START, WSHOP_CONFIRM_NEXT, WSHOP_CONFIRM_OPEN, WSHOP_CONFIRM_ASK,
    WSHOP_CONFIRM_ACCEPT, WSHOP_CONFIRM_ACCEPTED, WSHOP_CONFIRM_REJECT, WSHOP_CONFIRM_REJECTED
};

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
    case WSHOP_CONFIRM_START:
        *state = WSHOP_CONFIRM_NEXT;
    case WSHOP_CONFIRM_NEXT:
        MenuWShop_BuyConfirmStep(window, WSHOP_CONFIRM_OPEN, price);
        return;
    case WSHOP_CONFIRM_OPEN:
        message = TkMenuMainMes(WSHOP_TEXT_ASK_BUY);
        yes = TkMenuMainMes(WSHOP_TEXT_YES);
        TkMenuOpenSubCmdWindow(message, yes, TkMenuMainMes(WSHOP_TEXT_NO));
        yesNo = TOMenuGetYesNoWindow();
        yesNo->playSound = 0;
        yesNo->layer = 5;
        y = TkMenuGetYesNoWindowHeight(yesNo);
        y = -y / 2 - 0xD4;
        MENU_SHOP(yesNo)->price = y + g_TkMn2WShopPanelPosY;
        *state = WSHOP_CONFIRM_ASK;
    case WSHOP_CONFIRM_ASK:
        cur = TOMenuGetYesNoWindow();
        if (cur->selectionStep < 0) {
            TOMenuCloseYesNoWindow();
            MenuWShop_BuyConfirmStep(window, WSHOP_CONFIRM_REJECT, price);
            return;
        } else if (cur->selectionStep == 0) {
            return;
        } else {
            choice = cur->selection;
            TOMenuCloseYesNoWindow();
            if (choice == 0) {
                MenuWShop_BuyConfirmStep(window, WSHOP_CONFIRM_ACCEPT, price);
                return;
            } else {
                SndSepPlaySimple(MENU_SE_CURSOR);
                MenuWShop_BuyConfirmStep(window, WSHOP_CONFIRM_REJECT, price);
                return;
            }
        }
    case WSHOP_CONFIRM_ACCEPT:
        SndSepPlaySimple(MENU_SE_GIL);
        g_TkMenuWShopBoughtSlot = MsAddEquipment((SaveEquipment *)MENU_SHOP(window)->item);
        MsPayGIL(MENU_SHOP(window)->price);
        window->selectionStep = 1;
        *state = WSHOP_CONFIRM_ACCEPTED;
        return;
    case WSHOP_CONFIRM_REJECT:
        window->selectionStep = -1;
        *state = WSHOP_CONFIRM_REJECTED;
        return;
    case WSHOP_CONFIRM_ACCEPTED:
    case WSHOP_CONFIRM_REJECTED:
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
void MenuWShop_DrawBuyPanel(Task *window) {
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2WeaponBuySellWindow(g_TkMn2WShopPanelPos.x, g_TkMn2WShopPanelPos.y, MENU_SHOP(window)->item, MENU_SHOP(window)->price, MENU_SHOP(window)->gil);
    TkMn2DrawKickSyncPacket();
}

int MenuWShop_SubWindow2CanClose(Task *window) { return 1; }

Task *MenuWShop_OpenSubWindow2(Task *listWindow)
{
    Task *window = TkMenuMainAllocWindow();
    ShopStock *stock = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);

    window->update = MenuWShop_BuyConfirmCtrl;
    window->draw = MenuWShop_DrawBuyPanel;
    window->layer = 4;
    MENU_SHOP(window)->source = listWindow;
    window->canClose = MenuWShop_SubWindow2CanClose;
    MENU_SHOP(window)->item = (sptr)MenuWShop_GetRecord(stock->ids[listWindow->selection]);
    MENU_SHOP(window)->price = MenuShop_WeaponPrice((SaveEquipment *)MENU_SHOP(window)->item);
    MENU_SHOP(window)->owned = 1;
    MENU_SHOP(window)->gil = MsGetGIL();
    window->selection = 1;
    g_MenuWShopBuyWindow = window;
    TkMenuMainRegistWindow(window);
    return window;
}

void MenuWShop_CloseSubWindow2(void) {
    Task *window;

    if (g_MenuWShopBuyWindow) {
        g_MenuWShopBuyWindow->closeRequested = 1;
        window = g_MenuWShopBuyWindow;
        g_MenuWShopBuyWindow = 0;
        window->draw = 0;
    }
}

void MenuWShop_SellConfirmCtrl(Task *window)
{
    s32 *state = &window->state;
    u8 *name;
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
        case WSHOP_CONFIRM_START:
            *state = WSHOP_CONFIRM_NEXT;
            return;
        case WSHOP_CONFIRM_NEXT:
            st = WSHOP_CONFIRM_OPEN;
            continue;
        case WSHOP_CONFIRM_OPEN:
            MsGetSaveWeapon(MENU_SHOP(window)->inventoryIndex, &name);
            strcpy(g_TkMenuWShopSellNameBuf, (char *)name);
            TkMn2SetMacroParam(0, 0, (sptr)g_TkMenuWShopSellNameBuf);
            message = TkMenuMainMes(WSHOP_TEXT_ASK_SELL);
            yes = TkMenuMainMes(WSHOP_TEXT_YES);
            TkMenuOpenSubCmdWindow(message, yes, TkMenuMainMes(WSHOP_TEXT_NO));
            yesNo = TOMenuGetYesNoWindow();
            yesNo->playSound = 0;
            yesNo->layer = 5;
            y = TkMenuGetYesNoWindowHeight(yesNo);
            y = -y / 2 - 0xD4;
            MENU_SHOP(yesNo)->price = y + g_TkMn2WShopPanelPosY;
            *state = WSHOP_CONFIRM_ASK;
        case WSHOP_CONFIRM_ASK:
            cur = TOMenuGetYesNoWindow();
            if (cur->selectionStep < 0) {
                TOMenuCloseYesNoWindow();
                st = WSHOP_CONFIRM_REJECT;
                continue;
            }
            if (cur->selectionStep == 0) {
                return;
            }
            choice = cur->selection;
            TOMenuCloseYesNoWindow();
            st = WSHOP_CONFIRM_ACCEPT;
            if (choice != 0) {
                SndSepPlaySimple(MENU_SE_CURSOR);
                st = WSHOP_CONFIRM_REJECT;
            }
            continue;
        case WSHOP_CONFIRM_ACCEPT:
            window->selectionStep = 1;
            *state = WSHOP_CONFIRM_ACCEPTED;
            return;
        case WSHOP_CONFIRM_REJECT:
            window->selectionStep = -1;
            *state = WSHOP_CONFIRM_REJECTED;
            return;
        case WSHOP_CONFIRM_ACCEPTED:
        case WSHOP_CONFIRM_REJECTED:
        default:
            return;
        }
    }
}

void MenuWShop_DrawSellPanel(Task *window) {
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2WeaponBuySellWindow(g_TkMn2WShopPanelPos.x, g_TkMn2WShopPanelPos.y, MENU_SHOP(window)->item, -MENU_SHOP(window)->price, MENU_SHOP(window)->gil);
    TkMn2DrawKickSyncPacket();
}

int MenuWShop_SubWindow3CanClose(Task *window) { return 1; }

Task *MenuWShop_OpenSubWindow3(Task *listWindow)
{
    Task *window = TkMenuMainAllocWindow();
    u8 *name;
    int id;

    TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);
    id = SYS_TBL[listWindow->selection].id;
    MENU_SHOP(window)->source = listWindow;
    window->update = MenuWShop_SellConfirmCtrl;
    window->draw = MenuWShop_DrawSellPanel;
    window->canClose = MenuWShop_SubWindow3CanClose;
    window->layer = 4;
    MENU_SHOP(window)->item = (sptr)MsGetSaveWeapon(id, &name);
    MENU_SHOP(window)->price = MenuShop_WeaponSellPrice((SaveEquipment *)MENU_SHOP(window)->item);
    MENU_SHOP(window)->owned = 1;
    MENU_SHOP(window)->gil = MsGetGIL();
    MENU_SHOP(window)->inventoryIndex = id;
    window->selection = 1;
    g_MenuWShopSellWindow = window;
    TkMenuMainRegistWindow(window);
    return window;
}

void MenuWShop_CloseSubWindow3(void) {
    Task *window;

    if (g_MenuWShopSellWindow) {
        g_MenuWShopSellWindow->closeRequested = 1;
        window = g_MenuWShopSellWindow;
        g_MenuWShopSellWindow = 0;
        window->draw = 0;
    }
}

void TkMn2RefreshWeaponShopSell(void) { TkMn2RefreshList(TK_LIST_WEAPON_SELL); }

void TkMn2RefreshWeaponShopSell2(void) { TkMn2RefreshList(TK_LIST_WEAPON_SELL_2); }

void MenuWShop_InitList(void)
{
    ShopStock *list = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);
    s32 count;
    u8 *name;
    u16 *ids;
    int i;

    ids = MsGetSaveWeaponList(-1, -1, 0, &count);
    g_MenuWShopHasEmptyWeapon = 0;
    for (i = 0; i < count; i++, ids++) {
        if (MsGetSaveWeapon(*ids, &name)->occupied == 0) {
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
    Task *window;

    if (g_MenuWShopListWindow != 0) {
        TkMenuRestartSelFileWindow(g_MenuWShopListWindow);
        window = g_MenuWShopListWindow;
        window->state = 0;
        window->selectionStep = 0;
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
    Task *window;

    if (g_TkMenuWShopSubWindow4) {
        g_TkMenuWShopSubWindow4->closeRequested = 1;
        window = g_TkMenuWShopSubWindow4;
        g_TkMenuWShopSubWindow4 = 0;
        window->draw = 0;
    }
}

Task *MenuWShop_OpenSubWindow4(void) {
    Task *window = TkMenuMainAllocWindow();

    window->layer = 1;
    window->update = MenuWShop_SubWindow4CtrlNop;
    window->draw = MenuWShop_SubWindow4Draw;
    window->canClose = MenuWShop_SubWindow4CanClose;
    g_TkMenuWShopSubWindow4 = window;
    TkMenuMainRegistWindow(window);
    return window;
}

extern char g_TkMn2WShopModelQueueName[];
extern s32 g_TkMenuWShopPart0Size, g_TkMenuWShopPart4Size, g_TkMenuWShopPart2Size;

/* Steps of the weapon shop (MenuWShop_Step), in order from 0 */
enum {
    WSHOP_INIT, WSHOP_READ_PRICES, WSHOP_WAIT_PRICES, WSHOP_READ_STOCK, WSHOP_WAIT_STOCK,
    WSHOP_READ_WEAPONS, WSHOP_WAIT_WEAPONS, WSHOP_FRAME_IN, WSHOP_RESTART_COMMAND, WSHOP_COMMAND,
    WSHOP_BUY_OPEN, WSHOP_BUY_RESTART, WSHOP_BUY_LIST, WSHOP_BUY_CHOSEN, WSHOP_BUY_BACK,
    WSHOP_BUY_REFUSED, WSHOP_BUY_REFUSED_WAIT, WSHOP_BUY_CONFIRM_OPEN, WSHOP_BUY_CONFIRM, WSHOP_BUY_DONE,
    WSHOP_BUY_CANCELLED, WSHOP_EQUIP_ASK, WSHOP_EQUIP_ANSWER, WSHOP_SELL_OPEN, WSHOP_SELL_REFRESH,
    WSHOP_SELL_LIST, WSHOP_SELL_CHOSEN, WSHOP_SELL_BACK, WSHOP_SELL_REFUSED, WSHOP_SELL_REFUSED_WAIT,
    WSHOP_SELL_CONFIRM_OPEN, WSHOP_SELL_CONFIRM, WSHOP_SELL_DONE, WSHOP_SELL_CANCELLED, WSHOP_CLOSE,
    WSHOP_FRAME_OUT, WSHOP_END
};

/* The files of the shop: TkCdSize(WSHOP_FILE_GROUP, part) */
enum { WSHOP_FILE_GROUP = 0x2F, WSHOP_FILE_PRICES = 0, WSHOP_FILE_STOCK = 2, WSHOP_FILE_WEAPONS = 4 };

/* One step of the menu. A step that goes on at once calls the function again; the compiler makes a jump of it. */
static inline void MenuWShop_Step(V5Proc *task, int step)
{
    s32 *state = &task->state;

    switch (step) {
        case WSHOP_INIT: {
            s32 stockSize;
            g_TkMenuWShopPart0Size = TkCdSize(WSHOP_FILE_GROUP, WSHOP_FILE_PRICES);
            g_TkMenuWShopPart2Size = TkCdSize(WSHOP_FILE_GROUP, WSHOP_FILE_STOCK);
            g_TkMenuWShopPart4Size = TkCdSize(WSHOP_FILE_GROUP, WSHOP_FILE_WEAPONS);
            g_MenuWShopAbilityPriceTable = TOMenuGetAbilitymapWorkAdrs_thunk();
            stockSize = g_TkMenuWShopPart2Size;
            g_MenuWShopStockTable = (ExcelTable *)((u8 *)g_MenuWShopAbilityPriceTable + ((g_TkMenuWShopPart0Size + 0x3F) / 64) * 64);
            g_MenuWShopWeaponTable = (ExcelTable *)((u8 *)g_MenuWShopStockTable + ((stockSize + 0x3F) / 64) * 64);
#ifdef WSHOP_TRACE
            printf(g_TkMenuWShopPricesAddrFmt, g_MenuWShopAbilityPriceTable);
            printf(g_TkMenuWShopStockAddrFmt, g_MenuWShopStockTable);
            printf(g_TkMenuWShopWeaponsAddrFmt, g_MenuWShopWeaponTable);
#endif
            *state = WSHOP_READ_PRICES;
            return;
        }
        case WSHOP_READ_PRICES:
            if (TkCdReadSync(1) != 0) {
                return;
            }
#ifdef WSHOP_TRACE
            printf(g_TkMenuWShopPricesStart);
#endif
            MENU_READ_AND_SET_STATE(WSHOP_FILE_GROUP, WSHOP_FILE_PRICES, g_MenuWShopAbilityPriceTable, state, WSHOP_WAIT_PRICES);
            return;
        case WSHOP_WAIT_PRICES:
            if (TkCdReadSync(1) != 0) {
                return;
            }
#ifdef WSHOP_TRACE
            printf(g_TkMenuWShopPricesDone);
#endif
            *state = WSHOP_READ_STOCK;
            MenuWShop_Step(task, WSHOP_READ_STOCK);
            return;
        case WSHOP_READ_STOCK:
#ifdef WSHOP_TRACE
            printf(g_TkMenuWShopStockStart);
#endif
            MENU_READ_AND_SET_STATE(WSHOP_FILE_GROUP, WSHOP_FILE_STOCK, g_MenuWShopStockTable, state, WSHOP_WAIT_STOCK);
            return;
        case WSHOP_WAIT_STOCK:
            if (TkCdReadSync(1) != 0) {
                return;
            }
#ifdef WSHOP_TRACE
            printf(g_TkMenuWShopStockDone);
#endif
            *state = WSHOP_READ_WEAPONS;
            MenuWShop_Step(task, WSHOP_READ_WEAPONS);
            return;
        case WSHOP_READ_WEAPONS:
#ifdef WSHOP_TRACE
            printf(g_TkMenuWShopWeaponsStart);
#endif
            MENU_READ_AND_SET_STATE(WSHOP_FILE_GROUP, WSHOP_FILE_WEAPONS, g_MenuWShopWeaponTable, state, WSHOP_WAIT_WEAPONS);
            return;
        case WSHOP_WAIT_WEAPONS:
            if (TkCdReadSync(1) != 0) {
                return;
            }
#ifdef WSHOP_TRACE
            printf(g_TkMenuWShopWeaponsDone);
#endif
            MenuWShop_InitList();
            TkMn2RefreshWeaponShopSell();
            TkMn2SetMainFrameRatioDiff(-0x10);
            MenuWShop_OpenCommandWindow();
            *state = WSHOP_FRAME_IN;
            MenuWShop_Step(task, WSHOP_FRAME_IN);
            return;
        case WSHOP_FRAME_IN:
            if (TkMn2GetMainFrameRatio() > 0) {
                return;
            }
            *state = WSHOP_COMMAND;
            MenuWShop_Step(task, WSHOP_COMMAND);
            return;
        case WSHOP_RESTART_COMMAND:
            EE_PROTO(int (*)(void), TkMenuRestartSubCmdWindow2)();
            *state = WSHOP_COMMAND;
            MenuWShop_Step(task, WSHOP_COMMAND);
            return;
        case WSHOP_COMMAND:
            switch (g_TkMenuSubCmdWindow0->selection) {
            case WSHOP_LINE_BUY:
                if (g_MenuWShopListWindow == 0) {
                    MenuWShop_OpenListWindow();
                }
                MenuWShop_CloseSubWindow1();
                break;
            case WSHOP_LINE_SELL:
                if (g_MenuWShopSubWindow1 == 0) {
                    MenuWShop_OpenSubWindow1();
                }
                MenuWShop_CloseSubWindow0();
                break;
            case WSHOP_LINE_EXIT:
                break;
            }
            if (g_TkMenuSubCmdWindow0->selectionStep < 0) {
                *state = WSHOP_CLOSE;
                MenuWShop_Step(task, WSHOP_CLOSE);
                return;
            } else if (g_TkMenuSubCmdWindow0->selectionStep != 0) {
                switch (g_TkMenuSubCmdWindow0->selection) {
                case WSHOP_LINE_BUY:
                    *state = WSHOP_BUY_OPEN;
                    return;
                case WSHOP_LINE_SELL:
                    *state = WSHOP_SELL_OPEN;
                    return;
                case WSHOP_LINE_EXIT:
                    *state = WSHOP_CLOSE;
                    MenuWShop_Step(task, WSHOP_CLOSE);
                    return;
                default:
                    *state = WSHOP_RESTART_COMMAND;
                    return;
                }
            } else {
                return;
            }
        case WSHOP_BUY_OPEN:
        case WSHOP_BUY_RESTART:
            MenuWShop_RestartListWindow();
            *state = WSHOP_BUY_LIST;
            return;
        case WSHOP_BUY_LIST:
            if (g_MenuWShopListWindow->selectionStep < 0) {
                *state = WSHOP_BUY_BACK;
                return;
            }
            if (g_MenuWShopListWindow->selectionStep != 0) {
                ShopStock *stock = TkMn2GetExcelData(g_TkMenuWShopShopId, g_MenuWShopStockTable);

            if (MenuWShop_CanAfford(MenuWShop_GetRecord(stock->ids[g_MenuWShopListWindow->selection])) != 0) {
                SndSepPlaySimple(MENU_SE_CURSOR);
                MenuWShop_Step(task, WSHOP_BUY_CHOSEN);
                return;
            }
            SndSepPlaySimple(MENU_SE_ERROR);
            MenuWShop_Step(task, WSHOP_BUY_REFUSED);
            return;
            }
            return;
        case WSHOP_BUY_CHOSEN:
            *state = WSHOP_BUY_CONFIRM_OPEN;
            return;
        case WSHOP_BUY_REFUSED: {
            u8 *msg;
            if (g_MenuWShopHasEmptyWeapon != 0) {
                msg = TkMenuMainMes(WSHOP_TEXT_NO_GIL);
            } else {
                msg = TkMenuMainMes(WSHOP_TEXT_NO_ROOM);
            }
            TkMenuOpenSubCmdWindow(msg, 0, 0);
            TOMenuGetYesNoWindow()->layer = 4;
            *state = WSHOP_BUY_REFUSED_WAIT;
            return;
        }
        case WSHOP_BUY_REFUSED_WAIT: {
            Task *yesNo = TOMenuGetYesNoWindow();
            if (yesNo != 0 && yesNo->selectionStep != 0) {
                EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
                *state = WSHOP_BUY_RESTART;
            }
            return;
        }
        case WSHOP_BUY_CONFIRM_OPEN:
            MenuWShop_OpenSubWindow2(g_MenuWShopListWindow);
            *state = WSHOP_BUY_CONFIRM;
            return;
        case WSHOP_BUY_CONFIRM:
            if (g_MenuWShopBuyWindow->selectionStep < 0) {
                MenuWShop_Step(task, WSHOP_BUY_CANCELLED);
                return;
            } else if (g_MenuWShopBuyWindow->selectionStep != 0) {
                MenuWShop_Step(task, WSHOP_BUY_DONE);
                return;
            } else {
                return;
            }
        case WSHOP_BUY_DONE:
            MenuWShop_CloseSubWindow2();
            MenuWShop_InitList();
            TkMn2RefreshWeaponShopSell();
            *state = WSHOP_EQUIP_ASK;
            return;
        case WSHOP_BUY_CANCELLED:
            MenuWShop_CloseSubWindow2();
            *state = WSHOP_BUY_RESTART;
            return;
        case WSHOP_EQUIP_ASK: {
            int loss = MenuWShop_EquipLoss(g_TkMenuWShopBoughtSlot);
            u8 *yes = TkMenuMainMes(WSHOP_TEXT_YES);
            u8 *no = TkMenuMainMes(WSHOP_TEXT_NO);
            u8 *msg;
            switch (loss) {
            case EQUIP_LOSES_HP:
                msg = TkMenuMainMes(WSHOP_TEXT_EQUIP_LOSES_HP);
                break;
            case EQUIP_LOSES_MP:
                msg = TkMenuMainMes(WSHOP_TEXT_EQUIP_LOSES_MP);
                break;
            case EQUIP_LOSES_HP | EQUIP_LOSES_MP:
                msg = TkMenuMainMes(WSHOP_TEXT_EQUIP_LOSES_BOTH);
                break;
            case 0:
            default:
                msg = TkMenuMainMes(WSHOP_TEXT_ASK_EQUIP);
                break;
            }
            TkMenuOpenSubCmdWindow(msg, yes, no);
            {
                Task *yesNo = TOMenuGetYesNoWindow();
                yesNo->layer = 5;
                yesNo->playSound = 0;
            }
            *state = WSHOP_EQUIP_ANSWER;
            return;
        }
        case WSHOP_EQUIP_ANSWER: {
            Task *yesNo = TOMenuGetYesNoWindow();
            if (yesNo->selectionStep < 0) {
                MenuWShop_InitList();
                TkMn2RefreshWeaponShopSell();
                EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
                *state = WSHOP_BUY_RESTART;
                return;
            }
            if (yesNo->selectionStep != 0) {
                int choice = yesNo->selection;
                TOMenuCloseYesNoWindow();
                if (choice == 0) {
                    EE_PROTO(s32 (*)(int), SndSepPlaySimple)(MENU_SE_EQUIP);
                    MenuWShop_EquipBought(g_TkMenuWShopBoughtSlot);
                } else {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                }
                MenuWShop_InitList();
                TkMn2RefreshWeaponShopSell();
                *state = WSHOP_BUY_RESTART;
            }
            return;
        }
        case WSHOP_SELL_REFRESH:
            MenuWShop_InitList();
            TkMn2RefreshWeaponShopSell();
        case WSHOP_SELL_OPEN:
            MenuWShop_ClampSubWindow1();
            *state = WSHOP_SELL_LIST;
            return;
        case WSHOP_SELL_LIST:
            if (g_MenuWShopSubWindow1->selectionStep < 0) {
                *state = WSHOP_SELL_BACK;
                return;
            }
            if (g_MenuWShopSubWindow1->selectionStep != 0) {
                MenuWShop_Step(task, WSHOP_SELL_CHOSEN);
                return;
            }
            return;
        case WSHOP_SELL_CHOSEN: {
            MenuListRow *row = SYS_TBL;
            u32 canSell;
            row = &row[g_MenuWShopSubWindow1->selection];
            canSell = row->b3;
            if (canSell == 0) {
                MENU_CALL_AND_SET_STATE(EE_PROTO(s32 (*)(int), SndSepPlaySimple)(MENU_SE_ERROR), state, WSHOP_SELL_REFUSED);
            } else {
                MENU_CALL_AND_SET_STATE(EE_PROTO(s32 (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR), state, WSHOP_SELL_CONFIRM_OPEN);
            }
            return;
        }
        case WSHOP_BUY_BACK:
        case WSHOP_SELL_BACK:
            *state = WSHOP_RESTART_COMMAND;
            return;
        case WSHOP_SELL_REFUSED: {
            u16 id = SYS_TBL[g_MenuWShopSubWindow1->selection].id;
            u8 *msg;
            if (id != 0) {
                u8 *name;
                SaveEquipment *weapon = MsGetSaveWeapon(id, &name);
                if (((weapon->flags >> 2) & 1) || ((weapon->flags >> 3) & 1) || (weapon->flags & 1)) {
                    msg = TkMenuMainMes(WSHOP_TEXT_NOT_FOR_SALE);
                } else if (weapon->kind != 0) {
                    msg = TkMenuMainMes(WSHOP_TEXT_ARMOR_IN_USE);
                } else {
                    msg = TkMenuMainMes(WSHOP_TEXT_WEAPON_IN_USE);
                }
            } else {
                msg = TkMenuMainMes(WSHOP_TEXT_NOT_FOR_SALE);
            }
            TkMenuOpenSubCmdWindow(msg, 0, 0);
            TOMenuGetYesNoWindow()->layer = 4;
            *state = WSHOP_SELL_REFUSED_WAIT;
            return;
        }
        case WSHOP_SELL_REFUSED_WAIT: {
            Task *yesNo = TOMenuGetYesNoWindow();
            if (yesNo != 0 && yesNo->selectionStep != 0) {
                EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
                *state = WSHOP_SELL_REFRESH;
            }
            return;
        }
        case WSHOP_SELL_CONFIRM_OPEN:
            MenuWShop_OpenSubWindow3(g_MenuWShopSubWindow1);
            *state = WSHOP_SELL_CONFIRM;
            return;
        case WSHOP_SELL_CONFIRM:
            if (g_MenuWShopSellWindow->selectionStep < 0) {
                MenuWShop_Step(task, WSHOP_SELL_CANCELLED);
                return;
            } else if (g_MenuWShopSellWindow->selectionStep != 0) {
                MenuWShop_Step(task, WSHOP_SELL_DONE);
                return;
            } else {
                return;
            }
        case WSHOP_SELL_DONE: {
            u8 *name;
            u16 id;
            int price;
            SaveEquipment *weapon;
            int result;
            MenuListRow *rows;
            EE_PROTO(s32 (*)(int), SndSepPlaySimple)(MENU_SE_GIL);
            rows = SYS_TBL;
            id = rows[g_MenuWShopSubWindow1->selection].id;
            weapon = MsGetSaveWeapon(id, &name);
            price = MenuShop_WeaponSellPrice(weapon);
#ifdef WSHOP_TRACE
            printf(g_TkMenuWShopWeaponNameFmt, weapon->nameId);
            printf(g_TkMenuWShopWeaponClearFmt, id, id);
#endif
            result = MsRemoveSaveWeapon(id);
#ifdef WSHOP_TRACE
            printf(g_TkMenuWShopWeaponClearResultFmt, result);
#endif
            MsPayGIL(-price);
        }
        case WSHOP_SELL_CANCELLED:
            MenuWShop_CloseSubWindow3();
            *state = WSHOP_SELL_REFRESH;
            return;
        case WSHOP_CLOSE:
            AtelRegistCallbackQue2(0, TkMn2ArmsRefreshArms, g_TkMn2WShopModelQueueName);
            MenuWShop_CloseSubWindow1();
            MenuWShop_CloseSubWindow0();
            TkMn2SetMainFrameRatioDiff(0x10);
            *state = WSHOP_FRAME_OUT;
            return;
        case WSHOP_FRAME_OUT:
            if (TkMn2GetMainFrameRatio() >= 0x80) {
                *state = WSHOP_END;
            }
            return;
        case WSHOP_END:
            TkMenuCloseSubCmdWindow();
            TkMenuMainSleepMenu(TK_MENU_WEAPON_SHOP);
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

void TkMenuDebugPrintTaskState(char *label, Task *task)
{
#if !defined(FFX_TARGET_JP) && !defined(FFX_TARGET_OPM)
    char buf[32];
    char *text;

    if (task != 0) {
        sprintf(buf, g_TkMenuDebugStateFmt, task->state);
        text = buf;
    } else {
        text = g_TkMenuDebugNoTaskStr;
    }
    TODapsPrintf(g_TkMenuDebugLabelStateFmt, label, text);
#endif
}

void TkMenuDebugPrintProcState(char *label, V5Proc *proc)
{
#if !defined(FFX_TARGET_JP) && !defined(FFX_TARGET_OPM)
    char buf[0x20];

    sprintf(buf, g_TkMenuDebugStateFmt, proc->state);
    TODapsPrintf(g_TkMenuDebugLabelStateFmt, label, buf);
#endif
}

void TkMenuWShopDebugDraw(void)
{
#if !defined(FFX_TARGET_JP) && !defined(FFX_TARGET_OPM)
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
#endif
}

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuWShopProcs PAL_DATA("tk_wshop") = {
    .update = (int (*)())TkMenuCtrlWShop,
    .draw = (int (*)())TkMenuWShopDrawDebug,
    .onRegister = (void (*)(V5Proc *, int))TkMenuWShopLoadLayout,
    .activate = (void (*)(V5Proc *, int))TkMenuWShopActivate,
    .sleep = (void (*)(V5Proc *))TkMenuWShopCloseAll,
    .remove = (void (*)(V5Proc *))TkMenuWShopRemoveNop,
};
#endif

#ifndef FFX_PARTIAL_EE
/* TkMn2GetWShopPos loads four s16 values even for the two icon rectangles.
 * g_TkMn2WShopPanelPos names the first two fields of the panel rectangle. */
int g_TkMn2WShopPlateColor0 PAL_DATA("wshop_color0") = 0;
int g_TkMn2WShopPlateColor1 PAL_DATA("wshop_color1") = 0;
s16 g_TkMn2WShopCompareWeaponOfs[2] PAL_DATA("wshop_weapon") = { 0 };
s16 g_TkMn2WShopCompareIcon0Pos[4] PAL_DATA("wshop_icon0") = { 0 };
s16 g_TkMn2WShopCompareAbilitiesPos0[2] PAL_DATA("wshop_abilities0") = { 0 };
s16 g_TkMn2WShopCompareIcon1Pos[4] PAL_DATA("wshop_icon1") = { 0 };
s16 g_TkMn2WShopCompareAbilitiesPos1[2] PAL_DATA("wshop_abilities1") = { 0 };
FlagRec g_TkMn2WShopComparePlate PAL_DATA("wshop_compare") = { 0 };
s16 g_TkMn2WShopComparePlateRect[4] PAL_DATA("wshop_compare_rect") = { 0 };
Pt16s g_TkMn2WShopListOfs PAL_DATA("wshop_list") = { 0 };
s16 g_TkMn2WShopPanelRect[4] PAL_DATA("wshop_panel") = { 0 };
s16 g_TkMn2WShopBuySellItemPlateRect[4] PAL_DATA("wshop_item_rect") = { 0 };
s16 g_TkMn2WShopBuySellGilShapeOfs1[2] PAL_DATA("wshop_gil_shape1") = { 0 };
s16 g_TkMn2WShopBuySellGilShapeOfs2[2] PAL_DATA("wshop_gil_shape2") = { 0 };
s16 g_TkMn2WShopBuySellGilPlatePos[2] PAL_DATA("wshop_gil_pos") = { 0 };
s16 g_TkMn2WShopBuySellGilPlateRect[4] PAL_DATA("wshop_gil_rect") = { 0 };
s16 g_TkMn2WShopBuySellPriceOfs[2] PAL_DATA("wshop_price") = { 0 };
s16 g_TkMn2WShopBuySellRemainGilOfs[2] PAL_DATA("wshop_remain") = { 0 };
s16 g_TkMn2WShopBuySellWeaponOfs[2] PAL_DATA("wshop_buy_weapon") = { 0 };
s16 g_TkMn2WShopScrollBarRect[4] PAL_DATA("wshop_scroll") = { 0 };
Pt16s g_TkMn2WShopOwnerFacePos PAL_DATA("wshop_face") = { 0 };
FlagRec g_TkMn2WShopBuySellPlate PAL_DATA("wshop_buy") = { 0 };
FlagRec g_TkMn2WShopBuySellItemPlate PAL_DATA("wshop_buy_item") = { 0 };
#endif
