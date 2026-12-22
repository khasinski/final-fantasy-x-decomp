/* tu_239 0x212ea8-0x214650: low; ~TOBtlInitCtbWindow (config/tu_map.tsv) */
#include "common.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_popup.h"
#include "ffx/globals.h"

int func_00212EA8(void)
{
    return 0;
}

int TOOpenBtlWinTarget(BattleMenuWindow *window)
{
    TOSeqStartScene(2, g_TOBtlWinSeqBclose);
    return 1;
}

int TOWaitBtlWinTarget(BattleMenuWindow *work)
{
    _TOBtlGetTargetPad(work);
    return 0;
}

int TOCloseBtlWinTarget(BattleMenuWindow *window)
{
    return 1;
}

int func_00212F00(void)
{
    return 0;
}

int TODrawWaitBtlWinTarget(BattleMenuWindow *window)
{
    _TOBtlDrawTargetCursor();
    return 0;
}

int func_00212F28(void)
{
    return 0;
}

int TOOpenBtlLimitBreak(BattleMenuWindow *o)
{
    TOSeqInitScene(2);
    if (MsCheckLeftWindow(o->owner) == 1) {
        TOSeqStartScene(2, g_TOBtlLimitBreakSeqBevent);
        TOSeqStartScene(2, g_TOBtlLimitBreakSeqBeventlay);
    }
    if (MsCheckLeftWindow(o->owner) == 2) {
        TOSeqStartScene(2, g_TOBtlLimitBreakSeqBlimit);
        TOSeqStartScene(2, g_TOBtlLimitBreakSeqBlimitlay);
    }
    if (MsCheckLeftWindow(o->owner) == 3) {
        TOSeqStartScene(2, g_TOBtlLimitBreakSeqBtwo);
        TOSeqStartScene(2, g_TOBtlLimitBreakSeqBtwolay);
    }
    o->open = TOOpenBtlWinMain;
    return 1;
}

int TOKickOpenLimitBreakSecond(BattleMenuWindow *o)
{
    TOSeqInitScene(2);
    if (MsCheckLeftWindow(o->owner) == 1) {
        TOSeqStartScene(2, g_TOBtlLimitBreakSeqBevent);
        TOSeqStartScene(2, g_TOBtlLimitBreakSeqBeventlay);
    }
    if (MsCheckLeftWindow(o->owner) == 2) {
        TOSeqStartScene(2, g_TOBtlLimitBreakSeqBlimit);
        TOSeqStartScene(2, g_TOBtlLimitBreakSeqBlimitlay);
    }
    if (MsCheckLeftWindow(o->owner) == 3) {
        TOSeqStartScene(2, g_TOBtlLimitBreakSeqBtwo);
        TOSeqStartScene(2, g_TOBtlLimitBreakSeqBtwolay);
    }
    return 1;
}

int TOWaitBtlWinStart(BattleMenuWindow *o)
{
    o->state = 4;
    o->f7C = TOWaitBtlWinMain;
    o->f7C(o);
    return 0;
}

int TOBtlWinRangeNoop(BattleMenuWindow *o)
{
    s16 start;
    s16 end;

    start = o->top - o->cols;
    start = (start > o->count) ? o->count : (start >= 0) ? start : 0;
    end = start + o->rows * o->cols;
    end = (end > o->count) ? o->count : (end >= 0) ? end : 0;
    return 0;
}

extern s16 D_0032498C, g_TOBtlCtbScrollTarget, D_00324988, g_TOBtlCtbScrollPos;
extern u8 g_TOBtlCtbTopIndex;
extern s32 g_TOBtlCtbWindowVisibleMask;
extern CtbWindowEntry g_TOBtlCtbWindowEntries[32];
extern CtbWindowEntry *g_TOBtlCtbWindowPtrs[32];
void TOBtlInitCtbWindow(void)
{
    int count;
    int i;
    CtbWindowEntry *dst;
    CtbListEntry *src;
    g_TOBtlCtbTopIndex = 0;
    D_0032498C = 0;
    g_TOBtlCtbScrollTarget = 0;
    D_00324988 = 0;
    g_TOBtlCtbScrollPos = 0;
    g_TOBtlCtbWindowVisibleMask = 0;
    func_002EF0D0(g_TOBtlCtbWindowEntries, 0, sizeof(g_TOBtlCtbWindowEntries));
    func_002EF0D0(g_TOBtlCtbWindowPtrs, 0, sizeof(g_TOBtlCtbWindowPtrs));
    src = MsGetCTBlist(&count);
    dst = g_TOBtlCtbWindowEntries;
    for (i = 0; i < 16; i++) {
        dst->active = 1;
        dst->id = src->id;
        dst->displayedCtb = src->value;
        dst->targetCtb = src->value;
        dst->targetRow = i;
        dst->previousRow = i;
        dst->flags = 0;
        dst->x = 0;
        dst->y = i * 22;
        dst->step = 0;
        src++;
        dst++;
    }
    for (i = 15; i >= 0; i--) {
        g_TOBtlCtbWindowPtrs[i] = &g_TOBtlCtbWindowEntries[i];
    }
}

void TOBtlCtrlCtbWindow(int a0, int mask)
{
    CtbWindowEntry *tmp[32];
    int count;
    int i, j, k;
    int changed = 0;
    CtbListEntry *src;

    g_TOBtlCtbWindowVisibleMask = mask;
    src = MsGetCTBlist(&count);
    for (i = 0; i < 16; i++) {
        if (g_TOBtlCtbWindowPtrs[i]->id != src[i].id) {
            changed = 1;
            break;
        }
    }
    if (changed == 1) {
        for (i = 0; i < 16; i++) {
            g_TOBtlCtbWindowPtrs[i]->active = 1;
            g_TOBtlCtbWindowPtrs[i]->y = i * 22;
            g_TOBtlCtbWindowPtrs[i]->displayedCtb = g_TOBtlCtbWindowPtrs[i]->targetCtb;
            g_TOBtlCtbWindowPtrs[i]->x = 0;
            g_TOBtlCtbWindowPtrs[i]->frame = 0;
            g_TOBtlCtbWindowPtrs[i]->step = 0;
        }
        for (i = 16; i < 32; i++) {
            if (g_TOBtlCtbWindowPtrs[i] != 0) {
                g_TOBtlCtbWindowPtrs[i]->active = 0;
                g_TOBtlCtbWindowPtrs[i]->displayedCtb = g_TOBtlCtbWindowPtrs[i]->targetCtb;
                g_TOBtlCtbWindowPtrs[i]->x = 0;
                g_TOBtlCtbWindowPtrs[i]->y = 0;
                g_TOBtlCtbWindowPtrs[i]->frame = 0;
                g_TOBtlCtbWindowPtrs[i]->step = 0;
                g_TOBtlCtbWindowPtrs[i] = 0;
            }
        }
        func_002EF0D0(tmp, 0, sizeof(tmp));
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 16; j++) {
                if (tmp[j] == 0 && g_TOBtlCtbWindowPtrs[i]->id == src[j].id) {
                    tmp[j] = g_TOBtlCtbWindowPtrs[i];
                    g_TOBtlCtbWindowPtrs[i]->previousRow = g_TOBtlCtbWindowPtrs[i]->targetRow;
                    tmp[j]->targetRow = j;
                    g_TOBtlCtbWindowPtrs[i] = 0;
                    tmp[j]->targetCtb = src[j].value;
                    if (i == j) {
                        tmp[j]->step = 0;
                    } else if ((mask >> tmp[j]->id) & 1) {
                        tmp[j]->step = TOBtlCtbAnimIn;
                    } else {
                        tmp[j]->step = TOBtlCtbTick4;
                    }
                    break;
                }
            }
        }
        k = 16;
        for (i = 0; i < 16; i++) {
            if (g_TOBtlCtbWindowPtrs[i] != 0) {
                tmp[k] = g_TOBtlCtbWindowPtrs[i];
                g_TOBtlCtbWindowPtrs[i]->previousRow = g_TOBtlCtbWindowPtrs[i]->targetRow;
                tmp[k]->targetRow = k;
                g_TOBtlCtbWindowPtrs[i] = 0;
                tmp[k]->targetCtb = src[i].value;
                if ((mask >> tmp[k]->id) & 1) {
                    tmp[k]->step = TOBtlCtbAnimIn;
                } else {
                    tmp[k]->step = TOBtlCtbTick4;
                }
                k++;
            }
        }
        k = 16;
        for (i = 0; i < 16; i++) {
            if (tmp[i] == 0) {
                for (j = 0; j < 32; j++) {
                    if (g_TOBtlCtbWindowEntries[j].active == 0) {
                        break;
                    }
                }
                g_TOBtlCtbWindowEntries[j].targetRow = i;
                g_TOBtlCtbWindowEntries[j].active = 1;
                g_TOBtlCtbWindowEntries[j].previousRow = k;
                g_TOBtlCtbWindowEntries[j].id = src[i].id;
                g_TOBtlCtbWindowEntries[j].displayedCtb = src[i].value;
                g_TOBtlCtbWindowEntries[j].targetCtb = src[i].value;
                g_TOBtlCtbWindowEntries[j].y = k * 22;
                g_TOBtlCtbWindowEntries[j].x = 0;
                if ((mask >> g_TOBtlCtbWindowEntries[j].id) & 1) {
                    g_TOBtlCtbWindowEntries[j].step = TOBtlCtbAnimIn;
                } else {
                    g_TOBtlCtbWindowEntries[j].step = TOBtlCtbTick4;
                }
                tmp[i] = &g_TOBtlCtbWindowEntries[j];
                k++;
            }
        }
        __builtin_memcpy(g_TOBtlCtbWindowPtrs, tmp, 0x80);
    }
    for (i = 0; i < 32; i++) {
        if (g_TOBtlCtbWindowPtrs[i] != 0 && g_TOBtlCtbWindowPtrs[i]->step != 0) {
            g_TOBtlCtbWindowPtrs[i]->step(g_TOBtlCtbWindowPtrs[i]);
        }
    }
    for (i = 0; i < 32; i++) {
        if (g_TOBtlCtbWindowPtrs[i] != 0 && g_TOBtlCtbWindowPtrs[i]->targetCtb != g_TOBtlCtbWindowPtrs[i]->displayedCtb) {
            if (g_TOBtlCtbWindowPtrs[i]->targetCtb < g_TOBtlCtbWindowPtrs[i]->displayedCtb) {
                g_TOBtlCtbWindowPtrs[i]->displayedCtb -= 3;
                if (g_TOBtlCtbWindowPtrs[i]->targetCtb >= g_TOBtlCtbWindowPtrs[i]->displayedCtb) {
                    g_TOBtlCtbWindowPtrs[i]->displayedCtb = g_TOBtlCtbWindowPtrs[i]->targetCtb;
                }
            }
            if (g_TOBtlCtbWindowPtrs[i]->targetCtb > g_TOBtlCtbWindowPtrs[i]->displayedCtb) {
                g_TOBtlCtbWindowPtrs[i]->displayedCtb += 3;
                if (g_TOBtlCtbWindowPtrs[i]->targetCtb <= g_TOBtlCtbWindowPtrs[i]->displayedCtb) {
                    g_TOBtlCtbWindowPtrs[i]->displayedCtb = g_TOBtlCtbWindowPtrs[i]->targetCtb;
                }
            }
        }
    }
    if (D_003238D0.h12 & 8) {
        if (g_TOBtlCtbScrollTarget == g_TOBtlCtbScrollPos && (s8)g_TOBtlCtbTopIndex > 0) {
            g_TOBtlCtbTopIndex--;
            g_TOBtlCtbScrollTarget += 22;
        }
    } else if (D_003238D0.h12 & 2) {
        if (g_TOBtlCtbScrollTarget == g_TOBtlCtbScrollPos && (s8)g_TOBtlCtbTopIndex < 8) {
            g_TOBtlCtbTopIndex++;
            g_TOBtlCtbScrollTarget -= 22;
        }
    }
    if (g_TOBtlCtbScrollTarget < g_TOBtlCtbScrollPos) {
        g_TOBtlCtbScrollPos -= 11;
        if (g_TOBtlCtbScrollTarget >= g_TOBtlCtbScrollPos) {
            g_TOBtlCtbScrollPos = g_TOBtlCtbScrollTarget;
        }
    }
    if (g_TOBtlCtbScrollTarget > g_TOBtlCtbScrollPos) {
        g_TOBtlCtbScrollPos += 11;
        if (g_TOBtlCtbScrollTarget <= g_TOBtlCtbScrollPos) {
            g_TOBtlCtbScrollPos = g_TOBtlCtbScrollTarget;
        }
    }
}

extern s32 g_TOCursorColorMode4;
extern s32 g_TOCursorColorMode5;
void TODrawBtlCtbParts(int id, int val, int x, int y);

void TOBtlDrawCtbWindow(int x, int y)
{
    int i;
    s16 px;
    s16 py;

    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpBtlWindowFrame(x, y, 0x3A, 0xAE);
    if ((s8)g_TOBtlCtbTopIndex > 0) {
        TOMkpShapeXY(0x1B6, x + 0x3A, y);
    }
    if ((s8)g_TOBtlCtbTopIndex < 8) {
        TOMkpShapeXY(0x1B7, x + 0x3A, y + 0xAE);
    }
    TOMkpScrollBar(x + 2, y, 4, 0xAE, 0x10, 8, (s8)g_TOBtlCtbTopIndex);
    TOMakePktScissor(x, y, x + 0x3A, y + 0xAE);
    for (i = 0; i < 32; i++) {
        CtbWindowEntry *e = g_TOBtlCtbWindowPtrs[i];
        if (e != 0) {
            px = x + e->x + 8;
            py = y + e->y + g_TOBtlCtbScrollPos;
            if (e->step != TOBtlCtbSlideIn) {
                if (i == 0) {
                    TOMkpShapeXY(0x1D8, px, py);
                }
                TODrawBtlCtbParts(g_TOBtlCtbWindowPtrs[i]->id, g_TOBtlCtbWindowPtrs[i]->displayedCtb, px, py);
            }
        }
    }
    if (g_TOBtlMenuWindowStack[(s8)g_BtlActionDepth].isTarget == 1) {
        TODrawScissorXYWH(x - 0x1E, y, 0x58, 0xAE);
        px = x;
        for (i = 0; i < 16; i++) {
            py = y + g_TOBtlCtbWindowPtrs[i]->y + g_TOBtlCtbScrollPos;
            if ((g_TOBtlCtbWindowVisibleMask >> g_TOBtlCtbWindowPtrs[i]->id) & 1) {
                TOMkpShapeXY(0x1D6, x + px + 8, y);
                if (g_TOBtlCtbWindowPtrs[i]->id >= 0x14) {
                    TOMkpShapeXYC2(0x1AD, px, py, g_TOCursorColorMode5, g_TOCursorColorMode5);
                } else {
                    TOMkpShapeXYC2(0x1AD, px, py, g_TOCursorColorMode4, g_TOCursorColorMode4);
                }
                TOMkpShapeXY(0x1AE, px, py);
            }
        }
    }
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
}

void TODrawBtlCtbParts(int id, int val, int x, int y)
{
    if (val >= 0x3C) {
        TOMakePktBoxXY2RGBA(x, y, x + 0x28, y + 0x14, 0x59, 0xF, 0x7C, 0x80);
    }
    if (val >= 0x28 && val < 0x3C) {
        int x0 = x - 0x28;
        int y1 = y + 0x14;
        int x1;

        x1 = x0 + val;
        TOMakePktBoxXY2RGBA(x, y, x1, y1, 0x59, 0xF, 0x7C, 0x80);
        TOMakePktBoxXY2RGBA(x1, y, x + 0x28, y1, 0x95, 0x39, 0xC1, 0x80);
    }
    if (val >= 0x14 && val < 0x28) {
        int x0 = x - 0x14;
        int y1 = y + 0x14;
        int x1;

        x1 = x0 + val;
        TOMakePktBoxXY2RGBA(x, y, x1, y1, 0x95, 0x39, 0xC1, 0x80);
        TOMakePktBoxXY2RGBA(x1, y, x + 0x28, y1, 0xB5, 0x75, 0xD6, 0x80);
    }
    if (val < 0x14) {
        TOMakePktBoxXY2RGBA(x, y, x + val, y + 0x14, 0xB5, 0x75, 0xD6, 0x80);
    }
    if (val >= 0x14) {
        val = 0x14;
    }
    if (id < 8) {
        if (id == 6 && ((int (*)(void))AtelGetScenarioFlag)() < 0x434) {
            TOMkpShapeXY(0x1D4, x + val, y);
        } else {
            TOMkpShapeXY(id + 0x1B8, x + val, y);
        }
    }
    if (id >= 8 && id < 0x12) {
        TOMkpShapeXY(0x1C0, x + val, y);
    }
    if (id >= 0x14) {
        int kind = MsGetRamChrIconType(id);

        if (kind == 0x14) {
            TOMkpShapeXY(MsGetRamChrIconNumber(id) + 0x1CB, x + val, y);
            return;
        }
        if (kind == 0x15) {
            TOMkpShapeXY(0x1C2, x + val, y);
            return;
        }
        if (kind == 0x16) {
            TOMkpShapeXY(MsGetRamChrIconNumber(id) + 0x1C3, x + val, y);
            return;
        }
        if (kind == 0x17) {
            TOMkpShapeXY(0x1D3, x + val, y);
            return;
        }
        TOMkpShapeXY(0x1C1, x + val, y);
    }
}

int TOBtlCtbAnimIn(CtbWindowEntry *o)
{
    CtbSlideSteps t = g_TOBtlCtbAnimInSteps;

    o->x += t.dx[o->frame];
    o->frame++;
    if (o->frame >= 4) {
        o->frame = 0;
        o->step = TOBtlCtbSlideIn;
    }
    return 0;
}

int TOBtlCtbSlideIn(CtbWindowEntry *o)
{
    int d = (o->targetRow - o->previousRow) * 22;

    o->frame++;
    o->y += d / 4;
    if (o->frame >= 4) {
        o->frame = 0;
        o->step = TOBtlCtbAnimOut;
        o->y = o->targetRow * 22;
    }
    return 0;
}

s32 TOBtlCtbAnimOut(CtbWindowEntry *o)
{
    CtbSlideSteps t = g_TOBtlCtbAnimOutStepsX;

    o->x += t.dx[o->frame];
    o->frame++;
    if (o->frame >= 4) {
        o->frame = 0;
        o->step = 0;
        if (o->targetRow >= 16) {
            o->active = 0;
        }
    }
    return 0;
}

int TOBtlCtbTick4(CtbWindowEntry *c)
{
    c->frame++;
    if (c->frame >= 4) {
        c->frame = 0;
        c->step = TOBtlCtbSlideOut;
    }
    return 0;
}

int TOBtlCtbSlideOut(CtbWindowEntry *o)
{
    int d = (o->targetRow - o->previousRow) * 22;

    o->frame++;
    o->y += d / 4;
    if (o->frame >= 4) {
        o->frame = 0;
        o->step = TOBtlCtbAnimWait;
        o->y = o->targetRow * 22;
    }
    return 0;
}

int TOBtlCtbAnimWait(CtbWindowEntry *c)
{
    c->frame++;
    if (c->frame >= 4) {
        c->frame = 0;
        c->step = 0;
        if (c->targetRow >= 0x10) {
            c->active = 0;
        }
    }
    return 0;
}

void func_002140E0(void) {
}

void func_002140E8(void) {
}

void func_002140F0(void) {
}


void TOBtlDrawChangePrim(int id, int x, int y)
{
    TOMkpBtlWindowFrame(x, y, g_TOBtlSummonPrimW, g_TOBtlSummonPrimH);
    if (id >= 8) {
        TOMkpShapeXY(0x1C0, x + g_TOBtlChangePrimShapeOfsX, y + g_TOBtlChangePrimShapeOfsY);
    } else if (id == 6 && ((int (*)(void))AtelGetScenarioFlag)() < 0x434) {
        TOMkpShapeXY(0x1D4, x + g_TOBtlChangePrimShapeOfsX, y + g_TOBtlChangePrimShapeOfsY);
    } else {
        TOMkpShapeXY(id + 0x1B8, x + g_TOBtlChangePrimShapeOfsX, y + g_TOBtlChangePrimShapeOfsY);
    }
    TOMkpEasyMesFontLCenter(TOBtlGetChrName(id), x + g_TOBtlChangePrimNameOfsX, y + g_TOBtlSummonPrimNameOfsY);
    TOBtlDrawParamPlate(id, x + g_TOBtlSummonPrimPlateOfsX, y + g_TOBtlSummonPrimPlateOfsY);
}

int TOInitBtlWinChange(BattleMenuWindow *o)
{
    func_002EF0D0(&g_TOBtlChangeWinSel, 0, 0x18);
    g_TOBtlChangeWinSel.h0 = 3;
    g_TOBtlChangeWinSel.h2 = o->owner;
    o->cursor = 0;
    o->items = TOGetSaveWindow(o->owner, 10, &g_TOBtlChangeWinSel.wC);
    TOSeqInitScene(2);
    TOSeqStartScene(2, g_TOBtlWinSeqBclose);
    return 0;
}

int TOBtlCloseComWinChange(BattleMenuWindow *o)
{
    TOSeqInitScene(2);
    o->render = TODrawCloseBtlWinChangeNop;
    o->f7C = TOCloseBtlWinChange;
    return 0;
}

int TOOpenBtlWinChange(BattleMenuWindow *window)
{
    return 1;
}

int TOWaitBtlWinChange(BattleMenuWindow *work)
{
    _TOBtlGetChangePad(work);
    return 1;
}

int TOCloseBtlWinChange(BattleMenuWindow *window)
{
    return 1;
}

int func_00214318(void)
{
    return 0;
}

int TODrawWaitBtlWinChange(BattleMenuWindow *o)
{
    int i = 0;

    TOMakePktBoxXYWHRGBA(0, g_TOBtlChangeListY + o->cursor * g_TOBtlSummonListRowPitch, g_TOBtlSummonListX + g_TOBtlSummonPrimW + 16, g_TOBtlSummonPrimH, 0x80, 0x80, 0x80, 0x80);
    TOMkpShapeXY(0x1AC, g_TOBtlSummonListX + 36, g_TOBtlChangeListY);
    for (; i < g_TOBtlChangeWinSel.wC; i++) {
        TOBtlDrawChangePrim(((s16 *)o->items)[i], g_TOBtlSummonListX, g_TOBtlChangeListY + i * g_TOBtlSummonListRowPitch);
    }
    return 0;
}

int TODrawCloseBtlWinChangeNop(BattleMenuWindow *window)
{
    return 0;
}

void TOBtlSetChangeHelpMes(int id);
int TOBtlSetPrevAction(void);
int TOBtlSetNextAction(int a, int b);

void _TOBtlGetChangePad(BattleMenuWindow *o)
{
    int prev = o->cursor;

    if (!((D_003238D0.h12 & 0x4004) && (D_003238D0.h12 & 0x1001))) {
        if ((D_003238D0.h12 & 0x4004) != 0x4004 && (D_003238D0.h16 & 0x4004)) {
            o->cursor++;
        }
        if (!((D_003238D0.h12 & 0x1000) && (D_003238D0.h12 & 1))) {
            if ((D_003238D0.h16 & 0x1000) || (D_003238D0.h16 & 1)) {
                o->cursor--;
            }
        }
    }
    if (o->cursor >= g_TOBtlChangeWinSel.wC) {
        o->cursor = 0;
    }
    if (o->cursor < 0) {
        o->cursor = g_TOBtlChangeWinSel.wC - 1;
    }
    o->selectedItems[o->selectionIndex] = o->items[o->cursor];
    o->selectedRows[o->selectionIndex] = o->cursor;
    TOBtlSetChangeHelpMes(o->items[o->cursor]);
    if (o->cursor != prev) {
        SndPlayClick(1);
        return;
    }
    if (D_003238D0.h14 & 0x40) {
        if (g_BtlActionDepth > 0) {
            u32 next;
            TOBtlSetPrevAction();
            next = (u8)o->state + 1;
            o->state = next;
            SndPlayClick(4);
            return;
        }
    } else if (D_003238D0.h14 & 0x20) {
        if (TOCheckBtlCommandUse(o->owner, (u16)o->selectedItems[0]) >= 0) {
            o->state++;
            TOBtlSetNextAction(o->owner, (u16)o->selectedItems[0]);
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
    }
}
