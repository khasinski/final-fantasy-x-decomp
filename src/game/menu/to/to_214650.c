/* tu_240 0x214650-0x216fa0: low; ~TOBtlInit (config/tu_map.tsv) */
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

extern char g_TOBtlWindowSeqDumm79[];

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

    for (i = 0; i < 18; i++) {
        g_TOBtlCursorMemorySetFlags[i] = 0;
    }
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 10; j++) {
            g_TOBtlCursorSaveTable[i][j] = (BattleCursorSave){0};
            for (k = 0; k < 4; k++) {
                g_TOBtlCursorSaveTable[i][j].selectedItems[k] = 0xFF;
            }
            g_TOBtlCursorSaveTable[i][j].commandId = 0xFF;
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
    TOSeqGetNum(2, g_TOBtlWindowSeqDumm79, &g_TOBtlWindowMinWidth);
    TOSetExeMessageWindowArea(1);
    memset(g_TOBtlMenuWindowStack, 0, sizeof(g_TOBtlMenuWindowStack));
    memset(&toTarget, 0, sizeof(toTarget));
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 10; j++) {
            g_TOBtlCursorSaveTable[i][j].targetMask = 0;
        }
    }
    g_TOBtlActiveChrIdx = 0xFF;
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
    TOSeqInitAllScene(2);
}

void TOControlBtlWindow(void)
{
    int i;
    BattleMenuWindow *window;

    TOSeqCtrl(2);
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
    if (MsBattleGetStatus() == 1 && g_TOBtlActiveChrMask != 0) {
        TOBtlCtrlActiveChrCursor();
        TOBtlResetCursorQueue();
        for (i = 0; i < 8; i++) {
            switch (g_TOBtlMenuWindowStack[i].state) {
            case 0:
                break;
            case 2:
                window = &g_TOBtlMenuWindowStack[i];
                if (window->initialize != 0) {
                    window->initialize(window);
                }
                window->state++;
                break;
            case 3:
                window = &g_TOBtlMenuWindowStack[i];
                if (window->open(window) == 1) {
                    window->state++;
                }
                break;
            case 4: {
                BattleMenuWindow *current = &g_TOBtlMenuWindowStack[i];

                current->update(current);
                break;
            }
            case 1:
            case 5:
                g_TOBtlMenuWindowStack[i].state++;
                break;
            case 6:
                window = &g_TOBtlMenuWindowStack[i];
                if (window->close(window) == 1) {
                    window->state = 0;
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
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOSeqDraw(2, 0);
    TOBtlDrawDamageValue2();
    TOBtlDrawSimpleHelpMes(0);
    TOBtlDrawSimpleHelpMes(1);
    if (MsBattleGetStatus() != 2 && MsBattleGetStatus() != 1) {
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
        for (i = 0; i < 8; i++) {
            if (g_TOBtlMenuWindowStack[i].state >= 3) {
                BattleMenuCallback fn = g_TOBtlMenuWindowStack[i].render;
                if (fn != 0) {
                    fn(&g_TOBtlMenuWindowStack[i]);
                }
            }
        }
        TOBtlDrawHelpWin();
        TOBtlDrawInfoWin(toTarget.selectedId, 0x14, 0x46);
        TOBtlDrawInfoWinMes(toTarget.selectedId);
    }
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOSeqDraw(2, 1);
    TOBtlDrawCursorQueue();
}

void TOClearBtlWindow(void)
{
    TOBtlStopLimitTimer();
    TOInitPadData();
    TOSetExeMessageWindowArea(0);
    g_TOBtlWindowActive = 0;
}

extern s16 D_00692040[];
void TOBtlInitAnm(void);
void TOBtlInitCtbWindow(void);

void TOSetBtlActiveChr(int chr)
{
    if (MsBattleGetStatus() == 1 && g_TOBtlActiveChrMask == 0) {
        memset(D_00690678, 0, 0x20);
        D_00690698 = 0;
        g_TOBtlTwoSelectMode = 0;
        g_TOBtlGilInputAmount = 0;
        memset(g_TOBtlMenuWindowStack, 0, sizeof(g_TOBtlMenuWindowStack));
        g_BtlActionDepth = -1;
        memset(D_00692040, 0, 8);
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
        TOBtlSetNextAction(chr, 0xFE);
    }
}

extern u16 g_TOBtlReservedMp;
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
        {
            commandId = 0x3115;
            __builtin_memcpy(&g_TOBtlSavedTargetSelection, &toTarget, sizeof(toTarget));
        }
        if (g_TOBtlTwoSelectMode == 0x10000) {
            u8 *textBase;
            BattleActionData *data = MsGetComData(g_TOBtlMenuWindowStack[g_BtlActionDepth].commandId, &textBase);
            D_00692040[3] = MsGetCommandMP(g_TOBtlMenuWindowStack[g_BtlActionDepth].owner, data);
        }
    }

    {
        int next;
        switch (commandId) {
        case 0xFFFE:
            next = 0xD;
            break;
        case 0xFFFF:
            next = 0xC;
            break;
        default:
            next = TOCheckBtlCommandUse(chr, commandId);
            if (next < 0) {
                return 0;
            }
            break;
        }

        if (next == 0xFF) {
            TOBtlFinishCommand();
            return 1;
        }

        if (g_BtlActionDepth >= 0) {
            g_TOBtlMenuWindowStack[g_BtlActionDepth].state = 6;
            g_TOBtlMenuWindowStack[g_BtlActionDepth].selectedItems[g_TOBtlMenuWindowStack[g_BtlActionDepth].selectionIndex] = commandId;
        }
        g_BtlActionDepth++;
        memset(&g_TOBtlMenuWindowStack[g_BtlActionDepth], 0, sizeof(BattleMenuWindow));
        g_TOBtlMenuWindowStack[g_BtlActionDepth].selectedItems[0] = 0xFF;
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
        g_TOBtlMenuWindowStack[g_BtlActionDepth].state = 1;
        if (next < 0x81) {
            TOBtlSetCommand(g_BtlActionDepth, chr, commandId);
        }
        if (next == 0xFE) {
            TOBtlSetTarget(g_BtlActionDepth, chr, commandId);
        }
    }
    if (MsGetSaveConfigCursorSave() == 1
        && (s8)g_TOBtlCursorMemorySetFlags[g_TOBtlActiveChrIdx] == 1
        && (u16)(g_TOBtlMenuWindowStack[1].commandId + 2) >= 2) {
        BattleMenuWindow *window = &g_TOBtlMenuWindowStack[g_BtlActionDepth];

        if (window->owner < 0x12) {
            TOBtlSetDefaultCursorPos(window);
        }
    }
    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget == 1) {
        if (toTarget.aliveMask == 0xFFFFFFFFU && toTarget.groupMode == 0) {
            for (i = 0; i < g_TOBtlAllyCount; i++) {
                if (MsGetChrStatDeath(g_TOBtlAllyIds[i]) == 1) {
                    toTarget.groupCount = toTarget.allyCount;
                    toTarget.selectedId = g_TOBtlAllyIds[i];
                    toTarget.activeGroups = toTarget.allyGroups;
                    toTarget.side = 0;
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
    window->state = 5;
    window->owner = g_TOBtlActiveChrIdx;
    window->selectedItems[0] = 0xFF;
    if (window->commandId == 0x311E) {
        g_TOBtlTwoSelectMode = 0;
    }
    if (window->commandId == 0x3029) {
        g_TOBtlTwoSelectMode = 0;
    }
    if (window->isTarget == 1) {
        int depth = g_BtlActionDepth - 1;
        window->commandsDone = g_TOBtlMenuWindowStack[depth].commandsDone;
    }
    g_BtlActionDepth--;
    previous = &g_TOBtlMenuWindowStack[g_BtlActionDepth];
    previous->state = 2;
    if (previous->selectionIndex >= previous->selectionCount && previous->selectionIndex > 0) {
        previous->selectionIndex--;
    }
    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget == 1) {
        __builtin_memcpy(&toTarget, &g_TOBtlSavedTargetSelection, sizeof(toTarget));
        D_00692040[3] = 0;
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
        g_TOBtlPendingCommand.actions[i].commandIds[0] = 0xFF;
        g_TOBtlPendingCommand.actions[i].commandIds[1] = 0xFF;
        g_TOBtlPendingCommand.actions[i].targets = 0;
    }
    actionCount = 0;
    commandCount = 0;
    for (i = 0; i <= g_BtlActionDepth; i++) {
        int item = g_TOBtlMenuWindowStack[i].selectedItems[0];
        if ((u16)item == 0xFFFF) {
            continue;
        }
        if ((u16)item == 0xFFFE) {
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
    if (g_TOBtlTwoSelectMode == 0x100) {
        BattleMenuWindow *windows = g_TOBtlMenuWindowStack;
        g_TOBtlPendingCommand.actions[0].commandIds[0] = 0x311E;
        g_TOBtlPendingCommand.actions[0].commandIds[1] = windows[2].selectedItems[0];
        g_TOBtlPendingCommand.actions[1].commandIds[0] = windows[2].selectedItems[1];
        actionCount = 2;
    }
    if (actionCount == 0) {
        actionCount = 1;
    }
    g_TOBtlPendingCommand.id = (u8)g_TOBtlMenuWindowStack[0].owner;
    g_TOBtlPendingCommand.actionCount = (u8)actionCount;
    MsSetMenuCommand(&g_TOBtlPendingCommand);
    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget == 0) {
        targets = 1 << g_TOBtlMenuWindowStack[g_BtlActionDepth].owner;
    } else {
        targets = toTarget.selectedMask;
    }
    if (g_TOBtlPendingCommand.actions[0].commandIds[1] == 0xFF) {
        TOBtlCtrlCtbWindow((s16)g_TOBtlPendingCommand.actions[0].commandIds[0], targets);
    } else {
        TOBtlCtrlCtbWindow((s16)g_TOBtlPendingCommand.actions[0].commandIds[1], targets);
    }
}

void TOBtlFinishCommand(void)
{
    TOControlMsSetMenuCommand();
    MsSetBtlCommand(&g_TOBtlPendingCommand, g_TOBtlGilInputAmount, 0);
    if (MsGetSaveConfigCursorSave() == 1 && g_TOBtlPendingCommand.id < 0x12) {
        TOBtlMemoryCursorPos();
    }
    TOBtlCloseHelpWin();
    TOClearBtlActiveChr(g_TOBtlActiveChrIdx);
    TOSeqInitAllScene(2);
    g_TOBtlActiveChrIdx = 0xFF;
}

void TOMakeClampedRect(U3Rect *rect, int x, int y, int w, int h)
{
    rect->x1 = x + w;
    rect->x0 = x;
    rect->y0 = y;
    rect->y1 = y + h;
    rect->x0 = (rect->x0 > 0x1FF) ? 0x1FF : (rect->x0 >= 0) ? rect->x0 : 0;
    rect->y0 = (rect->y0 > 0x19F) ? 0x19F : (rect->y0 >= 0) ? rect->y0 : 0;
    rect->x1 = (rect->x1 > 0x1FF) ? 0x1FF : (rect->x1 >= 0) ? rect->x1 : 0;
    rect->y1 = (rect->y1 > 0x19F) ? 0x19F : (rect->y1 >= 0) ? rect->y1 : 0;
}

void func_002156B0(s16 v)
{
    D_003249A8 = v;
}

void TOBtlSetStatusWinDisp(s8 disp)
{
    g_TOBtlStatusWinDisp = disp;
}

/* What a choice leads to: the number of the submenu it opens, 0xFE the choice of a target, 0xFF the finished command
 * (0 for item 0xFE, the main window). Negative: it cannot be used, -4 means it is not even shown. */
int TOCheckBtlCommandUse(int owner, int item)
{
    struct { u8 *text; int count; } output;
    BattleActionData *command;
    int kind;
    if (item == 0xFE) {
        return 0;
    }
    if (item == 0xFF) {
        return -2;
    }
    command = MsGetComData(item, &output.text);
    if (MsGetCommandUse(owner, item) == 1) {
        return -1;
    }
    if (MsCheckUseCommand(owner, command, g_TOBtlReservedMp) == -1) {
        return -2;
    }
    kind = command->menuFlags & 0xF8;
    if (kind == 8 || kind == 16) {
        TOGetSaveWindow(owner, command->submenu, &output.count);
        if (output.count == 0) {
            return kind != 8 ? -3 : -4;
        }
        return command->submenu;
    }
    if (command->targeting & 1) {
        return 0xFE;
    }
    return g_TOBtlTwoSelectMode == 0x100 ? 0xFE : 0xFF;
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
    if (g_TOBtlTwoSelectMode == 0x100) {
        toTarget.canSwitchSide = 0;
        toTarget.side = 0;
        toTarget.groupCount = 1;
        toTarget.groupMode = 2;
        toTarget.activeGroups = toTarget.allyGroups;
        mask = toTarget.participantMask & toTarget.cursorMask & toTarget.event0Mask;
        toTarget.allyCount = 1;
        toTarget.cursor = 0;
        toTarget.allyGroups[0] = mask;
        toTarget.selectedMask = mask;
        toTarget.selectedId = 0xFF;
    }
    return 1;
}

u16 *TOGetSaveWindow(int chr, int kind, s32 *out)
{
    s32 count = 0;
    u16 *items = MsGetSaveWindow(chr, kind, &count);

    switch (kind) {
    case 6:
    case 17:
    case 20:
        *out = count;
        break;
    case 7:
    case 15:
        for (; count > 0 && items[count - 1] == 0xFF; count--) {
        }
        *out = count;
        if (*out <= 0) {
            *out = 1;
        }
        break;
    default:
        for (; count > 0 && items[count - 1] == 0xFF; count--) {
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
    case 0xFE:
        window->selectionIndex = 0;
        window->kind = 0;
        window->selectionCount = 1;
        break;
    case 0xFFFE:
        window->kind = 0xD;
        window->selectionCount = 1;
        window->selectionIndex = 0;
        break;
    case 0xFFFF:
        window->kind = 0xC;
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
            if (g_TOBtlMenuWindowStack[g_BtlActionDepth].commandId == 0x311E) {
                g_TOBtlTwoSelectMode = 0x100;
                g_TOBtlMenuWindowStack[g_BtlActionDepth].selectionCount = 2;
            }
            if (g_TOBtlMenuWindowStack[g_BtlActionDepth].commandId == 0x3029) {
                g_TOBtlTwoSelectMode = 0x10000;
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

        if (commandId == 0xFF) {
            continue;
        }
        command = MsGetComData(commandId, &textBase);
        if ((command->menuFlags & 0xF8) == 8) {
            TOGetSaveWindow(window->owner, command->submenu, &count);
            if (count == 0) {
                continue;
            }
        }
        _TOGetMessageWH(-1, textBase + command->name.parts[0].offset, &width, &height, 0, 0);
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
            width += 12;
            break;
        case 2:
        case 4:
            width += param * 12;
            width += 5;
            break;
        case 1:
        case 7:
            width += 20;
            break;
        case 17: {
            u16 labelW;
            u16 oldWidth;

            /* The labels are counted with the field index too. Only the width of the last one is added. */
            i = 0;
            if (window->nlabels > 0) {
                do {
                    _TOGetMessageWH(-1, window->label[i], &labelTextW, &labelTextH, 0, 0);
                    labelW = labelTextW;
                } while (++i < window->nlabels);
            } else {
                labelW = labelTextW;
            }
            oldWidth = width;
            width = oldWidth + labelW;
            break;
        }
        case 5:
        case 6:
            width += param * 12;
            break;
        case 18:
            width += param * 12;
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
            g_TOBtlPendingCommand.id = window->owner;
            g_TOBtlPendingCommand.actionCount = 1;
            g_TOBtlPendingCommand.actions[0].commandIds[0] = command;
            g_TOBtlPendingCommand.actions[0].commandIds[1] = 0xFF;
            toTarget.selectedMask = 1 << window->owner;
            g_TOBtlPendingCommand.actions[0].targets = 1 << window->owner;
            MsSetBtlCommand(&g_TOBtlPendingCommand, 0, 0);
            TOClearBtlActiveChr(g_TOBtlActiveChrIdx);
            TOBtlCloseHelpWin();
            TOSeqInitAllScene(2);
            g_TOBtlActiveChrIdx = 0xFF;
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
    }

    if (toPad.trigger & OP_PAD_L1) {
        if (MsGetSaveChrSummon(window->owner) != 0) {
            SndPlayClick(3);
            return;
        }
        if (TOBtlSetNextAction(window->owner, 0x3002) == 1) {
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
        return;
    }

    if (toPad.trigger & OP_PAD_LEFT) {
        if (MsCheckLeftWindow(window->owner) > 0) {
            TOBtlSetNextAction(window->owner, 0xFFFF);
            SndPlayClick(1);
            return;
        }
    }

    if (toPad.trigger & OP_PAD_RIGHT) {
        TOGetSaveWindow(window->owner, 0xD, &count);
        if (count == 0) {
            SndPlayClick(3);
            return;
        }
        TOBtlSetNextAction(window->owner, 0xFFFE);
        SndPlayClick(1);
        return;
    }

    previousCursor = window->cursor;
    if (toPad.repeat & OP_PAD_UP) {
        window->cursor -= window->cols;
    }
    if (toPad.repeat & OP_PAD_DOWN) {
        window->cursor += window->cols;
    }
    if (window->cursor < 0) {
        window->cursor += window->cols;
    }
    if (window->cursor >= window->itemCount) {
        if (window->cursor / window->cols > (window->itemCount - 1) / window->cols) {
            window->cursor -= window->cols;
        } else {
            window->cursor = window->itemCount - 1;
        }
    }

    window->selectedItems[window->selectionIndex] = window->items[window->cursor];
    window->selectedRows[window->selectionIndex] = window->cursor;

    if (toPad.trigger & OP_PAD_CROSS) {
        if (window->selectionIndex > 0) {
            window->selectedItems[window->selectionIndex] = 0xFF;
            window->selectedRows[window->selectionIndex] = 0xFF;
            window->selectionIndex--;
            window->cursor = window->selectedRows[window->selectionIndex];
            window->selectedItem = window->selectedItems[window->selectionIndex];
            MsSetUseItem(0);
            SndPlayClick(4);
            return;
        }
        if (g_BtlActionDepth > 0) {
            TOBtlSetPrevAction();
            window->state++;
            SndPlayClick(4);
            return;
        }
        return;
    }

    if (toPad.trigger & OP_PAD_CIRCLE) {
        if (TOCheckBtlCommandUse(window->owner, window->selectedItems[window->selectionIndex]) < 0) {
            SndPlayClick(3);
            return;
        }
        window->selectedItems[window->selectionIndex] = window->items[window->cursor];
        window->selectedRows[window->selectionIndex] = window->cursor;
        window->selectionIndex++;
        if (window->selectionIndex < window->selectionCount) {
            MsSetUseItem(window->selectedItems[0]);
            SndPlayClick(1);
            return;
        }
        if (TOBtlSetNextAction(window->owner, window->items[window->cursor]) == 1) {
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
        return;
    }

    if (window->cursor < window->top) {
        window->top -= window->cols;
        window->draw = TOBtlPadScrollDown;
    }
    if (window->cursor >= window->top + window->rows * window->cols) {
        window->top += window->cols;
        window->draw = TOBtlPadScrollUp;
    }
    if (window->rows * window->cols < window->itemCount) {
        /* count: the last possible top */
        count = ((window->itemCount + window->cols - 1) / window->cols - window->rows) * window->cols;
        window->top = (window->top > count) ? count : (window->top < 0 ? 0 : window->top);
    } else {
        window->top = 0;
    }

    if (window->cursor != previousCursor) {
        window->selectedItem = window->items[window->cursor];
        window->selectedRows[window->selectionIndex] = window->cursor;
        window->selectedItems[window->selectionIndex] = window->items[window->cursor];
        SndPlayClick(1);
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
            SndPlayClick(1);
            g_TOBtlPendingCommand.id = window->owner;
            g_TOBtlPendingCommand.actionCount = 1;
            g_TOBtlPendingCommand.actions[0].commandIds[0] = command;
            g_TOBtlPendingCommand.actions[0].commandIds[1] = 0xFF;
            toTarget.selectedMask = 1 << window->owner;
            g_TOBtlPendingCommand.actions[0].targets = 1 << window->owner;
            MsSetBtlCommand(&g_TOBtlPendingCommand, 0, 0);
            TOClearBtlActiveChr(g_TOBtlActiveChrIdx);
            TOBtlCloseHelpWin();
            TOSeqInitAllScene(2);
            g_TOBtlActiveChrIdx = 0xFF;
            return;
        }
        SndPlayClick(3);
    }

    if (toPad.trigger & OP_PAD_L1) {
        if (g_BtlActionDepth != 0) {
            SndPlayClick(3);
            return;
        }
        if (MsGetSaveChrSummon(window->owner) != 0) {
            SndPlayClick(3);
            return;
        }
        if (TOBtlSetNextAction(window->owner, 0x3002) == 1) {
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
        return;
    }

    if (g_BtlActionDepth == 0) {
        if (toPad.trigger & OP_PAD_LEFT) {
            if (MsCheckLeftWindow(window->owner) > 0) {
                TOBtlSetNextAction(window->owner, 0xFFFF);
                SndPlayClick(1);
                return;
            }
        }
        if (toPad.trigger & OP_PAD_RIGHT) {
            TOGetSaveWindow(window->owner, 0xD, &count);
            if (count == 0) {
                SndPlayClick(3);
                return;
            }
            TOBtlSetNextAction(window->owner, 0xFFFE);
            SndPlayClick(1);
            return;
        }
    }

    previousCursor = window->cursor;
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
            if (window->cursor < 0) {
                window->cursor += window->cols;
            }
            if (window->cursor >= window->itemCount) {
                if (window->cursor / window->cols > (window->itemCount - 1) / window->cols) {
                    window->cursor -= window->cols;
                } else {
                    window->cursor = window->itemCount - 1;
                }
            }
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

    window->selectedItems[window->selectionIndex] = window->items[window->cursor];
    window->selectedRows[window->selectionIndex] = window->cursor;

    if (toPad.trigger & OP_PAD_CROSS) {
        if (window->selectionIndex > 0) {
            window->selectedItems[window->selectionIndex] = 0xFF;
            window->selectedRows[window->selectionIndex] = 0xFF;
            window->selectionIndex--;
            window->cursor = window->selectedRows[window->selectionIndex];
            window->selectedItem = window->selectedItems[window->selectionIndex];
            MsSetUseItem(0);
            SndPlayClick(4);
            return;
        }
        if (g_BtlActionDepth > 0) {
            TOBtlSetPrevAction();
            window->state++;
            SndPlayClick(4);
            return;
        }
        return;
    }

    if (toPad.trigger & OP_PAD_CIRCLE) {
        if (TOCheckBtlCommandUse(window->owner, window->selectedItems[window->selectionIndex]) < 0) {
            SndPlayClick(3);
            return;
        }
        window->selectedItems[window->selectionIndex] = window->items[window->cursor];
        window->selectedRows[window->selectionIndex] = window->cursor;
        window->selectionIndex++;
        if (window->selectionIndex < window->selectionCount) {
            MsSetUseItem(window->selectedItems[0]);
            SndPlayClick(1);
            return;
        }
        if (TOBtlSetNextAction(window->owner, window->items[window->cursor]) == 1) {
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
        return;
    }

    if (window->cursor < window->top) {
        window->top -= window->cols;
        window->draw = TOBtlPadScrollDown;
    }
    if (window->cursor >= window->top + window->rows * window->cols) {
        window->top += window->cols;
        window->draw = TOBtlPadScrollUp;
    }
    if (window->rows * window->cols < window->itemCount) {
        /* count: the last possible top */
        count = ((window->itemCount + window->cols - 1) / window->cols - window->rows) * window->cols;
        window->top = (window->top > count) ? count : (window->top < 0 ? 0 : window->top);
    } else {
        window->top = 0;
    }

    if (window->cursor != previousCursor) {
        window->selectedItem = window->items[window->cursor];
        window->selectedRows[window->selectionIndex] = window->cursor;
        window->selectedItems[window->selectionIndex] = window->items[window->cursor];
        SndPlayClick(1);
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
            window->selectedItems[window->selectionIndex] = 0xFF;
            window->selectedRows[window->selectionIndex] = 0xFF;
            window->selectionIndex--;
            window->cursor = window->selectedRows[window->selectionIndex];
            window->selectedItem = window->selectedItems[window->selectionIndex];
            MsSetUseItem(0);
            SndPlayClick(4);
            return;
        }
        if (g_BtlActionDepth > 0) {
            TOBtlSetPrevAction();
            window->state++;
            SndPlayClick(4);
            return;
        }
        return;
    }

    if (toPad.trigger & OP_PAD_CIRCLE) {
        if (TOCheckBtlCommandUse(window->owner, window->items[window->cursor]) < 0) {
            SndPlayClick(3);
            return;
        }
        window->selectedItems[window->selectionIndex] = window->items[window->cursor];
        window->selectedRows[window->selectionIndex] = window->cursor;
        window->selectionIndex++;
        if (window->selectionIndex < window->selectionCount) {
            MsSetUseItem(window->selectedItems[0]);
            SndPlayClick(1);
            return;
        }
        if (TOBtlSetNextAction(window->owner, window->items[window->cursor]) == 1) {
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
        return;
    }

    if (toPad.trigger & OP_PAD_L1) {
        SndPlayClick(3);
        return;
    }

    previousCursor = window->cursor;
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
            if (window->cursor < 0) {
                window->cursor += window->cols;
            }
            if (window->cursor >= window->itemCount) {
                if (window->cursor / window->cols > (window->itemCount - 1) / window->cols) {
                    window->cursor -= window->cols;
                } else {
                    window->cursor = window->itemCount - 1;
                }
            }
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

    window->selectedItems[window->selectionIndex] = window->items[window->cursor];
    window->selectedRows[window->selectionIndex] = window->cursor;

    if (window->cursor < window->top) {
        window->top -= window->cols;
        window->draw = TOBtlPadScrollDown;
    }
    if (window->cursor >= window->top + window->rows * window->cols) {
        window->top += window->cols;
        window->draw = TOBtlPadScrollUp;
    }
    if (window->rows * window->cols < window->itemCount) {
        int maxTop = ((window->itemCount + window->cols - 1) / window->cols - window->rows) * window->cols;
        window->top = (window->top > maxTop) ? maxTop : (window->top < 0 ? 0 : window->top);
    } else {
        window->top = 0;
    }

    if (window->cursor != previousCursor) {
        window->selectedItem = window->items[window->cursor];
        SndPlayClick(1);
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

    for (chr = 0; chr < 28; chr++) {
        if ((toTarget.selectedMask >> chr) & 1) {
            MsGetChrTargetPos(chr, &x, &y);
            TOMkpSetEnvWindowSheet();
            if (chr < 20) {
                TOMakePktShapeCursor(4, x, y);
            } else {
                TOMakePktShapeCursor(5, x, y);
            }
        }
    }
}
