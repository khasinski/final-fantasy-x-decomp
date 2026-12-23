/* tu_256 0x22fb30-0x2315e8: high; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/particle_entry.h"

char *AtelGetSummonNameforFinalBattleSelector(int id);

u16 TkMn2StringWidth(u8 *text);
void MenuLimit_WindowDraw(Task *t);
int MenuLimit_WindowCanClose(Task *window);
void MenuLimit_WindowInit(Task *o);
extern u16 g_TkMenuLimitScrolls[32];
extern u16 g_TkMenuLimitCursors[32];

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

void TkMn2DrawSelItemsHelp(Task *t)
{
    SysEntry *e;
    u8 *r = 0;

    if (t->selection < (u16)t->itemCount) {
        e = SYS_TBL;
        e += t->selection;
        switch (e->b2) {
        case 18:
            if (e->h0 != 0) {
                r = TkMn2GetItemHelp(e->h0);
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            if (e->h0 != 0) {
                r = TkMn2GetAbilityHelp(e->h0);
            }
            break;
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
            if (e->h0 != 0) {
                r = TkMn2GetCommandHelp(e->h0);
            }
            break;
        case 2:
            if (e->h0 != 0xF) {
                r = MsGetMenuChrInfo(e->h0, 0);
            } else {
                r = TkMn2GetCommandHelp(0x30FF);
            }
            break;
        case 3:
            r = TkMenuMenu1Help(e->h0 + 0x1033);
            break;
        }
    }
    TkMenuSetHelpMessage(r);
}


void TkMn2CtrlSelItemsWindow(Task *o)
{
    Task *t = o;
    s32 *statep = &t->state;
    u16 s5 = TOMenuGetControlPad();
    u16 s4 = TOMenuGetControlPadRep();
    u16 s2 = TOMenuGetControlPadTrg();
    int state = t->state;

loop:
    switch (state) {
    case 0:
    case 1:
        TkMn2DrawSelItemsHelp(o);
        *statep = 2;
        break;
    case 2:
        EE_PROTO(int (*)(int), func_002429E0)(1);
        if (((s2 & s4) & 0xFFFF) == 0) {
            break;
        }
        *statep = 3;
    case 3: {
        int row = t->selection >> 1;
        int maxrow = ((u16)t->itemCount + 1) >> 1;

        if (s2 & 0x20) {
            if (t->control.check != 0) {
                int r = t->control.check(t, t->selection, t->selectionStep);
                if (r < 0) {
                    break;
                }
                if (r == 0) {
                    SndSepPlaySimple(0x80000003);
                    break;
                }
            }
            if (t->playSound != 0) {
                SndSepPlaySimple(0x80000001);
            }
            *statep = 12;
            break;
        }
        if (s2 & 0x40) {
            EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000004);
            *statep = 14;
            break;
        }
        if (s2 & 0x8000) {
            if (!(t->selection & 1)) {
                break;
            }
            EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
            t->selection &= ~1;
            TkMn2DrawSelItemsHelp(o);
            break;
        }
        if (s2 & 0x2000) {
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
            SndSepPlaySimple(0x80000001);
            TkMn2DrawSelItemsHelp(o);
            break;
        }
        if ((s4 & 1) && s5 == 1 && row > 0) {
            int dst = t->firstRow - t->extent;
            if (dst < 0) {
                dst = 0;
            }
            if (dst == t->firstRow) {
                break;
            }
            t->targetRow = dst;
            SndSepPlaySimple(0x80000001);
            func_002429E0(0);
            state = 6;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if ((s4 & 2) && s5 == 2 && row < maxrow - 1) {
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
            SndSepPlaySimple(0x80000001);
            func_002429E0(0);
            state = 10;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if ((s4 & 0x1000) && row > 0) {
            row--;
            EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
            t->selection -= 2;
            TkMn2DrawSelItemsHelp(o);
            if (row >= t->firstRow) {
                break;
            }
            func_002429E0(0);
            state = 4;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if ((s4 & 0x4000) && row < maxrow - 1) {
            SndSepPlaySimple(0x80000001);
            if (t->selection < (u16)t->itemCount - 2) {
                t->selection += 2;
                row++;
            } else {
                t->selection += 1;
                row++;
            }
            TkMn2DrawSelItemsHelp(o);
            if (row < t->firstRow + t->extent) {
                break;
            }
            func_002429E0(0);
            state = 8;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }
    case 4:
        t->transition = 0x1000;
        *statep = 5;
        t->targetRow = t->firstRow = t->firstRow - 1;
        s2 = 0;
    case 5:
        t->transition -= 0x333;
        if (t->transition <= 0 || (s2 & 0x1000)) {
            s2 = 0;
            t->transition = 0;
            t->selection -= (t->firstRow - t->targetRow) * 2;
            t->firstRow = t->targetRow;
            TkMn2DrawSelItemsHelp(o);
            EE_PROTO(int (*)(int), func_002429E0)(1);
            *statep = 3;
            state = 3;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 6:
        t->transition = 0x1000;
        *statep = 7;
    case 7:
        t->transition -= 0x111;
        if (t->transition <= 0) {
            s2 = 0;
            t->transition = 0;
            t->selection -= (t->firstRow - t->targetRow) * 2;
            t->firstRow = t->targetRow;
            TkMn2DrawSelItemsHelp(o);
            EE_PROTO(int (*)(int), func_002429E0)(1);
            *statep = 3;
            state = 3;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 8:
        t->transition = -0x1000;
        *statep = 9;
        t->targetRow = t->firstRow = t->firstRow + 1;
        s2 = 0;
    case 9:
        t->transition += 0x333;
        if (t->transition >= 0 || (s2 & 0x4000)) {
            t->transition = 0;
            t->selection += (t->targetRow - t->firstRow) * 2;
            t->firstRow = t->targetRow;
            TkMn2DrawSelItemsHelp(o);
            if (t->selection >= (u16)t->itemCount) {
                t->selection = (u16)t->itemCount - 1;
            }
            s2 = 0;
            EE_PROTO(int (*)(int), func_002429E0)(1);
            *statep = 3;
            state = 3;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10:
        t->transition = -0x1000;
        *statep = 11;
    case 11:
        t->transition += 0x111;
        if (t->transition >= 0) {
            t->transition = 0;
            t->selection += (t->targetRow - t->firstRow) * 2;
            t->firstRow = t->targetRow;
            if (t->selection >= (u16)t->itemCount) {
                t->selection = (u16)t->itemCount - 1;
            }
            s2 = 0;
            TkMn2DrawSelItemsHelp(o);
            EE_PROTO(int (*)(int), func_002429E0)(1);
            *statep = 3;
            state = 3;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 12:
        t->results[t->selectionStep] = t->selection;
        t->selectionStep++;
        *statep = 13;
        break;
    case 14:
        t->selectionStep--;
        *statep = 15;
        break;
    case 13:
    case 15:
    default:
        break;
    }
}

void TkMenuRestartWindow(Task *o) {
    if (o != 0) {
        o->selectionStep = 0;
        o->state = 1;
    }
}

void MenuLimit_ModeWindowCtrl(Task *o) {
    if (o->selectionStep == 0) {
        TkMn2CtrlSelItemsWindow(o);
    }
}


typedef struct LearnEntry {
    u16 id;
    u8 kind;
    u8 active;
} LearnEntry;

void MenuSelList_DrawRow(Task *t, int x, int y, int idx, int mode)
{
    LearnEntry *table = (LearnEntry *)0x1D57300;
    LearnEntry *e;

    if (mode == 0) {
        y -= t->transition / 128;
    }
    if (idx < 0 || idx >= (u16)t->itemCount) {
        return;
    }
    TkMn2DrawShapeByKind(x, y, 0x10);
    TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
    e = &table[idx];
    if (e->active != 0) {
        u8 *mes;
        switch (e->kind) {
        case 1:
            TkMenuDrawMenuCommand(e->id, x, y, 0);
            break;
        case 2:
            mes = (u8 *)AtelGetSummonNameforFinalBattleSelector(e->id);
            TkMn2DrawMesL(x + 0xC, y + 1, mes, 0);
            break;
        case 3:
            mes = TkMenuMenu1Mes(e->id + 0x1033);
            TkMn2DrawMesL(x + 0x1D, y + 1, mes, 0);
            break;
        }
    }
}

void MenuSelList_DrawRows(Task *a, int b, int page, int x, int y)
{
    int i;
    int r = page * 2 - 1;
    int l = page * 2 - 2;

    y += g_TkMenuSelListRowPos[1];
    for (i = 0; i < 9; i++) {
        MenuSelList_DrawRow(a, x + g_TkMenuSelListRowPos[0], y, l, b);
        l += 2;
        MenuSelList_DrawRow(a, x + g_TkMenuSelListRightColPos[0], y, r, b);
        TkMn2DrawKickSyncPacket2();
        y += 0x20;
        r += 2;
    }
}

void MenuSelList_DrawCursor(Task *t, int a1, int a2)
{
    int x;
    int y = g_TkMenuSelListRightColPos[1] + a2 + (((t->selection >> 1) - t->firstRow) << 5);

    if (t->selection & 1) {
        x = a1 + g_TkMenuSelListRightColPos[0];
    } else {
        x = a1 + g_TkMenuSelListRowPos[0];
    }
    TkMn2DrawHandCursor(x, y, 0);
}

void MenuSelList_DrawList(Task *t, s32 unused)
{
    s16 y = g_TkMenuSelListRightColPos[1];

    if (t->firstRow == t->targetRow) {
        TkMn2DrawScissorWipeY(y, 0xE0, 0, t->transition);
        MenuSelList_DrawRows(t, 0, t->firstRow, 0, -0x20);
    } else {
        TkMn2DrawScissorWipeY(y, 0xE0, 1, t->transition);
        MenuSelList_DrawRows(t, 1, t->firstRow, 0, -0x20);
        TkMn2DrawScissorWipeY(y, 0xE0, 2, t->transition);
        MenuSelList_DrawRows(t, 2, t->targetRow, 0, -(t->transition * 0xE0) / 0x1000 - 0x20);
    }
    TkMn2DrawScissorClear();
    TkMn2DrawVertBar(g_TkMenuSelListScrollBarRect[0], g_TkMenuSelListScrollBarRect[1], g_TkMenuSelListScrollBarRect[2], g_TkMenuSelListScrollBarRect[3], t->firstRow, t->extent,
                  ((u16)t->itemCount + 1) >> 1);
    if (t->selectionStep >= 0) {
        MenuSelList_DrawCursor(t, 0xC, 1);
    }
}

void MenuLimit_WindowDraw(Task *t)
{
    union {
        u8 *tableBase;
        u8 *text;
    } scratch;
    int w;
    int k = TkMenuGetCurrentPlayer();
    MenuCommandEntry *e = MsMenuStatusNum(0, &scratch.tableBase);

    e += TkMenuGetCommandOffset(e, 5, k, 0x48);
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    V5_TkMn2DrawInitPacket_void();
    if (t->data.learn.active != 0) {
        TkMn2DrawRectPlate(&g_TkMenuLimitWindowPlate);
        scratch.text = TkMn2GetCommandName(e->id);
        w = TkMn2StringWidth(scratch.text);
        TkMn2DrawMesL(g_TkMenuLimitWindowPlate.rect[0] + (g_TkMenuLimitWindowPlate.rect[2] - w) / 2, g_TkMenuLimitWindowPlate.rect[1] + 4, scratch.text, 0);
    } else {
        TkMn2DrawSheetCellPlate(g_TkMenuLimitFrameRect[0], g_TkMenuLimitFrameRect[1], 0);
    }
    MenuSelList_DrawList(t, k);
    TkMn2DrawKickSyncPacket();
}

int MenuLimit_WindowCanClose(Task *window) { return 1; }

int func_00230828(void) { return -1; }

void MenuLimit_WindowInit(Task *o) { o->state = 0; }

void TkMenuLimitClearWindow(void)
{
    Task *t = g_TkMenuLimitWindow;

    if (t != 0) {
        t->state = 0;
        t->selectionStep = 0;
    }
}

void TkMenuLimitClearWindow2(void)
{
    Task *t = g_TkMenuLimitModeWindow;

    if (t != 0) {
        t->state = 0;
        t->selectionStep = 0;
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

int TkMn2GetListMax(void);
void TkMn2RefreshList(int);
void MenuLimit_OpenWindow(int);
void MenuLimit_OpenModeWindow(int);

void MenuLimit_OpenWindow(int player)
{
    Task *task;
    int windowId;
    /* DEBT(REG): retain the active flag in s2 across both setup calls. */
    register int active __asm__("$18") = 1;

    task = TkMenuMainAllocWindow();

    {
        int kind = 2;
        task->data.learn.player = player;
        task->selection = 0;
        task->firstRow = 0;
        task->targetRow = 0;
        task->data.learn.active = active;
        task->update = MenuLimit_ModeWindowCtrl;
        task->draw = MenuLimit_WindowDraw;
        task->canClose = MenuLimit_WindowCanClose;
        task->layer = 1;
        task->owner = kind;
        task->requiredSelections = 1;
        task->selectionStep = -1;
        task->onRegister = MenuLimit_WindowInit;
    }
    windowId = TkMn2GetListMax();
    task->playSound = active;
    task->itemCount = (s16)windowId;
    task->group = 3;
    task->extent = 7;
    TkMenuMainRegistWindow(task);
    g_TkMenuLimitWindow = task;
    TkMn2SeqStartScene(g_TkMenuLimitSeqScene0);
    TkMn2SeqStartScene(g_TkMenuLimitSeqScene14);
}

void MenuLimit_OpenModeWindow(int a)
{
    int two;
    Task *t = TkMenuMainAllocWindow();

    TkMn2RefreshList(1);
    t->control.step = 0;
    two = 2; /* DEBT(FAKE): early constant load */
    t->data.learn.player = a;
    t->layer = 1;
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->data.learn.active = 0;
    t->update = MenuLimit_ModeWindowCtrl;
    t->draw = MenuLimit_WindowDraw;
    t->canClose = MenuLimit_WindowCanClose;
    t->owner = two;
    t->requiredSelections = 1;
    t->selectionStep = -1;
    t->onRegister = MenuLimit_WindowInit;
    t->itemCount = TkMn2GetListMax();
    t->group = 3;
    t->extent = 7;
    t->playSound = 0;
    t->firstRow = ((u32 *)g_TkMenuLimitScrolls)[a];
    t->targetRow = ((u32 *)g_TkMenuLimitScrolls)[a];
    t->selection = ((u32 *)g_TkMenuLimitCursors)[a];
    TkMenuMainRegistWindow(t);
    g_TkMenuLimitModeWindow = t;
}

extern s32 g_TkMenuLimitListScrolls[16];
extern s32 g_TkMenuLimitListCursors[16];
extern char g_TkMenuLimitSndOverdriveMsg[];
extern char g_TkMenuLimitSrcDstFmt[];
int TkMn2GetOverDriveType(int);
void TkMn2SetOverDriveId(int, int);
int TkMenuGetPlayerListMax(void);
int TkMenuGetPlayerSwitchEnabled(void);
void TkMenuSetPrevPlayer(void);
void TkMenuSetNextPlayer(void);
void TkMenuMainSleepMenu(int);

void TkMenuCtrlLimit(s32 *a0)
{
    s32 *statep = &a0[7];
    u16 s6 = TOMenuGetControlPad();
    u16 s5 = TOMenuGetControlPadRep();
    int state;
    int p;

    TOMenuGetControlPadTrg();
    state = *statep;
loop:
    switch (state) {
    case 0:
        *statep = 7;
    case 1:
        *statep = 3;
        state = 3;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 2:
        EE_PROTO(int (*)(void), TkMenuRestartSubCmdWindow2)();
        *statep = 3;
        state = 3;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 3: {
        Task *m = g_TkMenuSubCmdWindow0;
        s16 s2 = m->selection;
        s8 s7 = m->selectionStep;

        switch (s2) {
        case 0: {
            int p = TkMenuGetCurrentPlayer();
            if (g_TkMenuLimitWindow == 0) {
                MenuLimit_OpenWindow(p);
                g_TkMenuLimitWindow->selectionStep = -1;
            } else {
                TkMn2RefreshList(0);
            }
            g_TkMenuLimitWindow->itemCount = TkMn2GetListMax();
            g_TkMenuLimitWindow->firstRow = g_TkMenuLimitListScrolls[p];
            g_TkMenuLimitWindow->targetRow = g_TkMenuLimitListScrolls[p];
            g_TkMenuLimitWindow->selection = g_TkMenuLimitListCursors[p];
            TkMenuLimitCloseWindow2();
            break;
        }
        case 1: {
            int p = TkMenuGetCurrentPlayer();
            if (g_TkMenuLimitModeWindow == 0) {
                MenuLimit_OpenModeWindow(p);
                g_TkMenuLimitModeWindow->selectionStep = -1;
            } else {
                TkMn2RefreshList(1);
            }
            g_TkMenuLimitModeWindow->itemCount = TkMn2GetListMax();
            g_TkMenuLimitModeWindow->firstRow = ((u32 *)g_TkMenuLimitScrolls)[p];
            g_TkMenuLimitModeWindow->targetRow = ((u32 *)g_TkMenuLimitScrolls)[p];
            g_TkMenuLimitModeWindow->selection = ((u32 *)g_TkMenuLimitCursors)[p];
            TkMenuLimitCloseWindow();
            break;
        }
        }
        if (s7 > 0) {
            switch (s2) {
            case 0:
                state = 8;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            case 1:
                state = 4;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        if (s7 < 0) {
            state = 10;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    }
    case 4:
        TkMenuLimitClearWindow2();
        *statep = 6;
    case 5:
        TkMenuLimitClearWindow2();
        *statep = 6;
    case 6:
        if (g_TkMenuLimitModeWindow != 0) {
            int p2 = TkMenuGetCurrentPlayer();
            if (g_TkMenuLimitModeWindow->selectionStep > 0) {
                LearnEntry *table = (LearnEntry *)0x1D57300;
                func_002EF240(g_TkMenuLimitSndOverdriveMsg);
                if (TkMn2GetOverDriveType(p2) != table[g_TkMenuLimitModeWindow->selection].id) {
                    func_002EF240(g_TkMenuLimitSrcDstFmt, TkMn2GetOverDriveType(p2), table[g_TkMenuLimitModeWindow->selection].id);
                    SndSepPlaySimple(0x80000064);
                } else {
                    SndSepPlaySimple(0x80000003);
                }
                TkMn2RefreshList(1);
                TkMn2SetOverDriveId(p2, table[g_TkMenuLimitModeWindow->selection].id);
                TkMenuLimitClearWindow2();
                break;
            }
            if (g_TkMenuLimitModeWindow->selectionStep < 0) {
                ((s32 *)g_TkMenuLimitScrolls)[p2] = g_TkMenuLimitModeWindow->firstRow;
                ((s32 *)g_TkMenuLimitCursors)[p2] = g_TkMenuLimitModeWindow->selection;
                *statep = 2;
                break;
            }
        }
        if (TkMenuGetPlayerListMax() < 2) {
            break;
        }
        if (TkMenuGetPlayerSwitchEnabled() == 0) {
            break;
        }
        if ((s5 & 4) && s6 == 4) {
            p = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(0x80000004);
            ((s32 *)g_TkMenuLimitScrolls)[p] = g_TkMenuLimitModeWindow->firstRow;
            ((s32 *)g_TkMenuLimitCursors)[p] = g_TkMenuLimitModeWindow->selection;
            TkMenuSetPrevPlayer();
            p = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(1);
            if (g_TkMenuLimitModeWindow != 0) {
                g_TkMenuLimitModeWindow->itemCount = TkMn2GetListMax();
                g_TkMenuLimitModeWindow->firstRow = ((u32 *)g_TkMenuLimitScrolls)[p];
                g_TkMenuLimitModeWindow->targetRow = ((u32 *)g_TkMenuLimitScrolls)[p];
                g_TkMenuLimitModeWindow->selection = ((u32 *)g_TkMenuLimitCursors)[p];
                TkMn2DrawSelItemsHelp(g_TkMenuLimitModeWindow);
            }
            break;
        }
        if ((s5 & 8) && s6 == 8) {
            p = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(0x80000004);
            ((s32 *)g_TkMenuLimitScrolls)[p] = g_TkMenuLimitModeWindow->firstRow;
            ((s32 *)g_TkMenuLimitCursors)[p] = g_TkMenuLimitModeWindow->selection;
            TkMenuSetNextPlayer();
            p = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(1);
            if (g_TkMenuLimitModeWindow != 0) {
                g_TkMenuLimitModeWindow->itemCount = TkMn2GetListMax();
                g_TkMenuLimitModeWindow->firstRow = ((u32 *)g_TkMenuLimitScrolls)[p];
                g_TkMenuLimitModeWindow->targetRow = ((u32 *)g_TkMenuLimitScrolls)[p];
                g_TkMenuLimitModeWindow->selection = ((u32 *)g_TkMenuLimitCursors)[p];
                TkMn2DrawSelItemsHelp(g_TkMenuLimitModeWindow);
            }
            break;
        }
        break;
    case 7:
        TkMenuLimitClearWindow();
        *statep = 9;
    case 8:
        TkMenuLimitClearWindow();
        *statep = 9;
    case 9:
        if (g_TkMenuLimitWindow != 0 && g_TkMenuLimitWindow->selectionStep != 0) {
            int p2 = TkMenuGetCurrentPlayer();
            g_TkMenuLimitListScrolls[p2] = g_TkMenuLimitWindow->firstRow;
            g_TkMenuLimitListCursors[p2] = g_TkMenuLimitWindow->selection;
            g_TkMenuLimitWindow->selectionStep = -1;
            *statep = 2;
            break;
        }
        if (TkMenuGetPlayerListMax() < 2) {
            break;
        }
        if (TkMenuGetPlayerSwitchEnabled() == 0) {
            break;
        }
        if ((s5 & 4) && s6 == 4) {
            p = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(0x80000004);
            g_TkMenuLimitListScrolls[p] = g_TkMenuLimitWindow->firstRow;
            g_TkMenuLimitListCursors[p] = g_TkMenuLimitWindow->selection;
            TkMenuSetPrevPlayer();
            p = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(0);
            if (g_TkMenuLimitWindow != 0) {
                g_TkMenuLimitWindow->itemCount = TkMn2GetListMax();
                g_TkMenuLimitWindow->firstRow = g_TkMenuLimitListScrolls[p];
                g_TkMenuLimitWindow->targetRow = g_TkMenuLimitListScrolls[p];
                g_TkMenuLimitWindow->selection = g_TkMenuLimitListCursors[p];
                TkMn2DrawSelItemsHelp(g_TkMenuLimitWindow);
            }
            break;
        }
        if ((s5 & 8) && s6 == 8) {
            p = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(0x80000004);
            g_TkMenuLimitListScrolls[p] = g_TkMenuLimitWindow->firstRow;
            g_TkMenuLimitListCursors[p] = g_TkMenuLimitWindow->selection;
            TkMenuSetNextPlayer();
            p = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(0);
            if (g_TkMenuLimitWindow != 0) {
                g_TkMenuLimitWindow->itemCount = TkMn2GetListMax();
                g_TkMenuLimitWindow->firstRow = g_TkMenuLimitListScrolls[p];
                g_TkMenuLimitWindow->targetRow = g_TkMenuLimitListScrolls[p];
                g_TkMenuLimitWindow->selection = g_TkMenuLimitListCursors[p];
                TkMn2DrawSelItemsHelp(g_TkMenuLimitWindow);
            }
            break;
        }
        break;
    case 10:
        *statep = 11;
    case 11:
        *statep = 12;
    case 12:
        TkMenuMainSleepMenu(0x15);
        TkMenuMainActiveMenu(1, 0);
        break;
    default:
        break;
    }
}

void MenuLimit_Draw(void)
{
    int k = TkMenuGetCurrentPlayer();

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    V5_TkMn2DrawInitPacket_void();
    TkMn2DrawChrStatusPlate(g_TkMenuLimitIconPos[0], g_TkMenuLimitIconPos[1], k);
    DrawLimitPageOverDrive(g_TkMenuLimitPageRect[0], g_TkMenuLimitPageRect[1], k);
    TkMn2DrawKickSyncPacket();
}

void MenuLimit_InitScene(void) { MenuLimit_LoadLayout(); }

int TkMenuGetCurrentPlayerPos(void);
void TkMenuSetCurrentPlayerPos(int);
int TkMenuGetPlayerFromIndex2(int);
u8 *TOMenuGetStatusMes(int);
u8 *TOMenuGetStatusHelp(int);

void MenuLimit_Open(s32 *a0, s32 a1)
{
    u8 *arr0[2];
    u8 *arr1[2];
    int i;
    int cur;
    int max;

    a0[8] = a1;
    a0[7] = 0;
    for (i = 0; i < 16; i++) {
        g_TkMenuLimitListScrolls[i] = 0;
        g_TkMenuLimitListCursors[i] = 0;
    }
    cur = TkMenuGetCurrentPlayerPos();
    max = TkMenuGetPlayerListMax2();
    for (i = 0; i < max; i++) {
        int p;
        int od;
        int cnt;
        int j;
        LearnEntry *table = (LearnEntry *)0x1D57300;

        TkMenuSetCurrentPlayerPos(i);
        p = TkMenuGetPlayerFromIndex2(i);
        od = TkMn2GetOverDriveId(p);
        TkMn2RefreshList(1);
        cnt = TkMn2GetListMax();
        ((s32 *)g_TkMenuLimitCursors)[p] = 0;
        for (j = 0; j < cnt; j++, table++) {
            if (od == table->id) {
                ((s32 *)g_TkMenuLimitCursors)[p] = j;
                break;
            }
        }
        ((s32 *)g_TkMenuLimitScrolls)[p] = 0;
        if (((s32 *)g_TkMenuLimitCursors)[p] >= 7) {
            int row = ((s32 *)g_TkMenuLimitCursors)[p] / 2;
            int maxrow = (cnt + 1) / 2;

            ((s32 *)g_TkMenuLimitScrolls)[p] = row - 3;
            if (row + 4 >= maxrow) {
                ((s32 *)g_TkMenuLimitScrolls)[p] = maxrow - 7;
                if (((s32 *)g_TkMenuLimitScrolls)[p] < 0) {
                    ((s32 *)g_TkMenuLimitScrolls)[p] = 0;
                }
            }
        } else {
            ((s32 *)g_TkMenuLimitScrolls)[p] = 0;
        }
    }
    TkMenuSetCurrentPlayerPos(cur);
    TkMn2RefreshList(0);
    arr0[0] = TOMenuGetStatusMes(2);
    arr0[1] = TOMenuGetStatusMes(3);
    arr1[0] = TOMenuGetStatusHelp(2);
    arr1[1] = TOMenuGetStatusHelp(3);
    TkMenuOpenSubCmdWindowStdWidth(0, arr0, arr1, 2, 0);
    MenuSubCmd_CenterOpen();
    MenuLimit_OpenWindow(TkMenuGetCurrentPlayer());
    TkMenuSetSubCmdWindowCursor(0);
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
