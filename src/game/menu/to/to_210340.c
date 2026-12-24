/* tu_238 0x210340-0x212ea8: low; ~TOBtlInitAnm (config/tu_map.tsv) */
#include "common.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_panel.h"
#include "ffx/op_pad.h"

void TOBtlInitAnm(void)
{
    g_TOBtlMainWinFirstOpen = 1;
}

int func_00210350(void)
{
    return -1;
}

void TOBtlSetTargetCallback(BattleMenuWindow *window)
{
    window->open = TOOpenBtlWinTarget;
    window->update = TOWaitBtlWinTarget;
    window->close = TOCloseBtlWinTarget;
    window->initialize = 0;
    window->render = TODrawWaitBtlWinTarget;
}

void TOBtlSetCallback(BattleMenuWindow *window)
{
    switch (window->kind) {
    case 0:
        if (MsCheckLeftWindow(window->owner) > 0 && g_TOBtlMainWinFirstOpen == 1) {
            window->open = TOOpenBtlLimitBreak;
        } else {
            window->open = TOOpenBtlWinMain;
        }
        window->update = TOWaitBtlWinMain;
        window->close = TOCloseBtlWinMain;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinMain;
        break;
    case 13:
        window->open = TOOpenBtlWinRight;
        window->update = TOWaitBtlWinRight;
        window->close = TOCloseBtlWinRight;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinRight;
        break;
    case 12:
        window->open = TOOpenBtlWinLeft;
        window->update = TOWaitBtlWinLeft;
        window->close = TOCloseBtlWinLeft;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinLeft;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 14:
        window->open = TOOpenBtlWinSub;
        window->update = TOWaitBtlWinStd;
        window->close = TOCloseBtlWinSub;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinSub;
        break;
    case 6:
    case 17:
        window->open = TOOpenBtlWinSub;
        window->update = TOWaitBtlWinStd;
        window->close = TOCloseBtlWinSub;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinSub;
        break;
    case 7:
    case 15:
        window->open = TOOpenBtlWinWeapon;
        window->update = TOWaitBtlWinWeapon;
        window->close = TOCloseBtlWinWeapon;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinWeapon;
        break;
    case 5:
        window->open = TOOpenBtlWinSummon;
        window->update = TOWaitBtlWinSummon;
        window->close = TOCloseBtlWinSummon;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinSummon;
        break;
    case 10:
        window->initialize = TOInitBtlWinChange;
        window->open = TOOpenBtlWinChange;
        window->update = TOWaitBtlWinChange;
        window->close = TOCloseBtlWinChange;
        window->render = TODrawWaitBtlWinChange;
        break;
    case 20:
        window->open = TOOpenBtlWinPrepare;
        window->update = TOWaitBtlWinPrepare;
        window->close = TOCloseBtlWinPrepare;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinPrepare;
        break;
    case 21:
    case 22:
        if (window->commandId == 0x3024) {
            TOInitGilInput(100000);
        } else {
            TOInitGilInput(-1);
        }
        window->open = TOOpenBtlWinInputGil;
        window->update = TOWaitBtlWinInputGil;
        window->close = TOCloseBtlWinInputGil;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinInputGil;
        break;
    }
}

extern int g_SgFrameCount;
int TOBtlDrawCommandWindow(BattleMenuWindow *window);

void TOBtlSetWindowLayout(BattleMenuWindow *window)
{
    int w;
    int h;

    switch (window->kind) {
    case 0:
    case 12:
    case 13:
        window->showZero = 0;
        window->nfields = 1;
        window->fields[0] = 0x1000;
        window->posX = g_TOBtlWindowLayoutPosX;
        window->posY = g_TOBtlWindowLayoutPosY;
        window->cols = 1;
        window->rows = 3;
        break;
    case 1:
    case 2:
        window->showZero = 0;
        window->nfields = 2;
        window->fields[0] = 0x1000;
        window->fields[1] = 0x403;
        window->posX = g_TOBtlWindowLayoutPosX;
        window->posY = g_TOBtlWindowLayoutPosY;
        window->cols = 2;
        window->rows = 3;
        break;
    case 3:
    case 4:
    case 14:
        window->showZero = 0;
        window->nfields = 2;
        window->fields[0] = 0x1000;
        window->fields[1] = 0x402;
        window->posX = g_TOBtlWindowLayoutPosX;
        window->posY = g_TOBtlWindowLayoutPosY;
        window->cols = 2;
        window->rows = 3;
        break;
    case 6:
    case 17:
    case 20:
        window->nfields = 3;
        window->showZero = 1;
        window->fields[0] = 0x100;
        window->fields[1] = 0x1000;
        window->fields[2] = 0x202;
        window->posX = g_TOBtlWindowLayoutPosX;
        window->posY = g_TOBtlWindowLayoutPosY;
        window->cols = 2;
        window->rows = 3;
        break;
    case 7:
    case 15:
        window->nfields = 2;
        window->showZero = 0;
        window->fields[0] = 0x700;
        window->fields[1] = 0x1000;
        window->posX = g_TOBtlWindowLayoutPosX;
        window->posY = g_TOBtlWindowLayoutPosY;
        window->cols = 1;
        window->rows = 3;
        break;
    case 5:
    case 10:
        window->showZero = 1;
        window->nfields = 1;
        window->fields[0] = 0x1000;
        window->posX = g_TOBtlWindowLayoutPosX;
        window->posY = g_TOBtlWindowLayoutPosY;
        window->cols = 1;
        window->rows = 3;
        break;
    case 21:
    case 22:
        window->label[0] = MsGetRomBtlText(0x3014, 0);
        window->label[1] = MsGetRomBtlText(0x3015, 0);
        window->nlabels = 2;
        window->nfields = 2;
        window->showZero = 1;
        window->fields[0] = 0x1100;
        window->fields[1] = 0x1200;
        window->posX = g_TOBtlWindowLayoutPosX;
        window->posY = g_TOBtlWindowLayoutPosY;
        window->cols = 1;
        window->rows = 3;
        break;
    }
    window->top = 0;
    window->scrollY = 0;
    window->itemCount = window->count;
    TOBtlScanCommandWH(window);
    w = window->colWidth * window->cols + (window->cols - 1) * 16;
    h = window->rows * 20;
    window->frame[0] = 0;
    window->frame[1] = window->posY;
    window->frame[2] = window->posX + w + 32;
    window->frame[3] = window->posY + h + 2;
    if (window->frame[2] < g_TOBtlWindowMinWidth) {
        window->frame[2] = g_TOBtlWindowMinWidth;
    }
    window->area[0] = window->posX + 16;
    window->area[1] = window->posY + 1;
    window->area[2] = window->area[0] + w;
    window->area[3] = window->area[1] + h;
}

extern char g_TOBtlWinSeqBnormal[];
extern char g_TOBtlWinSeqBnormallay[];
extern char g_TOBtlWinSeqBnormale[];
extern char g_TOBtlWinSeqBnormalelay[];
extern char g_TOBtlWinSeqBnormall[];
extern char g_TOBtlWinSeqBnormalllay[];
extern char g_TOBtlWinSeqBnormalt[];
extern char g_TOBtlWinSeqBnormaltlay[];

int TOOpenBtlWinMain(BattleMenuWindow *window)
{
    TOSeqInitScene(2);
    switch (MsCheckLeftWindow(window->owner)) {
    case 0:
        TOSeqStartScene(2, g_TOBtlWinSeqBnormal);
        TOSeqStartScene(2, g_TOBtlWinSeqBnormallay);
        break;
    case 1:
        TOSeqStartScene(2, g_TOBtlWinSeqBnormale);
        TOSeqStartScene(2, g_TOBtlWinSeqBnormalelay);
        break;
    case 2:
        TOSeqStartScene(2, g_TOBtlWinSeqBnormall);
        TOSeqStartScene(2, g_TOBtlWinSeqBnormalllay);
        break;
    case 3:
        TOSeqStartScene(2, g_TOBtlWinSeqBnormalt);
        TOSeqStartScene(2, g_TOBtlWinSeqBnormaltlay);
        break;
    default:
        TOSeqStartScene(2, g_TOBtlWinSeqBnormal);
        TOSeqStartScene(2, g_TOBtlWinSeqBnormallay);
        break;
    }
    return 1;
}

int TOWaitBtlWinMain(BattleMenuWindow *window)
{
    if (g_TOBtlMainWinFirstOpen == 1) {
        SndPlayClick(2);
        g_TOBtlMainWinFirstOpen = 0;
    }
    _TOBtlGetMainPad(window);
    return 1;
}

int TOCloseBtlWinMain(BattleMenuWindow *window)
{
    TOSeqStopExecScene(2);
    return 1;
}

int func_00210A30(void)
{
    return 0;
}

int TODrawWaitBtlWinMain(BattleMenuWindow *window)
{
    s16 rowCount;
    int start;
    int end;
    int i;
    int color;
    int cursorX;
    int last;

    last = window->count - 1;
    rowCount = (last + window->cols) / window->cols;
    TODrawBoxXYWHC2(window->frame[0], window->frame[1], window->frame[2] - window->frame[0], window->frame[3] - window->frame[1], g_TOBtlWinFrameColor0, g_TOBtlWinFrameColor1);
    TOMkpScrollBar(window->frame[2] - 10, window->area[1], 4, window->area[3] - window->area[1], rowCount, window->rows, window->top / window->cols);
    TOMakePktScissor(window->area[0], window->area[1], window->area[2], window->area[3]);
    window->draw(window);
    if (window->top > window->count) {
        start = window->count;
    } else {
        start = window->top;
        if (start < 0) {
            start = 0;
        }
    }
    {
        int visibleEnd = window->rows * window->cols + start;
        if (visibleEnd > window->count) {
            end = window->count;
        } else {
            end = visibleEnd;
            if (end < 0) {
                end = 0;
            }
        }
    }
    for (i = start; i < end; i++) {
        s16 w;
        s16 h;
        ExcelTextBase base;
        BattleActionData *command;
        u8 *name;
        int usage;
        int x;
        int y;

        if (window->items[i] == 0xFF) {
            continue;
        }
        usage = TOCheckBtlCommandUse(window->owner, window->items[i]);
        if (usage == -4) {
            continue;
        }
        command = MsGetComData(window->items[i], &base.bytes);
        name = base.bytes + command->name.parts[0].offset;
        if (usage < 0) {
            color = 1;
        } else {
            color = 0;
        }
        _TOGetMessageWH(-1, name, &w, &h, 0, 0);
        x = window->area[0] + (window->colWidth - w) / 2 + (i % window->cols) * (window->colWidth + 16);
        y = window->area[1] + ((i - window->top) / window->cols) * 20;
        TODrawPlainTextStyle(name, x, y, color);
        if (i == window->cursor) {
            cursorX = x;
        }
    }
    {
        int cursorY = window->area[1] + ((window->cursor - window->top) / window->cols) * 20;
        TOBtlAddCursorQueue(0, cursorX, cursorY);
    }
    return 0;
}

int func_00210D10(void)
{
    return 0;
}

int TOOpenBtlWinLeft(BattleMenuWindow *window)
{
    TOSeqStartScene(2, g_TOBtlWinSeqBleftw);
    TOSeqStartScene(2, g_TOBtlWinSeqBleftwlay);
    return 1;
}

int TOWaitBtlWinLeft(BattleMenuWindow *window)
{
    _TOBtlGetLeftPad(window);
    return 0;
}

int TOCloseBtlWinLeft(BattleMenuWindow *window)
{
    TOSeqStopExecScene(2);
    return 1;
}

int func_00210D90(void)
{
    return 0;
}

int TODrawWaitBtlWinLeft(BattleMenuWindow *window)
{
    int i;
    int x;
    int y;

    TOBtlDrawCommandWindow(window);
    for (i = 0; i < window->selectionIndex; i++) {
        if (window->selectedRows[i] >= window->top && window->selectedRows[i] < window->top + window->rows * window->cols) {
            if ((g_SgFrameCount & 1) && window->selectedRows[i] >= window->top && window->selectedRows[i] <= window->top + window->rows * window->cols) {
                x = window->area[0];
                x += (window->selectedRows[i] % window->cols) * (window->colWidth + 16);
                y = window->area[1] + ((window->selectedRows[i] - window->top) / window->cols) * 20;
                TOBtlAddCursorQueue(0, x, y);
            }
        }
    }
    if (window->cursor >= window->top && window->cursor < window->top + window->rows * window->cols) {
        x = window->area[0];
        x += (window->cursor % window->cols) * (window->colWidth + 16);
        y = window->area[1] + ((window->cursor - window->top) / window->cols) * 20;
        TOBtlAddCursorQueue(0, x, y);
        return 0;
    }
    NO_RESULT;
}

int func_00210F58(void)
{
    return 0;
}

void _TOBtlGetLeftPad(BattleMenuWindow *window)
{
    s16 previousCursor;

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
    if (toPad.trigger & OP_PAD_TRIANGLE) {
        int command = MsMenuGetChrSkipCommand(window->owner);
        if (command != 0) {
            int mask;
            g_TOBtlPendingCommand.id = window->owner;
            g_TOBtlPendingCommand.actionCount = 1;
            g_TOBtlPendingCommand.actions[0].commandIds[0] = command;
            g_TOBtlPendingCommand.actions[0].commandIds[1] = 0xFF;
            mask = 1 << window->owner;
            toTarget.selectedMask = mask;
            g_TOBtlPendingCommand.actions[0].targets = mask;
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
        if (MsGetSaveChrSummon(window->owner) == 0) {
            if (TOBtlSetNextAction(window->owner, 0x3002) == 1) {
                SndPlayClick(1);
                return;
            }
            SndPlayClick(3);
            return;
        }
        SndPlayClick(3);
        return;
    }
    if (toPad.trigger & OP_PAD_RIGHT) {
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
            SndPlayClick(1);
        }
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
    if (window->cursor < window->top) {
        window->top -= window->cols;
    }
    if (window->cursor >= window->top + window->rows * window->cols) {
        window->top += window->cols;
    }
    if (window->itemCount > window->rows * window->cols) {
        int maxTop = ((window->itemCount + window->cols - 1) / window->cols - window->rows) * window->cols;
        window->top = (window->top > maxTop) ? maxTop : ((window->top < 0) ? 0 : window->top);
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

int TOOpenBtlWinRight(BattleMenuWindow *window)
{
    TOSeqStartScene(2, g_TOBtlWinSeqBrightw);
    TOSeqStartScene(2, g_TOBtlWinSeqBrightwlay);
    return 1;
}

int TOWaitBtlWinRight(BattleMenuWindow *window)
{
    _TOBtlGetRightPad(window);
    return 0;
}

int TOCloseBtlWinRight(BattleMenuWindow *window)
{
    TOSeqStopExecScene(2);
    return 1;
}

int func_00211518(void)
{
    return 0;
}

int TODrawWaitBtlWinRight(BattleMenuWindow *window)
{
    int i;
    int x;
    int y;

    TOBtlDrawCommandWindow(window);
    for (i = 0; i < window->selectionIndex; i++) {
        if (window->selectedRows[i] >= window->top && window->selectedRows[i] < window->top + window->rows * window->cols) {
            if ((g_SgFrameCount & 1) && window->selectedRows[i] >= window->top && window->selectedRows[i] <= window->top + window->rows * window->cols) {
                x = window->area[0];
                x += (window->selectedRows[i] % window->cols) * (window->colWidth + 16);
                y = window->area[1] + ((window->selectedRows[i] - window->top) / window->cols) * 20;
                TOBtlAddCursorQueue(0, x, y);
            }
        }
    }
    if (window->cursor >= window->top && window->cursor < window->top + window->rows * window->cols) {
        x = window->area[0];
        x += (window->cursor % window->cols) * (window->colWidth + 16);
        y = window->area[1] + ((window->cursor - window->top) / window->cols) * 20;
        TOBtlAddCursorQueue(0, x, y);
        return 0;
    }
    NO_RESULT;
}

int func_002116E0(void)
{
    return 0;
}

void _TOBtlGetRightPad(BattleMenuWindow *window)
{
    s16 previousCursor;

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
    if (toPad.trigger & OP_PAD_TRIANGLE) {
        int command = MsMenuGetChrSkipCommand(window->owner);
        if (command != 0) {
            int mask;
            g_TOBtlPendingCommand.id = window->owner;
            g_TOBtlPendingCommand.actionCount = 1;
            g_TOBtlPendingCommand.actions[0].commandIds[0] = command;
            g_TOBtlPendingCommand.actions[0].commandIds[1] = 0xFF;
            mask = 1 << window->owner;
            toTarget.selectedMask = mask;
            g_TOBtlPendingCommand.actions[0].targets = mask;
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
        if (MsGetSaveChrSummon(window->owner) == 0) {
            if (TOBtlSetNextAction(window->owner, 0x3002) == 1) {
                SndPlayClick(1);
                return;
            }
            SndPlayClick(3);
            return;
        }
        SndPlayClick(3);
        return;
    }
    if (toPad.trigger & OP_PAD_LEFT) {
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
            SndPlayClick(1);
        }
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
    if (window->cursor < window->top) {
        window->top -= window->cols;
    }
    if (window->cursor >= window->top + window->rows * window->cols) {
        window->top += window->cols;
    }
    if (window->itemCount > window->rows * window->cols) {
        int maxTop = ((window->itemCount + window->cols - 1) / window->cols - window->rows) * window->cols;
        window->top = (window->top > maxTop) ? maxTop : ((window->top < 0) ? 0 : window->top);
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

int func_00211C28(void)
{
    return 0;
}

int func_00211C30(void)
{
    return 0;
}

int TOOpenBtlWinSub(BattleMenuWindow *window)
{
    TOSeqStartScene(2, g_TOBtlWinSeqBsub);
    TOSeqStartScene(2, g_TOBtlWinSeqBsublay);
    return 1;
}

int TOWaitBtlWinStd(BattleMenuWindow *window)
{
    _TOBtlGetStdPad(window);
    return 0;
}

int TOCloseBtlWinSub(BattleMenuWindow *window)
{
    TOSeqStopExecScene(2);
    return 1;
}

int func_00211CB0(void)
{
    return 0;
}

int TODrawWaitBtlWinSub(BattleMenuWindow *window)
{
    int i;
    int x;
    int y;

    TOBtlDrawCommandWindow(window);
    for (i = 0; i < window->selectionIndex; i++) {
        if (window->selectedRows[i] >= window->top && window->selectedRows[i] < window->top + window->rows * window->cols) {
            if ((g_SgFrameCount & 1) && window->selectedRows[i] >= window->top && window->selectedRows[i] <= window->top + window->rows * window->cols) {
                x = window->area[0];
                x += (window->selectedRows[i] % window->cols) * (window->colWidth + 16);
                y = window->area[1] + ((window->selectedRows[i] - window->top) / window->cols) * 20;
                TOBtlAddCursorQueue(0, x, y);
            }
        }
    }
    if (window->cursor >= window->top && window->cursor < window->top + window->rows * window->cols) {
        x = window->area[0];
        x += (window->cursor % window->cols) * (window->colWidth + 16);
        y = window->area[1] + ((window->cursor - window->top) / window->cols) * 20;
        TOBtlAddCursorQueue(0, x, y);
        return 0;
    }
    NO_RESULT;
}

int func_00211E78(void)
{
    return 0;
}

/* Every row is made of fields, TOBtlSetWindowLayout chooses them. The high byte of a field is its kind (1 icon, 2 number
 * of items, 4 MP cost, 5 and 6 HP and MP of a character, 7 icon of a weapon or armor, 16 name), the low byte the number
 * of digits. */
int TOBtlDrawCommandWindow(BattleMenuWindow *window)
{
    s16 rowCount;
    int start;
    u8 *name;
    int usage;
    int end;
    int i;
    int color;
    int last;

    last = window->count - 1;
    rowCount = (last + window->cols) / window->cols;
    TODrawBoxXYWHC2(window->frame[0], window->frame[1], window->frame[2] - window->frame[0], window->frame[3] - window->frame[1], g_TOBtlWinFrameColor0, g_TOBtlWinFrameColor1);
    TOMkpScrollBar(window->frame[2] - 10, window->area[1], 4, window->area[3] - window->area[1], rowCount, window->rows, window->top / window->cols);
    TOMakePktScissor(window->area[0], window->area[1], window->area[2], window->area[3]);
    window->draw(window);
    if (window->top > window->count) {
        start = window->count;
    } else {
        start = window->top;
        if (start < 0) {
            start = 0;
        }
    }
    {
        int visibleEnd = window->rows * window->cols + start;
        if (visibleEnd > window->count) {
            end = window->count;
        } else {
            end = visibleEnd;
            if (end < 0) {
                end = 0;
            }
        }
    }
    for (i = start; i < end; i++) {
        ExcelTextBase base;
        BattleActionData *command;
        int x;
        int y;
        int j;

        if (window->items[i] == 0xFF) {
            continue;
        }
        usage = TOCheckBtlCommandUse(window->owner, window->items[i]);
        if (usage == -4) {
            continue;
        }
        command = MsGetComData(window->items[i], &base.bytes);
        name = base.bytes + command->name.parts[0].offset;
        x = window->area[0];
        x += (i % window->cols) * (window->colWidth + 16);
        y = window->area[1] + ((i - window->top) / window->cols) * 20;
        for (j = 0; j < window->nfields; j++) {
            u16 field = window->fields[j];
            int digits = field & 0xFF;
            int value;
            SaveEquipment *weapon;

            switch (field >> 8) {
            case 1:
                TOMkpMenuIcon(x, y, command->icon);
                x += 20;
                break;
            case 2:
                x += 5;
                value = MsGetSaveItemNum(window->items[i]);
                if (value > 0 || window->showZero == 1) {
                    TOMkpMesValueType(digits, value, x, y, color);
                }
                x += digits * 12;
                break;
            case 4:
                x += 5;
                value = MsGetCommandMP(window->owner, command);
                if (value > 0 || window->showZero == 1) {
                    TOMkpMesValueType(digits, value, x, y, color);
                }
                x += digits * 12;
                break;
            case 5:
                value = MsGetRamChrHP(window->items[i]);
                if (value > 0 || window->showZero == 1) {
                    TOMkpMesValueType(digits, value, x, y, color);
                }
                x += digits * 12;
                break;
            case 6:
                value = MsGetRamChrMP(window->items[i]);
                if (value > 0 || window->showZero == 1) {
                    TOMkpMesValueType(digits, value, x, y, color);
                }
                x += digits * 12;
                break;
            case 7:
                weapon = MsGetSaveWeapon(window->items[i], &base.bytes);
                TOMkpMenuIcon(x, y, weapon->owner * 2 + weapon->kind + 1);
                if (weapon->owner == weapon->equippedBy) {
                    TOMkpMenuIcon(x, y, 0x31); /* equipped */
                }
                x += 20;
                break;
            case 16:
                if (usage < 0) {
                    color = 1;
                } else {
                    color = 0;
                }
                TOMkpBaseMesFont(name, x, y, color);
                x += window->nameWidth;
                break;
            }
        }
    }
    return 0;
}

void TOBtlDrawSummonPrim(int chr, int x, int y)
{
    TOMkpBtlWindowFrame(x, y, g_TOBtlSummonPrimW, g_TOBtlSummonPrimH);
    TOMkpEasyMesFontLCenter(TOBtlGetChrName(chr), x + g_TOBtlSummonPrimW / 2, y + g_TOBtlSummonPrimNameOfsY);
    TOBtlDrawParamPlate(chr, x + g_TOBtlSummonPrimPlateOfsX, y + g_TOBtlSummonPrimPlateOfsY);
}

int TOOpenBtlWinSummon(BattleMenuWindow *window)
{
    TOSeqStartScene(2, g_TOBtlWinSeqBsub);
    TOSeqStartScene(2, g_TOBtlWinSeqBsublay);
    return 1;
}

int TOWaitBtlWinSummon(BattleMenuWindow *window)
{
    _TOBtlGetStdPad(window);
    return 1;
}

int TOCloseBtlWinSummon(BattleMenuWindow *window)
{
    TOSeqStopExecScene(2);
    return 1;
}

int func_002123B0(void)
{
    return 0;
}

extern s16 g_TOBtlSummonListX; /* parameter plate x */
extern s16 g_TOBtlSummonListRowPitch; /* parameter plate row pitch */

s32 TODrawWaitBtlWinSummon(BattleMenuWindow *window)
{
    s16 summon;

    TOBtlDrawCommandWindow(window);
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    summon = window->items[window->cursor];
    if (summon == 0x30FF) {
        TOBtlDrawSummonPrim(0xF, g_TOBtlSummonListX, 0xB4);
        TOBtlDrawSummonPrim(0x10, g_TOBtlSummonListX, g_TOBtlSummonListRowPitch + 0xB4);
        TOBtlDrawSummonPrim(0x11, g_TOBtlSummonListX, g_TOBtlSummonListRowPitch * 2 + 0xB4);
    } else {
        TOBtlDrawSummonPrim(summon, g_TOBtlSummonListX, g_TOBtlSummonListRowPitch * 2 + 0xB4);
    }
    {
        s32 x = window->area[0] + (window->cursor % window->cols) * (window->colWidth + 16);
        s32 y = window->area[1] + ((window->cursor - window->top) / window->cols) * 20;

        TOBtlAddCursorQueue(0, x, y);
    }
    return 0;
}

int func_002124F0(void)
{
    return 0;
}

int TOOpenBtlWinWeapon(BattleMenuWindow *window)
{
    TOSeqStartScene(2, g_TOBtlWinSeqBsub);
    TOSeqStartScene(2, g_TOBtlWinSeqBsublay);
    return 1;
}

int TOWaitBtlWinWeapon(BattleMenuWindow *window)
{
    _TOBtlGetStdPad(window);
    return 1;
}

int TOCloseBtlWinWeapon(BattleMenuWindow *window)
{
    TOSeqStopExecScene(2);
    return 1;
}

int func_00212570(void)
{
    return 0;
}

void TOBtlDrawWeaponAbilityWindow(int id, int x, int y);

s32 TODrawWaitBtlWinWeapon(BattleMenuWindow *window)
{
    s16 weapon;

    TOBtlDrawCommandWindow(window);
    {
        s32 x = window->area[0] + (window->cursor % window->cols) * (window->colWidth + 16);
        s32 y = window->area[1] + ((window->cursor - window->top) / window->cols) * 20;

        TOBtlAddCursorQueue(0, x, y);
    }
    weapon = window->items[window->cursor];
    if (weapon != 0xFF) {
        TOBtlDrawWeaponAbilityWindow(weapon, window->frame[2] + 0x14, 0x16D);
    }
    return 0;
}

int func_00212638(void)
{
    return 0;
}

int TOOpenBtlWinPrepare(BattleMenuWindow *window)
{
    TOSeqStartScene(2, g_TOBtlWinSeqBsub);
    TOSeqStartScene(2, g_TOBtlWinSeqBsublay);
    return 1;
}

int TOWaitBtlWinPrepare(BattleMenuWindow *window)
{
    _TOGetPadStatusPrepare(window);
    return 1;
}

int TOCloseBtlWinPrepare(BattleMenuWindow *window)
{
    TOSeqStopExecScene(2);
    return 1;
}

int func_002126B8(void)
{
    return 0;
}

int TODrawWaitBtlWinPrepare(BattleMenuWindow *window)
{
    int i;
    int x;
    int y;

    TOBtlDrawCommandWindow(window);
    for (i = 0; i < window->selectionIndex; i++) {
        if (window->selectedRows[i] >= window->top && window->selectedRows[i] < window->top + window->rows * window->cols) {
            if ((g_SgFrameCount & 1) && window->selectedRows[i] >= window->top && window->selectedRows[i] <= window->top + window->rows * window->cols) {
                x = window->area[0] - 10;
                x += (window->selectedRows[i] % window->cols) * (window->colWidth + 16);
                y = window->area[1] + ((window->selectedRows[i] - window->top) / window->cols) * 20;
                TOBtlAddCursorQueue(0, x, y);
            }
        }
    }
    if (window->cursor >= window->top && window->cursor < window->top + window->rows * window->cols) {
        x = window->area[0];
        x += (window->cursor % window->cols) * (window->colWidth + 16);
        y = window->area[1] + ((window->cursor - window->top) / window->cols) * 20;
        TOBtlAddCursorQueue(0, x, y);
        return 0;
    }
    NO_RESULT;
}

int func_00212880(void)
{
    return 0;
}

/* A negative limit: only the party's own gil limits the amount. */
void TOInitGilInput(int limit)
{
    char buf[0x10];
    s32 gil;

    memset(&g_TOBtlGilInputBox, 0, 0x1C);
    gil = MsGetGIL();
    g_TOBtlGilInputBox.ownedGil = gil;
    if (limit < 0 || gil < limit) {
        g_TOBtlGilInputBox.maxGil = gil;
    } else {
        g_TOBtlGilInputBox.maxGil = limit;
    }
    g_TOBtlGilInputBox.remainingGil = g_TOBtlGilInputBox.ownedGil;
    g_TOBtlGilInputBox.inputGil = 0;
    g_TOBtlGilInputBox.h6 = 0;
    g_TOBtlGilInputBox.digit = 0;
    sprintf(buf, g_TOBtlGilInputFmt, g_TOBtlGilInputBox.maxGil);
    g_TOBtlGilInputBox.lastDigit = strlen(buf) - 1;
    g_TOBtlGilInputAmount = 0;
}

int TOOpenBtlWinInputGil(BattleMenuWindow *window)
{
    TOSeqStartScene(2, g_TOBtlWinSeqBsub);
    TOSeqStartScene(2, g_TOBtlWinSeqBsublay);
    return 1;
}

typedef struct {
    s32 v[9];
} Pow10Tbl;

extern Pow10Tbl g_TOBtlGilInputPow10Tbl;

int TOWaitBtlWinInputGil(BattleMenuWindow *window)
{
    Pow10Tbl pow10 = g_TOBtlGilInputPow10Tbl;
    u16 pad = g_TOMenuPadRepeat;

    if (pad & OP_PAD_LEFT) {
        g_TOBtlGilInputBox.digit++;
        SndPlayClick(1);
    }
    if (pad & OP_PAD_RIGHT) {
        g_TOBtlGilInputBox.digit--;
        SndPlayClick(1);
    }
    if (g_TOBtlGilInputBox.digit < 0) {
        g_TOBtlGilInputBox.digit = g_TOBtlGilInputBox.lastDigit;
    }
    if (g_TOBtlGilInputBox.digit > g_TOBtlGilInputBox.lastDigit) {
        g_TOBtlGilInputBox.digit = 0;
    }
    if (pad & OP_PAD_UP) {
        if (g_TOBtlGilInputBox.inputGil < g_TOBtlGilInputBox.maxGil) {
            SndPlayClick(1);
        }
        g_TOBtlGilInputBox.inputGil += pow10.v[g_TOBtlGilInputBox.digit];
    }
    if (pad & OP_PAD_DOWN) {
        if (g_TOBtlGilInputBox.inputGil > 0) {
            SndPlayClick(1);
        }
        g_TOBtlGilInputBox.inputGil -= pow10.v[g_TOBtlGilInputBox.digit];
    }
    if (g_TOBtlGilInputBox.inputGil > g_TOBtlGilInputBox.maxGil) {
        g_TOBtlGilInputBox.inputGil = g_TOBtlGilInputBox.maxGil;
    }
    if (g_TOBtlGilInputBox.inputGil < 0) {
        g_TOBtlGilInputBox.inputGil = 0;
    }
    g_TOBtlGilInputBox.remainingGil = g_TOBtlGilInputBox.ownedGil - g_TOBtlGilInputBox.inputGil;
    if (pad & OP_PAD_CIRCLE) {
        if (TOBtlSetNextAction(window->owner, window->items[0]) == 1) {
            g_TOBtlGilInputAmount = g_TOBtlGilInputBox.inputGil;
            SndPlayClick(1);
        } else {
            SndPlayClick(3);
        }
        NO_RESULT;
    }
    if (pad & OP_PAD_CROSS) {
        if (g_BtlActionDepth > 0) {
            g_TOBtlGilInputAmount = 0;
            TOBtlSetPrevAction();
            window->state++;
            SndPlayClick(4);
        }
        NO_RESULT;
    }
    return 1;
}

int TOCloseBtlWinInputGil(BattleMenuWindow *window)
{
    TOSeqStopExecScene(2);
    return 1;
}

int func_00212BF0(void)
{
    return 0;
}

int TODrawWaitBtlWinInputGil(BattleMenuWindow *window)
{
    int x;
    int y;
    s16 textW;
    s16 textH;
    int labelW;
    int totalW;
    int totalH;

    labelW = 0;

    window->label[0] = MsGetRomBtlText(0x3014, 0);
    _TOGetMessageWH(0, window->label[0], &textW, &textH, 0, 0);
    if (textW > labelW) {
        labelW = textW;
    }
    window->label[1] = MsGetRomBtlText(0x3015, 0);
    _TOGetMessageWH(0, window->label[1], &textW, &textH, 0, 0);
    if (textW > labelW) {
        labelW = textW;
    }
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        totalW = labelW + 0x6C;
        totalH = window->rows * 20;
    } else {
        totalW = labelW + 0x51;
        totalH = window->rows * 20;
    }
    window->top = 0;
    window->scrollY = 0;
    window->itemCount = window->count;
    window->frame[0] = 0;
    window->frame[1] = window->posY;
    window->frame[2] = window->posX + totalW + 32;
    window->frame[3] = window->posY + totalH + 2;
    if (window->frame[2] < g_TOBtlWindowMinWidth) {
        window->frame[2] = g_TOBtlWindowMinWidth;
    }
    window->area[0] = window->posX + 16;
    window->area[1] = window->posY + 1;
    window->area[2] = window->area[0] + totalW;
    window->area[3] = window->area[1] + totalH;
    TODrawBoxXYWHC2(window->frame[0], window->frame[1], window->frame[2] - window->frame[0], window->frame[3] - window->frame[1], g_TOBtlWinFrameColor0, g_TOBtlWinFrameColor1);
    TOMakePktScissor(window->area[0] - 20, window->area[1], window->area[2], window->area[3]);
    x = window->area[2];
    y = window->area[1];
    TOMkpBaseMesFontPlain(window->label[0], window->area[0] - 20, y + 4);
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        int cursorOfs = g_TOBtlGilInputBox.digit * 12 + 12;
        TODrawBoxXYWHC2(x - cursorOfs, y + 4, 12, 20, 0x80008080, 0x80008080);
    } else {
        int cursorOfs = g_TOBtlGilInputBox.digit * 9 + 9;
        TODrawBoxXYWHC2(x - cursorOfs, y + 4, 9, 20, 0x80008080, 0x80008080);
    }
    TOMkpValueFontLClutRightType(9, g_TOBtlGilInputBox.inputGil, x, y + 4, 0);
    TOMkpBaseMesFontPlain(window->label[1], window->area[0] - 20, y + 0x22);
    TOMkpValueFontLClutRightType(9, g_TOBtlGilInputBox.remainingGil, x, y + 0x22, 0);
    return 0;
}
