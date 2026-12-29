/* tu_238 0x210340-0x212ea8: low; ~TOBtlInitAnm (config/tu_map.tsv) */
/* The command windows of the battle menu. For each kind of window (main list, left and right lists, submenus, summon,
 * weapon and armor, full item list, gil input) it holds the functions that open, update, close and draw it, and sets
 * its place and columns. to_btl_menu.c calls these functions through the window stack. The gil window lets the player
 * set the amount digit by digit. */
#include "common.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_panel.h"
#include "ffx/op_pad.h"
#include "ffx/btl_menu_window.h"
#include "ffx/menu_screens.h"

enum {
    GIL_LABEL_AMOUNT = 0x3014,
    GIL_LABEL_REMAINING = 0x3015,
    GIL_SPARE_CHANGE_MAX = 100000,
    GIL_DIGITS = 9,
    GIL_DIGIT_WIDTH_JP = 12,
    GIL_DIGIT_WIDTH_WESTERN = 9,
    SUMMON_PLATE_TOP = 180
};

void TOBtlInitAnm(void)
{
    g_TOBtlMainWinFirstOpen = 1;
}

/* No window has an animation buffer here. No known caller, like the TODrawOpen and TODrawClose functions below:
 * TOBtlSetCallback installs only the TODrawWait ones. Every window has its functions in the same order: open, wait,
 * close, and the drawing for each of these states. */
int TOBtlSearchFreeAnmBuff(void)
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
    case BTL_WINDOW_MAIN:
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
    case BTL_WINDOW_RIGHT:
        window->open = TOOpenBtlWinRight;
        window->update = TOWaitBtlWinRight;
        window->close = TOCloseBtlWinRight;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinRight;
        break;
    case BTL_WINDOW_LEFT:
        window->open = TOOpenBtlWinLeft;
        window->update = TOWaitBtlWinLeft;
        window->close = TOCloseBtlWinLeft;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinLeft;
        break;
    case BTL_WINDOW_BLACK_MAGIC:
    case BTL_WINDOW_WHITE_MAGIC:
    case BTL_WINDOW_SKILL:
    case BTL_WINDOW_OVERDRIVE:
    case BTL_WINDOW_SPECIAL:
        window->open = TOOpenBtlWinSub;
        window->update = TOWaitBtlWinStd;
        window->close = TOCloseBtlWinSub;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinSub;
        break;
    case BTL_WINDOW_ITEM:
    case BTL_WINDOW_ITEM_2:
        window->open = TOOpenBtlWinSub;
        window->update = TOWaitBtlWinStd;
        window->close = TOCloseBtlWinSub;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinSub;
        break;
    case BTL_WINDOW_EQUIPMENT:
    case BTL_WINDOW_EQUIPMENT_2:
        window->open = TOOpenBtlWinWeapon;
        window->update = TOWaitBtlWinWeapon;
        window->close = TOCloseBtlWinWeapon;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinWeapon;
        break;
    case BTL_WINDOW_SUMMON:
        window->open = TOOpenBtlWinSummon;
        window->update = TOWaitBtlWinSummon;
        window->close = TOCloseBtlWinSummon;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinSummon;
        break;
    case BTL_WINDOW_CHANGE:
        window->initialize = TOInitBtlWinChange;
        window->open = TOOpenBtlWinChange;
        window->update = TOWaitBtlWinChange;
        window->close = TOCloseBtlWinChange;
        window->render = TODrawWaitBtlWinChange;
        break;
    case BTL_WINDOW_PREPARE:
        window->open = TOOpenBtlWinPrepare;
        window->update = TOWaitBtlWinPrepare;
        window->close = TOCloseBtlWinPrepare;
        window->initialize = 0;
        window->render = TODrawWaitBtlWinPrepare;
        break;
    case BTL_WINDOW_GIL:
    case BTL_WINDOW_GIL_2:
        if (window->commandId == BTL_CMD_SPARE_CHANGE) {
            TOInitGilInput(GIL_SPARE_CHANGE_MAX);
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
    case BTL_WINDOW_MAIN:
    case BTL_WINDOW_LEFT:
    case BTL_WINDOW_RIGHT:
        window->showZero = 0;
        window->nfields = 1;
        window->fields[0] = BTL_FIELD(BTL_FIELD_NAME, 0);
        window->posX = g_TOBtlWindowLayoutPosX;
        window->posY = g_TOBtlWindowLayoutPosY;
        window->cols = 1;
        window->rows = 3;
        break;
    case BTL_WINDOW_BLACK_MAGIC:
    case BTL_WINDOW_WHITE_MAGIC:
        window->showZero = 0;
        window->nfields = 2;
        window->fields[0] = BTL_FIELD(BTL_FIELD_NAME, 0);
        window->fields[1] = BTL_FIELD(BTL_FIELD_MP_COST, 3);
        window->posX = g_TOBtlWindowLayoutPosX;
        window->posY = g_TOBtlWindowLayoutPosY;
        window->cols = 2;
        window->rows = 3;
        break;
    case BTL_WINDOW_SKILL:
    case BTL_WINDOW_OVERDRIVE:
    case BTL_WINDOW_SPECIAL:
        window->showZero = 0;
        window->nfields = 2;
        window->fields[0] = BTL_FIELD(BTL_FIELD_NAME, 0);
        window->fields[1] = BTL_FIELD(BTL_FIELD_MP_COST, 2);
        window->posX = g_TOBtlWindowLayoutPosX;
        window->posY = g_TOBtlWindowLayoutPosY;
        window->cols = 2;
        window->rows = 3;
        break;
    case BTL_WINDOW_ITEM:
    case BTL_WINDOW_ITEM_2:
    case BTL_WINDOW_PREPARE:
        window->nfields = 3;
        window->showZero = 1;
        window->fields[0] = BTL_FIELD(BTL_FIELD_ICON, 0);
        window->fields[1] = BTL_FIELD(BTL_FIELD_NAME, 0);
        window->fields[2] = BTL_FIELD(BTL_FIELD_ITEM_COUNT, 2);
        window->posX = g_TOBtlWindowLayoutPosX;
        window->posY = g_TOBtlWindowLayoutPosY;
        window->cols = 2;
        window->rows = 3;
        break;
    case BTL_WINDOW_EQUIPMENT:
    case BTL_WINDOW_EQUIPMENT_2:
        window->nfields = 2;
        window->showZero = 0;
        window->fields[0] = BTL_FIELD(BTL_FIELD_EQUIPMENT_ICON, 0);
        window->fields[1] = BTL_FIELD(BTL_FIELD_NAME, 0);
        window->posX = g_TOBtlWindowLayoutPosX;
        window->posY = g_TOBtlWindowLayoutPosY;
        window->cols = 1;
        window->rows = 3;
        break;
    case BTL_WINDOW_SUMMON:
    case BTL_WINDOW_CHANGE:
        window->showZero = 1;
        window->nfields = 1;
        window->fields[0] = BTL_FIELD(BTL_FIELD_NAME, 0);
        window->posX = g_TOBtlWindowLayoutPosX;
        window->posY = g_TOBtlWindowLayoutPosY;
        window->cols = 1;
        window->rows = 3;
        break;
    case BTL_WINDOW_GIL:
    case BTL_WINDOW_GIL_2:
        window->label[0] = MsGetRomBtlText(GIL_LABEL_AMOUNT, 0);
        window->label[1] = MsGetRomBtlText(GIL_LABEL_REMAINING, 0);
        window->nlabels = 2;
        window->nfields = 2;
        window->showZero = 1;
        window->fields[0] = BTL_FIELD(BTL_FIELD_LABEL, 0);
        window->fields[1] = BTL_FIELD(BTL_FIELD_NUMBER, 0);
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
    w = window->colWidth * window->cols + (window->cols - 1) * BTL_MENU_COLUMN_GAP;
    h = window->rows * BTL_MENU_ROW_PITCH;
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

/* First or last row to draw, inside the list */
static inline int btlClampRow(int row, int count)
{
    int clamped;

    if (row > count) {
        clamped = count;
    } else {
        clamped = row;
        if (clamped < 0) {
            clamped = 0;
        }
    }
    return clamped;
}

/* y of a row of the list */
static inline int btlRowY(BattleMenuWindow *window, int row)
{
    return window->area[1] + ((row - window->top) / window->cols) * BTL_MENU_ROW_PITCH;
}

/* Frame and scroll bar. The rows after it are cut at the edge of the area. */
static inline void btlDrawWindowFrame(BattleMenuWindow *window)
{
    int last;
    s16 rowCount;

    last = window->count - 1;
    rowCount = (last + window->cols) / window->cols;
    TODrawBoxXYWHC2(window->frame[0], window->frame[1], window->frame[2] - window->frame[0], window->frame[3] - window->frame[1], g_TOBtlWinFrameColor0, g_TOBtlWinFrameColor1);
    TOMkpScrollBar(window->frame[2] - 10, window->area[1], 4, window->area[3] - window->area[1], rowCount, window->rows, window->top / window->cols);
    TOMakePktScissor(window->area[0], window->area[1], window->area[2], window->area[3]);
    window->draw(window);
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
    TOSeqInitScene(TO_SEQ_BATTLE);
    switch (MsCheckLeftWindow(window->owner)) {
    case 0:
        TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBnormal);
        TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBnormallay);
        break;
    case BTL_LEFT_EVENT:
        TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBnormale);
        TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBnormalelay);
        break;
    case BTL_LEFT_OVERDRIVE:
        TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBnormall);
        TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBnormalllay);
        break;
    case BTL_LEFT_EVENT | BTL_LEFT_OVERDRIVE:
        TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBnormalt);
        TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBnormaltlay);
        break;
    default:
        TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBnormal);
        TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBnormallay);
        break;
    }
    return 1;
}

int TOWaitBtlWinMain(BattleMenuWindow *window)
{
    if (g_TOBtlMainWinFirstOpen == 1) {
        SndPlayClick(TO_CLICK_OPEN);
        g_TOBtlMainWinFirstOpen = 0;
    }
    _TOBtlGetMainPad(window);
    return 1;
}

int TOCloseBtlWinMain(BattleMenuWindow *window)
{
    TOSeqStopExecScene(TO_SEQ_BATTLE);
    return 1;
}

int TODrawOpenBtlWinMainNop(void)
{
    return 0;
}

int TODrawWaitBtlWinMain(BattleMenuWindow *window)
{
    int start;
    int end;
    int i;
    int color;
    int cursorX;

    btlDrawWindowFrame(window);
    start = btlClampRow(window->top, window->count);
    end = btlClampRow(window->rows * window->cols + start, window->count);
    for (i = start; i < end; i++) {
        s16 w;
        s16 h;
        ExcelTextBase base;
        BattleActionData *command;
        u8 *name;
        int usage;
        int x;
        int y;

        if (window->items[i] == SLOT_EMPTY) {
            continue;
        }
        usage = TOCheckBtlCommandUse(window->owner, window->items[i]);
        if (usage == BTL_CHOICE_HIDDEN) {
            continue;
        }
        command = MsGetComData(window->items[i], &base.bytes);
        name = base.bytes + command->name.parts[0].offset;
        if (usage < 0) {
            color = 1;
        } else {
            color = 0;
        }
        _TOGetMessageWH(BTL_COMMAND_MESSAGE_ID, name, &w, &h, 0, 0);
        x = window->area[0] + (window->colWidth - w) / 2 + (i % window->cols) * (window->colWidth + BTL_MENU_COLUMN_GAP);
        y = window->area[1] + ((i - window->top) / window->cols) * BTL_MENU_ROW_PITCH;
        TODrawPlainTextStyle(name, x, y, color);
        if (i == window->cursor) {
            cursorX = x;
        }
    }
    {
        int cursorY = window->area[1] + ((window->cursor - window->top) / window->cols) * BTL_MENU_ROW_PITCH;
        TOBtlAddCursorQueue(TO_CURSOR_HAND, cursorX, cursorY);
    }
    return 0;
}

int TODrawCloseBtlWinMainNop(void)
{
    return 0;
}

int TOOpenBtlWinLeft(BattleMenuWindow *window)
{
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBleftw);
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBleftwlay);
    return 1;
}

int TOWaitBtlWinLeft(BattleMenuWindow *window)
{
    _TOBtlGetLeftPad(window);
    return 0;
}

int TOCloseBtlWinLeft(BattleMenuWindow *window)
{
    TOSeqStopExecScene(TO_SEQ_BATTLE);
    return 1;
}

int TODrawOpenBtlWinLeftNop(void)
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
                x += (window->selectedRows[i] % window->cols) * (window->colWidth + BTL_MENU_COLUMN_GAP);
                y = btlRowY(window, window->selectedRows[i]);
                TOBtlAddCursorQueue(TO_CURSOR_HAND, x, y);
            }
        }
    }
    if (window->cursor >= window->top && window->cursor < window->top + window->rows * window->cols) {
        x = window->area[0];
        x += (window->cursor % window->cols) * (window->colWidth + BTL_MENU_COLUMN_GAP);
        y = btlRowY(window, window->cursor);
        TOBtlAddCursorQueue(TO_CURSOR_HAND, x, y);
        return 0;
    }
    NO_RESULT;
}

int TODrawCloseBtlWinLeftNop(void)
{
    return 0;
}

void _TOBtlGetLeftPad(BattleMenuWindow *window)
{
    s16 previousCursor;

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
        if (MsGetSaveChrSummon(window->owner) == 0) {
            if (TOBtlSetNextAction(window->owner, BTL_CMD_SWITCH) == 1) {
                SndPlayClick(TO_CLICK_CURSOR);
                return;
            }
            SndPlayClick(TO_CLICK_ERROR);
            return;
        }
        SndPlayClick(TO_CLICK_ERROR);
        return;
    }
    if (toPad.trigger & OP_PAD_RIGHT) {
        if (window->selectionIndex > 0) {
            btlStepBackSelection(window);
            MsSetUseItem(0);
            SndPlayClick(TO_CLICK_CANCEL);
            return;
        }
        if (g_BtlActionDepth > 0) {
            TOBtlSetPrevAction();
            window->state++;
            SndPlayClick(TO_CLICK_CURSOR);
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
    btlWrapCursorRows(window);
    btlStoreSelection(window);
    if (window->cursor < window->top) {
        window->top -= window->cols;
    }
    if (window->cursor >= window->top + window->rows * window->cols) {
        window->top += window->cols;
    }
    btlClampTop(window);
    if (window->cursor != previousCursor) {
        window->selectedItem = window->items[window->cursor];
        window->selectedRows[window->selectionIndex] = window->cursor;
        window->selectedItems[window->selectionIndex] = window->items[window->cursor];
        SndPlayClick(TO_CLICK_CURSOR);
    }
}

int TOOpenBtlWinRight(BattleMenuWindow *window)
{
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBrightw);
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBrightwlay);
    return 1;
}

int TOWaitBtlWinRight(BattleMenuWindow *window)
{
    _TOBtlGetRightPad(window);
    return 0;
}

int TOCloseBtlWinRight(BattleMenuWindow *window)
{
    TOSeqStopExecScene(TO_SEQ_BATTLE);
    return 1;
}

int TODrawOpenBtlWinRightNop(void)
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
                x += (window->selectedRows[i] % window->cols) * (window->colWidth + BTL_MENU_COLUMN_GAP);
                y = btlRowY(window, window->selectedRows[i]);
                TOBtlAddCursorQueue(TO_CURSOR_HAND, x, y);
            }
        }
    }
    if (window->cursor >= window->top && window->cursor < window->top + window->rows * window->cols) {
        x = window->area[0];
        x += (window->cursor % window->cols) * (window->colWidth + BTL_MENU_COLUMN_GAP);
        y = btlRowY(window, window->cursor);
        TOBtlAddCursorQueue(TO_CURSOR_HAND, x, y);
        return 0;
    }
    NO_RESULT;
}

int TODrawCloseBtlWinRightNop(void)
{
    return 0;
}

void _TOBtlGetRightPad(BattleMenuWindow *window)
{
    s16 previousCursor;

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
        if (MsGetSaveChrSummon(window->owner) == 0) {
            if (TOBtlSetNextAction(window->owner, BTL_CMD_SWITCH) == 1) {
                SndPlayClick(TO_CLICK_CURSOR);
                return;
            }
            SndPlayClick(TO_CLICK_ERROR);
            return;
        }
        SndPlayClick(TO_CLICK_ERROR);
        return;
    }
    if (toPad.trigger & OP_PAD_LEFT) {
        if (window->selectionIndex > 0) {
            btlStepBackSelection(window);
            MsSetUseItem(0);
            SndPlayClick(TO_CLICK_CANCEL);
            return;
        }
        if (g_BtlActionDepth > 0) {
            TOBtlSetPrevAction();
            window->state++;
            SndPlayClick(TO_CLICK_CURSOR);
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
    btlWrapCursorRows(window);
    btlStoreSelection(window);
    if (window->cursor < window->top) {
        window->top -= window->cols;
    }
    if (window->cursor >= window->top + window->rows * window->cols) {
        window->top += window->cols;
    }
    btlClampTop(window);
    if (window->cursor != previousCursor) {
        window->selectedItem = window->items[window->cursor];
        window->selectedRows[window->selectionIndex] = window->cursor;
        window->selectedItems[window->selectionIndex] = window->items[window->cursor];
        SndPlayClick(TO_CLICK_CURSOR);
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
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBsub);
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBsublay);
    return 1;
}

int TOWaitBtlWinStd(BattleMenuWindow *window)
{
    _TOBtlGetStdPad(window);
    return 0;
}

int TOCloseBtlWinSub(BattleMenuWindow *window)
{
    TOSeqStopExecScene(TO_SEQ_BATTLE);
    return 1;
}

int TODrawOpenBtlWinSubNop(void)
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
                x += (window->selectedRows[i] % window->cols) * (window->colWidth + BTL_MENU_COLUMN_GAP);
                y = btlRowY(window, window->selectedRows[i]);
                TOBtlAddCursorQueue(TO_CURSOR_HAND, x, y);
            }
        }
    }
    if (window->cursor >= window->top && window->cursor < window->top + window->rows * window->cols) {
        x = window->area[0];
        x += (window->cursor % window->cols) * (window->colWidth + BTL_MENU_COLUMN_GAP);
        y = btlRowY(window, window->cursor);
        TOBtlAddCursorQueue(TO_CURSOR_HAND, x, y);
        return 0;
    }
    NO_RESULT;
}

int TODrawCloseBtlWinSubNop(void)
{
    return 0;
}

/* Every row is made of fields, TOBtlSetWindowLayout chooses them. */
int TOBtlDrawCommandWindow(BattleMenuWindow *window)
{
    int start;
    u8 *name;
    int usage;
    int end;
    int i;
    int color;

    btlDrawWindowFrame(window);
    start = btlClampRow(window->top, window->count);
    end = btlClampRow(window->rows * window->cols + start, window->count);
    for (i = start; i < end; i++) {
        ExcelTextBase base;
        BattleActionData *command;
        int x;
        int y;
        int j;

        if (window->items[i] == SLOT_EMPTY) {
            continue;
        }
        usage = TOCheckBtlCommandUse(window->owner, window->items[i]);
        if (usage == BTL_CHOICE_HIDDEN) {
            continue;
        }
        command = MsGetComData(window->items[i], &base.bytes);
        name = base.bytes + command->name.parts[0].offset;
        x = window->area[0];
        x += (i % window->cols) * (window->colWidth + BTL_MENU_COLUMN_GAP);
        y = btlRowY(window, i);
        for (j = 0; j < window->nfields; j++) {
            u16 field = window->fields[j];
            int digits = field & 0xFF;
            int value;
            SaveEquipment *weapon;

            switch (field >> 8) {
            case BTL_FIELD_ICON:
                TOMkpMenuIcon(x, y, command->icon);
                x += BTL_MENU_ICON_WIDTH;
                break;
            case BTL_FIELD_ITEM_COUNT:
#ifndef FFX_MSG_EARLY
                x += 5;
#endif
                value = MsGetSaveItemNum(window->items[i]);
                if (value > 0 || window->showZero == 1) {
                    TOMkpMesValueType(digits, value, x, y, color);
                }
                x += digits * BTL_MENU_DIGIT_WIDTH;
                break;
            case BTL_FIELD_MP_COST:
#ifndef FFX_MSG_EARLY
                x += 5;
#endif
                value = MsGetCommandMP(window->owner, command);
                if (value > 0 || window->showZero == 1) {
                    TOMkpMesValueType(digits, value, x, y, color);
                }
                x += digits * BTL_MENU_DIGIT_WIDTH;
                break;
            case BTL_FIELD_HP:
                value = MsGetRamChrHP(window->items[i]);
                if (value > 0 || window->showZero == 1) {
                    TOMkpMesValueType(digits, value, x, y, color);
                }
                x += digits * BTL_MENU_DIGIT_WIDTH;
                break;
            case BTL_FIELD_MP:
                value = MsGetRamChrMP(window->items[i]);
                if (value > 0 || window->showZero == 1) {
                    TOMkpMesValueType(digits, value, x, y, color);
                }
                x += digits * BTL_MENU_DIGIT_WIDTH;
                break;
            case BTL_FIELD_EQUIPMENT_ICON:
                weapon = MsGetSaveWeapon(window->items[i], &base.bytes);
                TOMkpMenuIcon(x, y, weapon->owner * 2 + weapon->kind + 1);
                if (weapon->owner == weapon->equippedBy) {
                    TOMkpMenuIcon(x, y, MENU_ICON_EQUIPPED);
                }
                x += BTL_MENU_ICON_WIDTH;
                break;
            case BTL_FIELD_NAME:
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
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBsub);
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBsublay);
    return 1;
}

int TOWaitBtlWinSummon(BattleMenuWindow *window)
{
    _TOBtlGetStdPad(window);
    return 1;
}

int TOCloseBtlWinSummon(BattleMenuWindow *window)
{
    TOSeqStopExecScene(TO_SEQ_BATTLE);
    return 1;
}

int TODrawOpenBtlWinSummonNop(void)
{
    return 0;
}

extern s16 g_TOBtlSummonListX; /* parameter plate x */
extern s16 g_TOBtlSummonListRowPitch; /* parameter plate row pitch */

s32 TODrawWaitBtlWinSummon(BattleMenuWindow *window)
{
    s16 summon;

    TOBtlDrawCommandWindow(window);
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    summon = window->items[window->cursor];
    if (summon == BTL_CMD_MAGUS_SISTERS) {
        TOBtlDrawSummonPrim(BTL_CINDY, g_TOBtlSummonListX, SUMMON_PLATE_TOP);
        TOBtlDrawSummonPrim(BTL_SANDY, g_TOBtlSummonListX, g_TOBtlSummonListRowPitch + SUMMON_PLATE_TOP);
        TOBtlDrawSummonPrim(BTL_MINDY, g_TOBtlSummonListX, g_TOBtlSummonListRowPitch * 2 + SUMMON_PLATE_TOP);
    } else {
        TOBtlDrawSummonPrim(summon, g_TOBtlSummonListX, g_TOBtlSummonListRowPitch * 2 + SUMMON_PLATE_TOP);
    }
    {
        s32 x = window->area[0] + (window->cursor % window->cols) * (window->colWidth + BTL_MENU_COLUMN_GAP);
        s32 y = btlRowY(window, window->cursor);

        TOBtlAddCursorQueue(TO_CURSOR_HAND, x, y);
    }
    return 0;
}

int TODrawCloseBtlWinSummonNop(void)
{
    return 0;
}

int TOOpenBtlWinWeapon(BattleMenuWindow *window)
{
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBsub);
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBsublay);
    return 1;
}

int TOWaitBtlWinWeapon(BattleMenuWindow *window)
{
    _TOBtlGetStdPad(window);
    return 1;
}

int TOCloseBtlWinWeapon(BattleMenuWindow *window)
{
    TOSeqStopExecScene(TO_SEQ_BATTLE);
    return 1;
}

int TODrawOpenBtlWinWeaponNop(void)
{
    return 0;
}

void TOBtlDrawWeaponAbilityWindow(int id, int x, int y);

s32 TODrawWaitBtlWinWeapon(BattleMenuWindow *window)
{
    s16 weapon;

    TOBtlDrawCommandWindow(window);
    {
        s32 x = window->area[0] + (window->cursor % window->cols) * (window->colWidth + BTL_MENU_COLUMN_GAP);
        s32 y = btlRowY(window, window->cursor);

        TOBtlAddCursorQueue(TO_CURSOR_HAND, x, y);
    }
    weapon = window->items[window->cursor];
    if (weapon != SLOT_EMPTY) {
        TOBtlDrawWeaponAbilityWindow(weapon, window->frame[2] + 20, 365);
    }
    return 0;
}

int TODrawCloseBtlWinWeaponNop(void)
{
    return 0;
}

int TOOpenBtlWinPrepare(BattleMenuWindow *window)
{
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBsub);
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBsublay);
    return 1;
}

int TOWaitBtlWinPrepare(BattleMenuWindow *window)
{
    _TOGetPadStatusPrepare(window);
    return 1;
}

int TOCloseBtlWinPrepare(BattleMenuWindow *window)
{
    TOSeqStopExecScene(TO_SEQ_BATTLE);
    return 1;
}

int TODrawOpenBtlWinPrepareNop(void)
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
                x += (window->selectedRows[i] % window->cols) * (window->colWidth + BTL_MENU_COLUMN_GAP);
                y = btlRowY(window, window->selectedRows[i]);
                TOBtlAddCursorQueue(TO_CURSOR_HAND, x, y);
            }
        }
    }
    if (window->cursor >= window->top && window->cursor < window->top + window->rows * window->cols) {
        x = window->area[0];
        x += (window->cursor % window->cols) * (window->colWidth + BTL_MENU_COLUMN_GAP);
        y = btlRowY(window, window->cursor);
        TOBtlAddCursorQueue(TO_CURSOR_HAND, x, y);
        return 0;
    }
    NO_RESULT;
}

int TODrawCloseBtlWinPrepareNop(void)
{
    return 0;
}

/* A negative limit allows the player to spend all the party's gil. */
void TOInitGilInput(int limit)
{
    char buf[0x10];
    s32 gil;

    memset(&g_TOBtlGilInputBox, 0, sizeof(g_TOBtlGilInputBox));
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
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBsub);
    TOSeqStartScene(TO_SEQ_BATTLE, g_TOBtlWinSeqBsublay);
    return 1;
}

typedef struct {
    s32 v[GIL_DIGITS];
} Pow10Tbl;

extern Pow10Tbl g_TOBtlGilInputPow10Tbl;

int TOWaitBtlWinInputGil(BattleMenuWindow *window)
{
    Pow10Tbl pow10 = g_TOBtlGilInputPow10Tbl;
    u16 pad = g_TOMenuPadRepeat;

    if (pad & OP_PAD_LEFT) {
        g_TOBtlGilInputBox.digit++;
        SndPlayClick(TO_CLICK_CURSOR);
    }
    if (pad & OP_PAD_RIGHT) {
        g_TOBtlGilInputBox.digit--;
        SndPlayClick(TO_CLICK_CURSOR);
    }
    if (g_TOBtlGilInputBox.digit < 0) {
        g_TOBtlGilInputBox.digit = g_TOBtlGilInputBox.lastDigit;
    }
    if (g_TOBtlGilInputBox.digit > g_TOBtlGilInputBox.lastDigit) {
        g_TOBtlGilInputBox.digit = 0;
    }
    if (pad & OP_PAD_UP) {
        if (g_TOBtlGilInputBox.inputGil < g_TOBtlGilInputBox.maxGil) {
            SndPlayClick(TO_CLICK_CURSOR);
        }
        g_TOBtlGilInputBox.inputGil += pow10.v[g_TOBtlGilInputBox.digit];
    }
    if (pad & OP_PAD_DOWN) {
        if (g_TOBtlGilInputBox.inputGil > 0) {
            SndPlayClick(TO_CLICK_CURSOR);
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
            SndPlayClick(TO_CLICK_CURSOR);
        } else {
            SndPlayClick(TO_CLICK_ERROR);
        }
        NO_RESULT;
    }
    if (pad & OP_PAD_CROSS) {
        if (g_BtlActionDepth > 0) {
            g_TOBtlGilInputAmount = 0;
            TOBtlSetPrevAction();
            window->state++;
            SndPlayClick(TO_CLICK_CANCEL);
        }
        NO_RESULT;
    }
    return 1;
}

int TOCloseBtlWinInputGil(BattleMenuWindow *window)
{
    TOSeqStopExecScene(TO_SEQ_BATTLE);
    return 1;
}

int TODrawOpenBtlWinInputGilNop(void)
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

    window->label[0] = MsGetRomBtlText(GIL_LABEL_AMOUNT, 0);
    _TOGetMessageWH(0, window->label[0], &textW, &textH, 0, 0);
    if (textW > labelW) {
        labelW = textW;
    }
    window->label[1] = MsGetRomBtlText(GIL_LABEL_REMAINING, 0);
    _TOGetMessageWH(0, window->label[1], &textW, &textH, 0, 0);
    if (textW > labelW) {
        labelW = textW;
    }
    if (TO_USE_JAPANESE_FONT()) {
        totalW = labelW + GIL_DIGITS * GIL_DIGIT_WIDTH_JP;
        totalH = window->rows * BTL_MENU_ROW_PITCH;
    } else {
        totalW = labelW + GIL_DIGITS * GIL_DIGIT_WIDTH_WESTERN;
        totalH = window->rows * BTL_MENU_ROW_PITCH;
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
    if (TO_USE_JAPANESE_FONT()) {
        int cursorOfs = g_TOBtlGilInputBox.digit * GIL_DIGIT_WIDTH_JP + GIL_DIGIT_WIDTH_JP;
        TODrawBoxXYWHC2(x - cursorOfs, y + 4, GIL_DIGIT_WIDTH_JP, BTL_MENU_ROW_PITCH, 0x80008080, 0x80008080);
    } else {
        int cursorOfs = g_TOBtlGilInputBox.digit * GIL_DIGIT_WIDTH_WESTERN + GIL_DIGIT_WIDTH_WESTERN;
        TODrawBoxXYWHC2(x - cursorOfs, y + 4, GIL_DIGIT_WIDTH_WESTERN, BTL_MENU_ROW_PITCH, 0x80008080, 0x80008080);
    }
    TOMkpValueFontLClutRightType(GIL_DIGITS, g_TOBtlGilInputBox.inputGil, x, y + 4, 0);
    TOMkpBaseMesFontPlain(window->label[1], window->area[0] - 20, y + 34);
    TOMkpValueFontLClutRightType(GIL_DIGITS, g_TOBtlGilInputBox.remainingGil, x, y + 34, 0);
    return 0;
}
