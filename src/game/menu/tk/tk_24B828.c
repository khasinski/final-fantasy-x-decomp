/* tu_273 0x24b828-0x250d00: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/battle_party_stats.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_vector.h"
#include "ffx/status_history.h"
Task *TkMenuOpenNameEntryWindow(int a, int b);
int TkMenuGetArmor(int idx);
extern u16 g_TkMenuUseItemId;
int TkMenuGetWeapon(int idx);
void Menu_DrawWeaponAbilities(int x, int y, void *weapon);
void TkMn2DrawScissorWipeY(int a, int b, int c, int d);

void MenuItem_LoadTargetIconPos(void)
{
    TkMn2SeqGetPos(g_TkMenuTargetSeqPosLinmLine, g_TkMenuTargetIconPosA);
    TkMn2SeqGetPos(g_TkMenuTargetSeqPosRinmLine, g_TkMenuTargetIconPosB);
}

int MenuItem_CompareEntries(u32 *base, int i, int j) {
    u32 *p = base + i * 8;
    u32 *q = base + j * 8;
    int k;

    for (k = 0; k < 8; k++, p++, q++) {
        if (*p > *q) {
            return 1;
        }
        if (*p < *q) {
            return -1;
        }
    }
    return 0;
}

void MenuItem_SwapEntries(u32 *base, int i, int j) {
    u32 *p = base + i * 8;
    u32 *q = base + j * 8;
    int k;

    for (k = 7; k >= 0; k--) {
        u32 x = *p;
        u32 y = *q;

        *p++ = y;
        *q++ = x;
    }
}

extern char g_MenuItemSortGearIdPosFmt[];
extern char g_MenuItemSortGearAbilityIdFmt[];
extern char g_MenuItemSortGearMaskPosFmt[];
extern char g_MenuItemSortGearMaskBitFmt[];
extern char g_MenuItemSortGearSrcDstFmt[];
extern char g_MenuItemSortGearExchangeFmt[];

void MenuItem_SortGear(MenuListRow *tbl, int ofs, int count)
{
    u32 masks[200 * 8];
    u8 *name;
    int i;
    int j;

    for (i = 0; i < count; i++) {
        SaveEquipment *weapon;

        for (j = 0; j < 8; j++) {
            masks[i * 8 + j] = 0;
        }
        weapon = MsGetSaveWeapon((tbl + ofs)[i].id, &name);
        printf(g_MenuItemSortGearIdPosFmt, (tbl + ofs)[i].id, ofs + i);
        for (j = 0; j < weapon->slots; j++) {
            u16 ability = weapon->abilities[j];
            if (ability != 0xFF) {
                int word;
                int bit;
                printf(g_MenuItemSortGearAbilityIdFmt, ability);
                ability &= 0xFF;
                word = ability >> 5;
                bit = 31 - (ability & 0x1F);
                masks[i * 8 + word] |= 1 << bit;
                printf(g_MenuItemSortGearMaskPosFmt, word);
                printf(g_MenuItemSortGearMaskBitFmt, bit);
            }
        }
    }
    for (i = 0; i < count - 1; i++) {
        int best = i;
        for (j = i + 1; j < count; j++) {
            int cmp = MenuItem_CompareEntries(masks, best, j);
            if (cmp < 0) {
                printf(g_MenuItemSortGearSrcDstFmt, best, i);
                best = j;
            } else if (cmp == 0) {
                SaveEquipment *bestWeapon = MsGetSaveWeapon((tbl + ofs)[best].id, &name);
                SaveEquipment *weapon = MsGetSaveWeapon((tbl + ofs)[j].id, &name);
                int bestSlots = bestWeapon->slots;
                int slots = weapon->slots;
                if (bestSlots < slots) {
                    best = j;
                } else if (bestSlots == slots) {
                    int k;
                    for (k = 0; k < bestSlots; k++) {
                        int bestAbility = bestWeapon->abilities[k];
                        int ability = weapon->abilities[k];
                        if (bestAbility < ability) {
                            best = j;
                            break;
                        }
                        if (ability < bestAbility) {
                            break;
                        }
                    }
                }
            }
        }
        if (best != i) {
            u16 id = (tbl + ofs)[i].id;
            u16 bestId = (tbl + ofs)[best].id;
            printf(g_MenuItemSortGearExchangeFmt, ofs + i, ofs + best);
            SwapSaveGear(id, bestId);
            MenuItem_SwapEntries(masks, i, best);
        }
    }
}

void MenuItem_SortAllGear(void)
{
    u16 *p;
    int ofs = 0;
    int i;
    int j;

    for (i = 0; i < 7; i++) {
        p = g_TkMenuItemGearCounts[i];
        for (j = 1; j >= 0; j--) {
            int count = *p++;

            MenuItem_SortGear(SYS_TBL, ofs, count);
            ofs += count;
        }
    }
}

int Menu_FindFlagged(MenuListRow *tbl, int i, int end) {
    for (;;) {
        if (i >= end) {
            return -1;
        }
        if (tbl[i].b2 != 0) {
            return i;
        }
        i++;
    }
}

void MenuItem_PackGear(void) {
    MenuListRow *table = SYS_TBL;
    int next = 0;
    int count = TkMn2GetListCount();
    int i;
    for (i = 0; i < count; i++) {
        if (table[i].b2 == 0) {
            unsigned char tmp;
            next = Menu_FindFlagged(table, next < i + 1 ? i + 1 : next, count);
            if (next < 0) break;
            SwapSaveGear(table[i].id, table[next].id);
            tmp = table[i].b2;
            table[i].b2 = table[next].b2;
            table[next].b2 = tmp;
        }
    }
    TkMn2RefreshWeaponShopSell2();
}

void MenuItem_CountGearByOwner(void) {
    u8 *buf;
    MenuListRow *e = SYS_TBL;
    int i;
    int j;
    int count = TkMn2GetListCount();

    for (i = 0; i < 7; i++) {
        for (j = 1; j >= 0; j--) {
            g_TkMenuItemGearCounts[i][j] = 0;
        }
    }
    for (i = 0; i < count; i++, e++) {
        SaveEquipment *weapon = MsGetSaveWeapon(e->id, &buf);
        int owner = weapon->owner;
        if (owner < 7) {
            int isArmor = weapon->kind != 0;
            g_TkMenuItemGearCounts[owner][isArmor]++;
        }
    }
}

int Menu_FindByte(u8 *buf, int ch, int start, int end) {
    for (;;) {
        if (start >= end) {
            return -1;
        }
        if (buf[start] == ch) {
            return start;
        }
        start++;
    }
}

int MenuItem_SortGearByOwner(void)
{
    u8 owner[0x400];
    u8 *buf;
    MenuListRow *table = SYS_TBL;
    int count = TkMn2GetListCount();
    int i;
    int j;
    int pos = 0;

    for (i = 0; i < count; i++) {
        SaveEquipment *weapon = MsGetSaveWeapon(table[i].id, &buf);
        owner[i] = weapon->owner;
    }
    for (i = 0; i < 7; i++) {
        int ownerCount = g_TkMenuItemGearCounts[i][0] + g_TkMenuItemGearCounts[i][1];
        int next = pos + ownerCount - 1;
        for (j = 0; j < ownerCount; j++) {
            if (owner[pos + j] != i) {
                u8 tmp;
                next = Menu_FindByte(owner, i, next + 1, count);
                if (next < 0) {
                    return 0;
                }
                SwapSaveGear(table[pos + j].id, table[next].id);
                tmp = owner[pos + j];
                owner[pos + j] = owner[next];
                owner[next] = tmp;
            }
        }
        pos += ownerCount;
    }
    return 1;
}

int MenuItem_SortGearByKind(void)
{
    u8 kind[0x400];
    u8 *buf;
    MenuListRow *table = SYS_TBL;
    int count = TkMn2GetListCount();
    int i;
    int j;
    int pos;

    for (i = 0; i < count; i++) {
        SaveEquipment *weapon = MsGetSaveWeapon(table[i].id, &buf);
        kind[i] = weapon->kind != 0;
    }
    pos = 0;
    for (i = 0; i < 7; i++) {
        int weaponCount = g_TkMenuItemGearCounts[i][0];
        int next = pos + weaponCount - 1;
        for (j = 0; j < weaponCount; j++) {
            if (kind[pos + j] != 0) {
                u8 tmp;
                next = Menu_FindByte(kind, 0, next + 1, count);
                if (next < 0) {
                    return 0;
                }
                SwapSaveGear(table[pos + j].id, table[next].id);
                tmp = kind[pos + j];
                kind[pos + j] = kind[next];
                kind[next] = tmp;
            }
        }
        pos += weaponCount + g_TkMenuItemGearCounts[i][1];
    }
    return 1;
}

void MenuItem_DrawGearCursor(Task *t, int x, int y) {
    x += 0xC;
    y += 1;
    TkMn2DrawHandCursor(x + g_TkMn2WShopListOfs.x, y + g_TkMn2WShopListOfs.y + ((t->selection - t->firstRow) << 5), 0);
}


void MenuItem_DrawGearRow(Task *t, int x, int y, int index, int mode)
{
    MenuListRow *e = SYS_TBL;
    FlagRec rec;
    u8 *buf;

    if (mode == 0) {
        y -= t->transition / 0x80;
    }
    if (index < 0 || index >= (u16)t->itemCount) {
        return;
    }
    rec = g_TkMn2IShopRowPlate;
    e += index;
    rec.rect[0] = x;
    rec.rect[1] = y;
    TkMn2DrawShapeByKind(x, y, 0);
    TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
    if (t->selectionStep > 0 && index == t->results[0]) {
        TkMn2DrawHandCursor(x + 2, y - 1, 1);
    }
    if (e->b2 != 0) {
        TkMn2DrawMenuWeapon2(MsGetSaveWeapon(e->id, &buf), x, y, 0);
        TkMn2DrawKickSyncPacket2();
    }
}

void MenuItem_DrawRows(Task *task, s32 mode, s32 firstRow, s32 dx, s32 dy) {
    s32 x;
    s32 index;
    s32 row;
    s32 nextY;
    s32 y;

    row = -1;
    x = dx + g_TkMn2WShopListOfs.x;
    nextY = dy + g_TkMn2WShopListOfs.y;
    y = nextY;
    do {
        index = row + firstRow;
        MenuItem_DrawGearRow(task, x, y, index, mode);
        row += 1;
        nextY += 0x20;
        TkMn2DrawKickSyncPacket2();
        y = nextY;
    } while (row < 10);
}

void MenuItem_GearWindowCtrl(Task *window) {
    if (window->selectionStep >= 0) {
        TkMenuCtrlSelFileWindow(window);
    }
}

void TkMn2DrawCommonPlateL(FlagRec *);

void MenuItem_DrawGearInfo(Task *t) {
    u8 *buf;
    int chr = -1;

    if (g_TkMenuItemGearMode != 0) {
        MenuListRow *e = SYS_TBL;
        SaveEquipment *wpn;
        e += t->selection;
        if (e->id != 0 && e->b2 != 0) {
            wpn = MsGetSaveWeapon(e->id, &buf);
            if (wpn->occupied != 0) {
                chr = wpn->owner;
            }
        } else {
            wpn = 0;
        }
        TkMn2DrawChrSmallPlate(g_TkMn2WShopOwnerFacePos.x, g_TkMn2WShopOwnerFacePos.y, chr);
        if (e->id != 0 && e->b2 != 0) {
            int eq;
            SaveEquipment *cur;
            if (wpn->kind != 0) {
                eq = TkMenuGetArmor(chr);
            } else {
                eq = TkMenuGetWeapon(chr);
            }
            if (eq != 0xFF) {
                cur = MsGetSaveWeapon(eq, &buf);
            } else {
                cur = 0;
            }
            TkMn2DrawCommonPlateL(&g_TkMn2WShopComparePlate);
            TkMn2DrawSheetCellPlate(g_TkMn2WShopCompareIcon0Pos[0], g_TkMn2WShopCompareIcon0Pos[1], 0x12);
            if (cur != 0) {
                EE_PROTO(int (*)(int, int, void *), Menu_DrawWeaponAbilities)(g_TkMn2WShopCompareAbilitiesPos0[0], g_TkMn2WShopCompareAbilitiesPos0[1], cur);
                TkMn2DrawMenuWeapon2(cur, g_TkMn2WShopCompareWeaponOfs[0] + g_TkMn2WShopComparePlate.rect[0], g_TkMn2WShopCompareWeaponOfs[1] + g_TkMn2WShopComparePlate.rect[1], 0);
            } else {
                int x = g_TkMn2WShopComparePlate.rect[0] + 0x1D;
                int y = g_TkMn2WShopComparePlate.rect[1] + 1;
                TkMn2DrawMesL(g_TkMn2WShopCompareWeaponOfs[0] + x, g_TkMn2WShopCompareWeaponOfs[1] + y, TOMenuGetStatusMes(0x17), 0);
            }
            TkMn2DrawSheetCellPlate(g_TkMn2WShopCompareIcon1Pos[0], g_TkMn2WShopCompareIcon1Pos[1], 0x13);
            Menu_DrawWeaponAbilities(g_TkMn2WShopCompareAbilitiesPos1[0], g_TkMn2WShopCompareAbilitiesPos1[1], wpn);
        }
    } else {
        TkMn2DrawChrSmallPlate(g_TkMn2WShopOwnerFacePos.x, g_TkMn2WShopOwnerFacePos.y, -1);
    }
    TkMn2DrawKickSyncPacket2();
}

void MenuItem_DrawGearList(Task *window)
{
    int y;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    y = g_TkMn2WShopListOfs.y;
    MenuItem_DrawGearInfo(g_TkMenuItemGearWindow);
    if (window->firstRow == window->targetRow) {
        TkMn2DrawScissorWipeY(y - 8, 0x128, 0, window->transition);
        MenuItem_DrawRows(window, 0, window->firstRow, 0, -0x20);
    } else {
        TkMn2DrawScissorWipeY(y - 8, 0x128, 1, window->transition);
        MenuItem_DrawRows(window, 1, window->firstRow, 0, -0x20);
        TkMn2DrawScissorWipeY(y - 8, 0x128, 2, window->transition);
        MenuItem_DrawRows(window, 2, window->targetRow, 0, (-(window->transition * 0x120)) / 4096 - 0x20);
    }
    TkMn2DrawScissorClear();
    if (window->selectionStep >= 0) {
        MenuItem_DrawGearCursor(window, 0, 0);
    }
    TkMn2DrawVertBar(g_TkMn2WShopScrollBarRect[0], g_TkMn2WShopScrollBarRect[1], g_TkMn2WShopScrollBarRect[2], g_TkMn2WShopScrollBarRect[3], window->firstRow, window->extent, (u16)window->itemCount);
    TkMn2DrawKickSyncPacket();
}

int MenuItem_GearWindowCanClose(Task *window) { return 1; }

void MenuItem_OpenGearWindow(void)
{
    Task *t = TkMenuMainAllocWindow();

    V5_INT0(TkMn2RefreshWeaponShopSell2)();
    g_TkMenuItemGearMode = 0;
    TkMenuInitWindow(t, MenuItem_GearWindowCtrl, MenuItem_DrawGearList, MenuItem_GearWindowCanClose, 1);
    t->requiredSelections = 2;
    t->itemCount = TkMn2GetListCount();
    t->selectionStep = -1;
    t->extent = 9;
    g_TkMenuItemGearWindow = t;
    TkMenuMainRegistWindow(t);
    TkMn2SeqStartScene(g_MenuItemSeqScene32);
    TkMn2SeqStopScene(g_MenuItemSeqScene31);
    TkMn2SeqStopScene(g_MenuItemSeqScene9);
}

void TkMenuItemCloseWindow4(void)
{
    if (g_TkMenuItemGearWindow) {
        g_TkMenuItemGearWindow->closeRequested = 1;
        g_TkMenuItemGearWindow->draw = 0;
        g_TkMenuItemGearWindow = 0;
    }
}

void TkMenuItemCloseWindow(void)
{
    if (g_TkMenuItemListWindow) {
        g_TkMenuItemListWindow->closeRequested = 1;
        g_TkMenuItemListWindow->draw = 0;
        g_TkMenuItemListWindow = 0;
    }
}

void TkMenuItemCloseWindow3(void)
{
    if (g_TkMenuItemImportantWindow) {
        g_TkMenuItemImportantWindow->closeRequested = 1;
        g_TkMenuItemImportantWindow->draw = 0;
        g_TkMenuItemImportantWindow = 0;
    }
}

u8 *MsSaveItemNumBuffer(s32 *max);
int TkMenuSummonEnableMask(void);

void TkMenuItemRefresh(int mode)
{
    s32 max;
    u8 *buf;
    MenuListRow *e = SYS_TBL;
    u16 *numTbl = SYS_TBL2;
    u16 *typeBuf;
    u8 *numBuf;
    int i;

    TkMenuGetCurrentPlayer();
    for (i = 0; i < 512; i++) {
        e->id = 0;
        e->b2 = 0;
        e->b3 = 0;
        *numTbl = 0;
        e++;
        numTbl++;
    }
    typeBuf = (u16 *)MsSaveItemTypeBuffer(&max);
    numBuf = MsSaveItemNumBuffer(&max);
    e = SYS_TBL;
    numTbl = SYS_TBL2;
    g_TkMenuListFirstUsable = -1;
    g_TkMenuItemListMax = 0;
    for (i = 0; i < max; i++) {
        u16 id = *typeBuf++;
        u8 num = *numBuf++;
        BattleItemData *rom = TkMsGetRomItem(id, &buf);
        int idx = id & 0xFF;

        switch (mode) {
        case 0:
        case 4: {
            int flag;

            if (num == 0) {
                e++;
                break;
            }
            if (rom->action.flags & 1) {
                if (!((rom->action.menuTargetFlags >> 7) & 1) || ((rom->action.menuTargetFlags >> 6) & 1) || TkMenuSummonEnableMask() != 0) {
                    flag = 1;
                } else {
                    flag = 0;
                }
            } else {
                flag = 0;
            }
            if (mode == 4) {
                flag = 1;
            }
            if (num == 0) {
                flag = 0;
            }
            if (flag != 0 && g_TkMenuListFirstUsable < 0) {
                g_TkMenuListFirstUsable = i;
            }
            e->id = id;
            e->b2 = num;
            e->b3 = flag;
            numTbl[idx] = num;
            e++;
            break;
        }
        case 6:
            if (num != 0 && rom->sphereIndex != 0xFF) {
                e->id = id;
                e->b2 = num;
                e->b3 = 0;
                numTbl[idx] = num;
                e++;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 5:
            break;
        }
    }
    g_TkMenuItemListMax = ((uptr)e - (uptr)SYS_TBL) >> 2;
}

int TOAmapGetItemListMax(void) {
    return g_TkMenuItemListMax;
}

int TkMenuImportantListMax(void) {
    return g_TkMenuImportantListMax;
}

int TkMenuGetImportantCounter(void) {
    return g_TkMenuImportantCounter;
}

void TOAmapMakeItemList(int filter) {
    switch (filter) {
    case 0:
        TkMenuItemRefresh(2);
        break;
    case 1:
        TkMenuItemRefresh(1);
        break;
    case 2:
        TkMenuItemRefresh(3);
        break;
    case 3:
        TkMenuItemRefresh(6);
        break;
    }
}

int TOAmapGetItemListMax_thunk(void) { return TOAmapGetItemListMax(); }

int TOAmapGetItemType(int idx)
{
    MenuListRow *e = SYS_TBL;

    e += idx;
    return e->id;
}

int TOAmapGetItemNum(int idx)
{
    MenuListRow *e = SYS_TBL;

    e += idx;
    return e->b2;
}

int TkCalcImportantListMax(void)
{
    u8 *pos;
    int count = 0;
    int id = 0xA000;

    while (MsImportantPtr(id, &pos)->category != 0xFF) {
        count++;
        id++;
    }
    g_TkMenuImportantListMax = count;
    return count;
}

void TkMenuItemImportantRefresh(void)
{
    u8 *pos;
    u16 *p = SYS_TBL_IMPORTANT;
    int i = 0;
    int max = TkMenuImportantListMax();

    for (; i < max; i++) {
        *p++ = 0;
    }
    g_TkMenuImportantCounter = 0;
    p = SYS_TBL_IMPORTANT;
    for (i = 0; i < max; i++) {
        int id = i + 0xA000;

        if (TkMsImportantGet(id)) {
            KeyItemData *item = MsImportantPtr(id, &pos);

            p[item->menuOrder] = id;
            if (g_TkMenuImportantCounter < item->menuOrder + 1) {
                g_TkMenuImportantCounter = item->menuOrder + 1;
            }
        }
    }
}

int MenuAbility_GetRows(void) {
    return g_TkMenuAbilityListMax;
}

int MenuAbility_RefreshList(int player)
{
    MenuCommandEntry *rec;
    MenuListRow *e;
    PlayerCommandData *command;
    u8 *buf;
    int count = 0;
    int mp;
    int i;
    u16 id;

    rec = MsMenuStatusNum(0, 0);
    g_TkMenuListFirstUsable = -1;
    mp = TkMenuGetMP(player);
    e = SYS_TBL;
    for (i = 0; i < 512; i++) {
        e->id = 0;
        e->b2 = 0;
        e->b3 = 0;
        e++;
    }
    e = SYS_TBL;
    while (rec->group != 0xFF) {
        if (rec->subgroup == 0) {
            switch (rec->group) {
            case 0x40:
            case 0x41:
            case 0x44:
            case 0x45:
                id = rec->id;
                MsGetSavePlayerPtr(player);
                if (MsGetSaveCommand(player, id)) {
                    e->id = id;
                    e->b2 = 1;
                    command = MsGetRomPlyCommand(id, &buf);
                    if (((command->action.menuTargetFlags >> 6) & 1) && !(mp < command->action.mpCost)) {
                        e->b3 = 1;
                        if (g_TkMenuListFirstUsable < 0) {
                            g_TkMenuListFirstUsable = count;
                        }
                    } else {
                        e->b3 = 0;
                    }
                    e++;
                    count++;
                }
                break;
            case 0x42:
            case 0x43:
                break;
            }
        }
        rec++;
    }
    g_TkMenuAbilityListMax = count;
    return count;
}

u8 TkGetAbilityMapIdFromItemId(int itemId) {
    u8 *buf;

    return TkMsGetRomItem(itemId, &buf)->sphereIndex;
}

int MenuItem_Less(int a, int b) { return a < b; }

int TkMenuItemHealAmount(int id, int chr, int isMP) {
    u8 *buf;
    BattleItemData *item = TkMsGetRomItem(id, &buf);
    int amount = 0;

    switch (item->action.damageFormula) {
    case 6:
        amount = item->action.power * 50;
        break;
    case 7:
        amount = ((MsGetSavePlayerPtr(chr)->stats[2] + item->action.power) >> 1) * item->action.power;
        break;
    case 8:
        if (isMP == 0) {
            amount = TkMenuGetMaxHP(chr) * item->action.power / 16;
        } else {
            amount = TkMenuGetMaxMP(chr) * item->action.power / 16;
        }
        break;
    }
    return amount;
}

int Cmd_HealAmount(int id, int user) {
    u8 *buf;
    PlayerCommandData *command = MsGetRomPlyCommand(id, &buf);
    int amount = 0;

    switch (command->action.damageFormula) {
    case 6:
        amount = command->action.power * 50;
        break;
    case 7:
        amount = ((MsGetSavePlayerPtr(user)->stats[2] + command->action.power) >> 1) * command->action.power;
        break;
    case 8:
        amount = TkMenuGetMaxHP(user) * command->action.power / 16;
        break;
    }
    return amount;
}

void TkMenuAddHPCapped(int chr, int amount) {
    int hp = TkMenuGetHP(chr) + amount;

    if (hp >= TkMenuGetMaxHP(chr)) {
        hp = TkMenuGetMaxHP(chr);
    }
    TkMenuSetHP(chr, hp);
}

void MenuItem_ApplyHeal(s32 chr)
{
    u8 *buf;
    BattleItemData *rec;
    int i;
    int count;
    int amount;

    amount = TkMenuItemHealAmount(g_TkMenuUseItemId, chr, 0);
    if (g_TkMenuTargetIsSingle == 1) {
        TkMenuAddHPCapped(chr, amount);
        return;
    }
    rec = TkMsGetRomItem(g_TkMenuUseItemId, &buf);
    if (rec->action.menuTargetFlags >> 7) {
        count = TkMenuGetSummonListMax();
        for (i = 0; i < count; i++) {
            chr = TkMenuGetSummonFromIndex(i);
            TkMenuAddHPCapped(chr, TkMenuItemHealAmount(g_TkMenuUseItemId, chr, 0));
        }
    }
    if ((rec->action.menuTargetFlags >> 6) & 1) {
        count = TkMenuGetPlayerListMax();
        for (i = 0; i < count; i++) {
            chr = TkMenuGetPlayerFromIndex(i);
            TkMenuAddHPCapped(chr, TkMenuItemHealAmount(g_TkMenuUseItemId, chr, 0));
        }
    }
}

void MenuAbility_ApplyHeal(s32 chr, s32 user)
{
    u8 *buf;
    PlayerCommandData *rec;
    int i;
    int count;
    int amount;

    amount = Cmd_HealAmount(g_TkMenuUseItemId, user);
    if (g_TkMenuTargetIsSingle == 1) {
        TkMenuAddHPCapped(chr, amount);
        return;
    }
    rec = MsGetRomPlyCommand(g_TkMenuUseItemId, &buf);
    if (rec->action.menuTargetFlags >> 7) {
        count = TkMenuGetSummonListMax();
        for (i = 0; i < count; i++) {
            chr = TkMenuGetSummonFromIndex(i);
            TkMenuAddHPCapped(chr, TkMenuItemHealAmount(g_TkMenuUseItemId, chr, 0));
        }
    }
    if ((rec->action.menuTargetFlags >> 6) & 1) {
        count = TkMenuGetPlayerListMax();
        for (i = 0; i < count; i++) {
            chr = TkMenuGetPlayerFromIndex(i);
            TkMenuAddHPCapped(chr, TkMenuItemHealAmount(g_TkMenuUseItemId, chr, 0));
        }
    }
}

void MenuItem_AddMP(int chr, int amount) {
    int mp = TkMenuGetMP(chr) + amount;

    if (mp >= TkMenuGetMaxMP(chr)) {
        mp = TkMenuGetMaxMP(chr);
    }
    TkMenuSetMP(chr, mp);
}

void MenuItem_UseOnTargets(s32 chr)
{
    u8 *buf;
    BattleItemData *rec;
    int i;
    int count;
    int amount;

    amount = TkMenuItemHealAmount(g_TkMenuUseItemId, chr, 1);
    if (g_TkMenuTargetIsSingle == 1) {
        MenuItem_AddMP(chr, amount);
        return;
    }
    rec = TkMsGetRomItem(g_TkMenuUseItemId, &buf);
    if (rec->action.menuTargetFlags >> 7) {
        count = TkMenuGetSummonListMax();
        for (i = 0; i < count; i++) {
            chr = TkMenuGetSummonFromIndex(i);
            MenuItem_AddMP(chr, TkMenuItemHealAmount(g_TkMenuUseItemId, chr, 1));
        }
    }
    if ((rec->action.menuTargetFlags >> 6) & 1) {
        count = TkMenuGetPlayerListMax();
        for (i = 0; i < count; i++) {
            chr = TkMenuGetPlayerFromIndex(i);
            MenuItem_AddMP(chr, TkMenuItemHealAmount(g_TkMenuUseItemId, chr, 1));
        }
    }
}

int MenuItem_TargetNeedsRecovery(int mode, int isSingle, int chr)
{
    int needs = 0;

    switch (mode) {
    case 0:
        needs = MenuItem_Less(TkMenuGetHP(chr), TkMenuGetMaxHP(chr));
        break;
    case 1:
        needs = MenuItem_Less(TkMenuGetMP(chr), TkMenuGetMaxMP(chr));
        break;
    case 2:
        needs = MenuItem_Less(TkMenuGetHP(chr), TkMenuGetMaxHP(chr));
        needs |= MenuItem_Less(TkMenuGetMP(chr), TkMenuGetMaxMP(chr));
        break;
    case 3:
        needs = 1;
        break;
    }
    return needs;
}

extern u8 g_TkMenuTargetMode;

int MenuItem_ItemTargetMask(int id)
{
    u8 *buf;
    BattleItemData *item;
    int ret;
    u16 mask = 0;
    int i;
    int count;

    g_TkMenuUseItemId = id;
    item = TkMsGetRomItem(id, &buf);
    ret = 0;
    switch (item->action.damageFlags) {
    case 1:
        g_TkMenuTargetMode = 0;
        break;
    case 2:
        g_TkMenuTargetMode = 1;
        break;
    case 3:
        g_TkMenuTargetMode = 2;
        break;
    default:
        g_TkMenuTargetMode = 0;
        break;
    }
    if ((item->action.menuTargetFlags >> 4) & 1) {
        g_TkMenuTargetMode = 3;
    }
    switch ((item->action.targeting >> 2) & 3) {
    case 0:
        g_TkMenuTargetIsSingle = 1;
        break;
    case 1:
    case 2:
        g_TkMenuTargetIsSingle = 0;
        break;
    case 3:
        g_TkMenuTargetIsSingle = 1;
        break;
    default:
        g_TkMenuTargetIsSingle = 1;
        break;
    }
    if ((item->action.menuTargetFlags >> 7) & 1) {
        count = TkMenuGetSummonListMax();
        for (i = 0; i < count; i++) {
            int ch = TkMenuGetSummonFromIndex(i);
            if (MenuItem_TargetNeedsRecovery(g_TkMenuTargetMode, g_TkMenuTargetIsSingle, ch)) {
                mask |= 1 << i;
            }
        }
        ret = 1;
    }
    if ((item->action.menuTargetFlags >> 6) & 1) {
        count = TkMenuGetPlayerListMax();
        for (i = 0; i < count; i++) {
            int ch = TkMenuGetPlayerFromIndex(i);
            if (MenuItem_TargetNeedsRecovery(g_TkMenuTargetMode, g_TkMenuTargetIsSingle, ch)) {
                mask |= 1 << i;
            }
        }
        ret = 0;
    }
    g_TkMenuTargetMask = mask;
    return ret;
}

int MenuAbility_CommandTargetMask(int id)
{
    u8 *buf;
    PlayerCommandData *command;
    int ret;
    int mask = 0;
    int i;
    int count;

    g_TkMenuUseItemId = id;
    command = MsGetRomPlyCommand(id, &buf);
    ret = 0;
    switch (command->action.damageFlags) {
    case 1:
        g_TkMenuTargetMode = 0;
        break;
    case 2:
        g_TkMenuTargetMode = 1;
        break;
    case 3:
        g_TkMenuTargetMode = 2;
        break;
    default:
        g_TkMenuTargetMode = 0;
        break;
    }
    switch ((command->action.targeting >> 2) & 3) {
    case 0:
        g_TkMenuTargetIsSingle = 1;
        break;
    case 1:
    case 2:
        g_TkMenuTargetIsSingle = 0;
        break;
    case 3:
        g_TkMenuTargetIsSingle = 1;
        break;
    default:
        g_TkMenuTargetIsSingle = 1;
        break;
    }
    if ((command->action.menuTargetFlags >> 7) & 1) {
        count = TkMenuGetSummonListMax();
        for (i = 0; i < count; i++) {
            int ch = TkMenuGetSummonFromIndex(i);
            if (MenuItem_TargetNeedsRecovery(g_TkMenuTargetMode, g_TkMenuTargetIsSingle, ch)) {
                mask |= 1 << i;
            }
        }
        ret = 1;
    }
    if ((command->action.menuTargetFlags >> 6) & 1) {
        count = TkMenuGetPlayerListMax();
        for (i = 0; i < count; i++) {
            int ch = TkMenuGetPlayerFromIndex(i);
            if (MenuItem_TargetNeedsRecovery(g_TkMenuTargetMode, g_TkMenuTargetIsSingle, ch)) {
                mask |= 1 << i;
            }
        }
        ret = 0;
    }
    g_TkMenuTargetMask = mask;
    return ret;
}

void MenuItem_TargetWindowRegisterNop(Task *window) {
}

void MenuItem_TargetWindowCtrl(Task *window)
{
    s32 *state = &window->state;
    u16 held;
    u16 trig;
    int n;

    TOMenuGetControlPad();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    TkMenuWindowStepFade(window);
    switch (window->state) {
    case 0:
        window->selectionStep = 0;
        *state = 1;
        break;
    case 1:
        if (window->openRatio == 0x1000) {
            *state = 4;
        }
        break;
    case 2:
        window->selectionStep = -1;
        *state = 3;
        break;
    case 4:
        *state = 5;
        break;
    case 5:
        if (MENU_RAW(window)->words[0] == 0) {
            n = TkMenuGetPlayerListMax();
        } else {
            n = TkMenuGetSummonListMax();
        }
        if (trig & 0x20) {
            if ((g_TkMenuTargetIsSingle == 0 && g_TkMenuTargetMask != 0) || (g_TkMenuTargetIsSingle == 1 && ((g_TkMenuTargetMask >> window->selection) & 1))) {
                *state = 6;
                return;
            }
            SndSepPlaySimple(0x80000003);
            return;
        } else if (trig & 0x40) {
            PLAY_SE(0x80000004);
            *state = 8;
        } else if (n >= 2) {
            if (g_TkMenuTargetIsSingle == 1) {
                if (held & 0x4000) {
                    PLAY_SE(0x80000001);
                    window->selection += 1;
                    if (window->selection >= n) {
                        window->selection = 0;
                    }
                } else if (held & 0x1000) {
                    PLAY_SE(0x80000001);
                    window->selection -= 1;
                    if (window->selection < 0) {
                        window->selection = n - 1;
                    }
                }
            }
        }
        break;
    case 6:
        window->selectionStep = 1;
        g_TkMenuItemTargetCursorMemo[MENU_RAW(window)->words[0]] = window->selection;
        *state = 7;
        break;
    case 8:
        window->selectionStep = -1;
        g_TkMenuItemTargetCursorMemo[MENU_RAW(window)->words[0]] = window->selection;
        *state = 9;
        break;
    case 10:
        *state = 11;
        break;
    case 11:
        *state = 12;
        break;
    case 3:
    case 7:
    case 9:
    case 12:
        break;
    }
}

typedef struct {
    s16 x;
    s16 y;
} TkPt24DCD0;

extern char g_MenuItemTargetSeqPosLinm[];
extern char g_MenuItemTargetSeqPosLihpTex[];
extern char g_MenuItemTargetSeqPosLihp1[];
extern char g_MenuItemTargetSeqPosLihp2[];
extern char g_MenuItemTargetSeqPosRinm[];
extern char g_MenuItemTargetSeqPosRihpTex[];
extern char g_MenuItemTargetSeqPosRihp1[];
extern char g_MenuItemTargetSeqPosRihp2[];
extern char g_MenuItemTargetSlashStr[];
extern u32 g_MenuItemTargetShadowColor0;
extern u32 g_MenuItemTargetShadowColor1;
extern u32 g_MenuItemTargetBackColor0;
extern u32 g_MenuItemTargetBackColor1;
extern u32 g_MenuItemTargetFrameColor0;
extern u32 g_MenuItemTargetFrameColor1;
void TkVU1SyncPath(void);
void TOMenuOpenPktBuffTmp(void);
void TOMenuDrawKickTmp(void);
int MenuMn2_Ease(int a, int b);
void TOSeqGetPoint(int a, const char *name, s16 *out0, s16 *out1);
void TODrawBoxXYWHC2(int x, int y, int w, int h, u32 c0, u32 c1);
void TOMkpShapeXY(int id, int x, int y);
void TOMkpValueFont3d80(int val, int x, int y, int a3);
int TkMenuGetFrameCount(void);
int MenuPlayer_DamageClass(int chr);

void MenuItem_TargetWindowDraw(Task *t)
{
    u8 unused[0x20]; /* DEBT(PADDING): the original frame has 32 unused bytes here */
    TkPt24DCD0 iconPt;
    TkPt24DCD0 pts[4];
    int count;
    int dx;
    int x0;
    int x1;
    int x2;
    int w0;
    int w1;
    int w2;
    register int y __asm__("$21"); /* DEBT(REG): without the pin all saved registers move by one */
    int top;
    int i;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    if (MENU_RAW(t)->words[0] == 0) {
        count = TkMenuGetPlayerListMax();
    } else {
        count = TkMenuGetSummonListMax();
    }
    dx = 0;
    if (t->openStep >= 0) {
        dx = MenuMn2_Ease(t->openRatio, t->openStep) / 16;
    }
    if (MENU_RAW(t)->words[2] == 1) {
        x0 = 5;
        w0 = 0xFE;
        x1 = 0;
        w1 = 0xFE;
        x2 = 0;
        w2 = 0xB7;
        dx = -dx;
        TOSeqGetPoint(1, g_MenuItemTargetSeqPosLinm, &pts[0].x, &pts[0].y);
        TOSeqGetPoint(1, g_MenuItemTargetSeqPosLihpTex, &pts[1].x, &pts[1].y);
        TOSeqGetPoint(1, g_MenuItemTargetSeqPosLihp1, &pts[2].x, &pts[2].y);
        TOSeqGetPoint(1, g_MenuItemTargetSeqPosLihp2, &pts[3].x, &pts[3].y);
        iconPt = *(TkPt24DCD0 *)g_TkMenuTargetIconPosA;
    } else {
        x0 = 0x11E;
        w0 = 0xE7;
        x1 = 0x119;
        w1 = 0xE7;
        x2 = 0x119;
        w2 = 0x91;
        TOSeqGetPoint(1, g_MenuItemTargetSeqPosRinm, &pts[0].x, &pts[0].y);
        TOSeqGetPoint(1, g_MenuItemTargetSeqPosRihpTex, &pts[1].x, &pts[1].y);
        TOSeqGetPoint(1, g_MenuItemTargetSeqPosRihp1, &pts[2].x, &pts[2].y);
        TOSeqGetPoint(1, g_MenuItemTargetSeqPosRihp2, &pts[3].x, &pts[3].y);
        iconPt = *(TkPt24DCD0 *)g_TkMenuTargetIconPosB;
    }
    if (count >= 9) {
        top = 0x32 - (count - 9) * 0x1F;
    } else {
        top = 0x32;
    }
    for (i = 0, y = top; i < count; i++, y += 0x1F) {
        int blink = 1;
        int chr;
        void *name;
        int shapeId;
        int cur;
        int max;
        int sel;
        int col;
        int yofs;

        if (MENU_RAW(t)->words[0] == 0) {
            chr = TkMenuGetPlayerFromIndex(i);
        } else {
            chr = TkMenuGetSummonFromIndex(i);
        }
        yofs = 0x55;
        name = TOGetSaveChrName(chr);
        if (MENU_RAW(t)->words[1] == 1) {
            shapeId = 0x22;
            cur = TkMenuGetMP(chr);
            max = TkMenuGetMaxMP(chr);
        } else {
            shapeId = 0x21;
            cur = TkMenuGetHP(chr);
            max = TkMenuGetMaxHP(chr);
            MenuPlayer_DamageClass(chr);
        }
        TODrawBoxXYWHC2(dx + x0, y + 0x5B, w0, 0x1D, g_MenuItemTargetShadowColor0, g_MenuItemTargetShadowColor1);
        TODrawBoxXYWHC2(dx + x1, y + yofs, w1, 0x1D, g_MenuItemTargetBackColor0, g_MenuItemTargetBackColor1);
        {
            int ty = iconPt.y + 0x55;
            TOMkpShapeXY(0x52, dx + x2 + iconPt.x, ty + y);
        }
        TODrawMenuPlateXYWC2_Rfix(0xE5, 0xE6, dx + x2, y + 0x55, w2, g_MenuItemTargetFrameColor0, g_MenuItemTargetFrameColor1);
        {
            int ty = pts[1].y + 0x55;
            TOMkpShapeXY(shapeId, dx + x2 + pts[1].x, ty + y);
        }
        {
            int ty = pts[2].y + 0x55;
            TOMkpValueFont3d80(cur, dx + x2 + pts[2].x, ty + y, 0x25);
        }
        {
            int ty = pts[3].y + 0x55;
            TOMkpValueFont3d80(max, dx + x2 + pts[3].x, ty + y, 0x25);
        }
        {
            int tx = dx + x2 + pts[3].x - 0x3C;
            int ty = pts[3].y + 0x55;
            TOMkpFont3d80StringColour(g_MenuItemTargetSlashStr, tx, ty + y, 0x25);
        }
        {
            if (g_TkMenuTargetIsSingle == 1) {
                if (i == t->selection) {
                    sel = 1;
                } else {
                    sel = 0;
                }
            } else {
                sel = 1;
                if (((TkMenuGetFrameCount() / 2) + i) & 1) {
                    blink = 0;
                }
            }
        }
        if ((g_TkMenuTargetMask >> i) & 1) {
            col = MenuPlayer_DamageClass(chr);
        } else {
            col = 1;
        }
        {
            int y2 = y + 0x55;
            TOMkpBaseMesFont(name, dx + x2 + pts[0].x, y2 + pts[0].y, col);
        }
        if (t->openRatio == 0x1000 && sel != 0 && blink != 0) {
            int y2 = y + 0x55;
            TOMakePktShapeCursor(0, dx + x2 + pts[0].x - 4, y2 + pts[0].y);
        }
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

int MenuItem_TargetWindowCanClose(Task *window)
{
    return 1;
}

int MenuItem_TargetWindowCheck(Task *window, int index, int action)
{
    return 1;
}

void MenuItem_OpenTargetWindow(s32 kind, s32 mode, s32 side)
{
    int width = 0x77;
    Task *t = TkMenuMainAllocWindow();
    int i;

    g_TkMenuItemTargetWindow = t;
    if (kind == 0) {
        int count = TkMenuGetPlayerListMax();

        for (i = 0; i < count; i++) {
            int nameWidth = TkMenuDraw1612Width(TOGetSaveChrName(TkMenuGetPlayerFromIndex(i)));

            width = width < nameWidth ? nameWidth : width;
        }
    } else {
        int count = TkMenuGetSummonListMax();

        for (i = 0; i < count; i++) {
            int nameWidth = TkMenuDraw1612Width(TOGetSaveChrName(TkMenuGetSummonFromIndex(i)));

            width = width < nameWidth ? nameWidth : width;
        }
    }
    MENU_RAW(t)->words[1] = mode;
    t->onRegister = MenuItem_TargetWindowRegisterNop;
    t->update = MenuItem_TargetWindowCtrl;
    MENU_RAW(t)->words[2] = side;
    MENU_RAW(t)->words[0] = kind;
    t->draw = MenuItem_TargetWindowDraw;
    t->canClose = MenuItem_TargetWindowCanClose;
    t->control.check = MenuItem_TargetWindowCheck;
    t->layer = 2;
    t->openStep = 0x155;
    t->selection = g_TkMenuItemTargetCursorMemo[kind];
    MENU_RAW(t)->words[4] = width;
    TkMenuMainRegistWindow(t);
}

void TkMenuItemCloseWindow2(void)
{
    if (g_TkMenuItemTargetWindow) {
        g_TkMenuItemTargetWindow->closeRequested = 1;
        g_TkMenuItemTargetWindow = 0;
    }
}

void MenuItem_RefreshHelp(Task *window)
{
    void *help = 0;
    MenuListRow *e;
    int step;
    int idx;

    step = window->selectionStep;
    if (step < 0) {
        step = 0;
    }
    if (step >= window->requiredSelections) {
        step = window->requiredSelections - 1;
    }
    idx = window->selection * 2 + MENU_GRID(window)->positions[step];
    if (MENU_GRID(window)->count != 0) {
        switch (window->listMode) {
        case 0:
            e = SYS_TBL;
            e += idx;
            if (e->b2 != 0) {
                help = TkMenuGetItemHelp(e->id);
            }
            break;
        case 1:
            if (idx < TkMenuImportantListMax()) {
                idx = SYS_TBL_IMPORTANT[idx];

                if (idx != 0 && TkMsImportantGet(idx) != 0) {
                    help = TkMenuGetImportantHelp(idx);
                } else {
                    help = 0;
                }
            }
            break;
        case 2:
            if (idx < MenuAbility_GetRows()) {
                e = SYS_TBL;
                e += idx;
                switch (e->b2) {
                case 1:
                    help = TkMenuGetCommandHelp(e->id);
                    break;
                case 2:
                    help = MsGetMenuChrInfo(e->id, 0);
                    break;
                }
            }
            break;
        }
    }
    if (window->selectionStep >= 0) {
        TkMenuSetHelpMessage(help);
    }
}


void MenuItem_ListWindowCtrl(Task *window)
{
    u16 pad;
    u16 rep;
    u16 trg;
    s32 *state;
    int st;

    pad = TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    if (window->selectionStep < 0) {
        return;
    }
    state = &window->state;
    st = *state;
loop:
    switch (st) {
    case 1:
        window->selectionStep = 0;
        /* fallthrough */
    case 0:
        MenuItem_RefreshHelp(window);
        *state = 2;
        break;
    case 3:
        *state = 4;
        break;
    case 2: {
        if (MENU_GRID(window)->count != 0 && (trg & 0x20)) {
            if (window->control.check != 0) {
                if (window->control.check(window, window->selection * 2 + MENU_GRID(window)->positions[0], window->selectionStep) == 0) {
                    SndSepPlaySimple(0x80000003);
                    break;
                }
            }
            EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
            *state = 17;
            break;
        }
        if (trg & 0x40) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000004);
            *state = 19;
            break;
        }
        if (MENU_GRID(window)->count == 0) {
            break;
        }
        if (trg & 0x8000) {
            if (MENU_GRID(window)->positions[window->selectionStep] != 0) {
                EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
                MENU_GRID(window)->positions[window->selectionStep] = !MENU_GRID(window)->positions[window->selectionStep];
                MenuItem_RefreshHelp(window);
            }
            break;
        } else if (trg & 0x2000) {
            if (MENU_GRID(window)->positions[window->selectionStep] == 0) {
                if (window->selection * 2 < MENU_GRID(window)->count - 1) {
                    EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
                    MENU_GRID(window)->positions[window->selectionStep] = !MENU_GRID(window)->positions[window->selectionStep];
                    MenuItem_RefreshHelp(window);
                } else if (window->selection != 0) {
                    SndSepPlaySimple(0x80000001);
                    window->selection--;
                    MENU_GRID(window)->positions[window->selectionStep] = !MENU_GRID(window)->positions[window->selectionStep];
                    MenuItem_RefreshHelp(window);
                }
            }
            break;
        } else if ((rep & 0x1000) && window->selection > 0) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
            window->selection--;
            MenuItem_RefreshHelp(window);
            if (window->selection < window->firstRow) {
                TkMenuSetPlayerSwitchEnabled(0);
                st = 9;
            } else {
                break;
            }
        } else if ((rep & 0x4000) && window->selection < (u16)window->itemCount - 1) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
            window->selection++;
            if (window->selection * 2 + MENU_GRID(window)->positions[window->selectionStep] >= MENU_GRID(window)->count) {
                MENU_GRID(window)->positions[window->selectionStep] = 0;
            }
            MenuItem_RefreshHelp(window);
            if (window->selection >= window->firstRow + window->extent) {
                TkMenuSetPlayerSwitchEnabled(0);
                st = 13;
            } else {
                break;
            }
        } else if ((rep & 1) && pad == 1 && window->selection > 0) {
            int ny = window->firstRow - window->extent;

            if (ny < 0) {
                ny = 0;
            }
            if (ny != window->firstRow) {
                window->targetRow = ny;
                TkMenuSetPlayerSwitchEnabled(0);
                st = 10;
            } else {
                break;
            }
        } else if ((rep & 2) && pad == 2 && window->selection < (u16)window->itemCount - 1) {
            int max_top = (u16)window->itemCount - window->extent;
            int ny = window->firstRow + window->extent;

            if (ny >= max_top) {
                ny = max_top;
                if (ny < 0) {
                    ny = 0;
                }
            }
            if (ny != window->firstRow) {
                window->targetRow = ny;
                TkMenuSetPlayerSwitchEnabled(0);
                st = 14;
            } else {
                break;
            }
        } else {
            break;
        }
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 9:
        trg = 0;
        EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
        window->transition = 0x1000;
        *state = 11;
        window->targetRow = window->firstRow = window->firstRow - 1;
        st = 11;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 10:
        trg = 0;
        EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
        window->transition = 0x1000;
        *state = 12;
        st = 12;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 11:
        window->transition -= 0x333;
        if (window->transition <= 0 || (trg & 0x1000)) {
            trg = 0;
            window->transition = 0;
            window->selection -= window->firstRow - window->targetRow;
            window->firstRow = window->targetRow;
            MenuItem_RefreshHelp(window);
            TkMenuSetPlayerSwitchEnabled(1);
            *state = 2;
            st = 2;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 12:
        window->transition -= 0x111;
        if (window->transition <= 0) {
            trg = 0;
            window->transition = 0;
            window->selection -= window->firstRow - window->targetRow;
            window->firstRow = window->targetRow;
            MenuItem_RefreshHelp(window);
            TkMenuSetPlayerSwitchEnabled(1);
            *state = 2;
            st = 2;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 13:
        trg = 0;
        EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
        window->transition = -0x1000;
        *state = 15;
        window->targetRow = window->firstRow = window->firstRow + 1;
        st = 15;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 14:
        trg = 0;
        EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
        window->transition = -0x1000;
        *state = 16;
        st = 16;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 15:
        window->transition += 0x333;
        if (window->transition >= 0 || (trg & 0x4000)) {
            window->transition = 0;
            window->selection += window->targetRow - window->firstRow;
            window->firstRow = window->targetRow;
            if (window->selection * 2 + MENU_GRID(window)->positions[window->selectionStep] >= MENU_GRID(window)->count) {
                MENU_GRID(window)->positions[window->selectionStep] = 0;
            }
            trg = 0;
            MenuItem_RefreshHelp(window);
            TkMenuSetPlayerSwitchEnabled(1);
            *state = 2;
            st = 2;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 16:
        window->transition += 0x111;
        if (window->transition >= 0) {
            window->transition = 0;
            window->selection += window->targetRow - window->firstRow;
            window->firstRow = window->targetRow;
            if (window->selection * 2 + MENU_GRID(window)->positions[window->selectionStep] >= MENU_GRID(window)->count) {
                MENU_GRID(window)->positions[window->selectionStep] = 0;
            }
            trg = 0;
            MenuItem_RefreshHelp(window);
            TkMenuSetPlayerSwitchEnabled(1);
            *state = 2;
            st = 2;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 17: {
        int n;

        ((struct { u8 pad[0x2C]; s16 arr[2]; } *)window)->arr[window->selectionStep] = window->selection;
        if (++window->selectionStep >= window->requiredSelections) {
            *state = 18;
            st = 18;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        MENU_GRID(window)->positions[window->selectionStep] = MENU_GRID(window)->positions[window->selectionStep - 1];
        n = window->requiredSelections - 1;
        MENU_GRID(window)->positions[window->selectionStep + n] = window->firstRow;
        *state = 2;
        break;
    }
    case 19:
        window->selectionStep--;
        if (window->selectionStep < 0) {
            *state = 20;
            st = 20;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        window->selection = ((struct { u8 pad[0x2C]; s16 arr[2]; } *)window)->arr[window->selectionStep];
        window->targetRow = window->firstRow = MENU_GRID(window)->positions[window->selectionStep + window->requiredSelections];
        *state = 2;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 18:
    case 20:
        break;
    }
}

void MenuItem_HoldImportantWindow(Task *obj)
{
    obj->state = 0;
    if (g_TkMenuItemImportantWindow != 0) {
        g_TkMenuItemImportantWindow->selectionStep = 0;
        g_TkMenuItemImportantWindow->state = 3;
    }
}

void MenuItem_HoldGearWindow(Task *obj)
{
    obj->state = 0;
    if (g_TkMenuItemGearWindow != 0) {
        g_TkMenuItemGearWindow->selectionStep = 0;
        g_TkMenuItemGearWindow->state = 3;
    }
}

void MenuItem_HoldListWindow(Task *obj)
{
    obj->state = 0;
    if (g_TkMenuItemListWindow != 0) {
        g_TkMenuItemListWindow->selectionStep = 0;
        g_TkMenuItemListWindow->state = 3;
    }
}

void MenuItem_HoldListWindow_thunk(Task *obj)
{
    MenuItem_HoldListWindow(obj);
}

int MenuAbility_EntryUsable(Task *window, int idx, int action)
{
    MenuListRow *e = SYS_TBL;

    e += idx;
    return e->b3;
}

void TkMenuItemClearWindow2(void)
{
    if (g_TkMenuItemTargetWindow != 0) {
        g_TkMenuItemTargetWindow->selectionStep = 0;
        g_TkMenuItemTargetWindow->state = 0;
    }
}

void TkMenuItemClearWindow(void)
{
    if (g_TkMenuItemListWindow != 0) {
        g_TkMenuItemListWindow->selectionStep = 0;
        g_TkMenuItemListWindow->state = 0;
    }
}

void func_0024ECE0(void) {
}


void MenuItem_DrawListRow(Task *t, int x, int y, int idx, int mode)
{
    u8 *pos;
    MenuListRow *e;
    PlayerCommandData *cmd;
    int dim;

    switch (mode) {
    case 0:
        y -= t->transition / 0x80;
        idx += t->firstRow * 2;
        break;
    case 1:
        idx += t->targetRow * 2;
        break;
    case 2:
        idx += t->firstRow * 2;
        break;
    }
    switch (t->listMode) {
    case 0:
        if (idx < 0 || idx >= TOAmapGetItemListMax()) {
            return;
        }
        e = SYS_TBL;
        e += idx;
        dim = e->b3 == 0;
        TkMn2DrawShapeByKind(x, y, 0xA);
        if (e->b2 != 0) {
            TkMn2DrawMenuItem(e->id, x, y, dim);
            TkMn2DrawValueMR(x + 0xD3, y + 6, e->b2, dim);
        }
        break;
    case 1:
        if (idx < 0 || idx >= TkMenuImportantListMax()) {
            return;
        }
        idx = SYS_TBL_IMPORTANT[idx];
        if (idx != 0 && TkMsImportantGet(idx) != 0) {
            TkMn2DrawShapeByKind(x, y, 1);
            TkMn2DrawMenuImportant(idx, x, y, 0);
        }
        break;
    case 2:
        e = SYS_TBL;
        e += idx;
        if (idx < 0 || idx >= MenuAbility_GetRows()) {
            return;
        }
        dim = e->b3 == 0;
        switch (e->b2) {
        case 1:
            cmd = MsGetRomPlyCommand(e->id, &pos);
            TkMn2DrawShapeByKind(x, y, 0x12);
            TkMenuDrawMenuCommand(e->id, x, y, dim);
            if (cmd->action.mpCost != 0) {
                TkMn2DrawValueMR(x + 0xD3, y + 6, cmd->action.mpCost, dim);
            }
            break;
        case 2:
            TkMn2DrawShapeByKind(x, y, 2);
            break;
        }
        break;
    }
    if (t->requiredSelections == 2 && t->selectionStep > 0 && t->results[0] * 2 + MENU_GRID(t)->positions[0] == idx) {
        if ((TkMenuGetFrameCount() / 2) & 1) {
            TkMn2DrawHandCursor(x + 2, y + 1, 0);
        }
    }
}

void MenuItem_DrawListCursor(Task *t, int x, int y)
{
    int draw;
    int idx = t->selectionStep;

    if (idx >= t->requiredSelections) {
        idx = t->requiredSelections - 1;
    }
    if (!(((t->selectionStep >= t->requiredSelections && t->requiredSelections != 2) || t->selectionStep < 0) && g_TkMenuItemCursorMode == 0)) {
        if (MENU_GRID(t)->positions[idx] != 0) {
            x += 0xFF;
        }
        y += (t->selection - t->firstRow) << 5;
        draw = 1;
        if (g_TkMenuItemCursorMode == 2) {
            if ((TkMenuGetFrameCount() / 2) & 1) {
                if (t->selectionStep > 0) {
                    draw = 0;
                }
            }
        }
        if (draw) {
            TkMn2DrawHandCursor(x + 0xC, y + 1, 0);
        }
    }
}

void MenuItem_ListWindowDraw(Task *t) {
    int y;
    int baseY;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    if (g_TkMenuListIsItemFlag == 1) {
        TODrawScrollBar(g_TkMenuItemListRect[0], g_TkMenuItemListRect[1], g_TkMenuItemListRect[2], g_TkMenuItemListRect[3], t->firstRow, t->extent, (u16)t->itemCount);
    } else {
        TODrawScrollBar(g_TkMenuAbilityListRect[0], g_TkMenuAbilityListRect[1], g_TkMenuAbilityListRect[2], g_TkMenuAbilityListRect[3], t->firstRow, t->extent, (u16)t->itemCount);
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    if (t->listMode == 2) {
        baseY = 0x77;
        TkMn2DrawScissorRect(0, 0x72, 0x1FF, 0x120);
    } else {
        baseY = 0x62;
        TkMn2DrawScissorRect(0, 0x5D, 0x1FF, 0x19C);
    }
    {
        int height = (t->extent) * 0x20;
        y = baseY - 0x20;
        if (t->firstRow == t->targetRow) {
            int i;
            for (i = -1; i < t->extent + 1; i++, y += 0x20) {
                MenuItem_DrawListRow(t, 0x1E, y, i * 2, 0);
                MenuItem_DrawListRow(t, 0x117, y, i * 2 + 1, 0);
                TkMn2DrawKickSyncPacket2();
            }
        } else {
            int i;
            TkMn2DrawScissorWipeY(baseY - 8, height + 8, 1, t->transition);
            y = baseY;
            for (i = 0; i < t->extent; i++, y += 0x20) {
                MenuItem_DrawListRow(t, 0x1E, y, i * 2, 2);
                MenuItem_DrawListRow(t, 0x117, y, i * 2 + 1, 2);
                TkMn2DrawKickSyncPacket2();
            }
            y = baseY - (t->transition * 0x13F) / 4096;
            TkMn2DrawScissorWipeY(baseY - 8, height + 8, 2, t->transition);
            for (i = 0; i < t->extent; i++, y += 0x20) {
                MenuItem_DrawListRow(t, 0x1E, y, i * 2, 1);
                MenuItem_DrawListRow(t, 0x117, y, i * 2 + 1, 1);
                TkMn2DrawKickSyncPacket2();
            }
        }
    }
    TkMn2DrawScissorClear();
    if (MENU_GRID(t)->count != 0) {
        MenuItem_DrawListCursor(t, 0x1E, baseY);
    }
    TkMn2DrawKickSyncPacket();
}

int MenuItem_ListWindowCanClose(Task *window)
{
    return 1;
}

int MenuItem_EntryUsable(Task *window, int idx, int action)
{
    MenuListRow *e = SYS_TBL;

    e += idx;
    return e->b3;
}

extern u16 g_TkMenuItemSortOrder[];
u8 *MsSaveItemNumBuffer(int *n);

void MenuItem_SortInventory(void)
{
    u16 counts[256];
    int size;
    u16 *types;
    u8 *numbers;
    int i = 0;
    MenuListRow *item = SYS_TBL;
    u16 *order;
    int type;
    types = (u16 *)MsSaveItemTypeBuffer(&size);
    numbers = MsSaveItemNumBuffer(&size);
    for (; i < 256; i++) {
        types[i] = 0xFF;
        numbers[i] = 0;
        counts[i] = 0;
    }
    for (i = 0; i < TOAmapGetItemListMax(); i++, item++) {
        int quantity;
        int index = item->id;
        quantity = item->b2;
        index &= 0xFFF;
        if (quantity != 0) counts[index] = item->b2;
    }
    order = g_TkMenuItemSortOrder;
    while ((type = *order++) != 0xFFFF) {
        if (counts[type & 0xFFF] != 0) {
            *types++ = type;
            *numbers++ = counts[type & 0xFFF];
        }
    }
    TkMenuItemRefresh(4);
}

extern Task *g_TkMenuItemNameEntryWindow;
void TkMenuRestartSubCmdWindow1(void);
void TkMenuCloseSubCmdWindow1(void);

/* Uses the selected item on the selected target. Returns the next state of TkMenuCtrlItem. */
static inline int MenuItem_UseSelected(s32 *state)
{
    int target;

    if (MENU_RAW(g_TkMenuItemTargetWindow)->words[0] == 0) {
        target = TkMenuGetPlayerFromIndex(g_TkMenuItemTargetWindow->selection);
    } else {
        target = TkMenuGetSummonFromIndex(g_TkMenuItemTargetWindow->selection);
    }
    switch (g_TkMenuTargetMode) {
    case 0:
        SndSepPlaySimple(0x80000062);
        MenuItem_ApplyHeal(target);
        break;
    case 1:
        SndSepPlaySimple(0x80000062);
        MenuItem_UseOnTargets(target);
        break;
    case 2:
        SndSepPlaySimple(0x80000062);
        MenuItem_ApplyHeal(target);
        MenuItem_UseOnTargets(target);
        break;
    case 3:
        EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
        *state = 17;
        return 17;
    }
    return 15;
}

void TkMenuCtrlItem(Task *task)
{
    s32 *state = &task->control.step;
    int st;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    st = *state;
loop:
    switch (st) {
    case 0:
        *state = 1;
        break;
    case 1:
        *state = 2;
        break;
    case 2:
        g_TkMenuItemCursorMode = 0;
        TkMenuItemClearWindow();
        g_TkMenuItemListWindow->requiredSelections = 1;
        g_TkMenuItemListWindow->control.check = MenuItem_EntryUsable;
        TkMenuItemRefresh(0);
        func_0024ECE0();
        *state = 3;
        break;
    case 3:
        *state = 4;
        break;
    case 5:
        g_TkMenuItemCursorMode = 0;
        TkMenuItemClearWindow();
        /* fallthrough */
    case 4:
        *state = 6;
        break;
    case 6:
        g_TkMenuItemCursorMode = 0;
        if (g_TkMenuItemListWindow->selectionStep < 0) {
            *state = 19;
        }
        if (g_TkMenuItemListWindow->selectionStep > 0) {
            *state = 11;
            st = 11;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 7:
        TkMenuItemRefresh(0);
        TkMenuMainActiveMenu(23, 0);
        *state = 8;
        /* fallthrough */
    case 8:
        if ((TkMenuMainGetMenuActiveMask() & 0x800000) == 0) {
            *state = 9;
        }
        break;
    case 9:
        *state = 10;
        /* fallthrough */
    case 10:
        *state = 5;
        break;
    case 11: {
        u8 *buf;
        MenuListRow *e = SYS_TBL;

        e += g_TkMenuItemListWindow->selection * 2 + MENU_GRID(g_TkMenuItemListWindow)->positions[0];
        if (MsGetRomItem(e->id, &buf)->action.menuTargetFlags & 8) {
            g_TkMenuItemCursorMode = 1;
            st = 7;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        } else {
            int side = 2;
            int kind = MenuItem_ItemTargetMask(e->id);

            if (MENU_GRID(g_TkMenuItemListWindow)->positions[0] != 0) {
                side = 1;
            }
            g_TkMenuItemCursorMode = 2;
            TkMenuMainFreeWindowGroup(0);
            MenuItem_OpenTargetWindow(kind, g_TkMenuTargetMode, side);
            *state = 13;
        }
        break;
    }
    case 12: {
        u8 *buf;
        MenuListRow *e = SYS_TBL;

        e += g_TkMenuItemListWindow->selection * 2 + MENU_GRID(g_TkMenuItemListWindow)->positions[0];
        if (MsGetRomItem(e->id, &buf)->action.menuTargetFlags & 8) {
            g_TkMenuItemCursorMode = 1;
            st = 7;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        MenuItem_ItemTargetMask(e->id);
        *state = 13;
        break;
    }
    case 13:
        if (g_TkMenuItemTargetWindow->selectionStep < 0) {
            g_TkMenuItemCursorMode = 0;
            TkMenuItemCloseWindow2();
            *state = 5;
            break;
        }
        if (g_TkMenuItemTargetWindow->selectionStep > 0) {
            *state = 14;
        }
        break;
    case 14:
        st = MenuItem_UseSelected(state);
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 15: {
        MenuListRow *e;

        MsSaveItemUse(g_TkMenuUseItemId, -1);
        TkMenuItemRefresh(0);
        e = SYS_TBL;
        e += g_TkMenuItemListWindow->selection * 2 + MENU_GRID(g_TkMenuItemListWindow)->positions[0];
        if (e->b2 != 0) {
            TkMenuItemClearWindow2();
            *state = 12;
            break;
        }
        TkMenuItemCloseWindow2();
        *state = 5;
        break;
    }
    case 16:
        *state = 5;
        break;
    case 19:
        *state = 20;
        break;
    case 20:
        TkMenuItemRefresh(4);
        *state = 52;
        st = 52;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 17: {
        Task **p = &g_TkMenuItemNameEntryWindow;

        *p = TkMenuOpenNameEntryWindow(0, TkMenuGetSummonFromIndex(g_TkMenuItemTargetWindow->selection));
        *state = 18;
        break;
    }
    case 18:
        if ((u16)g_TkMenuItemNameEntryWindow->itemCount != 0) {
            g_TkMenuItemNameEntryWindow->closeRequested = 1;
            *state = 15;
        }
        break;
    case 21: {
        u8 *labels[4];
        u8 *help[4];

        labels[1] = TkMenuItemMes(3);
        labels[0] = TkMenuItemMes(4);
        help[1] = TkMenuItemHelp(3);
        help[0] = TkMenuItemHelp(4);
        TkMenuOpenSubCmdWindowBeside(0, labels, help, 2, 2);
        MenuSubCmd_SetValue(-0x199);
        MenuSubCmd_SetValue2(0x199);
        *state = 22;
        break;
    }
    case 22:
        *state = 23;
        break;
    case 24:
        TkMenuRestartSubCmdWindow1();
        /* fallthrough */
    case 23:
        TkMenuItemRefresh(4);
        *state = 25;
        break;
    case 25:
        if (g_TkMenuSubCmdWindow1->selectionStep < 0) {
            *state = 50;
            break;
        }
        if (g_TkMenuSubCmdWindow1->selectionStep > 0) {
            switch (g_TkMenuSubCmdWindow1->selection) {
            case 1:
                st = 28;
                break;
            case 0:
                st = 26;
                break;
            default:
                return;
            }
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 26:
        TkMenuItemClearWindow();
        g_TkMenuItemListWindow->requiredSelections = 2;
        g_TkMenuItemListWindow->control.step = 0;
        TkMenuItemRefresh(4);
        *state = 27;
        /* fallthrough */
    case 27:
        if (g_TkMenuItemListWindow->selectionStep < 0) {
            *state = 24;
            break;
        }
        if (g_TkMenuItemListWindow->selectionStep >= g_TkMenuItemListWindow->requiredSelections) {
            int size;
            u16 *types = (u16 *)MsSaveItemTypeBuffer(&size);
            u8 *nums = MsSaveItemNumBuffer(&size);
            int index0 = g_TkMenuItemListWindow->results[0] * 2 + MENU_GRID(g_TkMenuItemListWindow)->positions[0];
            int index1 = g_TkMenuItemListWindow->results[1] * 2 + MENU_GRID(g_TkMenuItemListWindow)->positions[1];
            u16 type0 = types[index0];
            u16 type1 = types[index1];
            u8 count0 = nums[index0];
            u8 count1 = nums[index1];

            types[index0] = type1;
            nums[index0] = count1;
            types[index1] = type0;
            nums[index1] = count0;
            TkMenuItemRefresh(4);
            MENU_GRID(g_TkMenuItemListWindow)->positions[0] = MENU_GRID(g_TkMenuItemListWindow)->positions[1];
            st = 26;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 28:
        MenuItem_SortInventory();
        *state = 29;
        /* fallthrough */
    case 29:
        *state = 24;
        st = 24;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 52:
        TkMenuRestartSubCmdWindow2();
        MenuSubCmd_SetValue(0x199);
        *state = 53;
        break;
    case 53:
        switch (g_TkMenuSubCmdWindow0->selection) {
        case 0:
        case 1:
            if (g_TkMenuItemListWindow == 0) {
                TkMenuItemRefresh(4);
                g_TkMenuItemListWindow = MenuItem_OpenListWindow(0);
                g_TkMenuItemListWindow->selectionStep = -1;
            }
            TkMenuItemCloseWindow3();
            TkMenuItemCloseWindow4();
            break;
        case 2:
            if (g_TkMenuItemGearWindow == 0) {
                MenuItem_OpenGearWindow();
            }
            TkMenuItemCloseWindow();
            TkMenuItemCloseWindow3();
            break;
        case 3:
            if (g_TkMenuItemImportantWindow == 0) {
                g_TkMenuItemImportantWindow = MenuItem_OpenListWindow(1);
                g_TkMenuItemImportantWindow->selectionStep = -1;
            }
            TkMenuItemCloseWindow4();
            TkMenuItemCloseWindow();
            break;
        }
        if (g_TkMenuSubCmdWindow0->selectionStep < 0) {
            *state = 54;
        }
        if (g_TkMenuSubCmdWindow0->selectionStep > 0) {
            switch (g_TkMenuSubCmdWindow0->selection) {
            case 0:
                *state = 2;
                break;
            case 1:
                *state = 21;
                break;
            case 2:
                *state = 30;
                break;
            case 3:
                *state = 44;
                break;
            }
        }
        break;
    case 30: {
        u8 *labels[4];
        u8 *help[4];

        labels[1] = TkMenuItemMes(12);
        labels[0] = TkMenuItemMes(13);
        help[1] = TkMenuItemHelp(12);
        help[0] = TkMenuItemHelp(13);
        TkMenuOpenSubCmdWindowBeside(0, labels, help, 2, 2);
        MenuSubCmd_SetValue(-0x199);
        MenuSubCmd_SetValue2(0x199);
        *state = 31;
        break;
    }
    case 31:
        *state = 32;
        break;
    case 33:
        TkMenuRestartSubCmdWindow1();
        /* fallthrough */
    case 32:
        V5_INT0(TkMn2RefreshWeaponShopSell2)();
        *state = 34;
        break;
    case 34:
        if (g_TkMenuSubCmdWindow1->selectionStep < 0) {
            *state = 35;
            break;
        }
        if (g_TkMenuSubCmdWindow1->selectionStep > 0) {
            switch (g_TkMenuSubCmdWindow1->selection) {
            case 0:
                st = 38;
                break;
            case 1:
                st = 37;
                break;
            default:
                return;
            }
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 35:
        MenuSubCmd_SetValue2(-0x199);
        MenuSubCmd_SetValue(0x199);
        TkMenuCloseSubCmdWindow1();
        V5_INT0(TkMn2RefreshWeaponShopSell2)();
        *state = 36;
        /* fallthrough */
    case 36:
        *state = 52;
        break;
    case 37:
        MenuItem_PackGear();
        MenuItem_CountGearByOwner();
        if (MenuItem_SortGearByOwner() != 0) {
            MenuItem_SortGearByKind();
            MenuItem_SortAllGear();
        }
        st = 33;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 38:
        g_TkMenuItemGearMode = 1;
        g_TkMenuItemGearWindow->selectionStep = 0;
        g_TkMenuItemGearWindow->state = 0;
        g_TkMenuItemGearWindow->playSound = 0;
        *state = 39;
        /* fallthrough */
    case 39:
        if (g_TkMenuItemGearWindow->selectionStep < 0) {
            *state = 40;
        }
        if (g_TkMenuItemGearWindow->selectionStep >= 2) {
            st = 42;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 40:
        g_TkMenuItemGearWindow->selectionStep = -1;
        g_TkMenuItemGearWindow->state = 0;
        *state = 41;
        /* fallthrough */
    case 41:
        *state = 33;
        g_TkMenuItemGearMode = 0;
        break;
    case 42: {
        MenuListRow *tbl = SYS_TBL;
        u16 secondId = tbl[g_TkMenuItemGearWindow->selection].id;
        u16 firstId = tbl[g_TkMenuItemGearWindow->results[0]].id;

        if (secondId == firstId) {
            SndSepPlaySimple(0x80000003);
        } else {
            SndSepPlaySimple(0x80000001);
            SwapSaveGear(secondId, firstId);
        }
        V5_INT0(TkMn2RefreshWeaponShopSell2)();
        *state = 43;
        /* fallthrough */
    }
    case 43:
        st = 38;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 44:
        g_TkMenuItemImportantWindow->selectionStep = 0;
        *state = 45;
        break;
    case 45:
        *state = 46;
        break;
    case 46:
        *state = 47;
        break;
    case 47:
        if (g_TkMenuItemImportantWindow->selectionStep != 0) {
            *state = 48;
        }
        break;
    case 48:
        g_TkMenuItemImportantWindow->state = 0;
        g_TkMenuItemImportantWindow->selectionStep = -1;
        *state = 49;
        break;
    case 50:
        MenuSubCmd_SetValue2(-0x199);
        MenuSubCmd_SetValue(0x199);
        TkMenuCloseSubCmdWindow1();
        TkMenuItemRefresh(4);
        *state = 51;
        /* fallthrough */
    case 49:
    case 51:
        *state = 52;
        break;
    case 54:
        *state = 55;
        /* fallthrough */
    case 55:
        *state = 56;
        /* fallthrough */
    case 56:
        TkMenuMainSleepMenu(3);
        TkMenuMainActiveMenu(1, 0);
        break;
    }
}

void MenuItem_StepStatusPlateTick(void)
{
    g_MenuAbilityStatusPlateTick++;
}

void MenuItem_InitScreenLayout(void) {
    TkMenuSetScreenX2Flag(1);
    MenuItem_LoadTargetIconPos();
    TOSeqGetRect(1, g_MenuItemSeqRectIScroll, &g_TkMenuItemListRect[0], &g_TkMenuItemListRect[1], &g_TkMenuItemListRect[2], &g_TkMenuItemListRect[3]);
}

Task *MenuItem_OpenListWindow(s32 listMode)
{
    Task *t = TkMenuMainAllocWindow();

    t->update = MenuItem_ListWindowCtrl;
    t->draw = MenuItem_ListWindowDraw;
    t->canClose = MenuItem_ListWindowCanClose;
    t->layer = 1;
    t->owner = 0;
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->requiredSelections = 1;
    t->listMode = listMode;
    MENU_GRID(t)->positions[0] = 0;
    MENU_GRID(t)->positions[1] = 0;
    switch (listMode) {
    case 0:
        g_TkMenuItemTargetCursorMemo[0] = 0;
        g_TkMenuItemTargetCursorMemo[1] = 0;
        t->itemCount = (TOAmapGetItemListMax() + 1) / 2;
        MENU_GRID(t)->count = TOAmapGetItemListMax();
        t->group = 3;
        t->extent = 0xA;
        t->x = 0x1D;
        t->y = 0x32;
        break;
    case 1:
        t->requiredSelections = 1;
        t->itemCount = (TkMenuGetImportantCounter() + 1) / 2;
        MENU_GRID(t)->count = TkMenuGetImportantCounter();
        t->extent = 0xA;
        t->x = 0x1D;
        t->y = 0x32;
        t->group = 0;
        break;
    case 2:
        t->control.check = MenuAbility_EntryUsable;
        t->group = 3;
        t->extent = 9;
        t->x = 0x1D;
        t->y = 0x50;
        t->requiredSelections = 1;
        g_TkMenuItemTargetCursorMemo[0] = 0;
        g_TkMenuItemTargetCursorMemo[1] = 0;
        break;
    }
    TkMenuMainRegistWindow(t);
    TkMn2SeqStartScene(g_MenuItemSeqScene31);
    TkMn2SeqStopScene(g_MenuItemSeqScene32);
    return t;
}

int MenuItem_IsUsable(Task *window, int index, int action)
{
    int usable = 1;

    if (index == 3 && TkMenuGetImportantCounter() == 0) {
        usable = 0;
    }
    return usable;
}

void MenuItem_Open(Task *t)
{
    u8 *labels[4];
    u8 *help[4];

    t->control.step = 0;
    g_TkMenuItemCursorMode = 0;
    g_TkMenuItemGearMode = 0;
    TkMenuItemRefresh(0);
    TkCalcImportantListMax();
    TkMenuItemImportantRefresh();
    g_TkMenuItemListWindow = MenuItem_OpenListWindow(0);
    g_TkMenuItemImportantWindow = 0;
    g_TkMenuItemGearWindow = 0;
    TkMn2SeqStopScene(g_MenuItemSeqScene31);
    labels[0] = TkMenuItemMes(0);
    labels[1] = TkMenuItemMes(1);
    labels[2] = TkMenuItemMes(9);
    labels[3] = TkMenuItemMes(2);
    help[0] = TkMenuItemHelp(0);
    help[1] = TkMenuItemHelp(1);
    help[2] = TkMenuItemHelp(9);
    help[3] = TkMenuItemHelp(2);
    TkMenuOpenSubCmdWindowStdWidth(MenuItem_IsUsable, labels, help, 4, 2);
    MenuSubCmd_CenterOpen();
    TkMenuSetSubCmdWindowCursor(0);
    func_0024ECE0();
    g_TkMenuListIsItemFlag = 1;
    TOSeqInitScene(1);
    TOSeqStartScene(1, g_MenuItemSeqScene0);
    TOSeqStartScene(1, g_MenuItemSeqScene9);
}

void MenuItem_CloseAllWindows(void) {
    TkMenuItemCloseWindow();
    TkMenuItemCloseWindow3();
    TkMenuItemCloseWindow4();
    TOSeqStopScene(1, g_MenuItemSeqScene9);
    TOSeqStopScene(1, g_MenuItemSeqScene19);
    TkMenuItemCloseWindow2();
    TkMenuItemCloseWindow3();
    TkMenuItemCloseWindow2();
    TkMenuItemCloseWindow4();
    TkMenuCloseSubCmdWindow();
}

void MenuItem_ClearScreenX2Flag(void)
{
    TkMenuSetScreenX2Flag(0);
}

extern s16 g_TkMenuAbilityCursorRow[];
extern s16 g_TkMenuAbilityCursorColumn[];
extern s16 g_TkMenuAbilityTopRow[];

/* Uses the selected ability on the selected target and pays its MP. Returns the next state of TkMenuCtrlAbility. */
static inline int MenuAbility_UseSelected(void)
{
    u8 *buf;
    int p = TkMenuGetCurrentPlayer();
    int mp = TkMenuGetMP(p);
    int cost = MsGetRomPlyCommand(g_TkMenuUseItemId, &buf)->action.mpCost;
    int target;

    mp -= cost;
    TkMenuSetMP(p, mp);
    if (MENU_RAW(g_TkMenuItemTargetWindow)->words[0] == 0) {
        target = TkMenuGetPlayerFromIndex(g_TkMenuItemTargetWindow->selection);
    } else {
        target = TkMenuGetSummonFromIndex(g_TkMenuItemTargetWindow->selection);
    }
    switch (g_TkMenuTargetMode) {
    case 0:
        SndSepPlaySimple(0x80000062);
        MenuAbility_ApplyHeal(target, p);
        break;
    case 1:
        break;
    case 2:
        SndSepPlaySimple(0x80000062);
        MenuAbility_ApplyHeal(target, p);
        break;
    }
    MenuAbility_RefreshList(p);
    if (mp < cost) {
        return 14;
    }
    MenuAbility_CommandTargetMask(g_TkMenuUseItemId);
    return 10;
}

void TkMenuCtrlAbility(Task *task)
{
    s32 *state = &task->control.step;
    u16 pad;
    u16 rep;
    int st;

    pad = TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    TkMenuFaceSlideUpdateNop(0, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    st = *state;
loop:
    switch (st) {
    case 0:
        *state = 1;
        break;
    case 1:
        *state = 2;
        break;
    case 3:
        TkMenuItemClearWindow();
        /* fallthrough */
    case 2:
        *state = 4;
        break;
    case 4:
        if (g_TkMenuItemListWindow->selectionStep > 0) {
            *state = 7;
            break;
        }
        if (g_TkMenuItemListWindow->selectionStep < 0) {
            TkMenuItemCloseWindow();
            *state = 5;
            break;
        }
        if (TkMenuGetPlayerListMax() < 2) {
            break;
        }
        if (TkMenuGetPlayerSwitchEnabled() == 0) {
            break;
        }
        if ((rep & 4) && pad == 4) {
            int p;

            SndSepPlaySimple(0x80000004);
            p = TkMenuGetCurrentPlayer();
            g_TkMenuAbilityCursorRow[p] = g_TkMenuItemListWindow->selection;
            g_TkMenuAbilityCursorColumn[p] = MENU_GRID(g_TkMenuItemListWindow)->positions[0];
            g_TkMenuAbilityTopRow[p] = g_TkMenuItemListWindow->firstRow;
            TkMenuSetPrevPlayer();
            MenuAbility_RefreshList(TkMenuGetCurrentPlayer());
            g_TkMenuItemListWindow->itemCount = (MenuAbility_GetRows() + 1) / 2;
            MENU_GRID(g_TkMenuItemListWindow)->count = MenuAbility_GetRows();
            p = TkMenuGetCurrentPlayer();
            if (g_TkMenuAbilityCursorRow[p] >= 0) {
                g_TkMenuItemListWindow->selection = g_TkMenuAbilityCursorRow[p];
                MENU_GRID(g_TkMenuItemListWindow)->positions[0] = g_TkMenuAbilityCursorColumn[p];
                g_TkMenuItemListWindow->targetRow = g_TkMenuItemListWindow->firstRow = g_TkMenuAbilityTopRow[p];
            } else {
                func_0024ECE0();
            }
            MenuItem_RefreshHelp(g_TkMenuItemListWindow);
        } else if ((rep & 8) && pad == 8) {
            int p;

            SndSepPlaySimple(0x80000004);
            p = TkMenuGetCurrentPlayer();
            g_TkMenuAbilityCursorRow[p] = g_TkMenuItemListWindow->selection;
            g_TkMenuAbilityCursorColumn[p] = MENU_GRID(g_TkMenuItemListWindow)->positions[0];
            g_TkMenuAbilityTopRow[p] = g_TkMenuItemListWindow->firstRow;
            TkMenuSetNextPlayer();
            MenuAbility_RefreshList(TkMenuGetCurrentPlayer());
            g_TkMenuItemListWindow->itemCount = (MenuAbility_GetRows() + 1) / 2;
            MENU_GRID(g_TkMenuItemListWindow)->count = MenuAbility_GetRows();
            p = TkMenuGetCurrentPlayer();
            if (g_TkMenuAbilityCursorRow[p] >= 0) {
                g_TkMenuItemListWindow->selection = g_TkMenuAbilityCursorRow[p];
                MENU_GRID(g_TkMenuItemListWindow)->positions[0] = g_TkMenuAbilityCursorColumn[p];
                g_TkMenuItemListWindow->targetRow = g_TkMenuItemListWindow->firstRow = g_TkMenuAbilityTopRow[p];
            } else {
                func_0024ECE0();
            }
            MenuItem_RefreshHelp(g_TkMenuItemListWindow);
        }
        break;
    case 5:
        *state = 6;
        /* fallthrough */
    case 6:
        *state = 16;
        st = 16;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 7: {
        MenuListRow *tbl = SYS_TBL;
        int side = 2;
        int idx = g_TkMenuItemListWindow->selection * 2 + MENU_GRID(g_TkMenuItemListWindow)->positions[0];
        int kind;

        tbl += idx;
        kind = MenuAbility_CommandTargetMask(tbl->id);

        if (MENU_GRID(g_TkMenuItemListWindow)->positions[0] != 0) {
            side = 1;
        }
        TkMenuMainFreeWindowGroup(0);
        MenuItem_OpenTargetWindow(kind, g_TkMenuTargetMode, side);
        *state = 8;
        break;
    }
    case 10:
        TkMenuItemClearWindow2();
        /* fallthrough */
    case 8:
    case 9:
        *state = 11;
        break;
    case 11:
        if (g_TkMenuItemTargetWindow->selectionStep > 0) {
            *state = 12;
        }
        if (g_TkMenuItemTargetWindow->selectionStep < 0) {
            *state = 14;
        }
        break;
    case 12:
        *state = 13;
        /* fallthrough */
    case 13:
        st = MenuAbility_UseSelected();
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 14:
        TkMenuItemCloseWindow2();
        *state = 15;
        break;
    case 15:
        *state = 3;
        break;
    case 16:
        *state = 17;
        /* fallthrough */
    case 17:
        *state = 18;
        /* fallthrough */
    case 18:
        TkMenuMainSleepMenu(2);
        TkMenuMainActiveMenu(1, 0);
        TOSeqStopScene(1, g_MenuAbilitySeqScene10);
        break;
    }
}

void MenuAbility_DrawStatusPlate(void)
{
    int player;

    g_MenuAbilityStatusPlateTick++;
    player = TkMenuGetCurrentPlayer();
    if ((TkMenuGetPartyBits() >> player) & 1) {
        TkVU1SyncPath();
        TOMenuOpenPktBuffTmp();
        TODrawBoxXYWHC2(g_TkMn2MainPlatePos.x, g_TkMn2MainPlatePos.y + 0x31, 0x200, g_TkMn2MainPlateHeight, g_TkMn2MainPlateColor0, g_TkMn2MainPlateColor1);
        TOMenuDrawKickTmp();
        TkVU1SyncPath();
    }
    TOMenuDrawStatusPlayerPlate(player, 0, 0x31);
}

void MenuAbility_GetLayoutRect(void) {
    TkMn2GetWShopPos();
    TkMn2GetIShopPos();
    TOSeqGetRect(1, g_MenuAbilitySeqRectAbScroll, &g_TkMenuAbilityListRect[0], &g_TkMenuAbilityListRect[1], &g_TkMenuAbilityListRect[2], &g_TkMenuAbilityListRect[3]);
}


void MenuAbility_OpenWindow(Task *t)
{
    s16 rowCounts[8];
    s16 counts[8];
    int i;

    g_TkMenuItemCursorMode = 2;
    t->control.step = 0;
    g_TkMenuItemListWindow = MenuItem_OpenListWindow(2);
    TkMenuItemClearWindow();
    func_0024ECE0();
    for (i = 0; i < 8; i++) {
        int rows;

        MenuAbility_RefreshList(i);
        rows = (g_TkMenuAbilityListMax + 1) / 2;
        if (g_TkMenuListFirstUsable < 0) {
            g_TkMenuListFirstUsable = 0;
        }
        g_TkMenuAbilityCursorRow[i] = g_TkMenuListFirstUsable / 2;
        g_TkMenuAbilityCursorColumn[i] = g_TkMenuListFirstUsable & 1;
        g_TkMenuAbilityTopRow[i] = g_TkMenuAbilityCursorRow[i] - (g_TkMenuItemListWindow->extent >> 1) + 1;
        rowCounts[i] = rows;
        counts[i] = g_TkMenuAbilityListMax;
        if (g_TkMenuAbilityTopRow[i] >= rows - g_TkMenuItemListWindow->extent) {
            g_TkMenuAbilityTopRow[i] = rows - g_TkMenuItemListWindow->extent;
        }
        if (g_TkMenuAbilityTopRow[i] < 0) {
            g_TkMenuAbilityTopRow[i] = 0;
        }
    }
    g_TkMenuItemListWindow->selection = g_TkMenuAbilityCursorRow[TkMenuGetCurrentPlayer()];
    MENU_GRID(g_TkMenuItemListWindow)->positions[0] = g_TkMenuAbilityCursorColumn[TkMenuGetCurrentPlayer()];
    g_TkMenuItemListWindow->targetRow = g_TkMenuItemListWindow->firstRow = g_TkMenuAbilityTopRow[TkMenuGetCurrentPlayer()];
    g_TkMenuItemListWindow->itemCount = rowCounts[TkMenuGetCurrentPlayer()];
    MENU_GRID(g_TkMenuItemListWindow)->count = counts[TkMenuGetCurrentPlayer()];
    MenuAbility_RefreshList(TkMenuGetCurrentPlayer());
    g_TkMenuListIsItemFlag = 0;
    TOSeqInitScene(1);
    TOSeqStartScene(1, g_MenuItemSeqScene0);
    TOSeqStartScene(1, g_MenuAbilitySeqScene10);
}

void TkMenuCloseItemWindows(void) {
    TkMenuItemCloseWindow();
    TkMenuItemCloseWindow3();
    TkMenuItemCloseWindow2();
    TkMenuCloseSubCmdWindow();
    TOSeqStopScene(1, g_MenuAbilitySeqScene10);
}

void MenuAbility_RemoveNop(void) {
}
