/* tu_257 0x2315e8-0x232c88: medium; ~Tk (config/tu_map.tsv) */
/* Customize screen of the main menu: adds an ability to a weapon or armor and pays with items. The first window lists
 * the owned gear, the second the abilities for the chosen piece with the items they need. Gear whose last ability
 * slot is taken, or that is flagged as unchangeable, is refused with a message. After the change the gear gets its
 * new name, and both names are shown if they differ. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_screens.h"
#include "ffx/menu_sound.h"
#include "ffx/inventory_ids.h"

/* The equipment window drives the ability list and both confirmation
 * dialogs. Steps shared with the next frame live in g_MenuKaizouState. */
enum CustomizeStep {
    CUSTOMIZE_START,
    CUSTOMIZE_RESTART_GEAR,
    CUSTOMIZE_SELECT_GEAR,
    CUSTOMIZE_SHOW_GEAR_ERROR,
    CUSTOMIZE_WAIT_GEAR_ERROR,
    CUSTOMIZE_OPEN_ABILITIES,
    CUSTOMIZE_REFRESH_ABILITIES,
    CUSTOMIZE_SELECT_ABILITY,
    CUSTOMIZE_CLOSE_ABILITIES,
    CUSTOMIZE_SHOW_ABILITY_ERROR,
    CUSTOMIZE_WAIT_NOTICE,
    CUSTOMIZE_CONFIRM,
    CUSTOMIZE_WAIT_CHOICE,
    CUSTOMIZE_APPLY
};

enum CustomizeMessage {
    CUSTOMIZE_TOO_FEW_ITEMS = 6,
    CUSTOMIZE_YES = 11,
    CUSTOMIZE_NO = 12,
    CUSTOMIZE_LOCKED = 26,
    CUSTOMIZE_NO_SLOT = 27,
    CUSTOMIZE_ALREADY_PRESENT = 28,
    CUSTOMIZE_CONFLICT = 29,
    CUSTOMIZE_SUCCESS = 30,
    CUSTOMIZE_RENAMED = 31,
    CUSTOMIZE_ASK = 33
};

enum {
    CUSTOMIZE_ROWS = 9,
    CUSTOMIZE_HEIGHT = CUSTOMIZE_ROWS * TK_ROW_HEIGHT,
    CUSTOMIZE_POPUP_LAYER = 4
};

void TkMenuKaizouLoadLayout(void)
{
    TkMn2GetCommonPlate(&g_TkMn2KaizouItemPlate, g_TkMenuKaizouSeqRectKbackplt, g_TkMenuKaizouSeqColShohiplt0, g_TkMenuKaizouSeqColShohiplt1, 0, 0);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKzonmplt, g_TkMenuKaizouIconPos);
    TkMn2SeqGetRect(g_TkMenuKaizouSeqRectKmojiplt1, g_TkMenuKaizouFrameRectA);
    TkMn2SeqGetRect(g_TkMenuKaizouSeqRectKmojiplt2, g_TkMenuKaizouFrameRectB);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKabplt, g_TkMenuKaizouAbilityPos);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKsobiplt, &g_TkMenuKaizouRowsPos);
    TkMn2SeqGetRect(g_TkMenuKaizouSeqRectKscrol, g_TkMenuKaizouScrollBarRect);
    TkMn2SeqGetRect(g_TkMenuKaizouSeqRectKmojiplt3, g_TkMenuKaizouMojiPlate3Rect);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKbackplt, g_TkMn2KaizouReqFrameOfs);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKitmplt, g_TkMn2KaizouReqItemOfs);
    TkMn2SeqGetRect(g_TkMenuKaizouSeqRectKmojiplt4, g_TkMn2KaizouReqMojiPlate4Rect);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKmaru, g_TkMn2KaizouReqIconOfs);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKlshohi, g_TkMn2KaizouReqValueOfs);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKrshohi, g_TkMn2KaizouReqRemainValueOfs);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKsobiplt2, g_TkMenuKaizouWeaponTitlePos);
}

void MenuKaizou_AddAbility(SaveEquipment *equipment, int id) {
    int i;

    for (i = 0; i < equipment->slots; i++) {
        u16 ability = equipment->abilities[i];

        if (ability == 0 || ability == SLOT_EMPTY) {
            equipment->abilities[i] = id;
            break;
        }
    }
    TkMsSetSaveParamAll();
}

void MenuKaizou_BuildItemList(int index)
{
    u8 *name;

    TkMn2BuildItemList_thunk(TK_LIST_KAIZOU, (sptr)MsGetSaveWeapon(g_MenuKaizouWeaponList[index], &name));
}

int MenuEquip_IsSelectable(int id, int viewOnly)
{
    u8 *name[4];
    SaveEquipment *equipment = MsGetSaveWeapon(id, name);

    if (equipment->occupied == 0) {
        return 0;
    }
    if ((equipment->flags >> EQUIPMENT_HIDDEN) & 1) {
        return 0;
    }
    if (viewOnly != 0) {
        return 1;
    }
    /* Both flags bar customization. The menu tests them separately. */
    if ((equipment->flags >> EQUIPMENT_LOCKED) & 1) {
        return 0;
    }
    if ((equipment->flags >> EQUIPMENT_STORY) & 1) {
        return 0;
    }
    return TkMn2IsLastAbilitySlotFree(equipment);
}

extern char g_TkMenuKaizouCloseMsg[];
extern char g_TkMenuKaizouSelCounterFmt[];
extern char g_TkMenuKaizouOkCancelMsg[];
extern char g_TkMenuKaizouSndMsg[];
extern char g_TkMenuKaizouNameBufA[];
extern char g_TkMenuKaizouNameBufB[];
void MenuKaizou_OpenListWindow(int index);
void MenuKaizou_RestartItemList(void);
void TkMenuKaizouCloseWindow2(void);

/* One step of the menu. A step that goes on at once calls the function again; the compiler makes a jump of it. */
static inline void MenuKaizou_Step(Task *window, s32 *state, int step)
{
    u8 *name;

    switch (step) {
    case CUSTOMIZE_START:
        *state = CUSTOMIZE_SELECT_GEAR;
        MenuKaizou_Step(window, state, CUSTOMIZE_SELECT_GEAR);
        return;
    case CUSTOMIZE_RESTART_GEAR:
        TkMenuSetHelpMessage(TkMenuMainHelp(TK_OPTION_KAIZOU));
        TkMenuRestartSelFileWindow(window);
        TMn2SetStatusBGDiff(-TK_STATUS_BG_STEP);
        *state = CUSTOMIZE_SELECT_GEAR;
        MenuKaizou_Step(window, state, CUSTOMIZE_SELECT_GEAR);
        return;
    case CUSTOMIZE_SELECT_GEAR:
        /* EE_PROTO in this file: the original probably had no prototype here: the code keeps $v0 free for an int result. */
        EE_PROTO(int (*)(Task *), TkMenuCtrlSelFileWindow)(window);
        if (window->selectionStep > 0) {
            u8 *message;

            if (MenuEquip_IsSelectable(g_MenuKaizouWeaponList[window->selection], 0) != 0) {
                PLAY_SE(MENU_SE_CURSOR);
                MenuKaizou_Step(window, state, CUSTOMIZE_OPEN_ABILITIES);
                return;
            } else {
                SaveEquipment *equipment;

                PLAY_SE(MENU_SE_ERROR);
                equipment = MsGetSaveWeapon(g_MenuKaizouWeaponList[window->selection], &message);
                if (((equipment->flags >> EQUIPMENT_LOCKED) & 1) || ((equipment->flags >> EQUIPMENT_STORY) & 1)) {
                    message = TOMenuGetSummonMes(CUSTOMIZE_LOCKED);
                } else {
                    message = TOMenuGetSummonMes(CUSTOMIZE_NO_SLOT);
                }
                TkMenuOpenSubCmdWindow(message, 0, 0);
                TOMenuGetYesNoWindow()->layer = CUSTOMIZE_POPUP_LAYER;
                MenuKaizou_Step(window, state, CUSTOMIZE_SHOW_GEAR_ERROR);
                return;
            }
        }
        return;
    case CUSTOMIZE_SHOW_GEAR_ERROR:
        *state = CUSTOMIZE_WAIT_GEAR_ERROR;
        return;
    case CUSTOMIZE_WAIT_GEAR_ERROR: {
        Task *yesNo = TOMenuGetYesNoWindow();

        if (yesNo != 0 && yesNo->selectionStep != 0) {
            EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
            *state = CUSTOMIZE_RESTART_GEAR;
        }
        return;
    }
    case CUSTOMIZE_OPEN_ABILITIES:
        TMn2SetStatusBGDiff(TK_STATUS_BG_STEP);
        MenuKaizou_OpenListWindow(window->selection);
        *state = CUSTOMIZE_SELECT_ABILITY;
        return;
    case CUSTOMIZE_REFRESH_ABILITIES:
        MenuKaizou_RestartItemList();
        MenuKaizou_BuildItemList(window->selection);
        *state = CUSTOMIZE_SELECT_ABILITY;
        return;
    case CUSTOMIZE_SELECT_ABILITY:
        if (g_MenuKaizouItemWindow->selectionStep < 0) {
            *state = CUSTOMIZE_CLOSE_ABILITIES;
            return;
        }
        if (g_MenuKaizouItemWindow->selectionStep != 0) {
            MenuListRow *row = SYS_TBL;
            u8 *message;

            row += g_MenuKaizouItemWindow->selection;
            TkMn2SetMacroParam(1, 0x35, row->id);
            switch (row->b2) {
            case TK_ROW_KAIZOU:
                PLAY_SE(MENU_SE_CURSOR);
                MenuKaizou_Step(window, state, CUSTOMIZE_CONFIRM);
                return;
            case TK_ROW_KAIZOU_TOO_FEW:
                message = TOMenuGetSummonMes(CUSTOMIZE_TOO_FEW_ITEMS);
                break;
            case TK_ROW_KAIZOU_WEAKER:
                message = TOMenuGetSummonMes(CUSTOMIZE_CONFLICT);
                break;
            case TK_ROW_KAIZOU_NO_SLOT:
                message = TOMenuGetSummonMes(CUSTOMIZE_NO_SLOT);
                break;
            case TK_ROW_KAIZOU_PRESENT:
            default:
                message = TOMenuGetSummonMes(CUSTOMIZE_ALREADY_PRESENT);
                break;
            }
            PLAY_SE(MENU_SE_ERROR);
            TkMenuOpenSubCmdWindow(message, 0, 0);
            TOMenuGetYesNoWindow()->layer = CUSTOMIZE_POPUP_LAYER;
            MenuKaizou_Step(window, state, CUSTOMIZE_SHOW_ABILITY_ERROR);
            return;
        }
        return;
    case CUSTOMIZE_CLOSE_ABILITIES:
        TkMn2SeqStopScene(g_TkMenuKaizouSeqScene23);
        TkMenuKaizouCloseWindow2();
        TkMn2InitStatusBG();
        *state = CUSTOMIZE_RESTART_GEAR;
        return;
    case CUSTOMIZE_SHOW_ABILITY_ERROR:
        *state = CUSTOMIZE_WAIT_NOTICE;
        return;
    case CUSTOMIZE_WAIT_NOTICE: {
        Task *yesNo = TOMenuGetYesNoWindow();

        if (yesNo != 0 && yesNo->selectionStep != 0) {
            EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
            *state = CUSTOMIZE_REFRESH_ABILITIES;
        }
        return;
    }
    case CUSTOMIZE_CONFIRM: {
        u8 *message = TOMenuGetSummonMes(CUSTOMIZE_ASK);
        u8 *yes = TOMenuGetSummonMes(CUSTOMIZE_YES);
        u8 *no = TOMenuGetSummonMes(CUSTOMIZE_NO);
        Task *yesNo;

        TkMenuOpenSubCmdWindow(message, yes, no);
        yesNo = TOMenuGetYesNoWindow();
        yesNo->layer = CUSTOMIZE_POPUP_LAYER;
        yesNo->playSound = 0;
        *state = CUSTOMIZE_WAIT_CHOICE;
        return;
    }
    case CUSTOMIZE_WAIT_CHOICE: {
        Task *yesNo = TOMenuGetYesNoWindow();

        if (yesNo->selectionStep < 0) {
            printf(g_TkMenuKaizouCloseMsg);
            printf(g_TkMenuKaizouSelCounterFmt, yesNo->selectionStep);
            EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
            *state = CUSTOMIZE_REFRESH_ABILITIES;
        } else if (yesNo->selectionStep != 0) {
            int selection;

            printf(g_TkMenuKaizouSelCounterFmt, yesNo->selectionStep);
            selection = yesNo->selection;
            TOMenuCloseYesNoWindow();
            if (selection == 0) {
                MenuKaizou_Step(window, state, CUSTOMIZE_APPLY);
                return;
            }
            PLAY_SE(MENU_SE_CURSOR);
            printf(g_TkMenuKaizouOkCancelMsg);
            *state = CUSTOMIZE_REFRESH_ABILITIES;
        }
        return;
    }
    case CUSTOMIZE_APPLY: {
        MenuListRow *row = SYS_TBL;
        BattleUpgrade *upgrade;
        SaveEquipment *equipment;
        u8 *message;

        row += g_MenuKaizouItemWindow->selection;
        upgrade = &TkMn2GetKaizou()[row->b3];
        equipment = MsGetSaveWeapon(g_MenuKaizouWeaponList[g_MenuKaizouWeaponWindow->selection], &name);
        strcpy(g_TkMenuKaizouNameBufA, (char *)name);
        MenuKaizou_AddAbility(equipment, row->id);
        MsSetWeaponName(equipment);
        MsSaveItemUse(upgrade->materialId, -upgrade->amount);
        printf(g_TkMenuKaizouSndMsg);
        SndSepPlaySimple(MENU_SE_CUSTOMIZE);
        MsGetSaveWeapon(g_MenuKaizouWeaponList[g_MenuKaizouWeaponWindow->selection], &name);
        strcpy(g_TkMenuKaizouNameBufB, (char *)name);
        if (strcmp(g_TkMenuKaizouNameBufB, g_TkMenuKaizouNameBufA) == 0) {
            message = TOMenuGetSummonMes(CUSTOMIZE_SUCCESS);
        } else {
            message = TOMenuGetSummonMes(CUSTOMIZE_RENAMED);
        }
        TkMn2SetMacroParam(0, 0, (sptr)g_TkMenuKaizouNameBufA);
        TkMn2SetMacroParam(2, 0, (sptr)g_TkMenuKaizouNameBufB);
        TkMenuOpenSubCmdWindow(message, 0, 0);
        TOMenuGetYesNoWindow()->layer = CUSTOMIZE_POPUP_LAYER;
        *state = CUSTOMIZE_WAIT_NOTICE;
        return;
    }
    default:
        return;
    }
}

void UpdateGearCustomizationMenuState(Task *window)
{
    TkMn2CalcStatusBGRatio();
    MenuKaizou_Step(window, &g_MenuKaizouState, g_MenuKaizouState);
}
int MenuKaizou_WeaponOwner(Task *window)
{
    u8 *name;
    SaveEquipment *equipment = MsGetSaveWeapon(g_MenuKaizouWeaponList[window->selection], &name);

    if (equipment->occupied == 0) {
        return -1;
    }
    return equipment->owner;
}

void MenuKaizou_DrawStatusBG(int level)
{
    int alpha = level >> 5;
    u32 color0;
    u32 color1;

    alpha <<= 24;
    if (alpha) {
        color0 = (g_TkMn2StatusBGColor0 & 0xFFFFFF) | alpha;
        color1 = (g_TkMn2StatusBGColor1 & 0xFFFFFF) | alpha;
        TkMn2DrawRect(0, g_TkMenuKaizouIconPosY, MENU_SCREEN_W, MENU_SCREEN_H - g_TkMenuKaizouIconPosY, color0, color1);
    }
}


void MenuKaizou_DrawRow(Task *window, int x, int y, int index, int mode)
{
    u8 *name[4];
    SaveEquipment *equipment;
    int dim;

    if (mode == TK_WIPE_STATIC) {
        y -= window->transition / 128;
    }
    if (index < 0 || index >= (u16)window->itemCount) {
        return;
    }
    TkMn2DrawShapeByKind(x, y, TK_PLATE_GEAR);
    TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], TK_SHAPE_ROW_ICON);
    equipment = MsGetSaveWeapon(g_MenuKaizouWeaponList[index], name);
    if (equipment->occupied == 0) {
        return;
    }
    if ((equipment->flags >> EQUIPMENT_HIDDEN) & 1) {
        return;
    }
    dim = MenuEquip_IsSelectable(g_MenuKaizouWeaponList[index], 0) == 0;
    TkMn2DrawMenuWeapon(g_MenuKaizouWeaponList[index], x, y, dim);
}

void MenuKaizou_DrawRows(Task *window, int mode, int firstRow, int x, int y)
{
    int i;

    x += g_TkMenuKaizouRowsPos.x;
    y += g_TkMenuKaizouRowsPos.y;
    for (i = -1; i <= CUSTOMIZE_ROWS; i++) {
        MenuKaizou_DrawRow(window, x, y, i + firstRow, mode);
        TkMn2DrawKickSyncPacket2();
        y += TK_ROW_HEIGHT;
    }
}


void MenuKaizou_DrawWeaponAbilities(int index)
{
    u8 *name[4];
    SaveEquipment *equipment = MsGetSaveWeapon(g_MenuKaizouWeaponList[index], name);
    int x;
    int y;
    int slot;

    if (equipment->occupied == 0) {
        return;
    }
    x = g_TkMenuKaizouAbilityPos[0];
    y = g_TkMenuKaizouAbilityPos[1];
    for (slot = 0; slot < equipment->slots; slot++, y += TK_ROW_HEIGHT) {
        TkMn2DrawShapeByKind(x, y, TK_PLATE_ABILITY);
        TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], TK_SHAPE_ROW_ICON);
    }
    x = g_TkMenuKaizouAbilityPos[0];
    y = g_TkMenuKaizouAbilityPos[1];
    for (slot = 0; slot < 4; slot++, y += TK_ROW_HEIGHT) {
        u16 id = equipment->abilities[slot];

        if (id != 0 && id != SLOT_EMPTY) {
            TkMenuDrawMenuAbility(id, x, y, 0);
        }
    }
}

void MenuKaizou_DrawCursor(Task *window, int x, int y)
{
    TkMn2DrawHandCursor(x, y + (window->selection - window->firstRow) * TK_ROW_HEIGHT, 0);
}

void MenuKaizou_Draw(Task *window)
{
    s16 y;

    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMenuGetCurrentPlayer();
    y = g_TkMenuKaizouRowsPos.y;
    if (window->firstRow == window->targetRow) {
        TkMn2DrawScissorWipeY(y, CUSTOMIZE_HEIGHT, TK_WIPE_STATIC, window->transition);
        MenuKaizou_DrawRows(window, TK_WIPE_STATIC, window->firstRow, 0, -TK_ROW_HEIGHT);
    } else {
        TkMn2DrawScissorWipeY(y, CUSTOMIZE_HEIGHT, TK_WIPE_OUT, window->transition);
        MenuKaizou_DrawRows(window, TK_WIPE_OUT, window->firstRow, 0, -TK_ROW_HEIGHT);
        TkMn2DrawScissorWipeY(y, CUSTOMIZE_HEIGHT, TK_WIPE_IN, window->transition);
        MenuKaizou_DrawRows(window, TK_WIPE_IN, window->targetRow, 0,
                            -(window->transition * CUSTOMIZE_HEIGHT) / TK_WIPE_FULL - TK_ROW_HEIGHT);
    }
    TkMn2DrawScissorClear();
    y = g_TkMenuKaizouRowsPos.y;
    MenuKaizou_DrawCursor(window, g_TkMenuKaizouRowsPos.x + 0xC, y + 1);
    TkMn2DrawVertBar(g_TkMenuKaizouScrollBarRect[0], g_TkMenuKaizouScrollBarRect[1], g_TkMenuKaizouScrollBarRect[2], g_TkMenuKaizouScrollBarRect[3], window->firstRow, window->extent, (u16)window->itemCount);
    TkMn2DrawSheetCellPlate(g_TkMenuKaizouFrameRectB[0], g_TkMenuKaizouFrameRectB[1], 7);
    TkMn2DrawSheetCellPlate(g_TkMenuKaizouFrameRectA[0], g_TkMenuKaizouFrameRectA[1], 6);
    MenuKaizou_DrawStatusBG(TkMn2GetStatusBG());
    MenuKaizou_DrawWeaponAbilities(window->selection);
    TkMn2DrawChrStatusPlate(g_TkMenuKaizouIconPos[0], g_TkMenuKaizouIconPos[1], MenuKaizou_WeaponOwner(window));
    TkMn2DrawKickSyncPacket();
}

int MenuKaizou_WindowCanClose(Task *window) { return 1; }

void MenuKaizou_ResetState(Task *window) {
    g_MenuKaizouState = CUSTOMIZE_START;
}

int MenuKaizou_IsSelectable(Task *window, int index, int action) {
    return MenuEquip_IsSelectable(g_MenuKaizouWeaponList[index], 1) != 0;
}

void MenuKaizou_OpenWindow(void)
{
    Task *window = TkMenuMainAllocWindow();

    window->layer = 1;
    window->selection = 0;
    window->firstRow = 0;
    window->targetRow = 0;
    window->onRegister = MenuKaizou_ResetState;
    window->update = UpdateGearCustomizationMenuState;
    window->draw = MenuKaizou_Draw;
    window->canClose = MenuKaizou_WindowCanClose;
    window->control.check = MenuKaizou_IsSelectable;
    window->owner = 1;
    window->requiredSelections = 1;
    window->itemCount = g_MenuKaizouWeaponCount;
    window->group = TK_GROUP_SUBMENU;
    window->playSound = 0;
    window->extent = CUSTOMIZE_ROWS;
    TkMenuMainRegistWindow(window);
    g_MenuKaizouWeaponWindow = window;
}

void MenuKaizou_RestartWeaponList(void) {
    if (g_MenuKaizouWeaponWindow) {
        TkMenuRestartSelFileWindow(g_MenuKaizouWeaponWindow);
    }
}

void TkMenuKaizouCloseWindow(void) {
    if (g_MenuKaizouWeaponWindow) {
        g_MenuKaizouWeaponWindow->closeRequested = 1;
        g_MenuKaizouWeaponWindow = 0;
    }
}

void MenuKaizou_ListWindowCtrl(Task *window) {
    TkMenuCtrlSelFileWindow(window);
    TkMn2DrawSelItemsHelp(window);
}

int MenuKaizou_ItemUsable(Task *window, int index, int action)
{
    MenuListRow *row = SYS_TBL;

    row += index;
    return row->b3 != SLOT_EMPTY;
}
void MenuKaizou_DrawWeaponTitle(int x, int y, int index)
{
    u8 *name[4];

    MsGetSaveWeapon(g_MenuKaizouWeaponList[index], name);
    TkMn2DrawShapeByKind(x, y, TK_PLATE_GEAR);
    TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], TK_SHAPE_ROW_ICON);
    TkMn2DrawMesL(x + 0x1D, y + 1, name[0], 0);
}

void MenuKaizouItem_DrawRow(Task *window, int x, int y, int index, int mode)
{
    if (mode == TK_WIPE_STATIC) {
        y -= window->transition / 128;
    }
    if (index >= 0 && index < (u16)window->itemCount) {
        MenuListRow *row = SYS_TBL;

        row += index;
        TkMn2DrawShapeByKind(x, y, TK_PLATE_ABILITY);
        TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], TK_SHAPE_ROW_ICON);
        if (row->b3 != SLOT_EMPTY) {
            int dim;
            int type = row->b2;

            dim = 1;
            if (type >= 9) {
                dim = 0;
                if (type != TK_ROW_KAIZOU) {
                    dim = 1;
                    __asm__(""); /* DEBT(ORDER): without this branch gcc selects the result with sltu, or movz for switch. */
                }
            }
            TkMenuDrawMenuAbility(row->id, x, y, dim);
        }
    }
}

void MenuKaizouItem_DrawCursor(Task *window, int x, int y)
{
    TkMn2DrawHandCursor(x, y + (window->selection - window->firstRow) * TK_ROW_HEIGHT, 0);
}

void MenuKaizouItem_DrawRows(Task *window, int mode, int firstRow, int x, int y)
{
    int i;

    x += g_TkMenuKaizouRowsPos.x;
    y += g_TkMenuKaizouRowsPos.y;
    for (i = -1; i <= CUSTOMIZE_ROWS; i++) {
        MenuKaizouItem_DrawRow(window, x, y, i + firstRow, mode);
        TkMn2DrawKickSyncPacket2();
        y += TK_ROW_HEIGHT;
    }
}


void DrawGearCustomizationMenu(Task *window)
{
    MenuListRow *list = SYS_TBL;
    MenuListRow *row;
    int item, cost;
    int y;

    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    row = &list[window->selection];
    if (row->b3 != SLOT_EMPTY) {
        BattleUpgrade *upgrade = &TkMn2GetKaizou()[row->b3];
        item = upgrade->materialId;
        cost = upgrade->amount;
    } else {
        item = -1;
        cost = 100;
    }
    if (item >= 0) {
        TkMn2ItemRequireWindow(g_TkMn2KaizouItemPlate.rect[0], g_TkMn2KaizouItemPlate.rect[1], item, cost, 0);
        TkMn2DrawSheetCellPlate(g_TkMenuKaizouMojiPlate3Rect[0], g_TkMenuKaizouMojiPlate3Rect[1], 0x10);
    }
    TkMenuGetCurrentPlayer();
    TkMn2DrawSheetCellPlate(g_TkMenuKaizouFrameRectA[0], g_TkMenuKaizouFrameRectA[1], 7);
    y = g_TkMenuKaizouRowsPos.y;
    if (window->firstRow == window->targetRow) {
        TkMn2DrawScissorWipeY(y, CUSTOMIZE_HEIGHT, TK_WIPE_STATIC, window->transition);
        MenuKaizouItem_DrawRows(window, TK_WIPE_STATIC, window->firstRow, 0, -TK_ROW_HEIGHT);
    } else {
        TkMn2DrawScissorWipeY(y, CUSTOMIZE_HEIGHT, TK_WIPE_OUT, window->transition);
        MenuKaizouItem_DrawRows(window, TK_WIPE_OUT, window->firstRow, 0, -TK_ROW_HEIGHT);
        TkMn2DrawScissorWipeY(y, CUSTOMIZE_HEIGHT, TK_WIPE_IN, window->transition);
        MenuKaizouItem_DrawRows(window, TK_WIPE_IN, window->targetRow, 0,
                                -(window->transition * CUSTOMIZE_HEIGHT) / TK_WIPE_FULL - TK_ROW_HEIGHT);
    }
    TkMn2DrawScissorClear();
    y = g_TkMenuKaizouRowsPos.y;
    MenuKaizouItem_DrawCursor(window, g_TkMenuKaizouRowsPos.x + 0xC, y + 1);
    TkMn2DrawVertBar(g_TkMenuKaizouScrollBarRect[0], g_TkMenuKaizouScrollBarRect[1], g_TkMenuKaizouScrollBarRect[2], g_TkMenuKaizouScrollBarRect[3], window->firstRow, window->extent, (u16)window->itemCount);
    MenuKaizou_DrawWeaponTitle(g_TkMenuKaizouWeaponTitlePos[0], g_TkMenuKaizouWeaponTitlePos[1], g_MenuKaizouWeaponWindow->selection);
    TkMn2DrawKickSyncPacket();
}

int MenuKaizou_ListWindowCanClose(Task *window) { return 1; }

void MenuKaizou_ListWindowInit(Task *window) { window->state = 0; }

void MenuKaizou_OpenListWindow(int index)
{
    Task *window = TkMenuMainAllocWindow();

    MenuKaizou_BuildItemList(index);
    MENU_RAW(window)->words[0] = index;
    window->layer = 3;
    window->selection = 0;
    window->firstRow = 0;
    window->targetRow = 0;
    window->onRegister = MenuKaizou_ListWindowInit;
    window->update = MenuKaizou_ListWindowCtrl;
    window->draw = DrawGearCustomizationMenu;
    window->canClose = MenuKaizou_ListWindowCanClose;
    window->control.check = MenuKaizou_ItemUsable;
    window->owner = 2;
    window->requiredSelections = 1;
    window->itemCount = TkMn2GetListCount();
    window->group = TK_GROUP_SUBMENU;
    window->playSound = 0;
    window->extent = CUSTOMIZE_ROWS;
    TkMenuMainRegistWindow(window);
    TkMn2SeqStartScene(g_TkMenuKaizouSeqScene23);
    g_MenuKaizouItemWindow = window;
}

void MenuKaizou_RestartItemList(void) {
    if (g_MenuKaizouItemWindow) {
        TkMenuRestartSelFileWindow(g_MenuKaizouItemWindow);
    }
}

void TkMenuKaizouCloseWindow2(void) {
    if (g_MenuKaizouItemWindow) {
        g_MenuKaizouItemWindow->closeRequested = 1;
        g_MenuKaizouItemWindow = 0;
    }
}

/* The screen controller closes in one pass. The equipment window runs
 * the separate CustomizeStep state machine while the screen is active. */
enum CustomizeScreenStep {
    GEAR_OPEN,
    GEAR_WAIT,
    GEAR_CLOSE,
    GEAR_LEAVE,
    GEAR_RETURN_TO_MAIN
};

void TkMenuCtrlKaizou(V5Proc *menu)
{
    s32 *state = &menu->state;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    switch (*state) {
    case GEAR_OPEN:
        MenuKaizou_OpenWindow();
        *state = GEAR_WAIT;
        /* fall through */
    case GEAR_WAIT:
        if (g_MenuKaizouWeaponWindow->selectionStep < 0) {
            *state = GEAR_CLOSE;
        }
        break;
    case GEAR_CLOSE:
        *state = GEAR_LEAVE;
        /* fall through */
    case GEAR_LEAVE:
        *state = GEAR_RETURN_TO_MAIN;
        /* fall through */
    case GEAR_RETURN_TO_MAIN:
        TkMenuMainSleepMenu(TK_MENU_KAIZOU);
        TkMenuMainActiveMenu(TK_MENU_MAIN, 0);
        break;
    }
}

void MenuKaizou_DrawEmptyPacket(void) { TkVU1SyncPath_thunk(); TkMn2DrawInitPacket(); TkMn2DrawKickSyncPacket(); }

void MenuKaizou_InitScene(void) { TkMenuKaizouLoadLayout(); }


void MenuKaizou_InitList(V5Proc *menu, int arg)
{
    s32 count;
    u8 *name;
    int i;

    menu->state = GEAR_OPEN;
    g_MenuKaizouWeaponList = MsGetSaveWeaponList(-1, -1, 0, &count);
    for (i = count - 1; i > 0; i--) {
        if (MsGetSaveWeapon(g_MenuKaizouWeaponList[i], &name)->occupied != 0) {
            i++;
            break;
        }
    }
    g_MenuKaizouWeaponCount = i;
    TkMn2InitStatusBG();
    TkMn2SeqStartScene(g_TkMenuKaizouSeqScene0);
    TkMn2SeqStartScene(g_TkMenuKaizouSeqScene21);
}

void MenuKaizou_Exit(void) {
    TkMsSetSaveParamAll();
    TkMenuKaizouCloseWindow();
    AtelRegistCallbackQue2(0, TkMn2ArmsRefreshArms, g_TkMenuKaizouModelQueueName);
    TkMn2InitStatusBG();
    TkMn2SeqStopScene(g_TkMenuKaizouSeqScene0);
    TkMn2SeqStopScene(g_TkMenuKaizouSeqScene21);
    TkMn2SeqStopScene(g_TkMenuKaizouSeqScene23);
}

void MenuKaizou_RemoveNop(void) {
}

int func_00232C80(void) { return 1; }

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuKaizouProcs PAL_DATA("tk_kaizou") = {
    .update = (int (*)())TkMenuCtrlKaizou,
    .draw = (int (*)())MenuKaizou_DrawEmptyPacket,
    .onRegister = (void (*)(V5Proc *, int))MenuKaizou_InitScene,
    .activate = MenuKaizou_InitList,
    .sleep = (void (*)(V5Proc *))MenuKaizou_Exit,
    .remove = (void (*)(V5Proc *))MenuKaizou_RemoveNop,
};
#endif

#ifndef FFX_PARTIAL_EE
/* TkMenuKaizouLoadLayout uses four shorts per rectangle and two per offset. */
s16 g_TkMn2KaizouReqFrameOfs[2] PAL_DATA("kaizou_frame") = { 0 };
FlagRec g_TkMn2KaizouItemPlate PAL_DATA("kaizou_item_plate") = { 0 };
s16 g_TkMn2KaizouReqItemOfs[2] PAL_DATA("kaizou_item") = { 0 };
s16 g_TkMn2KaizouReqMojiPlate4Rect[4] PAL_DATA("kaizou_text4") = { 0 };
s16 g_TkMn2KaizouReqIconOfs[2] PAL_DATA("kaizou_icon") = { 0 };
s16 g_TkMenuKaizouMojiPlate3Rect[4] PAL_DATA("kaizou_text3") = { 0 };
s16 g_TkMn2KaizouReqValueOfs[2] PAL_DATA("kaizou_value") = { 0 };
s16 g_TkMn2KaizouReqRemainValueOfs[2] PAL_DATA("kaizou_remain") = { 0 };
#endif
