/* tu_273 0x24b828-0x250d00: low; ~Tk (config/tu_map.tsv) */
/* Item screen and Ability screen of the main menu, which share one two-column list window and one target window. The
 * Item screen uses items on characters or aeons, sorts or swaps items and equipment and shows the key items; an item
 * can also open the name entry window for an aeon. The Ability screen casts healing commands outside battle: it takes
 * the MP and adds HP to the targets. */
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
#include "ffx/op_pad.h"
#include "ffx/menu_screens.h"
#include "ffx/menu_sound.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_queue.h"
#include "ffx/battle_ids.h"
extern u16 g_TkMenuUseItemId;
void Menu_DrawWeaponAbilities(int x, int y, SaveEquipment *weapon);

/* g_TkMenuItemCursorMode: when the hand stands in the list of items or abilities */
enum {
    TK_CURSOR_CHOOSING = 0, /* only while an entry is chosen */
    TK_CURSOR_ALWAYS = 1,
    TK_CURSOR_BLINK = 2     /* always, and it blinks after the choice */
};

void MenuItem_LoadTargetIconPos(void)
{
    TkMn2SeqGetPos(g_TkMenuTargetSeqPosLinmLine, g_TkMenuTargetIconPosA);
    TkMn2SeqGetPos(g_TkMenuTargetSeqPosRinmLine, g_TkMenuTargetIconPosB);
}

enum {
    GEAR_VISIBLE_ROWS = 9,
    GEAR_PAGE_HEIGHT = GEAR_VISIBLE_ROWS * TK_ROW_HEIGHT,
    ITEM_VISIBLE_ROWS = 10,
    ITEM_PAGE_HEIGHT = ITEM_VISIBLE_ROWS * TK_ROW_HEIGHT,
    ITEM_LIST_CAPACITY = 512
};

/* The first Japanese menu only lets the player swap gear manually. */
#ifndef FFX_TARGET_JP
/* Each low-byte ability ID occupies one bit. Smaller IDs occupy more
 * significant bits, so comparing from the first word puts those first. */
enum { GEAR_MASK_WORDS = 256 / 32 };

int MenuItem_CompareEntries(u32 *base, int i, int j) {
    u32 *p = base + i * GEAR_MASK_WORDS;
    u32 *q = base + j * GEAR_MASK_WORDS;
    int k;

    for (k = 0; k < GEAR_MASK_WORDS; k++, p++, q++) {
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
    u32 *p = base + i * GEAR_MASK_WORDS;
    u32 *q = base + j * GEAR_MASK_WORDS;
    int k;

    for (k = GEAR_MASK_WORDS - 1; k >= 0; k--) {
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

/* Within each owner's weapons or armor, break ties by slot count, then by ability ID in slot order. */
void MenuItem_SortGear(MenuListRow *tbl, int ofs, int count)
{
    u32 masks[BTL_EQUIPMENT_SLOTS * GEAR_MASK_WORDS];
    u8 *name;
    int i;
    int j;

    for (i = 0; i < count; i++) {
        SaveEquipment *weapon;

        for (j = 0; j < GEAR_MASK_WORDS; j++) {
            masks[i * GEAR_MASK_WORDS + j] = 0;
        }
        weapon = MsGetSaveWeapon((tbl + ofs)[i].id, &name);
        printf(g_MenuItemSortGearIdPosFmt, (tbl + ofs)[i].id, ofs + i);
        for (j = 0; j < weapon->slots; j++) {
            u16 ability = weapon->abilities[j];
            if (ability != BTL_EMPTY_SLOT) {
                int word;
                int bit;
                printf(g_MenuItemSortGearAbilityIdFmt, ability);
                ability &= 0xFF;
                word = ability >> 5;
                bit = 31 - (ability & 0x1F);
                masks[i * GEAR_MASK_WORDS + word] |= 1u << bit;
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

    for (i = 0; i < BTL_MAIN_PARTY; i++) {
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

    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        for (j = 1; j >= 0; j--) {
            g_TkMenuItemGearCounts[i][j] = 0;
        }
    }
    for (i = 0; i < count; i++, e++) {
        SaveEquipment *weapon = MsGetSaveWeapon(e->id, &buf);
        int owner = weapon->owner;
        if (owner < BTL_MAIN_PARTY) {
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
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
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
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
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

#endif

void MenuItem_DrawGearCursor(Task *t, int x, int y) {
    x += 0xC;
    y += 1;
    TkMn2DrawHandCursor(x + g_TkMn2WShopListOfs.x, y + g_TkMn2WShopListOfs.y + (t->selection - t->firstRow) * TK_ROW_HEIGHT, 0);
}


void MenuItem_DrawGearRow(Task *t, int x, int y, int index, int mode)
{
    MenuListRow *e = SYS_TBL;
    FlagRec rec;
    u8 *buf;

    if (mode == TK_WIPE_STATIC) {
        y -= t->transition / (TK_WIPE_FULL / TK_ROW_HEIGHT);
    }
    if (index < 0 || index >= (u16)t->itemCount) {
        return;
    }
    rec = g_TkMn2IShopRowPlate;
    e += index;
    rec.rect[0] = x;
    rec.rect[1] = y;
    TkMn2DrawShapeByKind(x, y, TK_PLATE_GEAR);
    TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], TK_SHAPE_ROW_ICON);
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
        nextY += TK_ROW_HEIGHT;
        TkMn2DrawKickSyncPacket2();
        y = nextY;
    } while (row < GEAR_VISIBLE_ROWS + 1);
}

void MenuItem_GearWindowCtrl(Task *window) {
    if (window->selectionStep >= 0) {
        TkMenuCtrlSelFileWindow(window);
    }
}


void MenuItem_DrawGearInfo(Task *t) {
    u8 *buf;
    int chr = -1;

#ifdef FFX_TARGET_JP
    if (g_TkMenuSubCmdWindow0->selectionStep > 0) {
#else
    if (g_TkMenuItemGearMode != 0) {
#endif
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
            if (eq != BTL_EMPTY_SLOT) {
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
        TkMn2DrawScissorWipeY(y - 8, GEAR_PAGE_HEIGHT + 8, TK_WIPE_STATIC, window->transition);
        MenuItem_DrawRows(window, TK_WIPE_STATIC, window->firstRow, 0, -TK_ROW_HEIGHT);
    } else {
        TkMn2DrawScissorWipeY(y - 8, GEAR_PAGE_HEIGHT + 8, TK_WIPE_OUT, window->transition);
        MenuItem_DrawRows(window, TK_WIPE_OUT, window->firstRow, 0, -TK_ROW_HEIGHT);
        TkMn2DrawScissorWipeY(y - 8, GEAR_PAGE_HEIGHT + 8, TK_WIPE_IN, window->transition);
        MenuItem_DrawRows(window, TK_WIPE_IN, window->targetRow, 0, -(window->transition * GEAR_PAGE_HEIGHT) / TK_WIPE_FULL - TK_ROW_HEIGHT);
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
#ifndef FFX_TARGET_JP
    g_TkMenuItemGearMode = 0;
#endif
    TkMenuInitWindow(t, MenuItem_GearWindowCtrl, MenuItem_DrawGearList, MenuItem_GearWindowCanClose, 1);
    t->requiredSelections = 2;
    t->itemCount = TkMn2GetListCount();
    t->selectionStep = -1;
    t->extent = GEAR_VISIBLE_ROWS;
    g_TkMenuItemGearWindow = t;
    TkMenuMainRegistWindow(t);
    TkMn2SeqStartScene(g_MenuItemSeqScene32);
    TkMn2SeqStopScene(g_MenuItemSeqScene31);
    TkMn2SeqStopScene(g_MenuItemSeqScene9);
}

void TkMenuItemCloseGearWindow(void)
{
    if (g_TkMenuItemGearWindow) {
        g_TkMenuItemGearWindow->closeRequested = 1;
        g_TkMenuItemGearWindow->draw = 0;
        g_TkMenuItemGearWindow = 0;
    }
}

void TkMenuItemCloseListWindow(void)
{
    if (g_TkMenuItemListWindow) {
        g_TkMenuItemListWindow->closeRequested = 1;
        g_TkMenuItemListWindow->draw = 0;
        g_TkMenuItemListWindow = 0;
    }
}

void TkMenuItemCloseImportantWindow(void)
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
    for (i = 0; i < ITEM_LIST_CAPACITY; i++) {
        e->id = 0;
        e->b2 = 0;
        e->b3 = 0;
        *numTbl = 0;
        e++;
        numTbl++;
    }
    typeBuf = MsSaveItemTypeBuffer(&max);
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
        case TK_ITEMS_MENU:
        case TK_ITEMS_ALL: {
            int flag;

            if (num == 0) {
                e++;
                break;
            }
            if (rom->action.flags & 1) {
                if (!((rom->action.menuTargetFlags >> MENU_TARGET_SUMMON_BIT) & 1) || ((rom->action.menuTargetFlags >> MENU_TARGET_PLAYER_BIT) & 1) || TkMenuSummonEnableMask() != 0) {
                    flag = 1;
                } else {
                    flag = 0;
                }
            } else {
                flag = 0;
            }
            if (mode == TK_ITEMS_ALL) {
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
        case TK_ITEMS_SPHERE:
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
    /* A pointer difference would sign-extend the count (sra instead of srl). */
    g_TkMenuItemListMax = ((uptr)e - (uptr)SYS_TBL) / sizeof(*e);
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
        TkMenuItemRefresh(TK_ITEMS_SPHERE);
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

#define IMPORTANT_ITEM_FIRST 0xA000 /* number of the first important item */

int TkCalcImportantListMax(void)
{
    u8 *pos;
    int count = 0;
    int id = IMPORTANT_ITEM_FIRST;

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
        int id = i + IMPORTANT_ITEM_FIRST;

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
    for (i = 0; i < ITEM_LIST_CAPACITY; i++) {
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
                    e->b2 = TK_ROW_NORMAL;
                    command = MsGetRomPlyCommand(id, &buf);
                    if (((command->action.menuTargetFlags >> MENU_TARGET_PLAYER_BIT) & 1) && !(mp < command->action.mpCost)) {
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

/* BattleActionData.damageFormula of the items and commands that heal in the menu */
enum {
    HEAL_FIXED = 6,      /* power * 50 */
    HEAL_MAGIC = 7,      /* with the magic of the user */
    HEAL_SIXTEENTHS = 8  /* power sixteenths of the maximum */
};

int TkMenuItemHealAmount(int id, int chr, int isMP) {
    u8 *buf;
    BattleItemData *item = TkMsGetRomItem(id, &buf);
    int amount = 0;

    switch (item->action.damageFormula) {
    case HEAL_FIXED:
        amount = item->action.power * 50;
        break;
    case HEAL_MAGIC:
        amount = ((MsGetSavePlayerPtr(chr)->stats[2] + item->action.power) >> 1) * item->action.power;
        break;
    case HEAL_SIXTEENTHS:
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
    case HEAL_FIXED:
        amount = command->action.power * 50;
        break;
    case HEAL_MAGIC:
        amount = ((MsGetSavePlayerPtr(user)->stats[2] + command->action.power) >> 1) * command->action.power;
        break;
    case HEAL_SIXTEENTHS:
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
    if (rec->action.menuTargetFlags >> MENU_TARGET_SUMMON_BIT) {
        count = TkMenuGetSummonListMax();
        for (i = 0; i < count; i++) {
            chr = TkMenuGetSummonFromIndex(i);
            TkMenuAddHPCapped(chr, TkMenuItemHealAmount(g_TkMenuUseItemId, chr, 0));
        }
    }
    if ((rec->action.menuTargetFlags >> MENU_TARGET_PLAYER_BIT) & 1) {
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
    if (rec->action.menuTargetFlags >> MENU_TARGET_SUMMON_BIT) {
        count = TkMenuGetSummonListMax();
        for (i = 0; i < count; i++) {
            chr = TkMenuGetSummonFromIndex(i);
            TkMenuAddHPCapped(chr, TkMenuItemHealAmount(g_TkMenuUseItemId, chr, 0));
        }
    }
    if ((rec->action.menuTargetFlags >> MENU_TARGET_PLAYER_BIT) & 1) {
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
    if (rec->action.menuTargetFlags >> MENU_TARGET_SUMMON_BIT) {
        count = TkMenuGetSummonListMax();
        for (i = 0; i < count; i++) {
            chr = TkMenuGetSummonFromIndex(i);
            MenuItem_AddMP(chr, TkMenuItemHealAmount(g_TkMenuUseItemId, chr, 1));
        }
    }
    if ((rec->action.menuTargetFlags >> MENU_TARGET_PLAYER_BIT) & 1) {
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
    case TK_EFFECT_HP:
        needs = MenuItem_Less(TkMenuGetHP(chr), TkMenuGetMaxHP(chr));
        break;
    case TK_EFFECT_MP:
        needs = MenuItem_Less(TkMenuGetMP(chr), TkMenuGetMaxMP(chr));
        break;
    case TK_EFFECT_HP_MP:
        needs = MenuItem_Less(TkMenuGetHP(chr), TkMenuGetMaxHP(chr));
        needs |= MenuItem_Less(TkMenuGetMP(chr), TkMenuGetMaxMP(chr));
        break;
    case TK_EFFECT_RENAME:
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
    ret = TK_TARGET_PLAYER;
    switch (item->action.damageFlags) {
    case BTL_DAMAGE_HP:
        g_TkMenuTargetMode = TK_EFFECT_HP;
        break;
    case BTL_DAMAGE_MP:
        g_TkMenuTargetMode = TK_EFFECT_MP;
        break;
    case BTL_DAMAGE_HP | BTL_DAMAGE_MP:
        g_TkMenuTargetMode = TK_EFFECT_HP_MP;
        break;
    default:
        g_TkMenuTargetMode = TK_EFFECT_HP;
        break;
    }
    if ((item->action.menuTargetFlags >> MENU_TARGET_RENAME_BIT) & 1) {
        g_TkMenuTargetMode = TK_EFFECT_RENAME;
    }
    switch ((item->action.targeting >> 2) & 3) {
    case BTL_TARGET_SINGLE:
        g_TkMenuTargetIsSingle = 1;
        break;
    case BTL_TARGET_GROUP:
    case BTL_TARGET_SIDE:
        g_TkMenuTargetIsSingle = 0;
        break;
    case BTL_TARGET_SELF:
        g_TkMenuTargetIsSingle = 1;
        break;
    default:
        g_TkMenuTargetIsSingle = 1;
        break;
    }
    if ((item->action.menuTargetFlags >> MENU_TARGET_SUMMON_BIT) & 1) {
        count = TkMenuGetSummonListMax();
        for (i = 0; i < count; i++) {
            int ch = TkMenuGetSummonFromIndex(i);
            if (MenuItem_TargetNeedsRecovery(g_TkMenuTargetMode, g_TkMenuTargetIsSingle, ch)) {
                mask |= 1 << i;
            }
        }
        ret = TK_TARGET_SUMMON;
    }
    if ((item->action.menuTargetFlags >> MENU_TARGET_PLAYER_BIT) & 1) {
        count = TkMenuGetPlayerListMax();
        for (i = 0; i < count; i++) {
            int ch = TkMenuGetPlayerFromIndex(i);
            if (MenuItem_TargetNeedsRecovery(g_TkMenuTargetMode, g_TkMenuTargetIsSingle, ch)) {
                mask |= 1 << i;
            }
        }
        ret = TK_TARGET_PLAYER;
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
    ret = TK_TARGET_PLAYER;
    switch (command->action.damageFlags) {
    case BTL_DAMAGE_HP:
        g_TkMenuTargetMode = TK_EFFECT_HP;
        break;
    case BTL_DAMAGE_MP:
        g_TkMenuTargetMode = TK_EFFECT_MP;
        break;
    case BTL_DAMAGE_HP | BTL_DAMAGE_MP:
        g_TkMenuTargetMode = TK_EFFECT_HP_MP;
        break;
    default:
        g_TkMenuTargetMode = TK_EFFECT_HP;
        break;
    }
    switch ((command->action.targeting >> 2) & 3) {
    case BTL_TARGET_SINGLE:
        g_TkMenuTargetIsSingle = 1;
        break;
    case BTL_TARGET_GROUP:
    case BTL_TARGET_SIDE:
        g_TkMenuTargetIsSingle = 0;
        break;
    case BTL_TARGET_SELF:
        g_TkMenuTargetIsSingle = 1;
        break;
    default:
        g_TkMenuTargetIsSingle = 1;
        break;
    }
    if ((command->action.menuTargetFlags >> MENU_TARGET_SUMMON_BIT) & 1) {
        count = TkMenuGetSummonListMax();
        for (i = 0; i < count; i++) {
            int ch = TkMenuGetSummonFromIndex(i);
            if (MenuItem_TargetNeedsRecovery(g_TkMenuTargetMode, g_TkMenuTargetIsSingle, ch)) {
                mask |= 1 << i;
            }
        }
        ret = TK_TARGET_SUMMON;
    }
    if ((command->action.menuTargetFlags >> MENU_TARGET_PLAYER_BIT) & 1) {
        count = TkMenuGetPlayerListMax();
        for (i = 0; i < count; i++) {
            int ch = TkMenuGetPlayerFromIndex(i);
            if (MenuItem_TargetNeedsRecovery(g_TkMenuTargetMode, g_TkMenuTargetIsSingle, ch)) {
                mask |= 1 << i;
            }
        }
        ret = TK_TARGET_PLAYER;
    }
    g_TkMenuTargetMask = mask;
    return ret;
}

/* Task.state of the target window */
enum {
    TARGET_WINDOW_OPEN = 0,
    TARGET_WINDOW_OPENING = 1,
    TARGET_WINDOW_REFUSE = 2, /* nothing sets it */
    TARGET_WINDOW_REFUSED = 3,
    TARGET_WINDOW_READY = 4,
    TARGET_WINDOW_CHOOSE = 5,
    TARGET_WINDOW_PICKED = 6,
    TARGET_WINDOW_DONE = 7,
    TARGET_WINDOW_CANCEL = 8,
    TARGET_WINDOW_CANCELLED = 9,
    TARGET_WINDOW_END = 10, /* nothing sets it */
    TARGET_WINDOW_END_WAIT = 11,
    TARGET_WINDOW_ENDED = 12
};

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
    case TARGET_WINDOW_OPEN:
        window->selectionStep = 0;
        *state = TARGET_WINDOW_OPENING;
        break;
    case TARGET_WINDOW_OPENING:
        if (window->openRatio == TK_FADE_FULL) {
            *state = TARGET_WINDOW_READY;
        }
        break;
    case TARGET_WINDOW_REFUSE:
        window->selectionStep = -1;
        *state = TARGET_WINDOW_REFUSED;
        break;
    case TARGET_WINDOW_READY:
        *state = TARGET_WINDOW_CHOOSE;
        break;
    case TARGET_WINDOW_CHOOSE:
        if (MENU_TARGET(window)->kind == TK_TARGET_PLAYER) {
            n = TkMenuGetPlayerListMax();
        } else {
            n = TkMenuGetSummonListMax();
        }
        if (trig & OP_PAD_CIRCLE) {
            if ((g_TkMenuTargetIsSingle == 0 && g_TkMenuTargetMask != 0) || (g_TkMenuTargetIsSingle == 1 && ((g_TkMenuTargetMask >> window->selection) & 1))) {
                *state = TARGET_WINDOW_PICKED;
                return;
            }
            SndSepPlaySimple(MENU_SE_ERROR);
            return;
        } else if (trig & OP_PAD_CROSS) {
            PLAY_SE(MENU_SE_CANCEL);
            *state = TARGET_WINDOW_CANCEL;
        } else if (n >= 2) {
            if (g_TkMenuTargetIsSingle == 1) {
                if (held & OP_PAD_DOWN) {
                    PLAY_SE(MENU_SE_CURSOR);
                    window->selection += 1;
                    if (window->selection >= n) {
                        window->selection = 0;
                    }
                } else if (held & OP_PAD_UP) {
                    PLAY_SE(MENU_SE_CURSOR);
                    window->selection -= 1;
                    if (window->selection < 0) {
                        window->selection = n - 1;
                    }
                }
            }
        }
        break;
    case TARGET_WINDOW_PICKED:
        window->selectionStep = 1;
        g_TkMenuItemTargetCursorMemo[MENU_TARGET(window)->kind] = window->selection;
        *state = TARGET_WINDOW_DONE;
        break;
    case TARGET_WINDOW_CANCEL:
        window->selectionStep = -1;
        g_TkMenuItemTargetCursorMemo[MENU_TARGET(window)->kind] = window->selection;
        *state = TARGET_WINDOW_CANCELLED;
        break;
    case TARGET_WINDOW_END:
        *state = TARGET_WINDOW_END_WAIT;
        break;
    case TARGET_WINDOW_END_WAIT:
        *state = TARGET_WINDOW_ENDED;
        break;
    case TARGET_WINDOW_REFUSED:
    case TARGET_WINDOW_DONE:
    case TARGET_WINDOW_CANCELLED:
    case TARGET_WINDOW_ENDED:
        break;
    }
}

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
int TkMenuGetFrameCount(void);

void MenuItem_TargetWindowDraw(Task *t)
{
    u8 unused[0x20]; /* DEBT(PADDING): the original frame has 32 unused bytes here */
    /* The two scene coordinates are copied together with lwl/lwr. */
    MenuPos iconPt;
    struct {
        MenuPos name, label, current, max;
    } pos;
    int count;
    int dx;
    int shadowX;
    int backX;
    int frameX;
    int shadowWidth;
    int backWidth;
    int frameWidth;
    int y;
    int top = 0x32;
    int i;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    if (MENU_TARGET(t)->kind == TK_TARGET_PLAYER) {
        count = TkMenuGetPlayerListMax();
    } else {
        count = TkMenuGetSummonListMax();
    }
    dx = 0;
    if (t->openStep >= 0) {
        dx = MenuMn2_Ease(t->openRatio, t->openStep) / 16;
    }
    if (MENU_TARGET(t)->side == TK_TARGET_LEFT) {
        shadowX = 5;
        shadowWidth = 0xFE;
        backX = 0;
        backWidth = 0xFE;
        frameX = 0;
        frameWidth = 0xB7;
        dx = -dx;
        TOSeqGetPoint(TO_SEQ_MENU, g_MenuItemTargetSeqPosLinm, &pos.name.x, &pos.name.y);
        TOSeqGetPoint(TO_SEQ_MENU, g_MenuItemTargetSeqPosLihpTex, &pos.label.x, &pos.label.y);
        TOSeqGetPoint(TO_SEQ_MENU, g_MenuItemTargetSeqPosLihp1, &pos.current.x, &pos.current.y);
        TOSeqGetPoint(TO_SEQ_MENU, g_MenuItemTargetSeqPosLihp2, &pos.max.x, &pos.max.y);
        iconPt = *(MenuPos *)g_TkMenuTargetIconPosA;
    } else {
        shadowX = 0x11E;
        shadowWidth = 0xE7;
        backX = 0x119;
        backWidth = 0xE7;
        frameX = 0x119;
        frameWidth = 0x91;
        TOSeqGetPoint(TO_SEQ_MENU, g_MenuItemTargetSeqPosRinm, &pos.name.x, &pos.name.y);
        TOSeqGetPoint(TO_SEQ_MENU, g_MenuItemTargetSeqPosRihpTex, &pos.label.x, &pos.label.y);
        TOSeqGetPoint(TO_SEQ_MENU, g_MenuItemTargetSeqPosRihp1, &pos.current.x, &pos.current.y);
        TOSeqGetPoint(TO_SEQ_MENU, g_MenuItemTargetSeqPosRihp2, &pos.max.x, &pos.max.y);
        iconPt = *(MenuPos *)g_TkMenuTargetIconPosB;
    }
    y = top;
    if (count >= 9) {
        y -= (count - 9) * 0x1F;
    }
    for (i = 0; i < count; i++, y += 0x1F) {
        int blink = 1;
        int chr;
        void *name;
        int shapeId;
        int cur;
        int max;
        int sel;
        int col;
        int yofs;

        if (MENU_TARGET(t)->kind == TK_TARGET_PLAYER) {
            chr = TkMenuGetPlayerFromIndex(i);
        } else {
            chr = TkMenuGetSummonFromIndex(i);
        }
        yofs = 0x55;
        name = TOGetSaveChrName(chr);
        if (MENU_TARGET(t)->effect == TK_EFFECT_MP) {
            shapeId = MENU_SHAPE_MP;
            cur = TkMenuGetMP(chr);
            max = TkMenuGetMaxMP(chr);
        } else {
            shapeId = MENU_SHAPE_HP;
            cur = TkMenuGetHP(chr);
            max = TkMenuGetMaxHP(chr);
            MenuPlayer_DamageClass(chr);
        }
        TODrawBoxXYWHC2(dx + shadowX, y + 0x5B, shadowWidth, 0x1D, g_MenuItemTargetShadowColor0, g_MenuItemTargetShadowColor1);
        TODrawBoxXYWHC2(dx + backX, y + yofs, backWidth, 0x1D, g_MenuItemTargetBackColor0, g_MenuItemTargetBackColor1);
        {
            int ty = iconPt.y + 0x55;
            TOMkpShapeXY(0x52, dx + frameX + iconPt.x, ty + y);
        }
        TODrawMenuPlateXYWC2_Rfix(0xE5, 0xE6, dx + frameX, y + 0x55, frameWidth, g_MenuItemTargetFrameColor0, g_MenuItemTargetFrameColor1);
        {
            int ty = pos.label.y + 0x55;
            TOMkpShapeXY(shapeId, dx + frameX + pos.label.x, ty + y);
        }
        {
            int ty = pos.current.y + 0x55;
            TOMkpValueFont3d80(cur, dx + frameX + pos.current.x, ty + y, 0x25);
        }
        {
            int ty = pos.max.y + 0x55;
            TOMkpValueFont3d80(max, dx + frameX + pos.max.x, ty + y, 0x25);
        }
        {
            int tx = dx + frameX + pos.max.x - 0x3C;
            int ty = pos.max.y + 0x55;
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
            TOMkpBaseMesFont(name, dx + frameX + pos.name.x, y2 + pos.name.y, col);
        }
        if (t->openRatio == TK_FADE_FULL && sel != 0 && blink != 0) {
            int y2 = y + 0x55;
            TOMakePktShapeCursor(0, dx + frameX + pos.name.x - 4, y2 + pos.name.y);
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
    if (kind == TK_TARGET_PLAYER) {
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
    MENU_TARGET(t)->effect = mode;
    t->onRegister = MenuItem_TargetWindowRegisterNop;
    t->update = MenuItem_TargetWindowCtrl;
    MENU_TARGET(t)->side = side;
    MENU_TARGET(t)->kind = kind;
    t->draw = MenuItem_TargetWindowDraw;
    t->canClose = MenuItem_TargetWindowCanClose;
    t->control.check = MenuItem_TargetWindowCheck;
    t->layer = 2;
    t->openStep = TK_FADE_FULL / 12;
    t->selection = g_TkMenuItemTargetCursorMemo[kind];
    MENU_TARGET(t)->nameWidth = width;
    TkMenuMainRegistWindow(t);
}

void TkMenuItemCloseTargetWindow(void)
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
        case TK_LIST_WINDOW_ITEM:
            e = SYS_TBL;
            e += idx;
            if (e->b2 != 0) {
                help = TkMenuGetItemHelp(e->id);
            }
            break;
        case TK_LIST_WINDOW_IMPORTANT:
            if (idx < TkMenuImportantListMax()) {
                idx = SYS_TBL_IMPORTANT[idx];

                if (idx != 0 && TkMsImportantGet(idx) != 0) {
                    help = TkMenuGetImportantHelp(idx);
                } else {
                    help = 0;
                }
            }
            break;
        case TK_LIST_WINDOW_ABILITY:
            if (idx < MenuAbility_GetRows()) {
                e = SYS_TBL;
                e += idx;
                switch (e->b2) {
                case TK_ROW_NORMAL:
                    help = TkMenuGetCommandHelp(e->id);
                    break;
                case TK_ROW_SUMMON:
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


/* Task.state of the list window */
enum {
    LIST_WINDOW_OPEN = 0,
    LIST_WINDOW_START = 1,
    LIST_WINDOW_CHOOSE = 2,
    LIST_WINDOW_HOLD = 3,
    LIST_WINDOW_HELD = 4,
    LIST_WINDOW_UP = 9, /* one row */
    LIST_WINDOW_PAGE_UP = 10,
    LIST_WINDOW_UP_MOVE = 11,
    LIST_WINDOW_PAGE_UP_MOVE = 12,
    LIST_WINDOW_DOWN = 13,
    LIST_WINDOW_PAGE_DOWN = 14,
    LIST_WINDOW_DOWN_MOVE = 15,
    LIST_WINDOW_PAGE_DOWN_MOVE = 16,
    LIST_WINDOW_PICKED = 17,
    LIST_WINDOW_DONE = 18,
    LIST_WINDOW_BACK = 19, /* to the first of two choices, or out */
    LIST_WINDOW_CANCELLED = 20
};

/* The list has arrived at targetRow: the cursor keeps its place in the window. */
static inline void endScrollUp(Task *window, s32 *state)
{
    window->transition = 0;
    window->selection -= window->firstRow - window->targetRow;
    window->firstRow = window->targetRow;
    MenuItem_RefreshHelp(window);
    TkMenuSetPlayerSwitchEnabled(1);
    *state = LIST_WINDOW_CHOOSE;
}

static inline void endScrollDown(Task *window, s32 *state)
{
    window->transition = 0;
    window->selection += window->targetRow - window->firstRow;
    window->firstRow = window->targetRow;
    if (window->selection * 2 + MENU_GRID(window)->positions[window->selectionStep] >= MENU_GRID(window)->count) {
        MENU_GRID(window)->positions[window->selectionStep] = 0;
    }
    MenuItem_RefreshHelp(window);
    TkMenuSetPlayerSwitchEnabled(1);
    *state = LIST_WINDOW_CHOOSE;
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
    case LIST_WINDOW_START:
        window->selectionStep = 0;
        /* fallthrough */
    case LIST_WINDOW_OPEN:
        MenuItem_RefreshHelp(window);
        *state = LIST_WINDOW_CHOOSE;
        break;
    case LIST_WINDOW_HOLD:
        *state = LIST_WINDOW_HELD;
        break;
    case LIST_WINDOW_CHOOSE: {
        if (MENU_GRID(window)->count != 0 && (trg & OP_PAD_CIRCLE)) {
            if (window->control.check != 0) {
                if (window->control.check(window, window->selection * 2 + MENU_GRID(window)->positions[0], window->selectionStep) == 0) {
                    SndSepPlaySimple(MENU_SE_ERROR);
                    break;
                }
            }
            EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
            *state = LIST_WINDOW_PICKED;
            break;
        }
        if (trg & OP_PAD_CROSS) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CANCEL);
            *state = LIST_WINDOW_BACK;
            break;
        }
        if (MENU_GRID(window)->count == 0) {
            break;
        }
        if (trg & OP_PAD_LEFT) {
            if (MENU_GRID(window)->positions[window->selectionStep] != 0) {
                EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
                MENU_GRID(window)->positions[window->selectionStep] = !MENU_GRID(window)->positions[window->selectionStep];
                MenuItem_RefreshHelp(window);
            }
            break;
        } else if (trg & OP_PAD_RIGHT) {
            if (MENU_GRID(window)->positions[window->selectionStep] == 0) {
                if (window->selection * 2 < MENU_GRID(window)->count - 1) {
                    EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
                    MENU_GRID(window)->positions[window->selectionStep] = !MENU_GRID(window)->positions[window->selectionStep];
                    MenuItem_RefreshHelp(window);
                } else if (window->selection != 0) {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                    window->selection--;
                    MENU_GRID(window)->positions[window->selectionStep] = !MENU_GRID(window)->positions[window->selectionStep];
                    MenuItem_RefreshHelp(window);
                }
            }
            break;
        } else if ((rep & OP_PAD_UP) && window->selection > 0) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
            window->selection--;
            MenuItem_RefreshHelp(window);
            if (window->selection < window->firstRow) {
                TkMenuSetPlayerSwitchEnabled(0);
                st = LIST_WINDOW_UP;
            } else {
                break;
            }
        } else if ((rep & OP_PAD_DOWN) && window->selection < (u16)window->itemCount - 1) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
            window->selection++;
            if (window->selection * 2 + MENU_GRID(window)->positions[window->selectionStep] >= MENU_GRID(window)->count) {
                MENU_GRID(window)->positions[window->selectionStep] = 0;
            }
            MenuItem_RefreshHelp(window);
            if (window->selection >= window->firstRow + window->extent) {
                TkMenuSetPlayerSwitchEnabled(0);
                st = LIST_WINDOW_DOWN;
            } else {
                break;
            }
        } else if ((rep & OP_PAD_L2) && pad == OP_PAD_L2 && window->selection > 0) {
            int ny = window->firstRow - window->extent;

            if (ny < 0) {
                ny = 0;
            }
            if (ny != window->firstRow) {
                window->targetRow = ny;
                TkMenuSetPlayerSwitchEnabled(0);
                st = LIST_WINDOW_PAGE_UP;
            } else {
                break;
            }
        } else if ((rep & OP_PAD_R2) && pad == OP_PAD_R2 && window->selection < (u16)window->itemCount - 1) {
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
                st = LIST_WINDOW_PAGE_DOWN;
            } else {
                break;
            }
        } else {
            break;
        }
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case LIST_WINDOW_UP:
        trg = 0;
        EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
        window->transition = TK_WIPE_FULL;
        *state = LIST_WINDOW_UP_MOVE;
        window->targetRow = window->firstRow = window->firstRow - 1;
        st = LIST_WINDOW_UP_MOVE;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case LIST_WINDOW_PAGE_UP:
        trg = 0;
        EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
        window->transition = TK_WIPE_FULL;
        *state = LIST_WINDOW_PAGE_UP_MOVE;
        st = LIST_WINDOW_PAGE_UP_MOVE;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case LIST_WINDOW_UP_MOVE:
        window->transition -= 0x333;
        if (window->transition <= 0 || (trg & OP_PAD_UP)) {
            endScrollUp(window, state);
            trg = 0;
            st = LIST_WINDOW_CHOOSE;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case LIST_WINDOW_PAGE_UP_MOVE:
        window->transition -= 0x111;
        if (window->transition <= 0) {
            endScrollUp(window, state);
            trg = 0;
            st = LIST_WINDOW_CHOOSE;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case LIST_WINDOW_DOWN:
        trg = 0;
        EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
        window->transition = -TK_WIPE_FULL;
        *state = LIST_WINDOW_DOWN_MOVE;
        window->targetRow = window->firstRow = window->firstRow + 1;
        st = LIST_WINDOW_DOWN_MOVE;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case LIST_WINDOW_PAGE_DOWN:
        trg = 0;
        EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
        window->transition = -TK_WIPE_FULL;
        *state = LIST_WINDOW_PAGE_DOWN_MOVE;
        st = LIST_WINDOW_PAGE_DOWN_MOVE;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case LIST_WINDOW_DOWN_MOVE:
        window->transition += 0x333;
        if (window->transition >= 0 || (trg & OP_PAD_DOWN)) {
            endScrollDown(window, state);
            trg = 0;
            st = LIST_WINDOW_CHOOSE;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case LIST_WINDOW_PAGE_DOWN_MOVE:
        window->transition += 0x111;
        if (window->transition >= 0) {
            endScrollDown(window, state);
            trg = 0;
            st = LIST_WINDOW_CHOOSE;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case LIST_WINDOW_PICKED: {
        int n;

        window->results[window->selectionStep] = window->selection;
        if (++window->selectionStep >= window->requiredSelections) {
            *state = LIST_WINDOW_DONE;
            st = LIST_WINDOW_DONE;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        MENU_GRID(window)->positions[window->selectionStep] = MENU_GRID(window)->positions[window->selectionStep - 1];
        n = window->requiredSelections - 1;
        MENU_GRID(window)->positions[window->selectionStep + n] = window->firstRow;
        *state = LIST_WINDOW_CHOOSE;
        break;
    }
    case LIST_WINDOW_BACK:
        window->selectionStep--;
        if (window->selectionStep < 0) {
            *state = LIST_WINDOW_CANCELLED;
            st = LIST_WINDOW_CANCELLED;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        window->selection = window->results[window->selectionStep];
        window->targetRow = window->firstRow = MENU_GRID(window)->positions[window->selectionStep + window->requiredSelections];
        *state = LIST_WINDOW_CHOOSE;
        break;
    case LIST_WINDOW_HELD:
    case 5:
    case 6:
    case 7:
    case 8:
    case LIST_WINDOW_DONE:
    case LIST_WINDOW_CANCELLED:
        break;
    }
}

void MenuItem_HoldImportantWindow(Task *obj)
{
    obj->state = 0;
    if (g_TkMenuItemImportantWindow != 0) {
        g_TkMenuItemImportantWindow->selectionStep = 0;
        g_TkMenuItemImportantWindow->state = LIST_WINDOW_HOLD;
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
        g_TkMenuItemListWindow->state = LIST_WINDOW_HOLD;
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

void TkMenuItemClearTargetWindow(void)
{
    if (g_TkMenuItemTargetWindow != 0) {
        g_TkMenuItemTargetWindow->selectionStep = 0;
        g_TkMenuItemTargetWindow->state = TARGET_WINDOW_OPEN;
    }
}

void TkMenuItemClearListWindow(void)
{
    if (g_TkMenuItemListWindow != 0) {
        g_TkMenuItemListWindow->selectionStep = 0;
        g_TkMenuItemListWindow->state = LIST_WINDOW_OPEN;
    }
}

void MenuItem_ListNop(void) {
}


/* DrawListRow uses its own ordering of incoming and outgoing pages. */
enum { ITEM_ROW_SCROLL = 0, ITEM_ROW_IN = 1, ITEM_ROW_OUT = 2 };

void MenuItem_DrawListRow(Task *t, int x, int y, int idx, int mode)
{
    u8 *pos;
    MenuListRow *e;
    PlayerCommandData *cmd;
    int dim;

    switch (mode) {
    case ITEM_ROW_SCROLL:
        y -= t->transition / (TK_WIPE_FULL / TK_ROW_HEIGHT);
        idx += t->firstRow * 2;
        break;
    case ITEM_ROW_IN:
        idx += t->targetRow * 2;
        break;
    case ITEM_ROW_OUT:
        idx += t->firstRow * 2;
        break;
    }
    switch (t->listMode) {
    case TK_LIST_WINDOW_ITEM:
        if (idx < 0 || idx >= TOAmapGetItemListMax()) {
            return;
        }
        e = SYS_TBL;
        e += idx;
        dim = e->b3 == 0;
        TkMn2DrawShapeByKind(x, y, TK_PLATE_ITEM);
        if (e->b2 != 0) {
            TkMn2DrawMenuItem(e->id, x, y, dim);
            TkMn2DrawValueMR(x + 0xD3, y + 6, e->b2, dim);
        }
        break;
    case TK_LIST_WINDOW_IMPORTANT:
        if (idx < 0 || idx >= TkMenuImportantListMax()) {
            return;
        }
        idx = SYS_TBL_IMPORTANT[idx];
        if (idx != 0 && TkMsImportantGet(idx) != 0) {
            TkMn2DrawShapeByKind(x, y, TK_PLATE_IMPORTANT);
            TkMn2DrawMenuImportant(idx, x, y, 0);
        }
        break;
    case TK_LIST_WINDOW_ABILITY:
        e = SYS_TBL;
        e += idx;
        if (idx < 0 || idx >= MenuAbility_GetRows()) {
            return;
        }
        dim = e->b3 == 0;
        switch (e->b2) {
        case TK_ROW_NORMAL:
            cmd = MsGetRomPlyCommand(e->id, &pos);
            TkMn2DrawShapeByKind(x, y, TK_PLATE_COMMAND);
            TkMenuDrawMenuCommand(e->id, x, y, dim);
            if (cmd->action.mpCost != 0) {
                TkMn2DrawValueMR(x + 0xD3, y + 6, cmd->action.mpCost, dim);
            }
            break;
        case TK_ROW_SUMMON:
            TkMn2DrawShapeByKind(x, y, TK_PLATE_SUMMON);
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
    if (!(((t->selectionStep >= t->requiredSelections && t->requiredSelections != 2) || t->selectionStep < 0) && g_TkMenuItemCursorMode == TK_CURSOR_CHOOSING)) {
        if (MENU_GRID(t)->positions[idx] != 0) {
            x += 0xFF;
        }
        y += (t->selection - t->firstRow) * TK_ROW_HEIGHT;
        draw = 1;
        if (g_TkMenuItemCursorMode == TK_CURSOR_BLINK) {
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
    if (t->listMode == TK_LIST_WINDOW_ABILITY) {
        baseY = 0x77;
        TkMn2DrawScissorRect(0, 0x72, 0x1FF, 0x120);
    } else {
        baseY = 0x62;
        TkMn2DrawScissorRect(0, 0x5D, 0x1FF, 0x19C);
    }
    {
        int height = t->extent * TK_ROW_HEIGHT;
        y = baseY - TK_ROW_HEIGHT;
        if (t->firstRow == t->targetRow) {
            int i;
            for (i = -1; i < t->extent + 1; i++, y += TK_ROW_HEIGHT) {
                MenuItem_DrawListRow(t, 0x1E, y, i * 2, ITEM_ROW_SCROLL);
                MenuItem_DrawListRow(t, 0x117, y, i * 2 + 1, ITEM_ROW_SCROLL);
                TkMn2DrawKickSyncPacket2();
            }
        } else {
            int i;
            TkMn2DrawScissorWipeY(baseY - 8, height + 8, TK_WIPE_OUT, t->transition);
            y = baseY;
            for (i = 0; i < t->extent; i++, y += TK_ROW_HEIGHT) {
                MenuItem_DrawListRow(t, 0x1E, y, i * 2, ITEM_ROW_OUT);
                MenuItem_DrawListRow(t, 0x117, y, i * 2 + 1, ITEM_ROW_OUT);
                TkMn2DrawKickSyncPacket2();
            }
            y = baseY - (t->transition * (ITEM_PAGE_HEIGHT - 1)) / TK_WIPE_FULL;
            TkMn2DrawScissorWipeY(baseY - 8, height + 8, TK_WIPE_IN, t->transition);
            for (i = 0; i < t->extent; i++, y += TK_ROW_HEIGHT) {
                MenuItem_DrawListRow(t, 0x1E, y, i * 2, ITEM_ROW_IN);
                MenuItem_DrawListRow(t, 0x117, y, i * 2 + 1, ITEM_ROW_IN);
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
    types = MsSaveItemTypeBuffer(&size);
    numbers = MsSaveItemNumBuffer(&size);
    for (; i < 256; i++) {
        types[i] = BTL_EMPTY_SLOT;
        numbers[i] = 0;
        counts[i] = 0;
    }
    for (i = 0; i < TOAmapGetItemListMax(); i++, item++) {
        int quantity;
        int index = item->id;
        quantity = item->b2;
        index &= BTL_ROW_MASK;
        if (quantity != 0) counts[index] = item->b2;
    }
    order = g_TkMenuItemSortOrder;
    while ((type = *order++) != 0xFFFF) {
        if (counts[type & BTL_ROW_MASK] != 0) {
            *types++ = type;
            *numbers++ = counts[type & BTL_ROW_MASK];
        }
    }
    TkMenuItemRefresh(TK_ITEMS_ALL);
}

extern Task *g_TkMenuItemNameEntryWindow;
void TkMenuRestartSubCmdWindow1(void);
void TkMenuCloseSubCmdWindow1(void);

/* Steps of the item menu */
enum {
    ITEM_STEP_OPEN = 0,
    ITEM_STEP_OPEN_WAIT = 1,
    ITEM_STEP_USE_OPEN = 2, /* use an item */
    ITEM_STEP_USE_OPEN_WAIT = 3,
    ITEM_STEP_USE_LIST = 4,
    ITEM_STEP_USE_LIST_AGAIN = 5,
    ITEM_STEP_USE_LIST_WAIT = 6,
    ITEM_STEP_MAP_OPEN = 7, /* the item is a map: the world map */
    ITEM_STEP_MAP_WAIT = 8,
    ITEM_STEP_MAP_END = 9,
    ITEM_STEP_MAP_ENDED = 10,
    ITEM_STEP_USE_PICKED = 11,
    ITEM_STEP_USE_MORE = 12, /* another one of the same item */
    ITEM_STEP_TARGET_WAIT = 13,
    ITEM_STEP_USE_NOW = 14,
    ITEM_STEP_USED = 15,
    ITEM_STEP_USE_END = 16, /* nothing sets it */
    ITEM_STEP_NAME_OPEN = 17, /* the item gives an aeon a new name */
    ITEM_STEP_NAME_WAIT = 18,
    ITEM_STEP_USE_CLOSE = 19,
    ITEM_STEP_USE_CLOSED = 20,
    ITEM_STEP_SORT_OPEN = 21, /* sort the items */
    ITEM_STEP_SORT_OPEN_WAIT = 22,
    ITEM_STEP_SORT_LIST = 23,
    ITEM_STEP_SORT_AGAIN = 24,
    ITEM_STEP_SORT_WAIT = 25,
    ITEM_STEP_SORT_HAND = 26, /* two items change places */
    ITEM_STEP_SORT_HAND_WAIT = 27,
    ITEM_STEP_SORT_AUTO = 28,
    ITEM_STEP_SORT_AUTO_END = 29,
#ifndef FFX_TARGET_JP
    ITEM_STEP_GEAR_OPEN = 30, /* sort weapons and armor */
    ITEM_STEP_GEAR_OPEN_WAIT = 31,
    ITEM_STEP_GEAR_LIST = 32,
    ITEM_STEP_GEAR_AGAIN = 33,
    ITEM_STEP_GEAR_WAIT = 34,
    ITEM_STEP_GEAR_CLOSE = 35,
    ITEM_STEP_GEAR_CLOSED = 36,
    ITEM_STEP_GEAR_AUTO = 37,
#endif
    ITEM_STEP_GEAR_HAND,
    ITEM_STEP_GEAR_HAND_WAIT,
    ITEM_STEP_GEAR_HAND_CANCEL,
    ITEM_STEP_GEAR_HAND_END,
    ITEM_STEP_GEAR_HAND_SWAP,
    ITEM_STEP_GEAR_HAND_SWAPPED,
    ITEM_STEP_IMPORTANT_OPEN, /* look at the important items */
    ITEM_STEP_IMPORTANT_OPEN_WAIT,
    ITEM_STEP_IMPORTANT_OPEN_WAIT_2,
    ITEM_STEP_IMPORTANT_WAIT,
    ITEM_STEP_IMPORTANT_CLOSE,
    ITEM_STEP_IMPORTANT_CLOSED,
    ITEM_STEP_SORT_CLOSE,
    ITEM_STEP_SORT_CLOSED,
    ITEM_STEP_COMMAND, /* choice between the four above */
    ITEM_STEP_COMMAND_WAIT,
    ITEM_STEP_CLOSE,
    ITEM_STEP_CLOSE_WAIT,
    ITEM_STEP_CLOSE_NOW
};

/* The commands at the top, and the two ways to sort */
enum { ITEM_COMMAND_USE = 0, ITEM_COMMAND_SORT = 1, ITEM_COMMAND_GEAR = 2, ITEM_COMMAND_IMPORTANT = 3 };
enum { SORT_BY_HAND = 0, SORT_BY_ITSELF = 1 };

/* Texts and help lines of these commands */
enum {
    ITEM_MES_USE = 0, ITEM_MES_SORT = 1, ITEM_MES_IMPORTANT = 2, ITEM_MES_SORT_AUTO = 3, ITEM_MES_SORT_HAND = 4,
    ITEM_MES_GEAR = 9, ITEM_MES_GEAR_AUTO = 12, ITEM_MES_GEAR_HAND = 13
};

/* Uses the selected item on the selected target. Returns the next state of TkMenuCtrlItem. */
static inline int MenuItem_UseSelected(s32 *state)
{
    int target;

    if (MENU_TARGET(g_TkMenuItemTargetWindow)->kind == TK_TARGET_PLAYER) {
        target = TkMenuGetPlayerFromIndex(g_TkMenuItemTargetWindow->selection);
    } else {
        target = TkMenuGetSummonFromIndex(g_TkMenuItemTargetWindow->selection);
    }
    switch (g_TkMenuTargetMode) {
    case TK_EFFECT_HP:
        SndSepPlaySimple(MENU_SE_HEAL);
        MenuItem_ApplyHeal(target);
        break;
    case TK_EFFECT_MP:
        SndSepPlaySimple(MENU_SE_HEAL);
        MenuItem_UseOnTargets(target);
        break;
    case TK_EFFECT_HP_MP:
        SndSepPlaySimple(MENU_SE_HEAL);
        MenuItem_ApplyHeal(target);
        MenuItem_UseOnTargets(target);
        break;
    case TK_EFFECT_RENAME:
        EE_PROTO(int (*)(int), SndSepPlaySimple)(MENU_SE_CURSOR);
        *state = ITEM_STEP_NAME_OPEN;
        return ITEM_STEP_NAME_OPEN;
    }
    return ITEM_STEP_USED;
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
    case ITEM_STEP_OPEN:
        *state = ITEM_STEP_OPEN_WAIT;
        break;
    case ITEM_STEP_OPEN_WAIT:
        *state = ITEM_STEP_USE_OPEN;
        break;
    case ITEM_STEP_USE_OPEN:
        g_TkMenuItemCursorMode = TK_CURSOR_CHOOSING;
        TkMenuItemClearListWindow();
        g_TkMenuItemListWindow->requiredSelections = 1;
        g_TkMenuItemListWindow->control.check = MenuItem_EntryUsable;
        TkMenuItemRefresh(TK_ITEMS_MENU);
        MenuItem_ListNop();
        *state = ITEM_STEP_USE_OPEN_WAIT;
        break;
    case ITEM_STEP_USE_OPEN_WAIT:
        *state = ITEM_STEP_USE_LIST;
        break;
    case ITEM_STEP_USE_LIST_AGAIN:
        g_TkMenuItemCursorMode = TK_CURSOR_CHOOSING;
        TkMenuItemClearListWindow();
        /* fallthrough */
    case ITEM_STEP_USE_LIST:
        *state = ITEM_STEP_USE_LIST_WAIT;
        break;
    case ITEM_STEP_USE_LIST_WAIT:
        g_TkMenuItemCursorMode = TK_CURSOR_CHOOSING;
        if (g_TkMenuItemListWindow->selectionStep < 0) {
            *state = ITEM_STEP_USE_CLOSE;
        }
        if (g_TkMenuItemListWindow->selectionStep > 0) {
            *state = ITEM_STEP_USE_PICKED;
            st = ITEM_STEP_USE_PICKED;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case ITEM_STEP_MAP_OPEN:
        TkMenuItemRefresh(TK_ITEMS_MENU);
        TkMenuMainActiveMenu(TK_MENU_WORLD_MAP, 0);
        *state = ITEM_STEP_MAP_WAIT;
        /* fallthrough */
    case ITEM_STEP_MAP_WAIT:
        if ((TkMenuMainGetMenuActiveMask() & (1 << TK_MENU_WORLD_MAP)) == 0) {
            *state = ITEM_STEP_MAP_END;
        }
        break;
    case ITEM_STEP_MAP_END:
        *state = ITEM_STEP_MAP_ENDED;
        /* fallthrough */
    case ITEM_STEP_MAP_ENDED:
        *state = ITEM_STEP_USE_LIST_AGAIN;
        break;
    case ITEM_STEP_USE_PICKED: {
        u8 *buf;
        MenuListRow *e = SYS_TBL;

        e += g_TkMenuItemListWindow->selection * 2 + MENU_GRID(g_TkMenuItemListWindow)->positions[0];
        if (MsGetRomItem(e->id, &buf)->action.menuTargetFlags & MENU_TARGET_WORLD_MAP) {
            g_TkMenuItemCursorMode = TK_CURSOR_ALWAYS;
            st = ITEM_STEP_MAP_OPEN;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        } else {
            int side = TK_TARGET_RIGHT;
            int kind = MenuItem_ItemTargetMask(e->id);

            if (MENU_GRID(g_TkMenuItemListWindow)->positions[0] != 0) {
                side = TK_TARGET_LEFT;
            }
            g_TkMenuItemCursorMode = TK_CURSOR_BLINK;
            TkMenuMainFreeWindowGroup(TK_GROUP_DEFAULT);
            MenuItem_OpenTargetWindow(kind, g_TkMenuTargetMode, side);
            *state = ITEM_STEP_TARGET_WAIT;
        }
        break;
    }
    case ITEM_STEP_USE_MORE: {
        u8 *buf;
        MenuListRow *e = SYS_TBL;

        e += g_TkMenuItemListWindow->selection * 2 + MENU_GRID(g_TkMenuItemListWindow)->positions[0];
        if (MsGetRomItem(e->id, &buf)->action.menuTargetFlags & MENU_TARGET_WORLD_MAP) {
            g_TkMenuItemCursorMode = TK_CURSOR_ALWAYS;
            st = ITEM_STEP_MAP_OPEN;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        MenuItem_ItemTargetMask(e->id);
        *state = ITEM_STEP_TARGET_WAIT;
        break;
    }
    case ITEM_STEP_TARGET_WAIT:
        if (g_TkMenuItemTargetWindow->selectionStep < 0) {
            g_TkMenuItemCursorMode = TK_CURSOR_CHOOSING;
            TkMenuItemCloseTargetWindow();
            *state = ITEM_STEP_USE_LIST_AGAIN;
            break;
        }
        if (g_TkMenuItemTargetWindow->selectionStep > 0) {
            *state = ITEM_STEP_USE_NOW;
        }
        break;
    case ITEM_STEP_USE_NOW:
        st = MenuItem_UseSelected(state);
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case ITEM_STEP_USED: {
        MenuListRow *e;

        MsSaveItemUse(g_TkMenuUseItemId, -1);
        TkMenuItemRefresh(TK_ITEMS_MENU);
        e = SYS_TBL;
        e += g_TkMenuItemListWindow->selection * 2 + MENU_GRID(g_TkMenuItemListWindow)->positions[0];
        if (e->b2 != 0) {
            TkMenuItemClearTargetWindow();
            *state = ITEM_STEP_USE_MORE;
            break;
        }
        TkMenuItemCloseTargetWindow();
        *state = ITEM_STEP_USE_LIST_AGAIN;
        break;
    }
    case ITEM_STEP_USE_END:
        *state = ITEM_STEP_USE_LIST_AGAIN;
        break;
    case ITEM_STEP_USE_CLOSE:
        *state = ITEM_STEP_USE_CLOSED;
        break;
    case ITEM_STEP_USE_CLOSED:
        TkMenuItemRefresh(TK_ITEMS_ALL);
        *state = ITEM_STEP_COMMAND;
        st = ITEM_STEP_COMMAND;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case ITEM_STEP_NAME_OPEN: {
        Task **p = &g_TkMenuItemNameEntryWindow;

        *p = TkMenuOpenNameEntryWindow(0, TkMenuGetSummonFromIndex(g_TkMenuItemTargetWindow->selection));
        *state = ITEM_STEP_NAME_WAIT;
        break;
    }
    case ITEM_STEP_NAME_WAIT:
        if ((u16)g_TkMenuItemNameEntryWindow->itemCount != 0) {
            g_TkMenuItemNameEntryWindow->closeRequested = 1;
            *state = ITEM_STEP_USED;
        }
        break;
    case ITEM_STEP_SORT_OPEN: {
        u8 *labels[4];
        u8 *help[4];

        labels[SORT_BY_ITSELF] = TkMenuItemMes(ITEM_MES_SORT_AUTO);
        labels[SORT_BY_HAND] = TkMenuItemMes(ITEM_MES_SORT_HAND);
        help[SORT_BY_ITSELF] = TkMenuItemHelp(ITEM_MES_SORT_AUTO);
        help[SORT_BY_HAND] = TkMenuItemHelp(ITEM_MES_SORT_HAND);
        TkMenuOpenSubCmdWindowBeside(0, labels, help, 2, TK_SWITCH_NONE);
        MenuSubCmd_SetValue(-0x199);
        MenuSubCmd_SetValue2(0x199);
        *state = ITEM_STEP_SORT_OPEN_WAIT;
        break;
    }
    case ITEM_STEP_SORT_OPEN_WAIT:
        *state = ITEM_STEP_SORT_LIST;
        break;
    case ITEM_STEP_SORT_AGAIN:
        TkMenuRestartSubCmdWindow1();
        /* fallthrough */
    case ITEM_STEP_SORT_LIST:
        TkMenuItemRefresh(TK_ITEMS_ALL);
        *state = ITEM_STEP_SORT_WAIT;
        break;
    case ITEM_STEP_SORT_WAIT:
        if (g_TkMenuSubCmdWindow1->selectionStep < 0) {
            *state = ITEM_STEP_SORT_CLOSE;
            break;
        }
        if (g_TkMenuSubCmdWindow1->selectionStep > 0) {
            switch (g_TkMenuSubCmdWindow1->selection) {
            case SORT_BY_ITSELF:
                st = ITEM_STEP_SORT_AUTO;
                break;
            case SORT_BY_HAND:
                st = ITEM_STEP_SORT_HAND;
                break;
            default:
                return;
            }
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case ITEM_STEP_SORT_HAND:
        TkMenuItemClearListWindow();
        g_TkMenuItemListWindow->requiredSelections = 2;
        g_TkMenuItemListWindow->control.step = 0;
        TkMenuItemRefresh(TK_ITEMS_ALL);
        *state = ITEM_STEP_SORT_HAND_WAIT;
        /* fallthrough */
    case ITEM_STEP_SORT_HAND_WAIT:
        if (g_TkMenuItemListWindow->selectionStep < 0) {
            *state = ITEM_STEP_SORT_AGAIN;
            break;
        }
        if (g_TkMenuItemListWindow->selectionStep >= g_TkMenuItemListWindow->requiredSelections) {
            int size;
            u16 *types = MsSaveItemTypeBuffer(&size);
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
            TkMenuItemRefresh(TK_ITEMS_ALL);
            MENU_GRID(g_TkMenuItemListWindow)->positions[0] = MENU_GRID(g_TkMenuItemListWindow)->positions[1];
            st = ITEM_STEP_SORT_HAND;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case ITEM_STEP_SORT_AUTO:
        MenuItem_SortInventory();
        *state = ITEM_STEP_SORT_AUTO_END;
        /* fallthrough */
    case ITEM_STEP_SORT_AUTO_END:
        *state = ITEM_STEP_SORT_AGAIN;
        st = ITEM_STEP_SORT_AGAIN;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case ITEM_STEP_COMMAND:
        TkMenuRestartSubCmdWindow2();
        MenuSubCmd_SetValue(0x199);
        *state = ITEM_STEP_COMMAND_WAIT;
        break;
    case ITEM_STEP_COMMAND_WAIT:
        switch (g_TkMenuSubCmdWindow0->selection) {
        case ITEM_COMMAND_USE:
        case ITEM_COMMAND_SORT:
            if (g_TkMenuItemListWindow == 0) {
                TkMenuItemRefresh(TK_ITEMS_ALL);
                g_TkMenuItemListWindow = MenuItem_OpenListWindow(TK_LIST_WINDOW_ITEM);
                g_TkMenuItemListWindow->selectionStep = -1;
            }
            TkMenuItemCloseImportantWindow();
            TkMenuItemCloseGearWindow();
            break;
        case ITEM_COMMAND_GEAR:
            if (g_TkMenuItemGearWindow == 0) {
                MenuItem_OpenGearWindow();
            }
            TkMenuItemCloseListWindow();
            TkMenuItemCloseImportantWindow();
            break;
        case ITEM_COMMAND_IMPORTANT:
            if (g_TkMenuItemImportantWindow == 0) {
                g_TkMenuItemImportantWindow = MenuItem_OpenListWindow(TK_LIST_WINDOW_IMPORTANT);
                g_TkMenuItemImportantWindow->selectionStep = -1;
            }
            TkMenuItemCloseGearWindow();
            TkMenuItemCloseListWindow();
            break;
        }
        if (g_TkMenuSubCmdWindow0->selectionStep < 0) {
            *state = ITEM_STEP_CLOSE;
        }
        if (g_TkMenuSubCmdWindow0->selectionStep > 0) {
            switch (g_TkMenuSubCmdWindow0->selection) {
            case ITEM_COMMAND_USE:
                *state = ITEM_STEP_USE_OPEN;
                break;
            case ITEM_COMMAND_SORT:
                *state = ITEM_STEP_SORT_OPEN;
                break;
            case ITEM_COMMAND_GEAR:
#ifdef FFX_TARGET_JP
                *state = ITEM_STEP_GEAR_HAND;
#else
                *state = ITEM_STEP_GEAR_OPEN;
#endif
                break;
            case ITEM_COMMAND_IMPORTANT:
                *state = ITEM_STEP_IMPORTANT_OPEN;
                break;
            }
        }
        break;
#ifndef FFX_TARGET_JP
    case ITEM_STEP_GEAR_OPEN: {
        u8 *labels[4];
        u8 *help[4];

        labels[SORT_BY_ITSELF] = TkMenuItemMes(ITEM_MES_GEAR_AUTO);
        labels[SORT_BY_HAND] = TkMenuItemMes(ITEM_MES_GEAR_HAND);
        help[SORT_BY_ITSELF] = TkMenuItemHelp(ITEM_MES_GEAR_AUTO);
        help[SORT_BY_HAND] = TkMenuItemHelp(ITEM_MES_GEAR_HAND);
        TkMenuOpenSubCmdWindowBeside(0, labels, help, 2, TK_SWITCH_NONE);
        MenuSubCmd_SetValue(-0x199);
        MenuSubCmd_SetValue2(0x199);
        *state = ITEM_STEP_GEAR_OPEN_WAIT;
        break;
    }
    case ITEM_STEP_GEAR_OPEN_WAIT:
        *state = ITEM_STEP_GEAR_LIST;
        break;
    case ITEM_STEP_GEAR_AGAIN:
        TkMenuRestartSubCmdWindow1();
        /* fallthrough */
    case ITEM_STEP_GEAR_LIST:
        V5_INT0(TkMn2RefreshWeaponShopSell2)();
        *state = ITEM_STEP_GEAR_WAIT;
        break;
    case ITEM_STEP_GEAR_WAIT:
        if (g_TkMenuSubCmdWindow1->selectionStep < 0) {
            *state = ITEM_STEP_GEAR_CLOSE;
            break;
        }
        if (g_TkMenuSubCmdWindow1->selectionStep > 0) {
            switch (g_TkMenuSubCmdWindow1->selection) {
            case SORT_BY_HAND:
                st = ITEM_STEP_GEAR_HAND;
                break;
            case SORT_BY_ITSELF:
                st = ITEM_STEP_GEAR_AUTO;
                break;
            default:
                return;
            }
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case ITEM_STEP_GEAR_CLOSE:
        MenuSubCmd_SetValue2(-0x199);
        MenuSubCmd_SetValue(0x199);
        TkMenuCloseSubCmdWindow1();
        V5_INT0(TkMn2RefreshWeaponShopSell2)();
        *state = ITEM_STEP_GEAR_CLOSED;
        /* fallthrough */
    case ITEM_STEP_GEAR_CLOSED:
        *state = ITEM_STEP_COMMAND;
        break;
    case ITEM_STEP_GEAR_AUTO:
        MenuItem_PackGear();
        MenuItem_CountGearByOwner();
        if (MenuItem_SortGearByOwner() != 0) {
            MenuItem_SortGearByKind();
            MenuItem_SortAllGear();
        }
        st = ITEM_STEP_GEAR_AGAIN;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
#endif
    case ITEM_STEP_GEAR_HAND:
#ifndef FFX_TARGET_JP
        g_TkMenuItemGearMode = 1;
#endif
        g_TkMenuItemGearWindow->selectionStep = 0;
        g_TkMenuItemGearWindow->state = 0;
        g_TkMenuItemGearWindow->playSound = 0;
        *state = ITEM_STEP_GEAR_HAND_WAIT;
        /* fallthrough */
    case ITEM_STEP_GEAR_HAND_WAIT:
        if (g_TkMenuItemGearWindow->selectionStep < 0) {
            *state = ITEM_STEP_GEAR_HAND_CANCEL;
        }
        if (g_TkMenuItemGearWindow->selectionStep >= 2) {
            st = ITEM_STEP_GEAR_HAND_SWAP;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case ITEM_STEP_GEAR_HAND_CANCEL:
        g_TkMenuItemGearWindow->selectionStep = -1;
        g_TkMenuItemGearWindow->state = 0;
        *state = ITEM_STEP_GEAR_HAND_END;
        /* fallthrough */
    case ITEM_STEP_GEAR_HAND_END:
#ifdef FFX_TARGET_JP
        *state = ITEM_STEP_COMMAND;
#else
        *state = ITEM_STEP_GEAR_AGAIN;
        g_TkMenuItemGearMode = 0;
#endif
        break;
    case ITEM_STEP_GEAR_HAND_SWAP: {
        MenuListRow *tbl = SYS_TBL;
        u16 secondId = tbl[g_TkMenuItemGearWindow->selection].id;
        u16 firstId = tbl[g_TkMenuItemGearWindow->results[0]].id;

        if (secondId == firstId) {
            SndSepPlaySimple(MENU_SE_ERROR);
        } else {
            SndSepPlaySimple(MENU_SE_CURSOR);
            SwapSaveGear(secondId, firstId);
        }
        V5_INT0(TkMn2RefreshWeaponShopSell2)();
        *state = ITEM_STEP_GEAR_HAND_SWAPPED;
        /* fallthrough */
    }
    case ITEM_STEP_GEAR_HAND_SWAPPED:
        st = ITEM_STEP_GEAR_HAND;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case ITEM_STEP_IMPORTANT_OPEN:
        g_TkMenuItemImportantWindow->selectionStep = 0;
        *state = ITEM_STEP_IMPORTANT_OPEN_WAIT;
        break;
    case ITEM_STEP_IMPORTANT_OPEN_WAIT:
        *state = ITEM_STEP_IMPORTANT_OPEN_WAIT_2;
        break;
    case ITEM_STEP_IMPORTANT_OPEN_WAIT_2:
        *state = ITEM_STEP_IMPORTANT_WAIT;
        break;
    case ITEM_STEP_IMPORTANT_WAIT:
        if (g_TkMenuItemImportantWindow->selectionStep != 0) {
            *state = ITEM_STEP_IMPORTANT_CLOSE;
        }
        break;
    case ITEM_STEP_IMPORTANT_CLOSE:
        g_TkMenuItemImportantWindow->state = LIST_WINDOW_OPEN;
        g_TkMenuItemImportantWindow->selectionStep = -1;
        *state = ITEM_STEP_IMPORTANT_CLOSED;
        break;
    case ITEM_STEP_SORT_CLOSE:
        MenuSubCmd_SetValue2(-0x199);
        MenuSubCmd_SetValue(0x199);
        TkMenuCloseSubCmdWindow1();
        TkMenuItemRefresh(TK_ITEMS_ALL);
        *state = ITEM_STEP_SORT_CLOSED;
        /* fallthrough */
    case ITEM_STEP_IMPORTANT_CLOSED:
    case ITEM_STEP_SORT_CLOSED:
        *state = ITEM_STEP_COMMAND;
        break;
    case ITEM_STEP_CLOSE:
        *state = ITEM_STEP_CLOSE_WAIT;
        /* fallthrough */
    case ITEM_STEP_CLOSE_WAIT:
        *state = ITEM_STEP_CLOSE_NOW;
        /* fallthrough */
    case ITEM_STEP_CLOSE_NOW:
        TkMenuMainSleepMenu(TK_MENU_ITEM);
        TkMenuMainActiveMenu(TK_MENU_MAIN, 0);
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
    TOSeqGetRect(TO_SEQ_MENU, g_MenuItemSeqRectIScroll, &g_TkMenuItemListRect[0], &g_TkMenuItemListRect[1], &g_TkMenuItemListRect[2], &g_TkMenuItemListRect[3]);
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
    case TK_LIST_WINDOW_ITEM:
        g_TkMenuItemTargetCursorMemo[0] = 0;
        g_TkMenuItemTargetCursorMemo[1] = 0;
        t->itemCount = (TOAmapGetItemListMax() + 1) / 2;
        MENU_GRID(t)->count = TOAmapGetItemListMax();
        t->group = TK_GROUP_SUBMENU;
        t->extent = ITEM_VISIBLE_ROWS;
        t->x = 0x1D;
        t->y = 0x32;
        break;
    case TK_LIST_WINDOW_IMPORTANT:
        t->requiredSelections = 1;
        t->itemCount = (TkMenuGetImportantCounter() + 1) / 2;
        MENU_GRID(t)->count = TkMenuGetImportantCounter();
        t->extent = ITEM_VISIBLE_ROWS;
        t->x = 0x1D;
        t->y = 0x32;
        t->group = TK_GROUP_DEFAULT;
        break;
    case TK_LIST_WINDOW_ABILITY:
        t->control.check = MenuAbility_EntryUsable;
        t->group = TK_GROUP_SUBMENU;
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

    if (index == ITEM_COMMAND_IMPORTANT && TkMenuGetImportantCounter() == 0) {
        usable = 0;
    }
    return usable;
}

void MenuItem_Open(Task *t)
{
    u8 *labels[4];
    u8 *help[4];

    t->control.step = ITEM_STEP_OPEN;
    g_TkMenuItemCursorMode = TK_CURSOR_CHOOSING;
#ifndef FFX_TARGET_JP
    g_TkMenuItemGearMode = 0;
#endif
    TkMenuItemRefresh(TK_ITEMS_MENU);
    TkCalcImportantListMax();
    TkMenuItemImportantRefresh();
    g_TkMenuItemListWindow = MenuItem_OpenListWindow(TK_LIST_WINDOW_ITEM);
    g_TkMenuItemImportantWindow = 0;
    g_TkMenuItemGearWindow = 0;
    TkMn2SeqStopScene(g_MenuItemSeqScene31);
    labels[ITEM_COMMAND_USE] = TkMenuItemMes(ITEM_MES_USE);
    labels[ITEM_COMMAND_SORT] = TkMenuItemMes(ITEM_MES_SORT);
    labels[ITEM_COMMAND_GEAR] = TkMenuItemMes(ITEM_MES_GEAR);
    labels[ITEM_COMMAND_IMPORTANT] = TkMenuItemMes(ITEM_MES_IMPORTANT);
    help[ITEM_COMMAND_USE] = TkMenuItemHelp(ITEM_MES_USE);
    help[ITEM_COMMAND_SORT] = TkMenuItemHelp(ITEM_MES_SORT);
    help[ITEM_COMMAND_GEAR] = TkMenuItemHelp(ITEM_MES_GEAR);
    help[ITEM_COMMAND_IMPORTANT] = TkMenuItemHelp(ITEM_MES_IMPORTANT);
    TkMenuOpenSubCmdWindowStdWidth(MenuItem_IsUsable, labels, help, 4, TK_SWITCH_NONE);
    MenuSubCmd_CenterOpen();
    TkMenuSetSubCmdWindowCursor(ITEM_COMMAND_USE);
    MenuItem_ListNop();
    g_TkMenuListIsItemFlag = 1;
    TOSeqInitScene(TO_SEQ_MENU);
    TOSeqStartScene(TO_SEQ_MENU, g_MenuItemSeqScene0);
    TOSeqStartScene(TO_SEQ_MENU, g_MenuItemSeqScene9);
}

void MenuItem_CloseAllWindows(void) {
    TkMenuItemCloseListWindow();
    TkMenuItemCloseImportantWindow();
    TkMenuItemCloseGearWindow();
    TOSeqStopScene(TO_SEQ_MENU, g_MenuItemSeqScene9);
    TOSeqStopScene(TO_SEQ_MENU, g_MenuItemSeqScene19);
    TkMenuItemCloseTargetWindow();
    TkMenuItemCloseImportantWindow();
    TkMenuItemCloseTargetWindow();
    TkMenuItemCloseGearWindow();
    TkMenuCloseSubCmdWindow();
}

void MenuItem_ClearScreenX2Flag(void)
{
    TkMenuSetScreenX2Flag(0);
}

extern s16 g_TkMenuAbilityCursorRow[];
extern s16 g_TkMenuAbilityCursorColumn[];
extern s16 g_TkMenuAbilityTopRow[];

/* Steps of the ability menu */
enum {
    ABILITY_STEP_OPEN = 0,
    ABILITY_STEP_OPEN_WAIT = 1,
    ABILITY_STEP_LIST = 2,
    ABILITY_STEP_LIST_AGAIN = 3,
    ABILITY_STEP_LIST_WAIT = 4,
    ABILITY_STEP_CLOSE = 5,
    ABILITY_STEP_CLOSE_WAIT = 6,
    ABILITY_STEP_PICKED = 7,
    ABILITY_STEP_TARGET = 8,
    ABILITY_STEP_TARGET_START = 9, /* nothing sets it */
    ABILITY_STEP_TARGET_AGAIN = 10,
    ABILITY_STEP_TARGET_WAIT = 11,
    ABILITY_STEP_USE = 12,
    ABILITY_STEP_USE_NOW = 13,
    ABILITY_STEP_TARGET_CLOSE = 14,
    ABILITY_STEP_TARGET_CLOSED = 15,
    ABILITY_STEP_LEAVE = 16,
    ABILITY_STEP_LEAVE_WAIT = 17,
    ABILITY_STEP_LEAVE_NOW = 18
};

/* One step of the menu. A step that goes on at once calls the function again; the compiler makes a jump of it. */
static inline void MenuAbility_Step(Task *task, int step, int pad, int rep)
{
    s32 *state = &task->control.step;

    switch (step) {
    case ABILITY_STEP_OPEN:
        *state = ABILITY_STEP_OPEN_WAIT;
        break;
    case ABILITY_STEP_OPEN_WAIT:
        *state = ABILITY_STEP_LIST;
        break;
    case ABILITY_STEP_LIST_AGAIN:
        TkMenuItemClearListWindow();
        /* fallthrough */
    case ABILITY_STEP_LIST:
        *state = ABILITY_STEP_LIST_WAIT;
        break;
    case ABILITY_STEP_LIST_WAIT:
        if (g_TkMenuItemListWindow->selectionStep > 0) {
            *state = ABILITY_STEP_PICKED;
            break;
        }
        if (g_TkMenuItemListWindow->selectionStep < 0) {
            TkMenuItemCloseListWindow();
            *state = ABILITY_STEP_CLOSE;
            break;
        }
        if (TkMenuGetPlayerListMax() < 2) {
            break;
        }
        if (TkMenuGetPlayerSwitchEnabled() == 0) {
            break;
        }
        if ((rep & OP_PAD_L1) && pad == OP_PAD_L1) {
            int p;

            SndSepPlaySimple(MENU_SE_CANCEL);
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
                MenuItem_ListNop();
            }
            MenuItem_RefreshHelp(g_TkMenuItemListWindow);
        } else if ((rep & OP_PAD_R1) && pad == OP_PAD_R1) {
            int p;

            SndSepPlaySimple(MENU_SE_CANCEL);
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
                MenuItem_ListNop();
            }
            MenuItem_RefreshHelp(g_TkMenuItemListWindow);
        }
        break;
    case ABILITY_STEP_CLOSE:
        *state = ABILITY_STEP_CLOSE_WAIT;
        /* fallthrough */
    case ABILITY_STEP_CLOSE_WAIT:
        *state = ABILITY_STEP_LEAVE;
        MenuAbility_Step(task, ABILITY_STEP_LEAVE, pad, rep);
        return;
    case ABILITY_STEP_PICKED: {
        MenuListRow *tbl = SYS_TBL;
        int side = TK_TARGET_RIGHT;
        int idx = g_TkMenuItemListWindow->selection * 2 + MENU_GRID(g_TkMenuItemListWindow)->positions[0];
        int kind;

        tbl += idx;
        kind = MenuAbility_CommandTargetMask(tbl->id);

        if (MENU_GRID(g_TkMenuItemListWindow)->positions[0] != 0) {
            side = TK_TARGET_LEFT;
        }
        TkMenuMainFreeWindowGroup(TK_GROUP_DEFAULT);
        MenuItem_OpenTargetWindow(kind, g_TkMenuTargetMode, side);
        *state = ABILITY_STEP_TARGET;
        break;
    }
    case ABILITY_STEP_TARGET_AGAIN:
        TkMenuItemClearTargetWindow();
        /* fallthrough */
    case ABILITY_STEP_TARGET:
    case ABILITY_STEP_TARGET_START:
        *state = ABILITY_STEP_TARGET_WAIT;
        break;
    case ABILITY_STEP_TARGET_WAIT:
        if (g_TkMenuItemTargetWindow->selectionStep > 0) {
            *state = ABILITY_STEP_USE;
        }
        if (g_TkMenuItemTargetWindow->selectionStep < 0) {
            *state = ABILITY_STEP_TARGET_CLOSE;
        }
        break;
    case ABILITY_STEP_USE:
        *state = ABILITY_STEP_USE_NOW;
        /* fallthrough */
    case ABILITY_STEP_USE_NOW: {
        u8 *buf;
        int p = TkMenuGetCurrentPlayer();
        int mp = TkMenuGetMP(p);
        int cost = MsGetRomPlyCommand(g_TkMenuUseItemId, &buf)->action.mpCost;
        int target;

        mp -= cost;
        TkMenuSetMP(p, mp);
        if (MENU_TARGET(g_TkMenuItemTargetWindow)->kind == TK_TARGET_PLAYER) {
            target = TkMenuGetPlayerFromIndex(g_TkMenuItemTargetWindow->selection);
        } else {
            target = TkMenuGetSummonFromIndex(g_TkMenuItemTargetWindow->selection);
        }
        switch (g_TkMenuTargetMode) {
        case TK_EFFECT_HP:
            SndSepPlaySimple(MENU_SE_HEAL);
            MenuAbility_ApplyHeal(target, p);
            break;
        case TK_EFFECT_MP:
            break;
        case TK_EFFECT_HP_MP:
            SndSepPlaySimple(MENU_SE_HEAL);
            MenuAbility_ApplyHeal(target, p);
            break;
        }
        MenuAbility_RefreshList(p);
        if (mp < cost) {
            MenuAbility_Step(task, ABILITY_STEP_TARGET_CLOSE, pad, rep);
            return;
        }
        MenuAbility_CommandTargetMask(g_TkMenuUseItemId);
        MenuAbility_Step(task, ABILITY_STEP_TARGET_AGAIN, pad, rep);
        return;
    }
    case ABILITY_STEP_TARGET_CLOSE:
        TkMenuItemCloseTargetWindow();
        *state = ABILITY_STEP_TARGET_CLOSED;
        break;
    case ABILITY_STEP_TARGET_CLOSED:
        *state = ABILITY_STEP_LIST_AGAIN;
        break;
    case ABILITY_STEP_LEAVE:
        *state = ABILITY_STEP_LEAVE_WAIT;
        /* fallthrough */
    case ABILITY_STEP_LEAVE_WAIT:
        *state = ABILITY_STEP_LEAVE_NOW;
        /* fallthrough */
    case ABILITY_STEP_LEAVE_NOW:
        TkMenuMainSleepMenu(TK_MENU_ABILITY);
        TkMenuMainActiveMenu(TK_MENU_MAIN, 0);
        TOSeqStopScene(TO_SEQ_MENU, g_MenuAbilitySeqScene10);
        break;
    }
}

void TkMenuCtrlAbility(Task *task)
{
    u16 pad;
    u16 rep;

    pad = TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    TkMenuFaceSlideUpdateNop(TK_SWITCH_PLAYER, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    MenuAbility_Step(task, task->control.step, pad, rep);
}
void MenuAbility_DrawStatusPlate(void)
{
    enum { STATUS_PLATE_Y = 49 };
    int player;

    g_MenuAbilityStatusPlateTick++;
    player = TkMenuGetCurrentPlayer();
    if ((TkMenuGetPartyBits() >> player) & 1) {
        TkVU1SyncPath();
        TOMenuOpenPktBuffTmp();
        TODrawBoxXYWHC2(g_TkMn2MainPlatePos.x, g_TkMn2MainPlatePos.y + STATUS_PLATE_Y, MENU_SCREEN_W, g_TkMn2MainPlateHeight, g_TkMn2MainPlateColor0, g_TkMn2MainPlateColor1);
        TOMenuDrawKickTmp();
        TkVU1SyncPath();
    }
    TOMenuDrawStatusPlayerPlate(player, 0, STATUS_PLATE_Y);
}

void MenuAbility_GetLayoutRect(void) {
    TkMn2GetWShopPos();
    TkMn2GetIShopPos();
    TOSeqGetRect(TO_SEQ_MENU, g_MenuAbilitySeqRectAbScroll, &g_TkMenuAbilityListRect[0], &g_TkMenuAbilityListRect[1], &g_TkMenuAbilityListRect[2], &g_TkMenuAbilityListRect[3]);
}


void MenuAbility_OpenWindow(Task *t)
{
    s16 rowCounts[8];
    s16 counts[8];
    int i;

    g_TkMenuItemCursorMode = TK_CURSOR_BLINK;
    t->control.step = ABILITY_STEP_OPEN;
    g_TkMenuItemListWindow = MenuItem_OpenListWindow(TK_LIST_WINDOW_ABILITY);
    TkMenuItemClearListWindow();
    MenuItem_ListNop();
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
    TOSeqInitScene(TO_SEQ_MENU);
    TOSeqStartScene(TO_SEQ_MENU, g_MenuItemSeqScene0);
    TOSeqStartScene(TO_SEQ_MENU, g_MenuAbilitySeqScene10);
}

void TkMenuCloseItemWindows(void) {
    TkMenuItemCloseListWindow();
    TkMenuItemCloseImportantWindow();
    TkMenuItemCloseTargetWindow();
    TkMenuCloseSubCmdWindow();
    TOSeqStopScene(TO_SEQ_MENU, g_MenuAbilitySeqScene10);
}

void MenuAbility_RemoveNop(void) {
}

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuItemProcs PAL_DATA("tk_item") = {
    .update = (int (*)())TkMenuCtrlItem,
    .draw = (int (*)())MenuItem_StepStatusPlateTick,
    .onRegister = (void (*)(V5Proc *, int))MenuItem_InitScreenLayout,
    .activate = (void (*)(V5Proc *, int))MenuItem_Open,
    .sleep = (void (*)(V5Proc *))MenuItem_CloseAllWindows,
    .remove = (void (*)(V5Proc *))MenuItem_ClearScreenX2Flag,
};

V5Proc g_TkMenuAbilityProcs PAL_DATA("tk_ability") = {
    .update = (int (*)())TkMenuCtrlAbility,
    .draw = (int (*)())MenuAbility_DrawStatusPlate,
    .onRegister = (void (*)(V5Proc *, int))MenuAbility_GetLayoutRect,
    .activate = (void (*)(V5Proc *, int))MenuAbility_OpenWindow,
    .sleep = (void (*)(V5Proc *))TkMenuCloseItemWindows,
    .remove = (void (*)(V5Proc *))MenuAbility_RemoveNop,
};
#endif

#ifndef FFX_PARTIAL_EE
/* MenuItem_SortInventory visits these item IDs in display order, using the
 * low 12 bits for its counts. 0xffff ends the scan. */
u16 g_TkMenuItemSortOrder[] PAL_DATA("item_order") = {
    0x2000, 0x2001, 0x2002, 0x2003, 0x2004, 0x2005, 0x2008, 0x2009,
    0x2006, 0x2007, 0x200a, 0x200b, 0x200c, 0x200d, 0x200e, 0x200f,
    0x2010, 0x2011, 0x2012, 0x2013, 0x2014, 0x2015, 0x2016, 0x201a,
    0x201b, 0x201c, 0x201d, 0x201e, 0x201f, 0x2020, 0x2021, 0x2022,
    0x2017, 0x2018, 0x2019, 0x2023, 0x2024, 0x2025, 0x2026, 0x2027,
    0x2028, 0x2029, 0x202a, 0x202b, 0x202c, 0x202d, 0x202e, 0x202f,
    0x2030, 0x2031, 0x2032, 0x2033, 0x2035, 0x2036, 0x2037, 0x2038,
    0x2039, 0x203a, 0x203b, 0x203c, 0x203d, 0x203e, 0x203f, 0x2040,
    0x2041, 0x2043, 0x2044, 0x2042, 0x2045, 0x2046, 0x2047, 0x2048,
    0x2049, 0x204a, 0x204b, 0x204c, 0x204d, 0x204e, 0x204f, 0x2050,
    0x2051, 0x2052, 0x2053, 0x2054, 0x2055, 0x2056, 0x2057, 0x2058,
    0x2059, 0x205a, 0x205b, 0x205c, 0x205d, 0x205e, 0x205f, 0x2060,
    0x2061, 0x2062, 0x2063, 0x2064, 0x2065, 0x2066, 0x2067, 0x2068,
    0x2069, 0x206a, 0x2034, 0x206b, 0x206c, 0x206d, 0x206e, 0x206f,
    0xffff
};
#endif
