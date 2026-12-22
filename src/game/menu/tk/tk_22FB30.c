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

void TkMenuDrawMenuCommand(int id, int x, int y, int f);
u16 TkMn2StringWidth(u8 *text);
void MenuLimit_WindowDraw(Task *t);
int func_00230820(Task *window);
void MenuLimit_WindowIdle(Task *o);
extern u16 D_00693CD8[32];
extern u16 D_00693D18[32];

void MenuLimit_LoadLayout(void)
{
    TkMn2SeqGetPos(D_00571CE0, D_00693C08);
    TkMn2SeqGetRect(D_00571CF0, D_00693C10);
    TkMn2GetCommonPlate(&D_00693C18, D_00571D00, D_00571D10, D_00571D20, 0, 0);
    TkMn2SeqGetPos(D_00571D30, D_00693C30);
    TkMn2SeqGetPos(D_00571D40, D_00693C38);
    TkMn2SeqGetRect(D_00571D50, D_00693C40);
    TkMn2SeqGetRect(D_00571D60, D_00693C48);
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

int func_002429E0(int);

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
        func_002429E0(1);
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
                ((int (*)(int))SndSepPlaySimple)(0x80000001);
            }
            *statep = 12;
            break;
        }
        if (s2 & 0x40) {
            ((int (*)(int))SndSepPlaySimple)(0x80000004);
            *statep = 14;
            break;
        }
        if (s2 & 0x8000) {
            if (!(t->selection & 1)) {
                break;
            }
            ((int (*)(int))SndSepPlaySimple)(0x80000001);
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
            ((int (*)(int))SndSepPlaySimple)(0x80000001);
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
            ((int (*)(int))SndSepPlaySimple)(0x80000001);
            func_002429E0(0);
            state = 6;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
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
            ((int (*)(int))SndSepPlaySimple)(0x80000001);
            func_002429E0(0);
            state = 10;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if ((s4 & 0x1000) && row > 0) {
            row--;
            ((int (*)(int))SndSepPlaySimple)(0x80000001);
            t->selection -= 2;
            TkMn2DrawSelItemsHelp(o);
            if (row >= t->firstRow) {
                break;
            }
            func_002429E0(0);
            state = 4;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if ((s4 & 0x4000) && row < maxrow - 1) {
            ((int (*)(int))SndSepPlaySimple)(0x80000001);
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
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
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
            func_002429E0(1);
            *statep = 3;
            state = 3;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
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
            func_002429E0(1);
            *statep = 3;
            state = 3;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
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
            func_002429E0(1);
            *statep = 3;
            state = 3;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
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
            func_002429E0(1);
            *statep = 3;
            state = 3;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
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
    func_00226D88(x, y, 0x10);
    func_00226E10(x + D_00325878[0] + 0x58, y + D_00325878[1], 0xD7);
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

    y += D_00693C30[1];
    for (i = 0; i < 9; i++) {
        MenuSelList_DrawRow(a, x + D_00693C30[0], y, l, b);
        l += 2;
        MenuSelList_DrawRow(a, x + D_00693C38[0], y, r, b);
        TkMn2DrawKickSyncPacket2();
        y += 0x20;
        r += 2;
    }
}

void MenuSelList_DrawCursor(Task *t, int a1, int a2)
{
    int x;
    int y = D_00693C38[1] + a2 + (((t->selection >> 1) - t->firstRow) << 5);

    if (t->selection & 1) {
        x = a1 + D_00693C38[0];
    } else {
        x = a1 + D_00693C30[0];
    }
    func_002270F8(x, y, 0);
}

void MenuSelList_DrawList(Task *t, s32 unused)
{
    s16 y = D_00693C38[1];

    if (t->firstRow == t->targetRow) {
        func_002274A0(y, 0xE0, 0, t->transition);
        MenuSelList_DrawRows(t, 0, t->firstRow, 0, -0x20);
    } else {
        func_002274A0(y, 0xE0, 1, t->transition);
        MenuSelList_DrawRows(t, 1, t->firstRow, 0, -0x20);
        func_002274A0(y, 0xE0, 2, t->transition);
        MenuSelList_DrawRows(t, 2, t->targetRow, 0, -(t->transition * 0xE0) / 0x1000 - 0x20);
    }
    TkMn2DrawScissorClear();
    TkMn2DrawVertBar(D_00693C40[0], D_00693C40[1], D_00693C40[2], D_00693C40[3], t->firstRow, t->extent,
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
        func_00226FC0(&D_00693C18);
        scratch.text = TkMn2GetCommandName(e->id);
        w = TkMn2StringWidth(scratch.text);
        TkMn2DrawMesL(D_00693C18.rect[0] + (D_00693C18.rect[2] - w) / 2, D_00693C18.rect[1] + 4, scratch.text, 0);
    } else {
        func_00226210(D_00693C48[0], D_00693C48[1], 0);
    }
    MenuSelList_DrawList(t, k);
    func_00225B00();
}

int func_00230820(Task *window) { return 1; }

int func_00230828(void) { return -1; }

void MenuLimit_WindowIdle(Task *o) { o->state = 0; }

void TkMenuLimitClearWindow(void)
{
    Task *t = D_00693C50;

    if (t != 0) {
        t->state = 0;
        t->selectionStep = 0;
    }
}

void TkMenuLimitClearWindow2(void)
{
    Task *t = D_00693C54;

    if (t != 0) {
        t->state = 0;
        t->selectionStep = 0;
    }
}

void TkMenuLimitCloseWindow(void)
{
    if (D_00693C50 != 0) {
        D_00693C50->closeRequested = 1;
        D_00693C50 = 0;
    }
}

void TkMenuLimitCloseWindow2(void)
{
    if (D_00693C54 != 0) {
        D_00693C54->closeRequested = 1;
        D_00693C54 = 0;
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
        task->canClose = func_00230820;
        task->layer = 1;
        task->owner = kind;
        task->requiredSelections = 1;
        task->selectionStep = -1;
        task->onRegister = MenuLimit_WindowIdle;
    }
    windowId = TkMn2GetListMax();
    task->playSound = active;
    task->itemCount = (s16)windowId;
    task->group = 3;
    task->extent = 7;
    TkMenuMainRegistWindow(task);
    D_00693C50 = task;
    TkMn2SeqStartScene(D_00571E00);
    TkMn2SeqStartScene(D_00571E08);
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
    t->canClose = func_00230820;
    t->owner = two;
    t->requiredSelections = 1;
    t->selectionStep = -1;
    t->onRegister = MenuLimit_WindowIdle;
    t->itemCount = TkMn2GetListMax();
    t->group = 3;
    t->extent = 7;
    t->playSound = 0;
    t->firstRow = ((u32 *)D_00693CD8)[a];
    t->targetRow = ((u32 *)D_00693CD8)[a];
    t->selection = ((u32 *)D_00693D18)[a];
    TkMenuMainRegistWindow(t);
    D_00693C54 = t;
}

extern s32 D_00693C58[16];
extern s32 D_00693C98[16];
extern char D_00571E10[];
extern char D_00571E28[];
int TkMenuRestartSubCmdWindow2(void);
int func_002EF240(const char *, ...);
int TkMn2GetOverDriveType(int);
void TkMn2SetOverDriveId(int, int);
int TkMenuGetPlayerListMax(void);
int func_002429D0(void);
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
        TkMenuRestartSubCmdWindow2();
        *statep = 3;
        state = 3;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 3: {
        Task *m = D_00326030;
        s16 s2 = m->selection;
        s8 s7 = m->selectionStep;

        switch (s2) {
        case 0: {
            int p = TkMenuGetCurrentPlayer();
            if (D_00693C50 == 0) {
                MenuLimit_OpenWindow(p);
                D_00693C50->selectionStep = -1;
            } else {
                TkMn2RefreshList(0);
            }
            D_00693C50->itemCount = TkMn2GetListMax();
            D_00693C50->firstRow = D_00693C58[p];
            D_00693C50->targetRow = D_00693C58[p];
            D_00693C50->selection = D_00693C98[p];
            TkMenuLimitCloseWindow2();
            break;
        }
        case 1: {
            int p = TkMenuGetCurrentPlayer();
            if (D_00693C54 == 0) {
                MenuLimit_OpenModeWindow(p);
                D_00693C54->selectionStep = -1;
            } else {
                TkMn2RefreshList(1);
            }
            D_00693C54->itemCount = TkMn2GetListMax();
            D_00693C54->firstRow = ((u32 *)D_00693CD8)[p];
            D_00693C54->targetRow = ((u32 *)D_00693CD8)[p];
            D_00693C54->selection = ((u32 *)D_00693D18)[p];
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
        if (D_00693C54 != 0) {
            int p2 = TkMenuGetCurrentPlayer();
            if (D_00693C54->selectionStep > 0) {
                LearnEntry *table = (LearnEntry *)0x1D57300;
                func_002EF240(D_00571E10);
                if (TkMn2GetOverDriveType(p2) != table[D_00693C54->selection].id) {
                    func_002EF240(D_00571E28, TkMn2GetOverDriveType(p2), table[D_00693C54->selection].id);
                    SndSepPlaySimple(0x80000064);
                } else {
                    SndSepPlaySimple(0x80000003);
                }
                TkMn2RefreshList(1);
                TkMn2SetOverDriveId(p2, table[D_00693C54->selection].id);
                TkMenuLimitClearWindow2();
                break;
            }
            if (D_00693C54->selectionStep < 0) {
                ((s32 *)D_00693CD8)[p2] = D_00693C54->firstRow;
                ((s32 *)D_00693D18)[p2] = D_00693C54->selection;
                *statep = 2;
                break;
            }
        }
        if (TkMenuGetPlayerListMax() < 2) {
            break;
        }
        if (func_002429D0() == 0) {
            break;
        }
        if ((s5 & 4) && s6 == 4) {
            p = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(0x80000004);
            ((s32 *)D_00693CD8)[p] = D_00693C54->firstRow;
            ((s32 *)D_00693D18)[p] = D_00693C54->selection;
            TkMenuSetPrevPlayer();
            p = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(1);
            if (D_00693C54 != 0) {
                D_00693C54->itemCount = TkMn2GetListMax();
                D_00693C54->firstRow = ((u32 *)D_00693CD8)[p];
                D_00693C54->targetRow = ((u32 *)D_00693CD8)[p];
                D_00693C54->selection = ((u32 *)D_00693D18)[p];
                TkMn2DrawSelItemsHelp(D_00693C54);
            }
            break;
        }
        if ((s5 & 8) && s6 == 8) {
            p = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(0x80000004);
            ((s32 *)D_00693CD8)[p] = D_00693C54->firstRow;
            ((s32 *)D_00693D18)[p] = D_00693C54->selection;
            TkMenuSetNextPlayer();
            p = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(1);
            if (D_00693C54 != 0) {
                D_00693C54->itemCount = TkMn2GetListMax();
                D_00693C54->firstRow = ((u32 *)D_00693CD8)[p];
                D_00693C54->targetRow = ((u32 *)D_00693CD8)[p];
                D_00693C54->selection = ((u32 *)D_00693D18)[p];
                TkMn2DrawSelItemsHelp(D_00693C54);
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
        if (D_00693C50 != 0 && D_00693C50->selectionStep != 0) {
            int p2 = TkMenuGetCurrentPlayer();
            D_00693C58[p2] = D_00693C50->firstRow;
            D_00693C98[p2] = D_00693C50->selection;
            D_00693C50->selectionStep = -1;
            *statep = 2;
            break;
        }
        if (TkMenuGetPlayerListMax() < 2) {
            break;
        }
        if (func_002429D0() == 0) {
            break;
        }
        if ((s5 & 4) && s6 == 4) {
            p = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(0x80000004);
            D_00693C58[p] = D_00693C50->firstRow;
            D_00693C98[p] = D_00693C50->selection;
            TkMenuSetPrevPlayer();
            p = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(0);
            if (D_00693C50 != 0) {
                D_00693C50->itemCount = TkMn2GetListMax();
                D_00693C50->firstRow = D_00693C58[p];
                D_00693C50->targetRow = D_00693C58[p];
                D_00693C50->selection = D_00693C98[p];
                TkMn2DrawSelItemsHelp(D_00693C50);
            }
            break;
        }
        if ((s5 & 8) && s6 == 8) {
            p = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(0x80000004);
            D_00693C58[p] = D_00693C50->firstRow;
            D_00693C98[p] = D_00693C50->selection;
            TkMenuSetNextPlayer();
            p = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(0);
            if (D_00693C50 != 0) {
                D_00693C50->itemCount = TkMn2GetListMax();
                D_00693C50->firstRow = D_00693C58[p];
                D_00693C50->targetRow = D_00693C58[p];
                D_00693C50->selection = D_00693C98[p];
                TkMn2DrawSelItemsHelp(D_00693C50);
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
    func_00225F30(D_00693C08[0], D_00693C08[1], k);
    DrawLimitPageOverDrive(D_00693C10[0], D_00693C10[1], k);
    func_00225B00();
}

void MenuLimit_InitScene(void) { MenuLimit_LoadLayout(); }

int TkMenuGetCurrentPlayerPos(void);
int TkMenuGetPlayerListMax2(void);
void TkMenuSetCurrentPlayerPos(int);
int TkMenuGetPlayerFromIndex2(int);
u8 *TOMenuGetStatusMes(int);
u8 *TOMenuGetStatusHelp(int);
void MenuSubCmd_CenterOpen(void);
void TkMenuSetSubCmdWindowCursor(int);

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
        D_00693C58[i] = 0;
        D_00693C98[i] = 0;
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
        ((s32 *)D_00693D18)[p] = 0;
        for (j = 0; j < cnt; j++, table++) {
            if (od == table->id) {
                ((s32 *)D_00693D18)[p] = j;
                break;
            }
        }
        ((s32 *)D_00693CD8)[p] = 0;
        if (((s32 *)D_00693D18)[p] >= 7) {
            int row = ((s32 *)D_00693D18)[p] / 2;
            int maxrow = (cnt + 1) / 2;

            ((s32 *)D_00693CD8)[p] = row - 3;
            if (row + 4 >= maxrow) {
                ((s32 *)D_00693CD8)[p] = maxrow - 7;
                if (((s32 *)D_00693CD8)[p] < 0) {
                    ((s32 *)D_00693CD8)[p] = 0;
                }
            }
        } else {
            ((s32 *)D_00693CD8)[p] = 0;
        }
    }
    TkMenuSetCurrentPlayerPos(cur);
    TkMn2RefreshList(0);
    arr0[0] = TOMenuGetStatusMes(2);
    arr0[1] = TOMenuGetStatusMes(3);
    arr1[0] = TOMenuGetStatusHelp(2);
    arr1[1] = TOMenuGetStatusHelp(3);
    func_002375F8(0, arr0, arr1, 2, 0);
    MenuSubCmd_CenterOpen();
    MenuLimit_OpenWindow(TkMenuGetCurrentPlayer());
    TkMenuSetSubCmdWindowCursor(0);
    TkMn2SeqStartScene(D_00571E00);
    TkMn2SeqStartScene(D_00571E08);
}

void MenuLimit_CloseAll(void)
{
    TkMenuCloseSubCmdWindow();
    TkMenuLimitCloseWindow();
    TkMenuLimitCloseWindow2();
    TkMn2SeqStartScene(D_00571E00);
    TkMn2SeqStartScene(D_00571E08);
}

void func_002315E0(void) {
}
