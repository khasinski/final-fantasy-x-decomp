/* tu_240 0x214650-0x216fa0: low; ~TOBtlInit (config/tu_map.tsv) */
/* Main control of the battle menu. TOControlBtlWindow, called every battle frame, runs a stack of up to eight
 * windows; choosing goes one level deeper, cancel goes back. The finished command, with its targets if it needs any,
 * goes to the battle with MsSetBtlCommand; until then the current choice is sent each frame as a preview for the turn
 * order. TODrawBtlWindow draws the windows; the rest reads the pad and checks if a command can be used. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"
#include "ffx/globals.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_tables.h"
#include "ffx/op_pad.h"
#include "ffx/btl_menu_window.h"
#include "ffx/menu_screens.h"

extern char g_TOBtlWindowSeqDumm79[];

/* Mix picks two items in one window. Doublecast opens the spell list twice,
 * keeping the first spell's target while picking the second spell. */
enum { BTL_PICK_MIX = 0x100, BTL_PICK_DOUBLECAST = 0x10000 };

/* Only one of the two submenu kinds hides the row when its list is empty. */
enum { BTL_SUBMENU_MASK = 0xf8, BTL_SUBMENU_HIDE_EMPTY = 8, BTL_SUBMENU_SHOW_EMPTY = 16 };

void TOBtlInitChrNum(void);
void TOBtlInitStatusWin(void);
void TOBtlInitEnemyLimit(void);
void TOBtlInitInfoWin(void);
void TOBtlInitInfoWinMes(void);
void TOBtlClearHelpText(void);
void TOBtlDrawLimitTimer(void);
void TOBtlInitLimitTimer(void);

void TOBtlInit(void)
{
    int i;
    int j;
    int k;

    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        g_TOBtlCursorMemorySetFlags[i] = 0;
    }
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        for (j = 0; j < BTL_CURSOR_SAVE_DEPTH; j++) {
            g_TOBtlCursorSaveTable[i][j] = (BattleCursorSave){0};
            for (k = 0; k < BTL_WINDOW_SELECTIONS; k++) {
                g_TOBtlCursorSaveTable[i][j].selectedItems[k] = BTL_EMPTY_SLOT;
            }
            g_TOBtlCursorSaveTable[i][j].commandId = BTL_EMPTY_SLOT;
        }
    }
}

void TOInitBtlWindow(void)
{
    int i;
    int j;

    TOInitPadData();
    g_TOBtlWindowActive = 1;
    g_TOBtlTwoSelectMode = 0;
    TOBtlInitActiveChrCursor();
    TOSeqGetNum(TO_SEQ_BATTLE, g_TOBtlWindowSeqDumm79, &g_TOBtlWindowMinWidth);
    TOSetExeMessageWindowArea(TO_AREA_BATTLE);
    memset(g_TOBtlMenuWindowStack, 0, sizeof(g_TOBtlMenuWindowStack));
    memset(&toTarget, 0, sizeof(toTarget));
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        for (j = 0; j < BTL_CURSOR_SAVE_DEPTH; j++) {
            g_TOBtlCursorSaveTable[i][j].targetMask = 0;
        }
    }
    g_TOBtlActiveChrIdx = BTL_NO_ACTOR;
    g_TOBtlStatusWinDisp = 1;
    g_TOBtlActiveChrMask = 0;
    g_TOBtlDamageGlyphCount = 0;
    TOBtlInitChrNum();
    TOBtlInitStatusWin();
    TOBtlInitEnemyLimit();
    TOBtlInitInfoWin();
    TOBtlInitInfoWinMes();
    TOBtlClearHelpText();
    TOBtlInitSimpleHelpMes(0);
    TOBtlInitSimpleHelpMes(1);
    TOBtlInitLimitTimer();
    TOBtlResetCursorQueue();
    TOSeqInitAllScene(TO_SEQ_BATTLE);
}

void TOControlBtlWindow(void)
{
    int i;
    BattleMenuWindow *window;

    TOSeqCtrl(TO_SEQ_BATTLE);
    TOBtlLoadTargetLists();
    TOBtlCtrlSimpleHelpMesNop(0);
    TOBtlCtrlSimpleHelpMesNop(1);
    TOBtlCtrlStatusWin();
    TOBtlCtrlEnemyLimit();
    TOBtlCtrlLibraWindow();
    TOBtlCtrlLimitTimer();
    TOBtlCtrlAuronLimitWindow();
    TOBtlCtrlTidusLimitWindow();
    TOBtlCtrlLuluLimitWindow();
    if (MsBattleGetStatus() == BTL_PHASE_MAIN && g_TOBtlActiveChrMask != 0) {
        TOBtlCtrlActiveChrCursor();
        TOBtlResetCursorQueue();
        for (i = 0; i < BTL_WINDOW_STACK_DEPTH; i++) {
            switch (g_TOBtlMenuWindowStack[i].state) {
            case BTL_WIN_INACTIVE:
                break;
            case BTL_WIN_INIT:
                window = &g_TOBtlMenuWindowStack[i];
                if (window->initialize != 0) {
                    window->initialize(window);
                }
                window->state++;
                break;
            case BTL_WIN_OPEN:
                window = &g_TOBtlMenuWindowStack[i];
                if (window->open(window) == 1) {
                    window->state++;
                }
                break;
            case BTL_WIN_UPDATE: {
                BattleMenuWindow *current = &g_TOBtlMenuWindowStack[i];

                current->update(current);
                break;
            }
            case BTL_WIN_WAIT_INIT:
            case BTL_WIN_WAIT_CLOSE:
                g_TOBtlMenuWindowStack[i].state++;
                break;
            case BTL_WIN_CLOSE:
                window = &g_TOBtlMenuWindowStack[i];
                if (window->close(window) == 1) {
                    window->state = BTL_WIN_INACTIVE;
                }
                break;
            }
        }
        TOBtlCtrlHelpWin();
        TOBtlCtrlInfoWin();
        TOBtlCtrlInfoWinMes();
        TOControlMsSetMenuCommand();
    }
}

void TODrawBtlWindow(void)
{
    int i;

    if (g_TOBtlWindowActive == 0) {
        return;
    }
    MsBattleCursorCalc();
    TOMkpSetEnvBtlWindow();
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOSeqDraw(TO_SEQ_BATTLE, 0);
    TOBtlDrawDamageValue2();
    TOBtlDrawSimpleHelpMes(0);
    TOBtlDrawSimpleHelpMes(1);
    if (MsBattleGetStatus() != BTL_PHASE_CONFIRM_RESULT && MsBattleGetStatus() != BTL_PHASE_MAIN) {
        return;
    }
    if (g_TOBtlStatusWinDisp == 1) {
        TOBtlDrawStatusWin();
    }
    TOBtlDrawEnemyLimit();
    TOBtlDrawLibraWindow();
    TOBtlDrawAuronLimitWindow();
    TOBtlDrawTidusLimitWindow();
    TOBtlDrawLuluLimitWindow();
    TOBtlDrawLimitTimer();
    if (g_TOBtlActiveChrMask != 0) {
        TOBtlDrawActiveChrCursor(g_TOBtlActiveChrIdx);
        TOBtlDrawCtbWindow(g_TOBtlCtbWindowX, g_TOBtlCtbWindowY);
        for (i = 0; i < BTL_WINDOW_STACK_DEPTH; i++) {
            if (g_TOBtlMenuWindowStack[i].state >= BTL_WIN_OPEN) {
                BattleMenuCallback fn = g_TOBtlMenuWindowStack[i].render;
                if (fn != 0) {
                    fn(&g_TOBtlMenuWindowStack[i]);
                }
            }
        }
        TOBtlDrawHelpWin();
        TOBtlDrawInfoWin(toTarget.selectedId, 20, 70);
        TOBtlDrawInfoWinMes(toTarget.selectedId);
    }
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOSeqDraw(TO_SEQ_BATTLE, 1);
    TOBtlDrawCursorQueue();
}

void TOClearBtlWindow(void)
{
    TOBtlStopLimitTimer();
    TOInitPadData();
    TOSetExeMessageWindowArea(TO_AREA_FIELD);
    g_TOBtlWindowActive = 0;
}

/* The fourth halfword aliases g_TOBtlReservedMp. During Doublecast,
 * MsCheckUseCommand adds the reserved MP to the second spell's cost. */
extern s16 g_TOBtlCastCostWork[4];
extern u16 g_TOBtlReservedMp;
void TOBtlInitAnm(void);
void TOBtlInitCtbWindow(void);

void TOSetBtlActiveChr(int chr)
{
    if (MsBattleGetStatus() == BTL_PHASE_MAIN && g_TOBtlActiveChrMask == 0) {
        memset(D_00690678, 0, 0x20);
        D_00690698 = 0;
        g_TOBtlTwoSelectMode = 0;
        g_TOBtlGilInputAmount = 0;
        memset(g_TOBtlMenuWindowStack, 0, sizeof(g_TOBtlMenuWindowStack));
        g_BtlActionDepth = -1;
        memset(g_TOBtlCastCostWork, 0, sizeof(g_TOBtlCastCostWork));
        memset(&g_TOBtlPendingCommand, 0, sizeof(g_TOBtlPendingCommand));
        TOBtlInitAnm();
        TOBtlInitCtbWindow();
        TOBtlInitChrNum();
        TOBtlInitStatusWin();
        TOBtlClearHelpText();
        TOBtlInitSimpleHelpMes(0);
        TOBtlInitSimpleHelpMes(1);
        TOBtlInitInfoWin();
        TOBtlInitInfoWinMes();
        TOBtlInitLimitTimer();
        g_TOBtlActiveChrMask |= 1 << chr;
        g_TOBtlActiveChrIdx = chr;
        TOBtlSetNextAction(chr, BTL_OPEN_MAIN_WINDOW);
    }
}

void TOBtlSetCommand(int depth, int unusedChr, int commandId);
void TOBtlSetTarget(int depth, int chr, int commandId);
void TOBtlSetDefaultCursorPos(BattleMenuWindow *window);
void TOBtlFinishCommand(void);

int TOBtlSetNextAction(int chr, int commandId)
{
    int i;

    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget == 1) {
        if (g_TOBtlMenuWindowStack[g_BtlActionDepth].commandsDone >= g_TOBtlMenuWindowStack[g_BtlActionDepth].commandCount) {
            TOBtlFinishCommand();
            return 1;
        }
        commandId = BTL_CMD_BLACK_MAGIC;
        __builtin_memcpy(&g_TOBtlSavedTargetSelection, &toTarget, sizeof(toTarget));
        if (g_TOBtlTwoSelectMode == BTL_PICK_DOUBLECAST) {
            u8 *textBase;
            BattleActionData *data = MsGetComData(g_TOBtlMenuWindowStack[g_BtlActionDepth].commandId, &textBase);
            g_TOBtlCastCostWork[3] = MsGetCommandMP(g_TOBtlMenuWindowStack[g_BtlActionDepth].owner, data);
        }
    }

    {
        int next;
        switch (commandId) {
        case BTL_OPEN_RIGHT_WINDOW:
            next = BTL_WINDOW_RIGHT;
            break;
        case BTL_OPEN_LEFT_WINDOW:
            next = BTL_WINDOW_LEFT;
            break;
        default:
            next = TOCheckBtlCommandUse(chr, commandId);
            if (next < 0) {
                return 0;
            }
            break;
        }

        if (next == BTL_CHOICE_FINISH) {
            TOBtlFinishCommand();
            return 1;
        }

        if (g_BtlActionDepth >= 0) {
            g_TOBtlMenuWindowStack[g_BtlActionDepth].state = BTL_WIN_CLOSE;
            g_TOBtlMenuWindowStack[g_BtlActionDepth].selectedItems[g_TOBtlMenuWindowStack[g_BtlActionDepth].selectionIndex] = commandId;
        }
        g_BtlActionDepth++;
        memset(&g_TOBtlMenuWindowStack[g_BtlActionDepth], 0, sizeof(BattleMenuWindow));
        g_TOBtlMenuWindowStack[g_BtlActionDepth].selectedItems[0] = BTL_EMPTY_SLOT;
        g_TOBtlMenuWindowStack[g_BtlActionDepth].owner = chr;
        g_TOBtlMenuWindowStack[g_BtlActionDepth].commandId = commandId;
        if (g_BtlActionDepth == 0) {
            g_TOBtlMenuWindowStack[g_BtlActionDepth].commandsDone = 0;
            g_TOBtlMenuWindowStack[g_BtlActionDepth].commandCount = 1;
        } else {
            int previous = g_BtlActionDepth - 1;
            g_TOBtlMenuWindowStack[g_BtlActionDepth].commandCount = g_TOBtlMenuWindowStack[previous].commandCount;
            g_TOBtlMenuWindowStack[g_BtlActionDepth].commandsDone = g_TOBtlMenuWindowStack[previous].commandsDone;
        }
        g_TOBtlMenuWindowStack[g_BtlActionDepth].state = BTL_WIN_WAIT_INIT;
        if (next < 0x81) {
            TOBtlSetCommand(g_BtlActionDepth, chr, commandId);
        }
        if (next == BTL_CHOICE_TARGET) {
            TOBtlSetTarget(g_BtlActionDepth, chr, commandId);
        }
    }
    /* The side-window requests wrap to 0 and 1 and skip cursor memory.
     * The flag is loaded as a signed byte even though the table holds u8. */
    if (MsGetSaveConfigCursorSave() == 1
        && (s8)g_TOBtlCursorMemorySetFlags[g_TOBtlActiveChrIdx] == 1
        && (u16)(g_TOBtlMenuWindowStack[1].commandId + 2) >= 2) {
        BattleMenuWindow *window = &g_TOBtlMenuWindowStack[g_BtlActionDepth];

        if (window->owner < BTL_PLAYER_SLOTS) {
            TOBtlSetDefaultCursorPos(window);
        }
    }
    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget == 1) {
        /* When the command allows KO'd targets, prefer a fallen ally. */
        if (toTarget.aliveMask == 0xFFFFFFFFU && toTarget.groupMode == BTL_TARGET_SINGLE) {
            for (i = 0; i < g_TOBtlAllyCount; i++) {
                if (MsGetChrStatDeath(g_TOBtlAllyIds[i]) == 1) {
                    toTarget.groupCount = toTarget.allyCount;
                    toTarget.selectedId = g_TOBtlAllyIds[i];
                    toTarget.activeGroups = toTarget.allyGroups;
                    toTarget.side = BTL_SIDE_ALLY;
                    toTarget.cursor = i;
                    toTarget.selectedMask = toTarget.allyGroups[i];
                    break;
                }
            }
        }
    }
    return 1;
}

int TOBtlSetPrevAction(void)
{
    BattleMenuWindow *window;
    BattleMenuWindow *previous;

    if (g_BtlActionDepth <= 0) {
        return 0;
    }
    window = &g_TOBtlMenuWindowStack[g_BtlActionDepth];
    window->state = BTL_WIN_WAIT_CLOSE;
    window->owner = g_TOBtlActiveChrIdx;
    window->selectedItems[0] = BTL_EMPTY_SLOT;
    if (window->commandId == BTL_CMD_MIX) {
        g_TOBtlTwoSelectMode = 0;
    }
    if (window->commandId == BTL_CMD_DOUBLECAST) {
        g_TOBtlTwoSelectMode = 0;
    }
    if (window->isTarget == 1) {
        int depth = g_BtlActionDepth - 1;
        window->commandsDone = g_TOBtlMenuWindowStack[depth].commandsDone;
    }
    g_BtlActionDepth--;
    previous = &g_TOBtlMenuWindowStack[g_BtlActionDepth];
    previous->state = BTL_WIN_INIT;
    if (previous->selectionIndex >= previous->selectionCount && previous->selectionIndex > 0) {
        previous->selectionIndex--;
    }
    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget == 1) {
        __builtin_memcpy(&toTarget, &g_TOBtlSavedTargetSelection, sizeof(toTarget));
        g_TOBtlCastCostWork[3] = 0;
    }
    return 1;
}

void TOClearBtlActiveChr(int unused)
{
    g_TOBtlActiveChrMask = 0;
    memset(D_00690678, 0, 0x20);
    D_00690698 = 0;
}


void TOControlMsSetMenuCommand(void)
{
    int i;
    int actionCount;
    int commandCount;
    u32 targets;

    for (i = 0; i < 3; i++) {
        g_TOBtlPendingCommand.actions[i].commandIds[0] = BTL_EMPTY_SLOT;
        g_TOBtlPendingCommand.actions[i].commandIds[1] = BTL_EMPTY_SLOT;
        g_TOBtlPendingCommand.actions[i].targets = 0;
    }
    actionCount = 0;
    commandCount = 0;
    for (i = 0; i <= g_BtlActionDepth; i++) {
        /* EE compares the low halfword of a promoted item against both requests. */
        int item = g_TOBtlMenuWindowStack[i].selectedItems[0];
        if ((u16)item == BTL_OPEN_LEFT_WINDOW) {
            continue;
        }
        if ((u16)item == BTL_OPEN_RIGHT_WINDOW) {
            continue;
        }
        if (g_TOBtlMenuWindowStack[i].isTarget == 0) {
            if (commandCount >= 2) {
                g_TOBtlPendingCommand.actions[actionCount].commandIds[0] = g_TOBtlPendingCommand.actions[actionCount].commandIds[1];
                commandCount--;
            }
            g_TOBtlPendingCommand.actions[actionCount].commandIds[commandCount] = item;
            commandCount++;
        } else {
            g_TOBtlPendingCommand.actions[actionCount].targets = g_TOBtlMenuWindowStack[i].targetMask;
            actionCount++;
            commandCount = 0;
        }
    }
    if (g_TOBtlTwoSelectMode == BTL_PICK_MIX) {
        BattleMenuWindow *windows = g_TOBtlMenuWindowStack;
        g_TOBtlPendingCommand.actions[0].commandIds[0] = BTL_CMD_MIX;
        g_TOBtlPendingCommand.actions[0].commandIds[1] = windows[2].selectedItems[0];
        g_TOBtlPendingCommand.actions[1].commandIds[0] = windows[2].selectedItems[1];
        actionCount = 2;
    }
    if (actionCount == 0) {
        actionCount = 1;
    }
    g_TOBtlPendingCommand.id = g_TOBtlMenuWindowStack[0].owner;
    g_TOBtlPendingCommand.actionCount = actionCount;
    MsSetMenuCommand(&g_TOBtlPendingCommand);
    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget == 0) {
        targets = 1 << g_TOBtlMenuWindowStack[g_BtlActionDepth].owner;
    } else {
        targets = toTarget.selectedMask;
    }
    if (g_TOBtlPendingCommand.actions[0].commandIds[1] == BTL_EMPTY_SLOT) {
        TOBtlCtrlCtbWindow((s16)g_TOBtlPendingCommand.actions[0].commandIds[0], targets);
    } else {
        TOBtlCtrlCtbWindow((s16)g_TOBtlPendingCommand.actions[0].commandIds[1], targets);
    }
}

void TOBtlFinishCommand(void)
{
    TOControlMsSetMenuCommand();
    MsSetBtlCommand(&g_TOBtlPendingCommand, g_TOBtlGilInputAmount, 0);
    if (MsGetSaveConfigCursorSave() == 1 && g_TOBtlPendingCommand.id < BTL_PLAYER_SLOTS) {
        TOBtlMemoryCursorPos();
    }
    TOBtlCloseHelpWin();
    TOClearBtlActiveChr(g_TOBtlActiveChrIdx);
    TOSeqInitAllScene(TO_SEQ_BATTLE);
    g_TOBtlActiveChrIdx = BTL_NO_ACTOR;
}

void TOMakeClampedRect(U3Rect *rect, int x, int y, int w, int h)
{
    rect->x1 = x + w;
    rect->x0 = x;
    rect->y0 = y;
    rect->y1 = y + h;
    rect->x0 = (rect->x0 > MENU_SCREEN_W - 1) ? MENU_SCREEN_W - 1 : (rect->x0 >= 0) ? rect->x0 : 0;
    rect->y0 = (rect->y0 > MENU_SCREEN_H - 1) ? MENU_SCREEN_H - 1 : (rect->y0 >= 0) ? rect->y0 : 0;
    rect->x1 = (rect->x1 > MENU_SCREEN_W - 1) ? MENU_SCREEN_W - 1 : (rect->x1 >= 0) ? rect->x1 : 0;
    rect->y1 = (rect->y1 > MENU_SCREEN_H - 1) ? MENU_SCREEN_H - 1 : (rect->y1 >= 0) ? rect->y1 : 0;
}

void func_002156B0(s16 v)
{
    D_003249A8 = v;
}

void TOBtlSetStatusWinDisp(s8 disp)
{
    g_TOBtlStatusWinDisp = disp;
}

/* A usable command opens a submenu, asks for a target or finishes immediately.
 * Negative results let the renderer distinguish hidden rows from disabled ones. */
int TOCheckBtlCommandUse(int owner, int item)
{
    struct { u8 *text; int count; } output;
    BattleActionData *command;
    int kind;
    if (item == BTL_OPEN_MAIN_WINDOW) {
        return BTL_WINDOW_MAIN;
    }
    if (item == BTL_EMPTY_SLOT) {
        return BTL_CHOICE_UNAVAILABLE;
    }
    command = MsGetComData(item, &output.text);
    if (MsGetCommandUse(owner, item) == 1) {
        return BTL_CHOICE_DISABLED;
    }
    if (MsCheckUseCommand(owner, command, g_TOBtlReservedMp) == -1) {
        return BTL_CHOICE_UNAVAILABLE;
    }
    kind = command->menuFlags & BTL_SUBMENU_MASK;
    if (kind == BTL_SUBMENU_HIDE_EMPTY || kind == BTL_SUBMENU_SHOW_EMPTY) {
        TOGetSaveWindow(owner, command->submenu, &output.count);
        if (output.count == 0) {
            return kind != BTL_SUBMENU_HIDE_EMPTY ? BTL_CHOICE_EMPTY : BTL_CHOICE_HIDDEN;
        }
        return command->submenu;
    }
    if (command->targeting & 1) {
        return BTL_CHOICE_TARGET;
    }
    return g_TOBtlTwoSelectMode == BTL_PICK_MIX ? BTL_CHOICE_TARGET : BTL_CHOICE_FINISH;
}

int TOCheckBtlCommandTarget(int owner, int commandId)
{
    s32 mask;

    TOBtlInitTargetWork(owner, commandId);
    TOBtlMakeTargetListBit();
    TOBtlMakeTargetGroupBit();
    TOBtlMakeTargetChrStatusBit();
    TOBtlMakeTargetCommandBit();
    TOBtlMakeTargetTargetBit();
    if (g_TOBtlTwoSelectMode == BTL_PICK_MIX) {
        toTarget.canSwitchSide = 0;
        toTarget.side = BTL_SIDE_ALLY;
        toTarget.groupCount = 1;
        toTarget.groupMode = BTL_TARGET_SIDE;
        toTarget.activeGroups = toTarget.allyGroups;
        mask = toTarget.participantMask & toTarget.cursorMask & toTarget.event0Mask;
        toTarget.allyCount = 1;
        toTarget.cursor = 0;
        toTarget.allyGroups[0] = mask;
        toTarget.selectedMask = mask;
        toTarget.selectedId = BTL_NO_ACTOR;
    }
    return 1;
}

u16 *TOGetSaveWindow(int chr, int kind, s32 *out)
{
    s32 count = 0;
    u16 *items = MsGetSaveWindow(chr, kind, &count);

    switch (kind) {
    case BTL_WINDOW_ITEM:
    case BTL_WINDOW_ITEM_2:
    case BTL_WINDOW_PREPARE:
        *out = count;
        break;
    case BTL_WINDOW_EQUIPMENT:
    case BTL_WINDOW_EQUIPMENT_2:
        for (; count > 0 && items[count - 1] == BTL_EMPTY_SLOT; count--) {
        }
        *out = count;
        if (*out <= 0) {
            *out = 1;
        }
        break;
    default:
        for (; count > 0 && items[count - 1] == BTL_EMPTY_SLOT; count--) {
        }
        *out = count;
        break;
    }
    return items;
}

void TOBtlSetCommand(int depth, int unusedChr, int commandId)
{
    BattleMenuWindow *window = &g_TOBtlMenuWindowStack[depth];

    window->isTarget = 0;
    switch (commandId) {
    case BTL_OPEN_MAIN_WINDOW:
        window->selectionIndex = 0;
        window->kind = BTL_WINDOW_MAIN;
        window->selectionCount = 1;
        break;
    case BTL_OPEN_RIGHT_WINDOW:
        window->kind = BTL_WINDOW_RIGHT;
        window->selectionCount = 1;
        window->selectionIndex = 0;
        break;
    case BTL_OPEN_LEFT_WINDOW:
        window->kind = BTL_WINDOW_LEFT;
        window->selectionCount = 1;
        window->selectionIndex = 0;
        break;
    default:
        {
            u8 *textBase;
            BattleActionData *command = MsGetComData(commandId, &textBase);

            g_TOBtlMenuWindowStack[depth].kind = command->submenu;
            g_TOBtlMenuWindowStack[depth].selectionIndex = 0;
            g_TOBtlMenuWindowStack[depth].selectionCount = 1;
            if (g_TOBtlMenuWindowStack[g_BtlActionDepth].commandId == BTL_CMD_MIX) {
                g_TOBtlTwoSelectMode = BTL_PICK_MIX;
                g_TOBtlMenuWindowStack[g_BtlActionDepth].selectionCount = 2;
            }
            if (g_TOBtlMenuWindowStack[g_BtlActionDepth].commandId == BTL_CMD_DOUBLECAST) {
                g_TOBtlTwoSelectMode = BTL_PICK_DOUBLECAST;
                g_TOBtlMenuWindowStack[g_BtlActionDepth].commandCount = 2;
            }
        }
        break;
    }
    {
        BattleMenuWindow *opened = &g_TOBtlMenuWindowStack[depth];
        TOBtlSetWindowItems(opened, opened->kind);
        TOBtlSetWindowLayout(opened);
        TOBtlSetCallback(opened);
    }
}

void TOBtlSetTarget(int depth, int chr, int commandId)
{
    BattleMenuWindow *window = &g_TOBtlMenuWindowStack[depth];

    window->isTarget = 1;
    TOCheckBtlCommandTarget(chr, commandId);
    window->cursor = toTarget.cursor;
    window->targetMask = toTarget.selectedMask;
    window->commandsDone++;
    TOBtlSetTargetCallback(window);
}

void TOBtlSetWindowItems(BattleMenuWindow *window, int kind)
{
    window->items = TOGetSaveWindow(window->owner, kind, &window->count);
    window->draw = TOBtlPadScrollNop;
}

void TOBtlScanCommandWH(BattleMenuWindow *window)
{
    s16 width;
    s16 height;
    s16 labelTextW;
    s16 labelTextH;
    u8 *textBase;
    s32 count;
    int colWidth;
    int maxW = 0;
    int i;

    for (i = 0; i < window->count; i++) {
        s16 commandId = window->items[i];
        BattleActionData *command;

        if (commandId == BTL_EMPTY_SLOT) {
            continue;
        }
        command = MsGetComData(commandId, &textBase);
        if ((command->menuFlags & BTL_SUBMENU_MASK) == BTL_SUBMENU_HIDE_EMPTY) {
            TOGetSaveWindow(window->owner, command->submenu, &count);
            if (count == 0) {
                continue;
            }
        }
        _TOGetMessageWH(BTL_COMMAND_MESSAGE_ID, textBase + command->name.parts[0].offset, &width, &height, 0, 0);
        if (maxW < width) {
            maxW = width;
        }
    }
    width = maxW;
    for (i = 0; i < window->nfields; i++) {
        u16 entry = window->fields[i];
        int param = entry & 0xFF;

        switch (entry >> 8) {
        case 3:
            width += BTL_MENU_DIGIT_WIDTH;
            break;
        case BTL_FIELD_ITEM_COUNT:
        case BTL_FIELD_MP_COST:
            width += param * BTL_MENU_DIGIT_WIDTH;
#ifndef FFX_MSG_EARLY
            width += 5;
#endif
            break;
        case BTL_FIELD_ICON:
        case BTL_FIELD_EQUIPMENT_ICON:
            width += BTL_MENU_ICON_WIDTH;
            break;
        case BTL_FIELD_LABEL: {
            u16 labelW;
            u16 oldWidth;

            /* The labels are counted with the field index too. Only the width of the last one is added. */
            i = 0;
            if (window->nlabels > 0) {
                do {
                    _TOGetMessageWH(BTL_COMMAND_MESSAGE_ID, window->label[i], &labelTextW, &labelTextH, 0, 0);
                    labelW = labelTextW;
                } while (++i < window->nlabels);
            } else {
                labelW = labelTextW;
            }
            oldWidth = width;
            width = oldWidth + labelW;
            break;
        }
        case BTL_FIELD_HP:
        case BTL_FIELD_MP:
            width += param * BTL_MENU_DIGIT_WIDTH;
            break;
        case BTL_FIELD_NUMBER:
            width += param * BTL_MENU_DIGIT_WIDTH;
            break;
        }
    }
    colWidth = width;
    window->nameWidth = maxW;
    window->colWidth = colWidth;
    window->rowHeight = 18;
}

void TOBtlPadScrollDown(BattleMenuWindow *window);
void TOBtlPadScrollUp(BattleMenuWindow *window);

/* The original Japanese release applies horizontal input first. Later builds ignore diagonals. */
static inline void btlMoveCursor(BattleMenuWindow *window)
{
#ifdef FFX_TARGET_JP
    if (toPad.repeat & OP_PAD_LEFT) {
        window->cursor--;
    }
    if (toPad.repeat & OP_PAD_RIGHT) {
        window->cursor++;
    }
    if (window->cursor < 0) {
        window->cursor = 0;
    }
    if (window->cursor >= window->itemCount) {
        window->cursor = window->itemCount - 1;
    }
    if (toPad.repeat & OP_PAD_UP) {
        window->cursor -= window->cols;
    }
    if (toPad.repeat & OP_PAD_DOWN) {
        window->cursor += window->cols;
    }
    btlWrapCursorRows(window);
#else
    if ((toPad.hold & (OP_PAD_UP | OP_PAD_LEFT)) != (OP_PAD_UP | OP_PAD_LEFT)
        && (toPad.hold & (OP_PAD_UP | OP_PAD_RIGHT)) != (OP_PAD_UP | OP_PAD_RIGHT)
        && (toPad.hold & (OP_PAD_DOWN | OP_PAD_LEFT)) != (OP_PAD_DOWN | OP_PAD_LEFT)
        && (toPad.hold & (OP_PAD_RIGHT | OP_PAD_DOWN)) != (OP_PAD_RIGHT | OP_PAD_DOWN)) {
        if (toPad.repeat == OP_PAD_UP) {
            window->cursor -= window->cols;
        }
        if (toPad.repeat == OP_PAD_DOWN) {
            window->cursor += window->cols;
        }
        if (toPad.repeat == OP_PAD_LEFT) {
            window->cursor--;
        }
        if (toPad.repeat == OP_PAD_RIGHT) {
            window->cursor++;
        }
        if (toPad.repeat == OP_PAD_UP || toPad.repeat == OP_PAD_DOWN) {
            btlWrapCursorRows(window);
        }
        if (toPad.repeat == OP_PAD_LEFT || toPad.repeat == OP_PAD_RIGHT) {
            if (window->cursor < 0) {
                window->cursor = 0;
            }
            if (window->cursor >= window->itemCount) {
                window->cursor = window->itemCount - 1;
            }
        }
    }
#endif
}

/* The page follows the cursor by one row; draw then moves it over in the next frame. */
static inline void btlScrollToCursor(BattleMenuWindow *window)
{
    if (window->cursor < window->top) {
        window->top -= window->cols;
        window->draw = TOBtlPadScrollDown;
    }
    if (window->cursor >= window->top + window->rows * window->cols) {
        window->top += window->cols;
        window->draw = TOBtlPadScrollUp;
    }
}

void _TOBtlGetMainPad(BattleMenuWindow *window)
{
    s32 count;
    s16 previousCursor;

    if (g_TOBtlActiveChrMask == 0) {
        return;
    }
    if (window->draw != TOBtlPadScrollNop) {
        return;
    }

    if (toPad.trigger & OP_PAD_TRIANGLE) {
        int command = MsMenuGetChrSkipCommand(window->owner);
        if (command != 0) {
            btlSendSkipCommand(window, command);
            SndPlayClick(TO_CLICK_CURSOR);
            return;
        }
        SndPlayClick(TO_CLICK_ERROR);
    }

    if (toPad.trigger & OP_PAD_L1) {
        if (MsGetSaveChrSummon(window->owner) != 0) {
            SndPlayClick(TO_CLICK_ERROR);
            return;
        }
        if (TOBtlSetNextAction(window->owner, BTL_CMD_SWITCH) == 1) {
            SndPlayClick(TO_CLICK_CURSOR);
            return;
        }
        SndPlayClick(TO_CLICK_ERROR);
        return;
    }

    if (toPad.trigger & OP_PAD_LEFT) {
        if (MsCheckLeftWindow(window->owner) > 0) {
            TOBtlSetNextAction(window->owner, BTL_OPEN_LEFT_WINDOW);
            SndPlayClick(TO_CLICK_CURSOR);
            return;
        }
    }

    if (toPad.trigger & OP_PAD_RIGHT) {
        TOGetSaveWindow(window->owner, BTL_WINDOW_RIGHT, &count);
        if (count == 0) {
            SndPlayClick(TO_CLICK_ERROR);
            return;
        }
        TOBtlSetNextAction(window->owner, BTL_OPEN_RIGHT_WINDOW);
        SndPlayClick(TO_CLICK_CURSOR);
        return;
    }

    previousCursor = window->cursor;
    if (toPad.repeat & OP_PAD_UP) {
        window->cursor -= window->cols;
    }
    if (toPad.repeat & OP_PAD_DOWN) {
        window->cursor += window->cols;
    }
    btlWrapCursorRows(window);

    btlStoreSelection(window);

    if (toPad.trigger & OP_PAD_CROSS) {
        if (window->selectionIndex > 0) {
            btlStepBackSelection(window);
            MsSetUseItem(0);
            SndPlayClick(TO_CLICK_CANCEL);
            return;
        }
        if (g_BtlActionDepth > 0) {
            TOBtlSetPrevAction();
            window->state++;
            SndPlayClick(TO_CLICK_CANCEL);
            return;
        }
        return;
    }

    if (toPad.trigger & OP_PAD_CIRCLE) {
        if (TOCheckBtlCommandUse(window->owner, window->selectedItems[window->selectionIndex]) < 0) {
            SndPlayClick(TO_CLICK_ERROR);
            return;
        }
        btlStoreSelection(window);
        window->selectionIndex++;
        if (window->selectionIndex < window->selectionCount) {
            MsSetUseItem(window->selectedItems[0]);
            SndPlayClick(TO_CLICK_CURSOR);
            return;
        }
        if (TOBtlSetNextAction(window->owner, window->items[window->cursor]) == 1) {
            SndPlayClick(TO_CLICK_CURSOR);
            return;
        }
        SndPlayClick(TO_CLICK_ERROR);
        return;
    }

    btlScrollToCursor(window);
    /* Reuse the save-window count for the last possible top. Passing a
     * separate local through btlClampTop loses the EE stack store. */
    if (window->rows * window->cols < window->itemCount) {
        count = ((window->itemCount + window->cols - 1) / window->cols - window->rows) * window->cols;
        window->top = (window->top > count) ? count : (window->top < 0 ? 0 : window->top);
    } else {
        window->top = 0;
    }

    if (window->cursor != previousCursor) {
        window->selectedItem = window->items[window->cursor];
        window->selectedRows[window->selectionIndex] = window->cursor;
        window->selectedItems[window->selectionIndex] = window->items[window->cursor];
        SndPlayClick(TO_CLICK_CURSOR);
    }
}

void _TOBtlGetStdPad(BattleMenuWindow *window)
{
    s32 count;
    s16 previousCursor;

    if (g_TOBtlActiveChrMask == 0) {
        return;
    }
    if (window->draw != TOBtlPadScrollNop) {
        return;
    }

    if (g_BtlActionDepth == 0 && (toPad.trigger & OP_PAD_TRIANGLE)) {
        int command = MsMenuGetChrSkipCommand(window->owner);
        if (command != 0) {
            SndPlayClick(TO_CLICK_CURSOR);
            btlSendSkipCommand(window, command);
            return;
        }
        SndPlayClick(TO_CLICK_ERROR);
    }

    if (toPad.trigger & OP_PAD_L1) {
        if (g_BtlActionDepth != 0) {
            SndPlayClick(TO_CLICK_ERROR);
            return;
        }
        if (MsGetSaveChrSummon(window->owner) != 0) {
            SndPlayClick(TO_CLICK_ERROR);
            return;
        }
        if (TOBtlSetNextAction(window->owner, BTL_CMD_SWITCH) == 1) {
            SndPlayClick(TO_CLICK_CURSOR);
            return;
        }
        SndPlayClick(TO_CLICK_ERROR);
        return;
    }

    if (g_BtlActionDepth == 0) {
        if (toPad.trigger & OP_PAD_LEFT) {
            if (MsCheckLeftWindow(window->owner) > 0) {
                TOBtlSetNextAction(window->owner, BTL_OPEN_LEFT_WINDOW);
                SndPlayClick(TO_CLICK_CURSOR);
                return;
            }
        }
        if (toPad.trigger & OP_PAD_RIGHT) {
            TOGetSaveWindow(window->owner, BTL_WINDOW_RIGHT, &count);
            if (count == 0) {
                SndPlayClick(TO_CLICK_ERROR);
                return;
            }
            TOBtlSetNextAction(window->owner, BTL_OPEN_RIGHT_WINDOW);
            SndPlayClick(TO_CLICK_CURSOR);
            return;
        }
    }

    previousCursor = window->cursor;
    btlMoveCursor(window);

    btlStoreSelection(window);

    if (toPad.trigger & OP_PAD_CROSS) {
        if (window->selectionIndex > 0) {
            btlStepBackSelection(window);
            MsSetUseItem(0);
            SndPlayClick(TO_CLICK_CANCEL);
            return;
        }
        if (g_BtlActionDepth > 0) {
            TOBtlSetPrevAction();
            window->state++;
            SndPlayClick(TO_CLICK_CANCEL);
            return;
        }
        return;
    }

    if (toPad.trigger & OP_PAD_CIRCLE) {
        if (TOCheckBtlCommandUse(window->owner, window->selectedItems[window->selectionIndex]) < 0) {
            SndPlayClick(TO_CLICK_ERROR);
            return;
        }
        btlStoreSelection(window);
        window->selectionIndex++;
        if (window->selectionIndex < window->selectionCount) {
            MsSetUseItem(window->selectedItems[0]);
            SndPlayClick(TO_CLICK_CURSOR);
            return;
        }
        if (TOBtlSetNextAction(window->owner, window->items[window->cursor]) == 1) {
            SndPlayClick(TO_CLICK_CURSOR);
            return;
        }
        SndPlayClick(TO_CLICK_ERROR);
        return;
    }

    btlScrollToCursor(window);
    /* Keep the same count slot as in _TOBtlGetMainPad. */
    if (window->rows * window->cols < window->itemCount) {
        count = ((window->itemCount + window->cols - 1) / window->cols - window->rows) * window->cols;
        window->top = (window->top > count) ? count : (window->top < 0 ? 0 : window->top);
    } else {
        window->top = 0;
    }

    if (window->cursor != previousCursor) {
        window->selectedItem = window->items[window->cursor];
        window->selectedRows[window->selectionIndex] = window->cursor;
        window->selectedItems[window->selectionIndex] = window->items[window->cursor];
        SndPlayClick(TO_CLICK_CURSOR);
    }
}

void _TOGetPadStatusPrepare(BattleMenuWindow *window)
{
    s16 previousCursor;

    if (g_TOBtlActiveChrMask == 0) {
        return;
    }
    if (window->draw != TOBtlPadScrollNop) {
        return;
    }

    if (toPad.trigger & OP_PAD_CROSS) {
        if (window->selectionIndex > 0) {
            btlStepBackSelection(window);
            MsSetUseItem(0);
            SndPlayClick(TO_CLICK_CANCEL);
            return;
        }
        if (g_BtlActionDepth > 0) {
            TOBtlSetPrevAction();
            window->state++;
            SndPlayClick(TO_CLICK_CANCEL);
            return;
        }
        return;
    }

    if (toPad.trigger & OP_PAD_CIRCLE) {
        if (TOCheckBtlCommandUse(window->owner, window->items[window->cursor]) < 0) {
            SndPlayClick(TO_CLICK_ERROR);
            return;
        }
        btlStoreSelection(window);
        window->selectionIndex++;
        if (window->selectionIndex < window->selectionCount) {
            MsSetUseItem(window->selectedItems[0]);
            SndPlayClick(TO_CLICK_CURSOR);
            return;
        }
        if (TOBtlSetNextAction(window->owner, window->items[window->cursor]) == 1) {
            SndPlayClick(TO_CLICK_CURSOR);
            return;
        }
        SndPlayClick(TO_CLICK_ERROR);
        return;
    }

    if (toPad.trigger & OP_PAD_L1) {
        SndPlayClick(TO_CLICK_ERROR);
        return;
    }

    previousCursor = window->cursor;
    btlMoveCursor(window);

    btlStoreSelection(window);

    btlScrollToCursor(window);
    btlClampTop(window);

    if (window->cursor != previousCursor) {
        window->selectedItem = window->items[window->cursor];
        SndPlayClick(TO_CLICK_CURSOR);
    }
}

void func_00216EE8(void)
{
}

void func_00216EF0(void)
{
}

void _TOBtlDrawTargetCursor(void)
{
    s32 x;
    s32 y;
    int chr;

    for (chr = 0; chr < BTL_TARGET_COUNT; chr++) {
        if ((toTarget.selectedMask >> chr) & 1) {
            MsGetChrTargetPos(chr, &x, &y);
            TOMkpSetEnvWindowSheet();
            if (chr < BTL_MON_TOP) {
                TOMakePktShapeCursor(TO_CURSOR_ALLY, x, y);
            } else {
                TOMakePktShapeCursor(TO_CURSOR_ENEMY, x, y);
            }
        }
    }
}

#ifndef FFX_PARTIAL_EE
/* TODrawBtlWindow draws the status window while this flag is set. */
s8 g_TOBtlStatusWinDisp PAL_DATA("btl_status_visible") = 1;
#endif

#ifndef FFX_PARTIAL_EE
/* TOInitBtlWindow clears all eight windows. The action depth selects the
 * current window as commands are pushed and cancelled. */
s32 g_TOBtlWindowActive PAL_DATA("btl_window_active") = 0;
s32 g_TOBtlTwoSelectMode PAL_DATA("btl_two_select") = 0;
BattleMenuWindow g_TOBtlMenuWindowStack[BTL_WINDOW_STACK_DEPTH] PAL_DATA("btl_windows") = { 0 };
s8 g_BtlActionDepth PAL_DATA("btl_depth") = 0;
s16 g_TOBtlWindowMinWidth PAL_DATA("btl_min_width") = 0;

/* Moving to the next action saves the whole selection, including the
 * selected mask and both group arrays. Going back restores the copy. */
BattleTargetSelection toTarget PAL_DATA("btl_target") = { 0 };
BattleTargetSelection g_TOBtlSavedTargetSelection PAL_DATA("btl_target_saved") = { 0 };
s16 g_TOBtlActiveChrIdx PAL_DATA("btl_active_chr") = 0;

/* The command preview and MsSetBtlCommand share one four-action command. */
BattleCommand g_TOBtlPendingCommand PAL_DATA("btl_pending") = { 0 };
s32 g_TOBtlGilInputAmount PAL_DATA("btl_gil_amount") = 0;
#endif
