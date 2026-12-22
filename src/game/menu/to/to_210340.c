/* tu_238 0x210340-0x212ea8: low; ~TOBtlInitAnm (config/tu_map.tsv) */
#include "common.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_panel.h"

void TOBtlInitAnm(void)
{
    D_00690298 = 1;
}

int func_00210350(void)
{
    return -1;
}

void TOBtlSetTargetCallback(BattleMenuWindow *o)
{
    o->open = TOOpenBtlWinTarget;
    o->update = TOWaitBtlWinTarget;
    o->close = TOCloseBtlWinTarget;
    o->initialize = 0;
    o->render = TODrawWaitBtlWinTarget;
}

void TOBtlSetCallback(BattleMenuWindow *o)
{
    switch (o->kind) {
    case 0:
        if (MsCheckLeftWindow(o->owner) > 0 && D_00690298 == 1) {
            o->open = TOOpenBtlLimitBreak;
        } else {
            o->open = TOOpenBtlWinMain;
        }
        o->update = TOWaitBtlWinMain;
        o->close = TOCloseBtlWinMain;
        o->initialize = 0;
        o->render = TODrawWaitBtlWinMain;
        break;
    case 13:
        o->open = TOOpenBtlWinRight;
        o->update = TOWaitBtlWinRight;
        o->close = TOCloseBtlWinRight;
        o->initialize = 0;
        o->render = TODrawWaitBtlWinRight;
        break;
    case 12:
        o->open = TOOpenBtlWinLeft;
        o->update = TOWaitBtlWinLeft;
        o->close = TOCloseBtlWinLeft;
        o->initialize = 0;
        o->render = TODrawWaitBtlWinLeft;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 14:
        o->open = TOOpenBtlWinSub;
        o->update = TOWaitBtlWinStd;
        o->close = TOCloseBtlWinSub;
        o->initialize = 0;
        o->render = TODrawWaitBtlWinSub;
        break;
    case 6:
    case 17:
        o->open = TOOpenBtlWinSub;
        o->update = TOWaitBtlWinStd;
        o->close = TOCloseBtlWinSub;
        o->initialize = 0;
        o->render = TODrawWaitBtlWinSub;
        break;
    case 7:
    case 15:
        o->open = TOOpenBtlWinWeapon;
        o->update = TOWaitBtlWinWeapon;
        o->close = TOCloseBtlWinWeapon;
        o->initialize = 0;
        o->render = TODrawWaitBtlWinWeapon;
        break;
    case 5:
        o->open = TOOpenBtlWinSummon;
        o->update = TOWaitBtlWinSummon;
        o->close = TOCloseBtlWinSummon;
        o->initialize = 0;
        o->render = TODrawWaitBtlWinSummon;
        break;
    case 10:
        o->initialize = TOInitBtlWinChange;
        o->open = TOOpenBtlWinChange;
        o->update = TOWaitBtlWinChange;
        o->close = TOCloseBtlWinChange;
        o->render = TODrawWaitBtlWinChange;
        break;
    case 20:
        o->open = TOOpenBtlWinPrepare;
        o->update = TOWaitBtlWinPrepare;
        o->close = TOCloseBtlWinPrepare;
        o->initialize = 0;
        o->render = TODrawWaitBtlWinPrepare;
        break;
    case 21:
    case 22:
        if (o->commandId == 0x3024) {
            TOInitGilInput(100000);
        } else {
            TOInitGilInput(-1);
        }
        o->open = TOOpenBtlWinInputGil;
        o->update = TOWaitBtlWinInputGil;
        o->close = TOCloseBtlWinInputGil;
        o->initialize = 0;
        o->render = TODrawWaitBtlWinInputGil;
        break;
    }
}

extern int D_00307F2C;
typedef struct {
    u8 pad0[0x14];
    u16 h14;
    u16 h16;
} PadWorkLocal;
extern PadWorkLocal _pad_D_003238D0 __asm__("D_003238D0");
extern s32 _w_g_TOBtlTargetSelectedMask __asm__("g_TOBtlTargetSelectedMask");
extern s16 _h_g_TOBtlActiveChrIdx __asm__("g_TOBtlActiveChrIdx");
int TOBtlDrawCommandWindow(BattleMenuWindow *o);
void _TOBtlAddCursorQueue(int a, s16 x, s16 y) __asm__("TOBtlAddCursorQueue");
void _TODrawBoxXYWHC2(int x, int y, int w, int h, u32 c0, u32 c1) __asm__("TODrawBoxXYWHC2");
void _TOMkpScrollBar(int x, int y, int w, int h, int pages, int rows, int top) __asm__("TOMkpScrollBar");
void _TODrawPlainTextStyle(int a, int b, int c, u8 d) __asm__("TODrawPlainTextStyle");
void _TOMkpBaseMesFontPlain(void *a, int b, int c) __asm__("TOMkpBaseMesFontPlain");
void _TOMkpValueFontLClutRightType(int a, int b, int c, int d, int e) __asm__("TOMkpValueFontLClutRightType");
void _TOMkpMenuIcon(int x, int y, int icon) __asm__("TOMkpMenuIcon");
void _TOMkpMesValueType(int digits, int val, int x, int y, int color) __asm__("TOMkpMesValueType");
void _TOMkpBaseMesFont(void *text, int x, int y, int color) __asm__("TOMkpBaseMesFont");
void _MsSetUseItem(int a) __asm__("MsSetUseItem");
int _MsGetSaveItemNum(int a) __asm__("MsGetSaveItemNum");
void _TOBtlCloseHelpWin(void) __asm__("TOBtlCloseHelpWin");
void _TOSeqInitAllScene(int a) __asm__("TOSeqInitAllScene");

void TOBtlSetWindowLayout(BattleMenuWindow *o)
{
    int w;
    int h;

    switch (o->kind) {
    case 0:
    case 12:
    case 13:
        o->showZero = 0;
        o->nfields = 1;
        o->fields[0] = 0x1000;
        o->posX = g_TOBtlWindowLayoutPosX;
        o->posY = g_TOBtlWindowLayoutPosY;
        o->cols = 1;
        o->rows = 3;
        break;
    case 1:
    case 2:
        o->showZero = 0;
        o->nfields = 2;
        o->fields[0] = 0x1000;
        o->fields[1] = 0x403;
        o->posX = g_TOBtlWindowLayoutPosX;
        o->posY = g_TOBtlWindowLayoutPosY;
        o->cols = 2;
        o->rows = 3;
        break;
    case 3:
    case 4:
    case 14:
        o->showZero = 0;
        o->nfields = 2;
        o->fields[0] = 0x1000;
        o->fields[1] = 0x402;
        o->posX = g_TOBtlWindowLayoutPosX;
        o->posY = g_TOBtlWindowLayoutPosY;
        o->cols = 2;
        o->rows = 3;
        break;
    case 6:
    case 17:
    case 20:
        o->nfields = 3;
        o->showZero = 1;
        o->fields[0] = 0x100;
        o->fields[1] = 0x1000;
        o->fields[2] = 0x202;
        o->posX = g_TOBtlWindowLayoutPosX;
        o->posY = g_TOBtlWindowLayoutPosY;
        o->cols = 2;
        o->rows = 3;
        break;
    case 7:
    case 15:
        o->nfields = 2;
        o->showZero = 0;
        o->fields[0] = 0x700;
        o->fields[1] = 0x1000;
        o->posX = g_TOBtlWindowLayoutPosX;
        o->posY = g_TOBtlWindowLayoutPosY;
        o->cols = 1;
        o->rows = 3;
        break;
    case 5:
    case 10:
        o->showZero = 1;
        o->nfields = 1;
        o->fields[0] = 0x1000;
        o->posX = g_TOBtlWindowLayoutPosX;
        o->posY = g_TOBtlWindowLayoutPosY;
        o->cols = 1;
        o->rows = 3;
        break;
    case 21:
    case 22:
        o->label[0] = MsGetRomBtlText(0x3014, 0);
        o->label[1] = MsGetRomBtlText(0x3015, 0);
        o->nlabels = 2;
        o->nfields = 2;
        o->showZero = 1;
        o->fields[0] = 0x1100;
        o->fields[1] = 0x1200;
        o->posX = g_TOBtlWindowLayoutPosX;
        o->posY = g_TOBtlWindowLayoutPosY;
        o->cols = 1;
        o->rows = 3;
        break;
    }
    o->top = 0;
    o->h3C = 0;
    o->h44 = o->count;
    TOBtlScanCommandWH(o);
    w = o->colWidth * o->cols + (o->cols - 1) * 16;
    h = o->rows * 20;
    o->frame[0] = 0;
    o->frame[1] = o->posY;
    o->frame[2] = o->posX + w + 32;
    o->frame[3] = o->posY + h + 2;
    if (o->frame[2] < g_TOBtlWindowMinWidth) {
        o->frame[2] = g_TOBtlWindowMinWidth;
    }
    o->area[0] = o->posX + 16;
    o->area[1] = o->posY + 1;
    o->area[2] = o->area[0] + w;
    o->area[3] = o->area[1] + h;
}

extern char g_TOBtlWinSeqBnormal[];
extern char g_TOBtlWinSeqBnormallay[];
extern char g_TOBtlWinSeqBnormale[];
extern char g_TOBtlWinSeqBnormalelay[];
extern char g_TOBtlWinSeqBnormall[];
extern char g_TOBtlWinSeqBnormalllay[];
extern char g_TOBtlWinSeqBnormalt[];
extern char g_TOBtlWinSeqBnormaltlay[];

int TOOpenBtlWinMain(BattleMenuWindow *o)
{
    TOSeqInitScene(2);
    switch (MsCheckLeftWindow(o->owner)) {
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

int TOWaitBtlWinMain(BattleMenuWindow *o)
{
    if (D_00690298 == 1) {
        SndPlayClick(2);
        D_00690298 = 0;
    }
    _TOBtlGetMainPad(o);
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

int TODrawWaitBtlWinMain(BattleMenuWindow *o)
{
    s16 pages;
    int start;
    int end;
    int i;
    int color;
    int curX;
    int n;

    n = o->count - 1;
    pages = (n + o->cols) / o->cols;
    _TODrawBoxXYWHC2(o->frame[0], o->frame[1], o->frame[2] - o->frame[0], o->frame[3] - o->frame[1], g_TOBtlWinFrameColor0, g_TOBtlWinFrameColor1);
    _TOMkpScrollBar(o->frame[2] - 10, o->area[1], 4, o->area[3] - o->area[1], pages, o->rows, o->top / o->cols);
    TOMakePktScissor(o->area[0], o->area[1], o->area[2], o->area[3]);
    o->draw(o);
    if (o->top > o->count) {
        start = o->count;
    } else {
        start = o->top;
        if (start < 0) {
            start = 0;
        }
    }
    {
        int tmp = o->rows * o->cols + start;
        if (tmp > o->count) {
            end = o->count;
        } else {
            end = tmp;
            if (end < 0) {
                end = 0;
            }
        }
    }
    for (i = start; i < end; i++) {
        s16 w;
        s16 h;
        ExcelTextBase text;
        BattleActionData *com;
        u8 *text2;
        int res;
        int x;
        int y;

        if (o->items[i] == 0xFF) {
            continue;
        }
        res = TOCheckBtlCommandUse(o->owner, o->items[i]);
        if (res == -4) {
            continue;
        }
        com = MsGetComData(o->items[i], &text.bytes);
        text2 = text.bytes + com->name.parts[0].offset;
        if (res < 0) {
            color = 1;
        } else {
            color = 0;
        }
        _TOGetMessageWH(-1, text2, &w, &h, 0, 0);
        x = o->area[0] + (o->colWidth - w) / 2 + (i % o->cols) * (o->colWidth + 16);
        y = o->area[1] + ((i - o->top) / o->cols) * 20;
        _TODrawPlainTextStyle((int)text2, x, y, color);
        if (i == o->cursor) {
            curX = x;
        }
    }
    {
        int curY = o->area[1] + ((o->cursor - o->top) / o->cols) * 20;
        _TOBtlAddCursorQueue(0, curX, curY);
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

int TOWaitBtlWinLeft(BattleMenuWindow *work)
{
    _TOBtlGetLeftPad(work);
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

int TODrawWaitBtlWinLeft(BattleMenuWindow *o)
{
    int i;
    int x;
    int y;

    TOBtlDrawCommandWindow(o);
    for (i = 0; i < o->selectionIndex; i++) {
        if (o->selectedRows[i] >= o->top && o->selectedRows[i] < o->top + o->rows * o->cols) {
            if ((D_00307F2C & 1) && o->selectedRows[i] >= o->top && o->selectedRows[i] <= o->top + o->rows * o->cols) {
                x = o->area[0];
                x += (o->selectedRows[i] % o->cols) * (o->colWidth + 0x10);
                y = o->area[1] + ((o->selectedRows[i] - o->top) / o->cols) * 0x14;
                _TOBtlAddCursorQueue(0, x, y);
            }
        }
    }
    if (o->cursor >= o->top && o->cursor < o->top + o->rows * o->cols) {
        x = o->area[0];
        x += (o->cursor % o->cols) * (o->colWidth + 0x10);
        y = o->area[1] + ((o->cursor - o->top) / o->cols) * 0x14;
        _TOBtlAddCursorQueue(0, x, y);
        return 0;
    }
}

int func_00210F58(void)
{
    return 0;
}

void _TOBtlGetLeftPad(BattleMenuWindow *o)
{
    s16 prev;

    if (_pad_D_003238D0.h14 & 0x20) {
        if (TOCheckBtlCommandUse(o->owner, o->selectedItems[o->selectionIndex]) < 0) {
            SndPlayClick(3);
            return;
        }
        o->selectedItems[o->selectionIndex] = o->items[o->cursor];
        o->selectedRows[o->selectionIndex] = o->cursor;
        o->selectionIndex++;
        if (o->selectionIndex < o->selectionCount) {
            _MsSetUseItem(o->selectedItems[0]);
            SndPlayClick(1);
            return;
        }
        if (TOBtlSetNextAction(o->owner, o->items[o->cursor]) == 1) {
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
        return;
    }
    if (_pad_D_003238D0.h14 & 0x10) {
        int cmd = MsMenuGetChrSkipCommand(o->owner);
        if (cmd != 0) {
            int bit;
            g_TOBtlPendingCommand.id = o->owner;
            g_TOBtlPendingCommand.actionCount = 1;
            g_TOBtlPendingCommand.actions[0].commandIds[0] = cmd;
            g_TOBtlPendingCommand.actions[0].commandIds[1] = 0xFF;
            bit = 1 << o->owner;
            _w_g_TOBtlTargetSelectedMask = bit;
            g_TOBtlPendingCommand.actions[0].targets = bit;
            MsSetBtlCommand(&g_TOBtlPendingCommand, 0, 0);
            TOClearBtlActiveChr(_h_g_TOBtlActiveChrIdx);
            _TOBtlCloseHelpWin();
            _TOSeqInitAllScene(2);
            _h_g_TOBtlActiveChrIdx = 0xFF;
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
    }
    if (_pad_D_003238D0.h14 & 4) {
        if (MsGetSaveChrSummon(o->owner) == 0) {
            if (TOBtlSetNextAction(o->owner, 0x3002) == 1) {
                SndPlayClick(1);
                return;
            }
            SndPlayClick(3);
            return;
        }
        SndPlayClick(3);
        return;
    }
    if (_pad_D_003238D0.h14 & 0x2000) {
        if (o->selectionIndex > 0) {
            o->selectedItems[o->selectionIndex] = 0xFF;
            o->selectedRows[o->selectionIndex] = 0xFF;
            o->selectionIndex--;
            o->cursor = o->selectedRows[o->selectionIndex];
            o->h1E = o->selectedItems[o->selectionIndex];
            _MsSetUseItem(0);
            SndPlayClick(4);
            return;
        }
        if (g_BtlActionDepth > 0) {
            TOBtlSetPrevAction();
            ((u8 *)o)[1]++;
            SndPlayClick(1);
        }
        return;
    }
    prev = o->cursor;
    if (_pad_D_003238D0.h16 & 0x1000) {
        o->cursor -= o->cols;
    }
    if (_pad_D_003238D0.h16 & 0x4000) {
        o->cursor += o->cols;
    }
    if (o->cursor < 0) {
        o->cursor += o->cols;
    }
    if (o->cursor >= o->h44) {
        if (o->cursor / o->cols > (o->h44 - 1) / o->cols) {
            o->cursor -= o->cols;
        } else {
            o->cursor = o->h44 - 1;
        }
    }
    o->selectedItems[o->selectionIndex] = o->items[o->cursor];
    o->selectedRows[o->selectionIndex] = o->cursor;
    if (o->cursor < o->top) {
        o->top -= o->cols;
    }
    if (o->cursor >= o->top + o->rows * o->cols) {
        o->top += o->cols;
    }
    if (o->h44 > o->rows * o->cols) {
        int maxTop = ((o->h44 + o->cols - 1) / o->cols - o->rows) * o->cols;
        o->top = (o->top > maxTop) ? maxTop : ((o->top < 0) ? 0 : o->top);
    } else {
        o->top = 0;
    }
    if (o->cursor != prev) {
        o->h1E = o->items[o->cursor];
        o->selectedRows[o->selectionIndex] = o->cursor;
        o->selectedItems[o->selectionIndex] = o->items[o->cursor];
        SndPlayClick(1);
    }
}

int TOOpenBtlWinRight(BattleMenuWindow *window)
{
    TOSeqStartScene(2, g_TOBtlWinSeqBrightw);
    TOSeqStartScene(2, g_TOBtlWinSeqBrightwlay);
    return 1;
}

int TOWaitBtlWinRight(BattleMenuWindow *work)
{
    _TOBtlGetRightPad(work);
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

int TODrawWaitBtlWinRight(BattleMenuWindow *o)
{
    int i;
    int x;
    int y;

    TOBtlDrawCommandWindow(o);
    for (i = 0; i < o->selectionIndex; i++) {
        if (o->selectedRows[i] >= o->top && o->selectedRows[i] < o->top + o->rows * o->cols) {
            if ((D_00307F2C & 1) && o->selectedRows[i] >= o->top && o->selectedRows[i] <= o->top + o->rows * o->cols) {
                x = o->area[0];
                x += (o->selectedRows[i] % o->cols) * (o->colWidth + 0x10);
                y = o->area[1] + ((o->selectedRows[i] - o->top) / o->cols) * 0x14;
                _TOBtlAddCursorQueue(0, x, y);
            }
        }
    }
    if (o->cursor >= o->top && o->cursor < o->top + o->rows * o->cols) {
        x = o->area[0];
        x += (o->cursor % o->cols) * (o->colWidth + 0x10);
        y = o->area[1] + ((o->cursor - o->top) / o->cols) * 0x14;
        _TOBtlAddCursorQueue(0, x, y);
        return 0;
    }
}

int func_002116E0(void)
{
    return 0;
}

void _TOBtlGetRightPad(BattleMenuWindow *o)
{
    s16 prev;

    if (_pad_D_003238D0.h14 & 0x20) {
        if (TOCheckBtlCommandUse(o->owner, o->selectedItems[o->selectionIndex]) < 0) {
            SndPlayClick(3);
            return;
        }
        o->selectedItems[o->selectionIndex] = o->items[o->cursor];
        o->selectedRows[o->selectionIndex] = o->cursor;
        o->selectionIndex++;
        if (o->selectionIndex < o->selectionCount) {
            _MsSetUseItem(o->selectedItems[0]);
            SndPlayClick(1);
            return;
        }
        if (TOBtlSetNextAction(o->owner, o->items[o->cursor]) == 1) {
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
        return;
    }
    if (_pad_D_003238D0.h14 & 0x10) {
        int cmd = MsMenuGetChrSkipCommand(o->owner);
        if (cmd != 0) {
            int bit;
            g_TOBtlPendingCommand.id = o->owner;
            g_TOBtlPendingCommand.actionCount = 1;
            g_TOBtlPendingCommand.actions[0].commandIds[0] = cmd;
            g_TOBtlPendingCommand.actions[0].commandIds[1] = 0xFF;
            bit = 1 << o->owner;
            _w_g_TOBtlTargetSelectedMask = bit;
            g_TOBtlPendingCommand.actions[0].targets = bit;
            MsSetBtlCommand(&g_TOBtlPendingCommand, 0, 0);
            TOClearBtlActiveChr(_h_g_TOBtlActiveChrIdx);
            _TOBtlCloseHelpWin();
            _TOSeqInitAllScene(2);
            _h_g_TOBtlActiveChrIdx = 0xFF;
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
    }
    if (_pad_D_003238D0.h14 & 4) {
        if (MsGetSaveChrSummon(o->owner) == 0) {
            if (TOBtlSetNextAction(o->owner, 0x3002) == 1) {
                SndPlayClick(1);
                return;
            }
            SndPlayClick(3);
            return;
        }
        SndPlayClick(3);
        return;
    }
    if (_pad_D_003238D0.h14 & 0x8000) {
        if (o->selectionIndex > 0) {
            o->selectedItems[o->selectionIndex] = 0xFF;
            o->selectedRows[o->selectionIndex] = 0xFF;
            o->selectionIndex--;
            o->cursor = o->selectedRows[o->selectionIndex];
            o->h1E = o->selectedItems[o->selectionIndex];
            _MsSetUseItem(0);
            SndPlayClick(4);
            return;
        }
        if (g_BtlActionDepth > 0) {
            TOBtlSetPrevAction();
            ((u8 *)o)[1]++;
            SndPlayClick(1);
        }
        return;
    }
    prev = o->cursor;
    if (_pad_D_003238D0.h16 & 0x1000) {
        o->cursor -= o->cols;
    }
    if (_pad_D_003238D0.h16 & 0x4000) {
        o->cursor += o->cols;
    }
    if (o->cursor < 0) {
        o->cursor += o->cols;
    }
    if (o->cursor >= o->h44) {
        if (o->cursor / o->cols > (o->h44 - 1) / o->cols) {
            o->cursor -= o->cols;
        } else {
            o->cursor = o->h44 - 1;
        }
    }
    o->selectedItems[o->selectionIndex] = o->items[o->cursor];
    o->selectedRows[o->selectionIndex] = o->cursor;
    if (o->cursor < o->top) {
        o->top -= o->cols;
    }
    if (o->cursor >= o->top + o->rows * o->cols) {
        o->top += o->cols;
    }
    if (o->h44 > o->rows * o->cols) {
        int maxTop = ((o->h44 + o->cols - 1) / o->cols - o->rows) * o->cols;
        o->top = (o->top > maxTop) ? maxTop : ((o->top < 0) ? 0 : o->top);
    } else {
        o->top = 0;
    }
    if (o->cursor != prev) {
        o->h1E = o->items[o->cursor];
        o->selectedRows[o->selectionIndex] = o->cursor;
        o->selectedItems[o->selectionIndex] = o->items[o->cursor];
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

int TOWaitBtlWinStd(BattleMenuWindow *work)
{
    _TOBtlGetStdPad(work);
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

int TODrawWaitBtlWinSub(BattleMenuWindow *o)
{
    int i;
    int x;
    int y;

    TOBtlDrawCommandWindow(o);
    for (i = 0; i < o->selectionIndex; i++) {
        if (o->selectedRows[i] >= o->top && o->selectedRows[i] < o->top + o->rows * o->cols) {
            if ((D_00307F2C & 1) && o->selectedRows[i] >= o->top && o->selectedRows[i] <= o->top + o->rows * o->cols) {
                x = o->area[0];
                x += (o->selectedRows[i] % o->cols) * (o->colWidth + 0x10);
                y = o->area[1] + ((o->selectedRows[i] - o->top) / o->cols) * 0x14;
                _TOBtlAddCursorQueue(0, x, y);
            }
        }
    }
    if (o->cursor >= o->top && o->cursor < o->top + o->rows * o->cols) {
        x = o->area[0];
        x += (o->cursor % o->cols) * (o->colWidth + 0x10);
        y = o->area[1] + ((o->cursor - o->top) / o->cols) * 0x14;
        _TOBtlAddCursorQueue(0, x, y);
        return 0;
    }
}

int func_00211E78(void)
{
    return 0;
}

int TOBtlDrawCommandWindow(BattleMenuWindow *o)
{
    s16 pages;
    int start;
    u8 *text2;
    int res;
    int end;
    int i;
    int color;
    int n;

    n = o->count - 1;
    pages = (n + o->cols) / o->cols;
    _TODrawBoxXYWHC2(o->frame[0], o->frame[1], o->frame[2] - o->frame[0], o->frame[3] - o->frame[1], g_TOBtlWinFrameColor0, g_TOBtlWinFrameColor1);
    _TOMkpScrollBar(o->frame[2] - 10, o->area[1], 4, o->area[3] - o->area[1], pages, o->rows, o->top / o->cols);
    TOMakePktScissor(o->area[0], o->area[1], o->area[2], o->area[3]);
    o->draw(o);
    if (o->top > o->count) {
        start = o->count;
    } else {
        start = o->top;
        if (start < 0) {
            start = 0;
        }
    }
    {
        int tmp = o->rows * o->cols + start;
        if (tmp > o->count) {
            end = o->count;
        } else {
            end = tmp;
            if (end < 0) {
                end = 0;
            }
        }
    }
    for (i = start; i < end; i++) {
        ExcelTextBase text;
        BattleActionData *com;
        int x;
        int y;
        int j;

        if (o->items[i] == 0xFF) {
            continue;
        }
        res = TOCheckBtlCommandUse(o->owner, o->items[i]);
        if (res == -4) {
            continue;
        }
        com = MsGetComData(o->items[i], &text.bytes);
        text2 = text.bytes + com->name.parts[0].offset;
        x = o->area[0];
        x += (i % o->cols) * (o->colWidth + 16);
        y = o->area[1] + ((i - o->top) / o->cols) * 20;
        for (j = 0; j < o->nfields; j++) {
            u16 f = o->fields[j];
            int digits = f & 0xFF;
            int val;
            SaveEquipment *w;

            switch (f >> 8) {
            case 1:
                _TOMkpMenuIcon(x, y, com->icon);
                x += 20;
                break;
            case 2:
                x += 5;
                val = _MsGetSaveItemNum(o->items[i]);
                if (val > 0 || o->showZero == 1) {
                    _TOMkpMesValueType(digits, val, x, y, color);
                }
                x += digits * 12;
                break;
            case 4:
                x += 5;
                val = MsGetCommandMP(o->owner, com);
                if (val > 0 || o->showZero == 1) {
                    _TOMkpMesValueType(digits, val, x, y, color);
                }
                x += digits * 12;
                break;
            case 5:
                val = MsGetRamChrHP(o->items[i]);
                if (val > 0 || o->showZero == 1) {
                    _TOMkpMesValueType(digits, val, x, y, color);
                }
                x += digits * 12;
                break;
            case 6:
                val = MsGetRamChrMP(o->items[i]);
                if (val > 0 || o->showZero == 1) {
                    _TOMkpMesValueType(digits, val, x, y, color);
                }
                x += digits * 12;
                break;
            case 7:
                w = MsGetSaveWeapon(o->items[i], &text.address);
                _TOMkpMenuIcon(x, y, w->owner * 2 + w->kind + 1);
                if (w->owner == w->equippedBy) {
                    _TOMkpMenuIcon(x, y, 0x31);
                }
                x += 20;
                break;
            case 16:
                if (res < 0) {
                    color = 1;
                } else {
                    color = 0;
                }
                _TOMkpBaseMesFont(text2, x, y, color);
                x += o->nameWidth;
                break;
            }
        }
    }
    return 0;
}

void TOBtlDrawSummonPrim(int p, int x, int y)
{
    TOMkpBtlWindowFrame(x, y, g_TOBtlSummonPrimW, g_TOBtlSummonPrimH);
    TOMkpEasyMesFontLCenter(TOBtlGetChrName(p), x + g_TOBtlSummonPrimW / 2, y + g_TOBtlSummonPrimNameOfsY);
    TOBtlDrawParamPlate(p, x + g_TOBtlSummonPrimPlateOfsX, y + g_TOBtlSummonPrimPlateOfsY);
}

int TOOpenBtlWinSummon(BattleMenuWindow *window)
{
    TOSeqStartScene(2, g_TOBtlWinSeqBsub);
    TOSeqStartScene(2, g_TOBtlWinSeqBsublay);
    return 1;
}

int TOWaitBtlWinSummon(BattleMenuWindow *work)
{
    _TOBtlGetStdPad(work);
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

s32 TODrawWaitBtlWinSummon(BattleMenuWindow *o)
{
    s16 id;

    TOBtlDrawCommandWindow(o);
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    id = o->items[o->cursor];
    if (id == 0x30FF) {
        TOBtlDrawSummonPrim(0xF, g_TOBtlSummonListX, 0xB4);
        TOBtlDrawSummonPrim(0x10, g_TOBtlSummonListX, g_TOBtlSummonListRowPitch + 0xB4);
        TOBtlDrawSummonPrim(0x11, g_TOBtlSummonListX, g_TOBtlSummonListRowPitch * 2 + 0xB4);
    } else {
        TOBtlDrawSummonPrim(id, g_TOBtlSummonListX, g_TOBtlSummonListRowPitch * 2 + 0xB4);
    }
    {
        s32 x = o->area[0] + (o->cursor % o->cols) * (o->colWidth + 0x10);
        s32 y = o->area[1] + ((o->cursor - o->top) / o->cols) * 0x14;

        _TOBtlAddCursorQueue(0, x, y);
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

int TOWaitBtlWinWeapon(BattleMenuWindow *work)
{
    _TOBtlGetStdPad(work);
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

s32 TODrawWaitBtlWinWeapon(BattleMenuWindow *o)
{
    s16 id;

    TOBtlDrawCommandWindow(o);
    {
        s32 x = o->area[0] + (o->cursor % o->cols) * (o->colWidth + 0x10);
        s32 y = o->area[1] + ((o->cursor - o->top) / o->cols) * 0x14;

        _TOBtlAddCursorQueue(0, x, y);
    }
    id = o->items[o->cursor];
    if (id != 0xFF) {
        TOBtlDrawWeaponAbilityWindow(id, o->frame[2] + 0x14, 0x16D);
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

int TOWaitBtlWinPrepare(BattleMenuWindow *work)
{
    _TOGetPadStatusPrepare(work);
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

int TODrawWaitBtlWinPrepare(BattleMenuWindow *o)
{
    int i;
    int x;
    int y;

    TOBtlDrawCommandWindow(o);
    for (i = 0; i < o->selectionIndex; i++) {
        if (o->selectedRows[i] >= o->top && o->selectedRows[i] < o->top + o->rows * o->cols) {
            if ((D_00307F2C & 1) && o->selectedRows[i] >= o->top && o->selectedRows[i] <= o->top + o->rows * o->cols) {
                x = o->area[0] - 10;
                x += (o->selectedRows[i] % o->cols) * (o->colWidth + 0x10);
                y = o->area[1] + ((o->selectedRows[i] - o->top) / o->cols) * 0x14;
                _TOBtlAddCursorQueue(0, x, y);
            }
        }
    }
    if (o->cursor >= o->top && o->cursor < o->top + o->rows * o->cols) {
        x = o->area[0];
        x += (o->cursor % o->cols) * (o->colWidth + 0x10);
        y = o->area[1] + ((o->cursor - o->top) / o->cols) * 0x14;
        _TOBtlAddCursorQueue(0, x, y);
        return 0;
    }
}

int func_00212880(void)
{
    return 0;
}

void TOInitGilInput(int n)
{
    char buf[0x10];
    s32 max;

    func_002EF0D0(&g_TOBtlGilInputBox, 0, 0x1C);
    max = MsGetGIL();
    g_TOBtlGilInputBox.w8 = max;
    if (n < 0 || max < n) {
        g_TOBtlGilInputBox.wC = max;
    } else {
        g_TOBtlGilInputBox.wC = n;
    }
    g_TOBtlGilInputBox.w14 = g_TOBtlGilInputBox.w8;
    g_TOBtlGilInputBox.w10 = 0;
    g_TOBtlGilInputBox.h6 = 0;
    g_TOBtlGilInputBox.h4 = 0;
    func_002F0008(buf, g_TOBtlGilInputFmt, g_TOBtlGilInputBox.wC);
    g_TOBtlGilInputBox.h2 = func_002F0840(buf) - 1;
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

int TOWaitBtlWinInputGil(BattleMenuWindow *work)
{
    BattleMenuWindow *o = work;
    Pow10Tbl pow10 = g_TOBtlGilInputPow10Tbl;
    u16 pad = g_TOMenuPadRepeat;

    if (pad & 0x8000) {
        g_TOBtlGilInputBox.h4++;
        SndPlayClick(1);
    }
    if (pad & 0x2000) {
        g_TOBtlGilInputBox.h4--;
        SndPlayClick(1);
    }
    if (g_TOBtlGilInputBox.h4 < 0) {
        g_TOBtlGilInputBox.h4 = g_TOBtlGilInputBox.h2;
    }
    if (g_TOBtlGilInputBox.h4 > g_TOBtlGilInputBox.h2) {
        g_TOBtlGilInputBox.h4 = 0;
    }
    if (pad & 0x1000) {
        if (g_TOBtlGilInputBox.w10 < g_TOBtlGilInputBox.wC) {
            SndPlayClick(1);
        }
        g_TOBtlGilInputBox.w10 += pow10.v[g_TOBtlGilInputBox.h4];
    }
    if (pad & 0x4000) {
        if (g_TOBtlGilInputBox.w10 > 0) {
            SndPlayClick(1);
        }
        g_TOBtlGilInputBox.w10 -= pow10.v[g_TOBtlGilInputBox.h4];
    }
    if (g_TOBtlGilInputBox.w10 > g_TOBtlGilInputBox.wC) {
        g_TOBtlGilInputBox.w10 = g_TOBtlGilInputBox.wC;
    }
    if (g_TOBtlGilInputBox.w10 < 0) {
        g_TOBtlGilInputBox.w10 = 0;
    }
    g_TOBtlGilInputBox.w14 = g_TOBtlGilInputBox.w8 - g_TOBtlGilInputBox.w10;
    if (pad & 0x20) {
        if (TOBtlSetNextAction(o->owner, o->items[0]) == 1) {
            g_TOBtlGilInputAmount = g_TOBtlGilInputBox.w10;
            SndPlayClick(1);
        } else {
            SndPlayClick(3);
        }
        return;
    }
    if (pad & 0x40) {
        if (g_BtlActionDepth > 0) {
            g_TOBtlGilInputAmount = 0;
            TOBtlSetPrevAction();
            ((u8 *)o)[1]++;
            SndPlayClick(4);
        }
        return;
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

int TODrawWaitBtlWinInputGil(BattleMenuWindow *o)
{
    int x;
    int y0;
    register int y __asm__("$16"); /* DEBT(REG): preserve the row coordinate in s0 across font calls */
    s16 w;
    s16 h;
    int maxW;
    int totalW;
    int totalH;

    maxW = 0;

    o->label[0] = MsGetRomBtlText(0x3014, 0);
    _TOGetMessageWH(0, o->label[0], &w, &h, 0, 0);
    if (w > maxW) {
        maxW = w;
    }
    o->label[1] = MsGetRomBtlText(0x3015, 0);
    _TOGetMessageWH(0, o->label[1], &w, &h, 0, 0);
    if (w > maxW) {
        maxW = w;
    }
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        totalW = maxW + 0x6C;
        totalH = o->rows * 20;
    } else {
        totalW = maxW + 0x51;
        totalH = o->rows * 20;
    }
    o->top = 0;
    o->h3C = 0;
    o->h44 = o->count;
    o->frame[0] = 0;
    o->frame[1] = o->posY;
    o->frame[2] = o->posX + totalW + 32;
    o->frame[3] = o->posY + totalH + 2;
    if (o->frame[2] < g_TOBtlWindowMinWidth) {
        o->frame[2] = g_TOBtlWindowMinWidth;
    }
    o->area[0] = o->posX + 16;
    o->area[1] = o->posY + 1;
    o->area[2] = o->area[0] + totalW;
    o->area[3] = o->area[1] + totalH;
    _TODrawBoxXYWHC2(o->frame[0], o->frame[1], o->frame[2] - o->frame[0], o->frame[3] - o->frame[1], g_TOBtlWinFrameColor0, g_TOBtlWinFrameColor1);
    TOMakePktScissor(o->area[0] - 20, o->area[1], o->area[2], o->area[3]);
    x = o->area[2];
    y0 = o->area[1];
    y = y0 + 4;
    _TOMkpBaseMesFontPlain(o->label[0], o->area[0] - 20, y);
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        int off = g_TOBtlGilInputBox.h4 * 12 + 12;
        _TODrawBoxXYWHC2(x - off, y, 12, 20, 0x80008080, 0x80008080);
    } else {
        int off = g_TOBtlGilInputBox.h4 * 9 + 9;
        _TODrawBoxXYWHC2(x - off, y, 9, 20, 0x80008080, 0x80008080);
    }
    _TOMkpValueFontLClutRightType(9, g_TOBtlGilInputBox.w10, x, y, 0);
    y = y0 + 0x22;
    _TOMkpBaseMesFontPlain(o->label[1], o->area[0] - 20, y);
    _TOMkpValueFontLClutRightType(9, g_TOBtlGilInputBox.w14, x, y, 0);
    return 0;
}
