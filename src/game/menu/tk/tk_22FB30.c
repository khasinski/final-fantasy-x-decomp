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
#include "ffx/menu_popup.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/particle_entry.h"
#include "ffx/op_pad.h"

char *AtelGetSummonNameforFinalBattleSelector(int id);

void MenuLimit_WindowDraw(Task *t);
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

void TkMn2DrawSelItemsHelp(Task *t)
{
    MenuListRow *e;
    u8 *help = 0;

    if (t->selection < (u16)t->itemCount) {
        e = SYS_TBL;
        e += t->selection;
        switch (e->b2) {
        case 18:
            if (e->id != 0) {
                help = TkMn2GetItemHelp(e->id);
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            if (e->id != 0) {
                help = TkMn2GetAbilityHelp(e->id);
            }
            break;
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
            if (e->id != 0) {
                help = TkMn2GetCommandHelp(e->id);
            }
            break;
        case 2:
            if (e->id != 0xF) {
                help = MsGetMenuChrInfo(e->id, 0);
            } else {
                help = TkMn2GetCommandHelp(0x30FF);
            }
            break;
        case 3:
            help = TkMenuMenu1Help(e->id + 0x1033);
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
    case 0:
    case 1:
        TkMn2DrawSelItemsHelp(window);
        *statep = 2;
        break;
    case 2:
        TkMenuSetPlayerSwitchEnabled(1);
        if (((trg & rep) & 0xFFFF) == 0) {
            break;
        }
        *statep = 3;
    case 3: {
        int row = t->selection >> 1;
        int maxrow = ((u16)t->itemCount + 1) >> 1;

        if (trg & OP_PAD_CIRCLE) {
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
        if (trg & OP_PAD_CROSS) {
            /* EE_PROTO in this file: the original probably had no prototype here: the code keeps $v0 free for an int result. */
            EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000004);
            *statep = 14;
            break;
        }
        if (trg & OP_PAD_LEFT) {
            if (!(t->selection & 1)) {
                break;
            }
            EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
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
            SndSepPlaySimple(0x80000001);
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
            SndSepPlaySimple(0x80000001);
            TkMenuSetPlayerSwitchEnabled(0);
            state = 6;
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
            SndSepPlaySimple(0x80000001);
            TkMenuSetPlayerSwitchEnabled(0);
            state = 10;
        } else if ((rep & OP_PAD_UP) && row > 0) {
            row--;
            EE_PROTO(int (*)(int), SndSepPlaySimple)(0x80000001);
            t->selection -= 2;
            TkMn2DrawSelItemsHelp(window);
            if (row >= t->firstRow) {
                break;
            }
            TkMenuSetPlayerSwitchEnabled(0);
            state = 4;
        } else if ((rep & OP_PAD_DOWN) && row < maxrow - 1) {
            SndSepPlaySimple(0x80000001);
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
            state = 8;
        } else {
            break;
        }
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
    case 4:
        t->transition = 0x1000;
        *statep = 5;
        t->targetRow = t->firstRow = t->firstRow - 1;
        trg = 0;
    case 5:
        t->transition -= 0x333;
        if (t->transition <= 0 || (trg & OP_PAD_UP)) {
            trg = 0;
            t->transition = 0;
            t->selection -= (t->firstRow - t->targetRow) * 2;
            t->firstRow = t->targetRow;
            TkMn2DrawSelItemsHelp(window);
            TkMenuSetPlayerSwitchEnabled(1);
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
            trg = 0;
            t->transition = 0;
            t->selection -= (t->firstRow - t->targetRow) * 2;
            t->firstRow = t->targetRow;
            TkMn2DrawSelItemsHelp(window);
            TkMenuSetPlayerSwitchEnabled(1);
            *statep = 3;
            state = 3;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 8:
        t->transition = -0x1000;
        *statep = 9;
        t->targetRow = t->firstRow = t->firstRow + 1;
        trg = 0;
    case 9:
        t->transition += 0x333;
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
            trg = 0;
            TkMn2DrawSelItemsHelp(window);
            TkMenuSetPlayerSwitchEnabled(1);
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

void TkMenuRestartWindow(Task *window) {
    if (window != 0) {
        window->selectionStep = 0;
        window->state = 1;
    }
}

void MenuLimit_ModeWindowCtrl(Task *window) {
    if (window->selectionStep == 0) {
        TkMn2CtrlSelItemsWindow(window);
    }
}


void MenuSelList_DrawRow(Task *t, int x, int y, int idx, int mode)
{
    MenuListRow *table = SYS_TBL;
    MenuListRow *e;

    if (mode == 0) {
        y -= t->transition / 128;
    }
    if (idx < 0 || idx >= (u16)t->itemCount) {
        return;
    }
    TkMn2DrawShapeByKind(x, y, 0x10);
    TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
    e = &table[idx];
    if (e->b3 != 0) {
        u8 *mes;
        switch (e->b2) {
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

void MenuSelList_DrawRows(Task *list, int mode, int page, int x, int y)
{
    int i;
    int right = page * 2 - 1;
    int left = page * 2 - 2;

    y += g_TkMenuSelListRowPos[1];
    for (i = 0; i < 9; i++) {
        MenuSelList_DrawRow(list, x + g_TkMenuSelListRowPos[0], y, left, mode);
        left += 2;
        MenuSelList_DrawRow(list, x + g_TkMenuSelListRightColPos[0], y, right, mode);
        TkMn2DrawKickSyncPacket2();
        y += 0x20;
        right += 2;
    }
}

void MenuSelList_DrawCursor(Task *t, int dx, int dy)
{
    int x;
    int y = g_TkMenuSelListRightColPos[1] + dy + (((t->selection >> 1) - t->firstRow) << 5);

    if (t->selection & 1) {
        x = dx + g_TkMenuSelListRightColPos[0];
    } else {
        x = dx + g_TkMenuSelListRowPos[0];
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
    int width;
    int player = TkMenuGetCurrentPlayer();
    MenuCommandEntry *e = MsMenuStatusNum(0, &scratch.tableBase);

    e += TkMenuGetCommandOffset(e, 5, player, 0x48);
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    if (t->data.learn.active != 0) {
        TkMn2DrawRectPlate(&g_TkMenuLimitWindowPlate);
        scratch.text = TkMn2GetCommandName(e->id);
        width = TkMn2StringWidth(scratch.text);
        TkMn2DrawMesL(g_TkMenuLimitWindowPlate.rect[0] + (g_TkMenuLimitWindowPlate.rect[2] - width) / 2, g_TkMenuLimitWindowPlate.rect[1] + 4, scratch.text, 0);
    } else {
        TkMn2DrawSheetCellPlate(g_TkMenuLimitFrameRect[0], g_TkMenuLimitFrameRect[1], 0);
    }
    MenuSelList_DrawList(t, player);
    TkMn2DrawKickSyncPacket();
}

int MenuLimit_WindowCanClose(Task *window) { return 1; }

int func_00230828(void) { return -1; }

void MenuLimit_WindowInit(Task *window) { window->state = 0; }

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

void MenuLimit_OpenWindow(int player);
void MenuLimit_OpenModeWindow(int player);

static __inline__ void MenuLimit_InitWindow(Task *t, int player, int owner)
{
    t->data.learn.player = player;
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->update = MenuLimit_ModeWindowCtrl;
    t->draw = MenuLimit_WindowDraw;
    t->canClose = MenuLimit_WindowCanClose;
    t->layer = 1;
    t->owner = owner;
    t->requiredSelections = 1;
    t->selectionStep = -1;
    t->onRegister = MenuLimit_WindowInit;
}

void MenuLimit_OpenWindow(int player)
{
    Task *task = TkMenuMainAllocWindow();

    MenuLimit_InitWindow(task, player, 2);
    task->data.learn.active = 1;
    task->itemCount = TkMn2GetListMax();
    task->group = 3;
    task->extent = 7;
    task->playSound = 1;
    TkMenuMainRegistWindow(task);
    g_TkMenuLimitWindow = task;
    TkMn2SeqStartScene(g_TkMenuLimitSeqScene0);
    TkMn2SeqStartScene(g_TkMenuLimitSeqScene14);
}

void MenuLimit_OpenModeWindow(int player)
{
    Task *t = TkMenuMainAllocWindow();

    TkMn2RefreshList(1);
    t->control.step = 0;
    MenuLimit_InitWindow(t, player, 2);
    t->data.learn.active = 0;
    t->itemCount = TkMn2GetListMax();
    t->group = 3;
    t->extent = 7;
    t->playSound = 0;
    t->firstRow = g_TkMenuLimitScrolls[player];
    t->targetRow = g_TkMenuLimitScrolls[player];
    t->selection = g_TkMenuLimitCursors[player];
    TkMenuMainRegistWindow(t);
    g_TkMenuLimitModeWindow = t;
}

extern s32 g_TkMenuLimitListScrolls[16];
extern s32 g_TkMenuLimitListCursors[16];
extern char g_TkMenuLimitSndOverdriveMsg[];
extern char g_TkMenuLimitSrcDstFmt[];

void TkMenuCtrlLimit(Task *t)
{
    s32 *statep = &t->control.step;
    u16 pad = TOMenuGetControlPad();
    u16 rep = TOMenuGetControlPadRep();
    int state;
    int player;

    TOMenuGetControlPadTrg();
    state = *statep;
loop:
    switch (state) {
    case 0:
        *statep = 7;
    case 1:
        *statep = 3;
        state = 3;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 2:
        EE_PROTO(int (*)(void), TkMenuRestartSubCmdWindow2)();
        *statep = 3;
        state = 3;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 3: {
        Task *subWindow = g_TkMenuSubCmdWindow0;
        s16 selection = subWindow->selection;
        s8 step = subWindow->selectionStep;

        switch (selection) {
        case 0: {
            int player = TkMenuGetCurrentPlayer();
            if (g_TkMenuLimitWindow == 0) {
                MenuLimit_OpenWindow(player);
                g_TkMenuLimitWindow->selectionStep = -1;
            } else {
                TkMn2RefreshList(0);
            }
            g_TkMenuLimitWindow->itemCount = TkMn2GetListMax();
            g_TkMenuLimitWindow->firstRow = g_TkMenuLimitListScrolls[player];
            g_TkMenuLimitWindow->targetRow = g_TkMenuLimitListScrolls[player];
            g_TkMenuLimitWindow->selection = g_TkMenuLimitListCursors[player];
            TkMenuLimitCloseWindow2();
            break;
        }
        case 1: {
            int player = TkMenuGetCurrentPlayer();
            if (g_TkMenuLimitModeWindow == 0) {
                MenuLimit_OpenModeWindow(player);
                g_TkMenuLimitModeWindow->selectionStep = -1;
            } else {
                TkMn2RefreshList(1);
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
            case 0:
                state = 8;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            case 1:
                state = 4;
                goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        if (step < 0) {
            state = 10;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
            int player = TkMenuGetCurrentPlayer();
            if (g_TkMenuLimitModeWindow->selectionStep > 0) {
                MenuListRow *table = SYS_TBL;
                printf(g_TkMenuLimitSndOverdriveMsg);
                if (TkMn2GetOverDriveType(player) != table[g_TkMenuLimitModeWindow->selection].id) {
                    printf(g_TkMenuLimitSrcDstFmt, TkMn2GetOverDriveType(player), table[g_TkMenuLimitModeWindow->selection].id);
                    SndSepPlaySimple(0x80000064);
                } else {
                    SndSepPlaySimple(0x80000003);
                }
                TkMn2RefreshList(1);
                TkMn2SetOverDriveId(player, table[g_TkMenuLimitModeWindow->selection].id);
                TkMenuLimitClearWindow2();
                break;
            }
            if (g_TkMenuLimitModeWindow->selectionStep < 0) {
                g_TkMenuLimitScrolls[player] = g_TkMenuLimitModeWindow->firstRow;
                g_TkMenuLimitCursors[player] = g_TkMenuLimitModeWindow->selection;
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
        if ((rep & OP_PAD_L1) && pad == OP_PAD_L1) {
            player = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(0x80000004);
            g_TkMenuLimitScrolls[player] = g_TkMenuLimitModeWindow->firstRow;
            g_TkMenuLimitCursors[player] = g_TkMenuLimitModeWindow->selection;
            TkMenuSetPrevPlayer();
            player = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(1);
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
            SndSepPlaySimple(0x80000004);
            g_TkMenuLimitScrolls[player] = g_TkMenuLimitModeWindow->firstRow;
            g_TkMenuLimitCursors[player] = g_TkMenuLimitModeWindow->selection;
            TkMenuSetNextPlayer();
            player = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(1);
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
    case 7:
        TkMenuLimitClearWindow();
        *statep = 9;
    case 8:
        TkMenuLimitClearWindow();
        *statep = 9;
    case 9:
        if (g_TkMenuLimitWindow != 0 && g_TkMenuLimitWindow->selectionStep != 0) {
            int player = TkMenuGetCurrentPlayer();
            g_TkMenuLimitListScrolls[player] = g_TkMenuLimitWindow->firstRow;
            g_TkMenuLimitListCursors[player] = g_TkMenuLimitWindow->selection;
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
        if ((rep & OP_PAD_L1) && pad == OP_PAD_L1) {
            player = TkMenuGetCurrentPlayer();
            SndSepPlaySimple(0x80000004);
            g_TkMenuLimitListScrolls[player] = g_TkMenuLimitWindow->firstRow;
            g_TkMenuLimitListCursors[player] = g_TkMenuLimitWindow->selection;
            TkMenuSetPrevPlayer();
            player = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(0);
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
            SndSepPlaySimple(0x80000004);
            g_TkMenuLimitListScrolls[player] = g_TkMenuLimitWindow->firstRow;
            g_TkMenuLimitListCursors[player] = g_TkMenuLimitWindow->selection;
            TkMenuSetNextPlayer();
            player = TkMenuGetCurrentPlayer();
            TkMn2RefreshList(0);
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

void MenuLimit_Open(Task *t, int startArg)
{
    u8 *labels[2];
    u8 *help[2];
    int i;
    int cur;
    int max;

    t->startArg = startArg;
    t->control.step = 0;
    for (i = 0; i < 16; i++) {
        g_TkMenuLimitListScrolls[i] = 0;
        g_TkMenuLimitListCursors[i] = 0;
    }
    cur = TkMenuGetCurrentPlayerPos();
    max = TkMenuGetPlayerListMax2();
    for (i = 0; i < max; i++) {
        int player;
        int overdriveId;
        int count;
        int j;
        MenuListRow *table = SYS_TBL;

        TkMenuSetCurrentPlayerPos(i);
        player = TkMenuGetPlayerFromIndex2(i);
        overdriveId = TkMn2GetOverDriveId(player);
        TkMn2RefreshList(1);
        count = TkMn2GetListMax();
        g_TkMenuLimitCursors[player] = 0;
        for (j = 0; j < count; j++, table++) {
            if (overdriveId == table->id) {
                g_TkMenuLimitCursors[player] = j;
                break;
            }
        }
        g_TkMenuLimitScrolls[player] = 0;
        if (g_TkMenuLimitCursors[player] >= 7) {
            int row = g_TkMenuLimitCursors[player] / 2;
            int maxrow = (count + 1) / 2;

            g_TkMenuLimitScrolls[player] = row - 3;
            if (row + 4 >= maxrow) {
                g_TkMenuLimitScrolls[player] = maxrow - 7;
                if (g_TkMenuLimitScrolls[player] < 0) {
                    g_TkMenuLimitScrolls[player] = 0;
                }
            }
        } else {
            g_TkMenuLimitScrolls[player] = 0;
        }
    }
    TkMenuSetCurrentPlayerPos(cur);
    TkMn2RefreshList(0);
    labels[0] = TOMenuGetStatusMes(2);
    labels[1] = TOMenuGetStatusMes(3);
    help[0] = TOMenuGetStatusHelp(2);
    help[1] = TOMenuGetStatusHelp(3);
    TkMenuOpenSubCmdWindowStdWidth(0, labels, help, 2, 0);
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
