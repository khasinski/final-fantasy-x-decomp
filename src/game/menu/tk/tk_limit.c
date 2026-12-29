/* tu_256 0x22fb30-0x2315e8: high; ~Tk (config/tu_map.tsv) */
/* Overdrive screen of the main menu. One list shows the overdrives of the current character, the other sets the
 * overdrive mode among the modes already learned; L1 and R1 change the character, and the cursor of each list is kept
 * per character. The file also has the general control for two-column lists, which the sell list of the item shop
 * uses too, and the function that shows the help text of the selected row. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_screens.h"
#include "ffx/menu_popup.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/particle_entry.h"
#include "ffx/op_pad.h"
#include "ffx/battle_ids.h"
#include "ffx/menu_sound.h"

/* Two-column list shared by the Overdrive menu and the item shop. */
enum SelectionStep {
    SELECT_INIT,
    SELECT_RESTART,
    SELECT_WAIT_INPUT,
    SELECT_INPUT,
    SELECT_START_ROW_UP,
    SELECT_ROW_UP,
    SELECT_START_PAGE_UP,
    SELECT_PAGE_UP,
    SELECT_START_ROW_DOWN,
    SELECT_ROW_DOWN,
    SELECT_START_PAGE_DOWN,
    SELECT_PAGE_DOWN,
    SELECT_ACCEPT,
    SELECT_ACCEPTED,
    SELECT_CANCEL,
    SELECT_CANCELLED
};

enum {
    LIST_VISIBLE_ROWS = 7,
    LIST_HEIGHT = LIST_VISIBLE_ROWS * TK_ROW_HEIGHT,
    LIST_ROW_STEP = TK_WIPE_FULL / 5,
    LIST_PAGE_STEP = TK_WIPE_FULL / 15,
    MODE_TEXT_BASE = 0x1033 /* Menu1 rows 51..70 follow BattleOverdriveMode */
};

char *AtelGetSummonNameforFinalBattleSelector(int id);

void MenuLimit_WindowDraw(Task *window);
extern s32 g_TkMenuLimitScrolls[16]; /* of the overdrive window, for a player */
extern s32 g_TkMenuLimitCursors[16];

void MenuLimit_LoadLayout(void)
{
    TkMn2SeqGetPos(g_TkMenuLimitSeqPos4nameplt, g_TkMenuLimitIconPos);
    TkMn2SeqGetRect(g_TkMenuLimitSeqRect2lgplt, g_TkMenuLimitPageRect);
    TkMn2GetCommonPlate(&g_TkMenuLimitWindowPlate, g_TkMenuLimitSeqRectLwplt, g_TkMenuLimitSeqColLwplt0, g_TkMenuLimitSeqColLwplt1, 0, 0);
    TkMn2SeqGetPos(g_TkMenuLimitSeqPos2llplt, g_TkMenuSelListRowPos);
    TkMn2SeqGetPos(g_TkMenuLimitSeqPos2lrplt, g_TkMenuSelListRightColPos);
    TkMn2SeqGetRect(g_TkMenuLimitSeqRectLscroll, g_TkMenuSelListScrollBarRect);
    TkMn2SeqGetRect(g_TkMenuLimitSeqRectLmojiplt, g_TkMenuLimitFrameRect);
}

void TkMn2DrawSelItemsHelp(Task *window)
{
    MenuListRow *row;
    u8 *help = 0;

    if (window->selection < (u16)window->itemCount) {
        row = SYS_TBL;
        row += window->selection;
        switch (row->b2) {
        case TK_ROW_ITEM:
            if (row->id != 0) {
                help = TkMn2GetItemHelp(row->id);
            }
            break;
        case TK_ROW_KAIZOU:
        case TK_ROW_KAIZOU_PRESENT:
        case 13:
        case TK_ROW_KAIZOU_TOO_FEW:
        case TK_ROW_KAIZOU_WEAKER:
        case TK_ROW_KAIZOU_NO_SLOT:
            if (row->id != 0) {
                help = TkMn2GetAbilityHelp(row->id);
            }
            break;
        case TK_ROW_NORMAL:
        case TK_ROW_GROW:
        case TK_ROW_GROW_LEARNED:
        case TK_ROW_GROW_LOCKED:
        case TK_ROW_GROW_TOO_FEW:
            if (row->id != 0) {
                help = TkMn2GetCommandHelp(row->id);
            }
            break;
        case TK_ROW_SUMMON:
            if (row->id != BTL_MAGUS_FIRST) {
                help = MsGetMenuChrInfo(row->id, 0);
            } else {
                help = TkMn2GetCommandHelp(BTL_CMD_MAGUS_SISTERS);
            }
            break;
        case TK_ROW_OVERDRIVE_MODE:
            help = TkMenuMenu1Help(row->id + MODE_TEXT_BASE);
            break;
        }
    }
    TkMenuSetHelpMessage(help);
}


void TkMn2CtrlSelItemsWindow(Task *window)
{
    Task *t = window;
    s32 *statep = &t->state;
    u16 pad = TOMenuGetControlPad();
    u16 rep = TOMenuGetControlPadRep();
    u16 trg = TOMenuGetControlPadTrg();
    int state = t->state;

loop:
    switch (state) {
    case SELECT_INIT:
    case SELECT_RESTART:
        TkMn2DrawSelItemsHelp(window);
        *statep = SELECT_WAIT_INPUT;
        break;
    case SELECT_WAIT_INPUT:
        TkMenuSetPlayerSwitchEnabled(1);
        if (((trg & rep) & 0xFFFF) == 0) {
            break;
        }
        *statep = SELECT_INPUT;
        /* fall through */
    case SELECT_INPUT: {
        int row = t->selection >> 1;
        int maxrow = ((u16)t->itemCount + 1) >> 1;

        if (trg & OP_PAD_CIRCLE) {
            if (t->control.check != 0) {
                int r = t->control.check(t, t->selection, t->selectionStep);
                if (r < 0) {
                    break;
                }
                if (r == 0) {
                    SndSepPlaySimple(MENU_SE_ERROR);
                    break;
                }
            }
            if (t->playSound != 0) {
                SndSepPlaySimple(MENU_SE_CURSOR);
            }
            *statep = SELECT_ACCEPT;
            break;
        }
        if (trg & OP_PAD_CROSS) {
            /* EE_PROTO in this file: the original probably had no prototype here: the code keeps $v0 free for an int result. */
            PLAY_SE(MENU_SE_CANCEL);
            *statep = SELECT_CANCEL;
            break;
        }
        if (trg & OP_PAD_LEFT) {
            if (!(t->selection & 1)) {
                break;
            }
            PLAY_SE(MENU_SE_CURSOR);
            t->selection &= ~1;
            TkMn2DrawSelItemsHelp(window);
            break;
        }
        if (trg & OP_PAD_RIGHT) {
            if (t->selection & 1) {
                break;
            }
            if (t->selection < (u16)t->itemCount - 1) {
                t->selection |= 1;
            } else {
                if (row == 0) {
                    break;
                }
                t->selection -= 1;
            }
            SndSepPlaySimple(MENU_SE_CURSOR);
            TkMn2DrawSelItemsHelp(window);
            break;
        }
        if ((rep & OP_PAD_L2) && pad == OP_PAD_L2 && row > 0) {
            int dst = t->firstRow - t->extent;
            if (dst < 0) {
                dst = 0;
            }
            if (dst == t->firstRow) {
                break;
            }
            t->targetRow = dst;
            SndSepPlaySimple(MENU_SE_CURSOR);
            TkMenuSetPlayerSwitchEnabled(0);
            state = SELECT_START_PAGE_UP;
        } else if ((rep & OP_PAD_R2) && pad == OP_PAD_R2 && row < maxrow - 1) {
            int lim = maxrow - t->extent;
            int dst = t->firstRow + t->extent;
            if (dst >= lim) {
                dst = lim;
                if (dst < 0) {
                    dst = 0;
                }
            }
            if (dst == t->firstRow) {
                break;
            }
            t->targetRow = dst;
            SndSepPlaySimple(MENU_SE_CURSOR);
            TkMenuSetPlayerSwitchEnabled(0);
            state = SELECT_START_PAGE_DOWN;
        } else if ((rep & OP_PAD_UP) && row > 0) {
            row--;
            PLAY_SE(MENU_SE_CURSOR);
            t->selection -= 2;
            TkMn2DrawSelItemsHelp(window);
            if (row >= t->firstRow) {
                break;
            }
            TkMenuSetPlayerSwitchEnabled(0);
            state = SELECT_START_ROW_UP;
        } else if ((rep & OP_PAD_DOWN) && row < maxrow - 1) {
            SndSepPlaySimple(MENU_SE_CURSOR);
            if (t->selection < (u16)t->itemCount - 2) {
                t->selection += 2;
                row++;
            } else {
                t->selection += 1;
                row++;
            }
            TkMn2DrawSelItemsHelp(window);
            if (row < t->firstRow + t->extent) {
                break;
            }
            TkMenuSetPlayerSwitchEnabled(0);
            state = SELECT_START_ROW_DOWN;
        } else {
            break;
        }
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
    case SELECT_START_ROW_UP:
        t->transition = TK_WIPE_FULL;
        *statep = SELECT_ROW_UP;
        t->targetRow = t->firstRow = t->firstRow - 1;
        trg = 0;
        /* fall through */
    case SELECT_ROW_UP:
        t->transition -= LIST_ROW_STEP;
        if (t->transition <= 0 || (trg & OP_PAD_UP)) {
            trg = 0;
            t->transition = 0;
            t->selection -= (t->firstRow - t->targetRow) * 2;
            t->firstRow = t->targetRow;
            TkMn2DrawSelItemsHelp(window);
            TkMenuSetPlayerSwitchEnabled(1);
            *statep = SELECT_INPUT;
            state = SELECT_INPUT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case SELECT_START_PAGE_UP:
        t->transition = TK_WIPE_FULL;
        *statep = SELECT_PAGE_UP;
        /* fall through */
    case SELECT_PAGE_UP:
        t->transition -= LIST_PAGE_STEP;
        if (t->transition <= 0) {
            trg = 0;
            t->transition = 0;
            t->selection -= (t->firstRow - t->targetRow) * 2;
            t->firstRow = t->targetRow;
            TkMn2DrawSelItemsHelp(window);
            TkMenuSetPlayerSwitchEnabled(1);
            *statep = SELECT_INPUT;
            state = SELECT_INPUT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case SELECT_START_ROW_DOWN:
        t->transition = -TK_WIPE_FULL;
        *statep = SELECT_ROW_DOWN;
        t->targetRow = t->firstRow = t->firstRow + 1;
        trg = 0;
        /* fall through */
    case SELECT_ROW_DOWN:
        t->transition += LIST_ROW_STEP;
        if (t->transition >= 0 || (trg & OP_PAD_DOWN)) {
            t->transition = 0;
            t->selection += (t->targetRow - t->firstRow) * 2;
            t->firstRow = t->targetRow;
            TkMn2DrawSelItemsHelp(window);
            if (t->selection >= (u16)t->itemCount) {
                t->selection = (u16)t->itemCount - 1;
            }
            trg = 0;
            TkMenuSetPlayerSwitchEnabled(1);
            *statep = SELECT_INPUT;
            state = SELECT_INPUT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case SELECT_START_PAGE_DOWN:
        t->transition = -TK_WIPE_FULL;
        *statep = SELECT_PAGE_DOWN;
        /* fall through */
    case SELECT_PAGE_DOWN:
        t->transition += LIST_PAGE_STEP;
        if (t->transition >= 0) {
            t->transition = 0;
            t->selection += (t->targetRow - t->firstRow) * 2;
            t->firstRow = t->targetRow;
            if (t->selection >= (u16)t->itemCount) {
                t->selection = (u16)t->itemCount - 1;
            }
            trg = 0;
            TkMn2DrawSelItemsHelp(window);
            TkMenuSetPlayerSwitchEnabled(1);
            *statep = SELECT_INPUT;
            state = SELECT_INPUT;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case SELECT_ACCEPT:
        t->results[t->selectionStep] = t->selection;
        t->selectionStep++;
        *statep = SELECT_ACCEPTED;
        break;
    case SELECT_CANCEL:
        t->selectionStep--;
        *statep = SELECT_CANCELLED;
        break;
    case SELECT_ACCEPTED:
    case SELECT_CANCELLED:
    default:
        break;
    }
}

void TkMenuRestartWindow(Task *window) {
    if (window != 0) {
        window->selectionStep = 0;
        window->state = SELECT_RESTART;
    }
}

void MenuLimit_ModeWindowCtrl(Task *window) {
    if (window->selectionStep == 0) {
        TkMn2CtrlSelItemsWindow(window);
    }
}


void MenuSelList_DrawRow(Task *list, int x, int y, int index, int mode)
{
    MenuListRow *rows = SYS_TBL;
    MenuListRow *row;

    if (mode == TK_WIPE_STATIC) {
        y -= list->transition / 128;
    }
    if (index < 0 || index >= (u16)list->itemCount) {
        return;
    }
    TkMn2DrawShapeByKind(x, y, TK_PLATE_ABILITY);
    TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], TK_SHAPE_ROW_ICON);
    row = &rows[index];
    if (row->b3 != 0) {
        u8 *text;
        switch (row->b2) {
        case TK_ROW_NORMAL:
            TkMenuDrawMenuCommand(row->id, x, y, 0);
            break;
        case TK_ROW_SUMMON:
            text = (u8 *)AtelGetSummonNameforFinalBattleSelector(row->id);
            TkMn2DrawMesL(x + 0xC, y + 1, text, 0);
            break;
        case TK_ROW_OVERDRIVE_MODE:
            text = TkMenuMenu1Mes(row->id + MODE_TEXT_BASE);
            TkMn2DrawMesL(x + 0x1D, y + 1, text, 0);
            break;
        }
    }
}

void MenuSelList_DrawRows(Task *list, int mode, int page, int x, int y)
{
    int i;
    int right = page * 2 - 1;
    int left = page * 2 - 2;

    y += g_TkMenuSelListRowPos[1];
    /* One extra row on each side stays clipped until the list scrolls. */
    for (i = 0; i < LIST_VISIBLE_ROWS + 2; i++) {
        MenuSelList_DrawRow(list, x + g_TkMenuSelListRowPos[0], y, left, mode);
        left += 2;
        MenuSelList_DrawRow(list, x + g_TkMenuSelListRightColPos[0], y, right, mode);
        TkMn2DrawKickSyncPacket2();
        y += TK_ROW_HEIGHT;
        right += 2;
    }
}

void MenuSelList_DrawCursor(Task *list, int dx, int dy)
{
    int x;
    int y = g_TkMenuSelListRightColPos[1] + dy + ((list->selection >> 1) - list->firstRow) * TK_ROW_HEIGHT;

    if (list->selection & 1) {
        x = dx + g_TkMenuSelListRightColPos[0];
    } else {
        x = dx + g_TkMenuSelListRowPos[0];
    }
    TkMn2DrawHandCursor(x, y, 0);
}

void MenuSelList_DrawList(Task *list, s32 unused)
{
    s16 y = g_TkMenuSelListRightColPos[1];

    if (list->firstRow == list->targetRow) {
        TkMn2DrawScissorWipeY(y, LIST_HEIGHT, TK_WIPE_STATIC, list->transition);
        MenuSelList_DrawRows(list, TK_WIPE_STATIC, list->firstRow, 0, -TK_ROW_HEIGHT);
    } else {
        TkMn2DrawScissorWipeY(y, LIST_HEIGHT, TK_WIPE_OUT, list->transition);
        MenuSelList_DrawRows(list, TK_WIPE_OUT, list->firstRow, 0, -TK_ROW_HEIGHT);
        TkMn2DrawScissorWipeY(y, LIST_HEIGHT, TK_WIPE_IN, list->transition);
        MenuSelList_DrawRows(list, TK_WIPE_IN, list->targetRow, 0,
                             -(list->transition * LIST_HEIGHT) / TK_WIPE_FULL - TK_ROW_HEIGHT);
    }
    TkMn2DrawScissorClear();
    TkMn2DrawVertBar(g_TkMenuSelListScrollBarRect[0], g_TkMenuSelListScrollBarRect[1], g_TkMenuSelListScrollBarRect[2], g_TkMenuSelListScrollBarRect[3], list->firstRow, list->extent,
                  ((u16)list->itemCount + 1) >> 1);
    if (list->selectionStep >= 0) {
        MenuSelList_DrawCursor(list, 0xC, 1);
    }
}

void MenuLimit_WindowDraw(Task *window)
{
    union {
        u8 *tableBase;
        u8 *text;
    } scratch;
    int width;
    int player = TkMenuGetCurrentPlayer();
    MenuCommandEntry *command = MsMenuStatusNum(0, &scratch.tableBase);

    command += TkMenuGetCommandOffset(command, 5, player, 0x48);
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    if (window->data.learn.active != 0) {
        TkMn2DrawRectPlate(&g_TkMenuLimitWindowPlate);
        scratch.text = TkMn2GetCommandName(command->id);
        width = TkMn2StringWidth(scratch.text);
        TkMn2DrawMesL(g_TkMenuLimitWindowPlate.rect[0] + (g_TkMenuLimitWindowPlate.rect[2] - width) / 2, g_TkMenuLimitWindowPlate.rect[1] + 4, scratch.text, 0);
    } else {
        TkMn2DrawSheetCellPlate(g_TkMenuLimitFrameRect[0], g_TkMenuLimitFrameRect[1], 0);
    }
    MenuSelList_DrawList(window, player);
    TkMn2DrawKickSyncPacket();
}

int MenuLimit_WindowCanClose(Task *window) { return 1; }

int func_00230828(void) { return -1; }

void MenuLimit_WindowInit(Task *window) { window->state = SELECT_INIT; }

void TkMenuLimitClearWindow(void)
{
    Task *window = g_TkMenuLimitWindow;

    if (window != 0) {
        window->state = SELECT_INIT;
        window->selectionStep = 0;
    }
}

void TkMenuLimitClearWindow2(void)
{
    Task *window = g_TkMenuLimitModeWindow;

    if (window != 0) {
        window->state = SELECT_INIT;
        window->selectionStep = 0;
    }
}

void TkMenuLimitCloseWindow(void)
{
    if (g_TkMenuLimitWindow != 0) {
        g_TkMenuLimitWindow->closeRequested = 1;
        g_TkMenuLimitWindow = 0;
    }
}

void TkMenuLimitCloseWindow2(void)
{
    if (g_TkMenuLimitModeWindow != 0) {
        g_TkMenuLimitModeWindow->closeRequested = 1;
        g_TkMenuLimitModeWindow = 0;
    }
}

void MenuLimit_OpenWindow(int player);
void MenuLimit_OpenModeWindow(int player);

static __inline__ void MenuLimit_InitWindow(Task *window, int player, int owner)
{
    window->data.learn.player = player;
    window->selection = 0;
    window->firstRow = 0;
    window->targetRow = 0;
    window->update = MenuLimit_ModeWindowCtrl;
    window->draw = MenuLimit_WindowDraw;
    window->canClose = MenuLimit_WindowCanClose;
    window->layer = 1;
    window->owner = owner;
    window->requiredSelections = 1;
    window->selectionStep = -1;
    window->onRegister = MenuLimit_WindowInit;
}

void MenuLimit_OpenWindow(int player)
{
    Task *window = TkMenuMainAllocWindow();

    MenuLimit_InitWindow(window, player, 2);
    window->data.learn.active = 1;
    window->itemCount = TkMn2GetListMax();
    window->group = TK_GROUP_SUBMENU;
    window->extent = LIST_VISIBLE_ROWS;
    window->playSound = 1;
    TkMenuMainRegistWindow(window);
    g_TkMenuLimitWindow = window;
    TkMn2SeqStartScene(g_TkMenuLimitSeqScene0);
    TkMn2SeqStartScene(g_TkMenuLimitSeqScene14);
}

void MenuLimit_OpenModeWindow(int player)
{
    Task *window = TkMenuMainAllocWindow();

    TkMn2RefreshList(TK_LIST_OVERDRIVE_MODE);
    window->control.check = 0;
    MenuLimit_InitWindow(window, player, 2);
    window->data.learn.active = 0;
    window->itemCount = TkMn2GetListMax();
    window->group = TK_GROUP_SUBMENU;
    window->extent = LIST_VISIBLE_ROWS;
    window->playSound = 0;
    window->firstRow = g_TkMenuLimitScrolls[player];
    window->targetRow = g_TkMenuLimitScrolls[player];
    window->selection = g_TkMenuLimitCursors[player];
    TkMenuMainRegistWindow(window);
    g_TkMenuLimitModeWindow = window;
}

extern s32 g_TkMenuLimitListScrolls[16];
extern s32 g_TkMenuLimitListCursors[16];
extern char g_TkMenuLimitSndOverdriveMsg[];
extern char g_TkMenuLimitSrcDstFmt[];

enum LimitStep {
    LIMIT_INIT,
    LIMIT_START,
    LIMIT_RESTART_TAB,
    LIMIT_SELECT_TAB,
    LIMIT_OPEN_MODES,
    LIMIT_RESET_MODES,
    LIMIT_SELECT_MODE,
    LIMIT_OPEN_COMMANDS,
    LIMIT_RESET_COMMANDS,
    LIMIT_VIEW_COMMANDS,
    LIMIT_CLOSE,
    LIMIT_LEAVE,
    LIMIT_RETURN_TO_MAIN
};

enum { LIMIT_TAB_COMMANDS, LIMIT_TAB_MODES, LIMIT_TAB_COUNT };

/* The two tabs keep separate selection and scroll positions per player.
 * The controller may enter a tab on the same frame as the confirm press. */
void TkMenuCtrlLimit(V5Proc *menu)
{
    s32 *statep = &menu->state;
    u16 pad = TOMenuGetControlPad();
    u16 rep = TOMenuGetControlPadRep();
    int state;
    int player;

    TOMenuGetControlPadTrg();
    state = *statep;
loop:
    switch (state) {
    case LIMIT_INIT:
        *statep = LIMIT_OPEN_COMMANDS;
        /* fall through */
    case LIMIT_START:
        *statep = LIMIT_SELECT_TAB;
        state = LIMIT_SELECT_TAB;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case LIMIT_RESTART_TAB:
        EE_PROTO(int (*)(void), TkMenuRestartSubCmdWindow2)();
        *statep = LIMIT_SELECT_TAB;
        state = LIMIT_SELECT_TAB;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case LIMIT_SELECT_TAB: {
        Task *subWindow = g_TkMenuSubCmdWindow0;
        s16 selection = subWindow->selection;
        s8 step = subWindow->selectionStep;

        switch (selection) {
        case LIMIT_TAB_COMMANDS: {
            int player = TkMenuGetCurrentPlayer();
            if (g_TkMenuLimitWindow == 0) {
                MenuLimit_OpenWindow(player);
                g_TkMenuLimitWindow->selectionStep = -1;
            } else {
                TkMn2RefreshList(TK_LIST_COMMAND);
            }
            g_TkMenuLimitWindow->itemCount = TkMn2GetListMax();
            g_TkMenuLimitWindow->firstRow = g_TkMenuLimitListScrolls[player];
            g_TkMenuLimitWindow->targetRow = g_TkMenuLimitListScrolls[player];
            g_TkMenuLimitWindow->selection = g_TkMenuLimitListCursors[player];
            TkMenuLimitCloseWindow2();
            break;
        }
        case LIMIT_TAB_MODES: {
            int player = TkMenuGetCurrentPlayer();
            if (g_TkMenuLimitModeWindow == 0) {
                MenuLimit_OpenModeWindow(player);
                g_TkMenuLimitModeWindow->selectionStep = -1;
            } else {
                TkMn2RefreshList(TK_LIST_OVERDRIVE_MODE);
            }
            g_TkMenuLimitModeWindow->itemCount = TkMn2GetListMax();
            g_TkMenuLimitModeWindow->firstRow = g_TkMenuLimitScrolls[player];
            g_TkMenuLimitModeWindow->targetRow = g_TkMenuLimitScrolls[player];
            g_TkMenuLimitModeWindow->selection = g_TkMenuLimitCursors[player];
            TkMenuLimitCloseWindow();
            break;
        }
        }
        if (step > 0) {
            switch (selection) {
            case LIMIT_TAB_COMMANDS:
                state = LIMIT_RESET_COMMANDS;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            case LIMIT_TAB_MODES:
                state = LIMIT_OPEN_MODES;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        if (step < 0) {
            state = LIMIT_CLOSE;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }
    case LIMIT_OPEN_MODES:
        TkMenuLimitClearWindow2();
        *statep = LIMIT_SELECT_MODE;
        /* fall through */
    case LIMIT_RESET_MODES:
        TkMenuLimitClearWindow2();
        *statep = LIMIT_SELECT_MODE;
        /* fall through */
    case LIMIT_SELECT_MODE:
        if (g_TkMenuLimitModeWindow != 0) {
            int player = TkMenuGetCurrentPlayer();
            if (g_TkMenuLimitModeWindow->selectionStep > 0) {
                MenuListRow *table = SYS_TBL;
                printf(g_TkMenuLimitSndOverdriveMsg);
                if (TkMn2GetOverDriveType(player) != table[g_TkMenuLimitModeWindow->selection].id) {
                    printf(g_TkMenuLimitSrcDstFmt, TkMn2GetOverDriveType(player), table[g_TkMenuLimitModeWindow->selection].id);
                    SndSepPlaySimple(MENU_SE_OVERDRIVE_MODE);
                } else {
                    SndSepPlaySimple(MENU_SE_ERROR);
                }
                TkMn2RefreshList(TK_LIST_OVERDRIVE_MODE);
                TkMn2SetOverDriveId(player, table[g_TkMenuLimitModeWindow->selection].id);
                TkMenuLimitClearWindow2();
                break;
            }
            if (g_TkMenuLimitModeWindow->selectionStep < 0) {
                g_TkMenuLimitScrolls[player] = g_TkMenuLimitModeWindow->firstRow;
                g_TkMenuLimitCursors[player] = g_TkMenuLimitModeWindow->selection;
                *statep = LIMIT_RESTART_TAB;
                break;
            }
        }
        if (TkMenuGetPlayerListMax() < 2) {
            break;
        }
        if (TkMenuGetPlayerSwitchEnabled() == 0) {
            break;
        }
        if ((rep & OP_PAD_L1) && pad == OP_PAD_L1) {
            player = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(MENU_SE_CANCEL);
            g_TkMenuLimitScrolls[player] = g_TkMenuLimitModeWindow->firstRow;
            g_TkMenuLimitCursors[player] = g_TkMenuLimitModeWindow->selection;
            TkMenuSetPrevPlayer();
            player = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(TK_LIST_OVERDRIVE_MODE);
            if (g_TkMenuLimitModeWindow != 0) {
                g_TkMenuLimitModeWindow->itemCount = TkMn2GetListMax();
                g_TkMenuLimitModeWindow->firstRow = g_TkMenuLimitScrolls[player];
                g_TkMenuLimitModeWindow->targetRow = g_TkMenuLimitScrolls[player];
                g_TkMenuLimitModeWindow->selection = g_TkMenuLimitCursors[player];
                TkMn2DrawSelItemsHelp(g_TkMenuLimitModeWindow);
            }
            break;
        }
        if ((rep & OP_PAD_R1) && pad == OP_PAD_R1) {
            player = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(MENU_SE_CANCEL);
            g_TkMenuLimitScrolls[player] = g_TkMenuLimitModeWindow->firstRow;
            g_TkMenuLimitCursors[player] = g_TkMenuLimitModeWindow->selection;
            TkMenuSetNextPlayer();
            player = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(TK_LIST_OVERDRIVE_MODE);
            if (g_TkMenuLimitModeWindow != 0) {
                g_TkMenuLimitModeWindow->itemCount = TkMn2GetListMax();
                g_TkMenuLimitModeWindow->firstRow = g_TkMenuLimitScrolls[player];
                g_TkMenuLimitModeWindow->targetRow = g_TkMenuLimitScrolls[player];
                g_TkMenuLimitModeWindow->selection = g_TkMenuLimitCursors[player];
                TkMn2DrawSelItemsHelp(g_TkMenuLimitModeWindow);
            }
            break;
        }
        break;
    case LIMIT_OPEN_COMMANDS:
        TkMenuLimitClearWindow();
        *statep = LIMIT_VIEW_COMMANDS;
        /* fall through */
    case LIMIT_RESET_COMMANDS:
        TkMenuLimitClearWindow();
        *statep = LIMIT_VIEW_COMMANDS;
        /* fall through */
    case LIMIT_VIEW_COMMANDS:
        if (g_TkMenuLimitWindow != 0 && g_TkMenuLimitWindow->selectionStep != 0) {
            int player = TkMenuGetCurrentPlayer();
            g_TkMenuLimitListScrolls[player] = g_TkMenuLimitWindow->firstRow;
            g_TkMenuLimitListCursors[player] = g_TkMenuLimitWindow->selection;
            g_TkMenuLimitWindow->selectionStep = -1;
            *statep = LIMIT_RESTART_TAB;
            break;
        }
        if (TkMenuGetPlayerListMax() < 2) {
            break;
        }
        if (TkMenuGetPlayerSwitchEnabled() == 0) {
            break;
        }
        if ((rep & OP_PAD_L1) && pad == OP_PAD_L1) {
            player = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(MENU_SE_CANCEL);
            g_TkMenuLimitListScrolls[player] = g_TkMenuLimitWindow->firstRow;
            g_TkMenuLimitListCursors[player] = g_TkMenuLimitWindow->selection;
            TkMenuSetPrevPlayer();
            player = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(TK_LIST_COMMAND);
            if (g_TkMenuLimitWindow != 0) {
                g_TkMenuLimitWindow->itemCount = TkMn2GetListMax();
                g_TkMenuLimitWindow->firstRow = g_TkMenuLimitListScrolls[player];
                g_TkMenuLimitWindow->targetRow = g_TkMenuLimitListScrolls[player];
                g_TkMenuLimitWindow->selection = g_TkMenuLimitListCursors[player];
                TkMn2DrawSelItemsHelp(g_TkMenuLimitWindow);
            }
            break;
        }
        if ((rep & OP_PAD_R1) && pad == OP_PAD_R1) {
            player = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(MENU_SE_CANCEL);
            g_TkMenuLimitListScrolls[player] = g_TkMenuLimitWindow->firstRow;
            g_TkMenuLimitListCursors[player] = g_TkMenuLimitWindow->selection;
            TkMenuSetNextPlayer();
            player = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(TK_LIST_COMMAND);
            if (g_TkMenuLimitWindow != 0) {
                g_TkMenuLimitWindow->itemCount = TkMn2GetListMax();
                g_TkMenuLimitWindow->firstRow = g_TkMenuLimitListScrolls[player];
                g_TkMenuLimitWindow->targetRow = g_TkMenuLimitListScrolls[player];
                g_TkMenuLimitWindow->selection = g_TkMenuLimitListCursors[player];
                TkMn2DrawSelItemsHelp(g_TkMenuLimitWindow);
            }
            break;
        }
        break;
    case LIMIT_CLOSE:
        *statep = LIMIT_LEAVE;
        /* fall through */
    case LIMIT_LEAVE:
        *statep = LIMIT_RETURN_TO_MAIN;
        /* fall through */
    case LIMIT_RETURN_TO_MAIN:
        TkMenuMainSleepMenu(TK_MENU_LIMIT);
        TkMenuMainActiveMenu(TK_MENU_MAIN, 0);
        break;
    default:
        break;
    }
}

void MenuLimit_Draw(void)
{
    int player = TkMenuGetCurrentPlayer();

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2DrawChrStatusPlate(g_TkMenuLimitIconPos[0], g_TkMenuLimitIconPos[1], player);
    DrawLimitPageOverDrive(g_TkMenuLimitPageRect[0], g_TkMenuLimitPageRect[1], player);
    TkMn2DrawKickSyncPacket();
}

void MenuLimit_InitScene(void) { MenuLimit_LoadLayout(); }

void TkMenuSetCurrentPlayerPos(int pos);

/* Activation also stores startArg at +0x20, the word immediately after
 * the V5Proc header. Task exposes both that word and the step at +0x1C. */
void MenuLimit_Open(Task *task, int startArg)
{
    u8 *labels[LIMIT_TAB_COUNT];
    u8 *help[LIMIT_TAB_COUNT];
    int i;
    int currentPos;
    int playerCount;

    task->startArg = startArg;
    task->control.step = LIMIT_INIT;
    for (i = 0; i < (int)(sizeof(g_TkMenuLimitListScrolls) / sizeof(s32)); i++) {
        g_TkMenuLimitListScrolls[i] = 0;
        g_TkMenuLimitListCursors[i] = 0;
    }
    currentPos = TkMenuGetCurrentPlayerPos();
    playerCount = TkMenuGetPlayerListMax2();
    for (i = 0; i < playerCount; i++) {
        int player;
        int overdriveId;
        int count;
        int j;
        MenuListRow *entry = SYS_TBL;

        TkMenuSetCurrentPlayerPos(i);
        player = TkMenuGetPlayerFromIndex2(i);
        overdriveId = TkMn2GetOverDriveId(player);
        TkMn2RefreshList(TK_LIST_OVERDRIVE_MODE);
        count = TkMn2GetListMax();
        g_TkMenuLimitCursors[player] = 0;
        for (j = 0; j < count; j++, entry++) {
            if (overdriveId == entry->id) {
                g_TkMenuLimitCursors[player] = j;
                break;
            }
        }
#ifdef FFX_TARGET_JP
        /* JP positions the cursor four rows below the top when possible. */
        if (g_TkMenuLimitCursors[player] >= 8) {
            g_TkMenuLimitScrolls[player] = (g_TkMenuLimitCursors[player] - 8) / 2;
        } else {
            g_TkMenuLimitScrolls[player] = 0;
        }
#else
        g_TkMenuLimitScrolls[player] = 0;
        if (g_TkMenuLimitCursors[player] >= LIST_VISIBLE_ROWS) {
            int row = g_TkMenuLimitCursors[player] / 2;
            int rowCount = (count + 1) / 2;

            g_TkMenuLimitScrolls[player] = row - LIST_VISIBLE_ROWS / 2;
            if (row + (LIST_VISIBLE_ROWS + 1) / 2 >= rowCount) {
                g_TkMenuLimitScrolls[player] = rowCount - LIST_VISIBLE_ROWS;
                if (g_TkMenuLimitScrolls[player] < 0) {
                    g_TkMenuLimitScrolls[player] = 0;
                }
            }
        } else {
            g_TkMenuLimitScrolls[player] = 0;
        }
#endif
    }
    TkMenuSetCurrentPlayerPos(currentPos);
    TkMn2RefreshList(TK_LIST_COMMAND);
    labels[LIMIT_TAB_COMMANDS] = TOMenuGetStatusMes(2);
    labels[LIMIT_TAB_MODES] = TOMenuGetStatusMes(3);
    help[LIMIT_TAB_COMMANDS] = TOMenuGetStatusHelp(2);
    help[LIMIT_TAB_MODES] = TOMenuGetStatusHelp(3);
    TkMenuOpenSubCmdWindowStdWidth(0, labels, help, LIMIT_TAB_COUNT, TK_SWITCH_PLAYER);
    MenuSubCmd_CenterOpen();
    MenuLimit_OpenWindow(TkMenuGetCurrentPlayer());
    TkMenuSetSubCmdWindowCursor(LIMIT_TAB_COMMANDS);
    TkMn2SeqStartScene(g_TkMenuLimitSeqScene0);
    TkMn2SeqStartScene(g_TkMenuLimitSeqScene14);
}

void MenuLimit_CloseAll(void)
{
    TkMenuCloseSubCmdWindow();
    TkMenuLimitCloseWindow();
    TkMenuLimitCloseWindow2();
    TkMn2SeqStartScene(g_TkMenuLimitSeqScene0);
    TkMn2SeqStartScene(g_TkMenuLimitSeqScene14);
}

void MenuLimit_RemoveNop(void) {
}

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuLimitProcs PAL_DATA("tk_limit") = {
    .update = (int (*)())TkMenuCtrlLimit,
    .draw = (int (*)())MenuLimit_Draw,
    .onRegister = (void (*)(V5Proc *, int))MenuLimit_InitScene,
    .activate = (void (*)(V5Proc *, int))MenuLimit_Open,
    .sleep = (void (*)(V5Proc *))MenuLimit_CloseAll,
    .remove = (void (*)(V5Proc *))MenuLimit_RemoveNop,
};
#endif
