/* tu_255 0x22ce70-0x22fb30: high; ~Tk (config/tu_map.tsv) */
/* Aeon screen of the main menu. The player picks an aeon and then opens its status pages, teaches it an ability, or
 * raises one of ten stats. The last two are paid with items and appear only when certain key items are owned. The
 * aeon growth table gives the item and amount for each ability, and the item and size of the increase for each stat;
 * the number of items for a stat is computed from its present value. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_transition.h"
#include "ffx/menu_popup.h"
#include "ffx/tk_sprite.h"
#include "ffx/op_pad.h"
#include "ffx/menu_screens.h"
#include "ffx/battle_ids.h"

/* These selectors also index the label and help tables. */
enum { AEON_STATUS, AEON_LEARN, AEON_RAISE_STAT };
enum { AEON_LEARN_KEY = 0xA01E, AEON_STAT_KEY = 0xA01F, AEON_LEARN_ANY_KEY = 0xA022 };
enum { AEON_ROWS = 9, AEON_LIST_HEIGHT = AEON_ROWS * TK_ROW_HEIGHT, AEON_STAT_COUNT = 10 };
enum { AEON_BASE, AEON_CURRENT };
enum {
    AEON_TEXT_LEARN_TITLE = 5, AEON_TEXT_NEED_ITEMS, AEON_TEXT_LOCKED, AEON_TEXT_ALREADY_LEARNED,
    AEON_TEXT_STAT_MAX, AEON_TEXT_CONFIRM_LEARN, AEON_TEXT_YES, AEON_TEXT_NO,
    AEON_TEXT_LEARNED, AEON_TEXT_CONFIRM_STAT, AEON_TEXT_STAT_RAISED
};

/* Command groups from MsMenuStatusNum, in the order the aeon's status pages cycle. */
enum { AEON_GROUP_FIRST = 0x42, AEON_GROUP_SECOND = 0x43, AEON_GROUP_THIRD = 0x47, AEON_GROUP_LAST = 0x46 };
enum {
    STATUS_START, STATUS_PREPARE, STATUS_ENABLE, STATUS_RESTORE, STATUS_BROWSE,
    STATUS_STOP, STATUS_IDLE,
    STATUS_OPEN_FIRST, STATUS_FIRST, STATUS_OPEN_SECOND, STATUS_SECOND,
    STATUS_OPEN_THIRD, STATUS_THIRD, STATUS_OPEN_LAST, STATUS_LAST, STATUS_CLOSE, STATUS_CLOSED
};

void TkMenuSummonLoadLayout(void)
{
    TkMn2GetCommonPlate(&g_TkMn2SummonBattleCountPlate, g_TkMenuSummonSeqRectSnoplt, g_TkMenuSummonSeqColSnoplt0, g_TkMenuSummonSeqColSnoplt1, 0, 0);
    TkMn2GetCommonPlate(&g_TkMn2SummonItemPlate, g_TkMenuSummonSeqRectShohiplt, g_TkMenuSummonSeqColShohiplt0, g_TkMenuSummonSeqColShohiplt1, 0, 0);
    TkMn2SeqGetPos(g_TkMenuSummonSeqPosShiplt, g_TkMn2SummonReqCellOfs);
    TkMn2SeqGetPos(g_TkMenuSummonSeqPosShshape, g_TkMn2SummonReqIconOfs);
    TkMn2SeqGetPos(g_TkMenuSummonSeqPosLshohi, g_TkMn2SummonReqValueOfs);
    TkMn2SeqGetPos(g_TkMenuSummonSeqPosRshohi, g_TkMn2SummonReqRemainValueOfs);
    TkMn2SeqGetRect(g_TkMenuSummonSeqRectShabscroll, g_TkMenuSummonScrollBarRect);
    TkMn2SeqGetRect(g_TkMenuSummonSeqRectShmojiplt1, g_TkMenuSummonWindowFrameRectA);
    TkMn2SeqGetRect(g_TkMenuSummonSeqRectShmojiplt2, g_TkMenuSummonWindowFrameRectB);
    TkMn2SeqGetPos(g_TkMenuSummonSeqPosShs, g_TkMenuSummonGrowValuePos);
    TkMn2SeqGetPos(g_TkMenuSummonSeqPosSnoplt, g_TkMn2SummonCountPlatePos);
    TkMn2SeqGetPos(g_TkMenuSummonSeqPosSnomoji, g_TkMn2SummonCountPosA);
    TkMn2SeqGetPos(g_TkMenuSummonSeqPosSno2moji, g_TkMn2SummonCountPosB);
    TkMn2SeqGetPos(g_TkMenuSummonSeqPos5nameplt, g_TkMenuSummonListPos);
    TkMn2SeqGetPos(g_TkMenuSummonSeqPosNamestr, g_TkMenuSummonListCursorPos);
    TkMn2SeqGetPos(g_TkMenuSummonSeqPosShabplt, g_TkMenuSummonGrowRowsPos);
    g_TkMenuSummonListRowOffsetY = TkMn2SeqGetNum(g_TkMenuSummonSeqNum5nameplt);
}

void MenuSummon_StatusWindowCtrl(Task *window)
{
    s32 *state = &window->state;
    u16 pad;
    u16 rep;
    u16 trg;
    int summon;
    int se;

    pad = TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    Menu_CursorEase(TK_SWITCH_SUMMON, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    TkMn2CalcStatusBGRatio();
    summon = TkMenuGetCurrentSummon();
    switch (window->state) {
    case STATUS_START:
        *state = STATUS_PREPARE;
        /* fallthrough */
    case STATUS_PREPARE:
        *state = STATUS_ENABLE;
        /* fallthrough */
    case STATUS_ENABLE:
        *state = STATUS_BROWSE;
        break;
    case STATUS_RESTORE:
        TMn2SetStatusBGDiff(-TK_STATUS_BG_STEP);
        TkMn2SeqStopScene(g_TkMenuSummonSeqScene24);
        *state = STATUS_BROWSE;
        break;
    case STATUS_BROWSE:
        switch (summon) {
        case BTL_YOJIMBO:
        case BTL_CINDY:
        case BTL_SANDY:
        case BTL_MINDY:
            break;
        default:
            if (trg & OP_PAD_CIRCLE) {
                PLAY_SE(MENU_SE_CURSOR);
                *state = STATUS_OPEN_FIRST;
                return;
            }
        }
        if (trg & OP_PAD_CROSS) {
            PLAY_SE(MENU_SE_CANCEL);
            *state = STATUS_CLOSE;
        }
        if (TkMenuGetSummonListMax() >= 2) {
            if (TkMenuGetPlayerSwitchEnabled() != 0) {
                if ((rep & OP_PAD_L1) && pad == OP_PAD_L1) {
                    PLAY_SE(MENU_SE_CANCEL);
                    TkMenuSetPrevSummon();
                    TkMenuFlushSummonCommand(TkMenuGetCurrentSummon());
                    return;
                } else if ((rep & OP_PAD_R1) && pad == OP_PAD_R1) {
                    PLAY_SE(MENU_SE_CANCEL);
                    TkMenuSetNextSummon();
                    TkMenuFlushSummonCommand(TkMenuGetCurrentSummon());
                    return;
                }
            }
        }
        break;
    case STATUS_STOP:
        *state = STATUS_IDLE;
        break;
    case STATUS_OPEN_FIRST:
        TMn2SetStatusBGDiff(TK_STATUS_BG_STEP);
        TkMn2SeqStartScene(g_TkMenuSummonSeqScene24);
        TkMenuOpenStatusPageWindow(1, 1, AEON_GROUP_FIRST, 0);
        *state = STATUS_FIRST;
        break;
    case STATUS_FIRST:
        if (trg & OP_PAD_CIRCLE) {
            PLAY_SE(MENU_SE_CURSOR);
            TkMenuCloseStatusPageWindow(1);
            *state = STATUS_OPEN_SECOND;
        } else if (trg & OP_PAD_CROSS) {
            PLAY_SE(MENU_SE_CANCEL);
            TkMenuCloseStatusPageWindow(1);
            *state = STATUS_RESTORE;
        }
        break;
    case STATUS_OPEN_SECOND:
        TkMenuOpenStatusPageWindow(1, 2, AEON_GROUP_SECOND, 0);
        *state = STATUS_SECOND;
        break;
    case STATUS_SECOND:
        if (trg & OP_PAD_CIRCLE) {
            PLAY_SE(MENU_SE_CURSOR);
            TkMenuCloseStatusPageWindow(2);
            *state = STATUS_OPEN_THIRD;
        } else if (trg & OP_PAD_CROSS) {
            PLAY_SE(MENU_SE_CANCEL);
            TkMenuCloseStatusPageWindow(2);
            *state = STATUS_RESTORE;
        }
        break;
    case STATUS_OPEN_THIRD:
        TkMenuOpenStatusPageWindow(1, 3, AEON_GROUP_THIRD, 0);
        *state = STATUS_THIRD;
        break;
    case STATUS_THIRD:
        if (trg & OP_PAD_CIRCLE) {
            PLAY_SE(MENU_SE_CURSOR);
            TkMenuCloseStatusPageWindow(3);
            *state = STATUS_OPEN_LAST;
        } else if (trg & OP_PAD_CROSS) {
            PLAY_SE(MENU_SE_CANCEL);
            TkMenuCloseStatusPageWindow(3);
            *state = STATUS_RESTORE;
        }
        break;
    case STATUS_OPEN_LAST:
        TkMenuOpenStatusPageWindow(1, 4, AEON_GROUP_LAST, 0);
        *state = STATUS_LAST;
        break;
    case STATUS_LAST:
        if (trg & OP_PAD_CIRCLE) {
            se = MENU_SE_CURSOR;
        } else if (trg & OP_PAD_CROSS) {
            se = MENU_SE_CANCEL;
        } else {
            break;
        }
        PLAY_SE(se);
        TkMenuCloseStatusPageWindow(4);
        *state = STATUS_RESTORE;
        break;
    case STATUS_CLOSE:
        window->selectionStep = -1;
        *state = STATUS_CLOSED;
        break;
    case STATUS_IDLE:
    case STATUS_CLOSED:
        break;
    }
}

void MenuSummon_StatusWindowDraw(Task *unused)
{
    int summon = TkMenuGetCurrentSummon();

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkMn2DrawInitPacket();
    MenuStatus_DrawPage(0, 0, summon, 1, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos, TK_FADE_FULL);
    TkMn2MainStatusPlayerStatus(0, 0, summon, TK_FADE_FULL);
    MenuStatus_DrawSummonPlate(0, 0, summon, 1, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    TkMn2DrawStatusBG(TkMn2GetStatusBG(), 1);
    TkMn2DrawKickSyncPacket();
}

int MenuSummon_StatusWindowCanClose(Task *unused) { return 1; }


void MenuSummon_OpenStatusWindow(void)
{
    Task *window = TkMenuMainAllocWindow();

    g_TkMenuSummonStatusWindow = window;
    window->update = MenuSummon_StatusWindowCtrl;
    window->draw = MenuSummon_StatusWindowDraw;
    window->canClose = MenuSummon_StatusWindowCanClose;
    window->group = TK_GROUP_SUBMENU;
    window->selectionStep = 0;
    g_TkMenuFaceSlideRatio = 0;
    g_TkMenuFaceSlideFromPos = TkMenuGetCurrentSummonPos();
    g_TkMenuFaceSlideToPos = TkMenuGetCurrentSummonPos();
    g_TkMenuFacePlayerPos = TkMenuGetCurrentSummonPos();
    TkMenuMainRegistWindow(window);
    TkMenuFlushSummonCommand(TkMenuGetCurrentSummon());
    TkMn2InitStatusBG();
    TkMn2SeqStopScene(g_TkMenuSummonSeqScene15);
    TkMn2SeqStartScene(g_TkMenuSummonSeqScene11);
}

void MenuSummon_CloseStatusWindow(void)
{
    if (g_TkMenuSummonStatusWindow) {
        TkMn2InitStatusBG();
        g_TkMenuSummonStatusWindow->closeRequested = 1;
        g_TkMenuSummonStatusWindow = 0;
        TkMn2SeqStopScene(g_TkMenuSummonSeqScene11);
    }
}

extern s16 g_TkMenuWeaponAbilityIconOfs[2];
void TkMn2DrawShapeByKind(int x, int y, int kind);

void MenuSummon_DrawGrowItemRow(Task *window, int x, int y, int index, int mode)
{
    if (mode == TK_WIPE_STATIC) {
        y -= window->transition / (TK_WIPE_FULL / TK_ROW_HEIGHT);
    }
    if (index >= 0 && index < (u16)window->itemCount) {
        MenuListRow *row;

        TkMn2DrawShapeByKind(x, y, TK_PLATE_ABILITY);
        TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], TK_SHAPE_ROW_ICON);
        row = SYS_TBL;
        row += index;
        if (row->b2 != TK_ROW_EMPTY) {
            TkMenuDrawMenuCommand(row->id, x, y, row->b2 != TK_ROW_GROW);
        }
    }
}

void MenuSummon_DrawGrowItemRows(Task *window, int mode, int firstRow, int x, int y)
{
    int i;

    x += g_TkMenuSummonGrowRowsPos[0];
    y += g_TkMenuSummonGrowRowsPos[1];
    for (i = -1; i <= AEON_ROWS; i++) {
        MenuSummon_DrawGrowItemRow(window, x, y, i + firstRow, mode);
        TkMn2DrawKickSyncPacket2();
        y += TK_ROW_HEIGHT;
    }
}

void MenuSummon_DrawGrowCursor(Task *window, int x, int y)
{
    TkMn2DrawHandCursor(x, y + (window->selection - window->firstRow) * TK_ROW_HEIGHT, 0);
}

void TkMn2DrawCommonWindow(FlagRec *plate);

void MenuSummon_GrowWindowDraw(Task *window)
{
    FlagRec box;
    s32 chr;
    MenuListRow *row;
    s32 item;
    u8 amount;
    int x;
    s16 y;

    TkVU1SyncPath_thunk();
    chr = TkMenuGetCurrentSummon();
    row = SYS_TBL;
    row += window->selection;
    if (row->b2 != TK_ROW_EMPTY) {
        BattleUpgrade *upgrade = &TkMn2GetSummonGrow()[row->b3];
        item = upgrade->materialId;
        amount = upgrade->amount;
    } else {
        item = -1;
        amount = 0;
    }
    if (item >= 0) {
        TkMn2ItemRequireWindow(g_TkMn2SummonItemPlate.rect[0], g_TkMn2SummonItemPlate.rect[1], item, amount, 0);
    }
    MenuStatus_DrawPage(0, 0, chr, 3, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos, TK_FADE_FULL);
    /* DEBT(TYPE): this call was compiled with an int prototype */
    EE_PROTO(int (*)(int, int, int, int, s32 *, s32 *, s32 *, s32 *), MenuStatus_DrawSummonPlate)(0, 0, chr, 3, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    TkMn2DrawSheetCellPlate(g_TkMenuSummonWindowFrameRectA[0], g_TkMenuSummonWindowFrameRectA[1], 0xF);
    if (item >= 0) {
        TkMn2DrawSheetCellPlate(g_TkMenuSummonWindowFrameRectB[0], g_TkMenuSummonWindowFrameRectB[1], 0x10);
    }
    y = g_TkMenuSummonGrowRowsPos[1];
    if (window->firstRow == window->targetRow) {
        TkMn2DrawScissorWipeY(y, AEON_LIST_HEIGHT, TK_WIPE_STATIC, window->transition);
        MenuSummon_DrawGrowItemRows(window, TK_WIPE_STATIC, window->firstRow, 0, -TK_ROW_HEIGHT);
    } else {
        TkMn2DrawScissorWipeY(y, AEON_LIST_HEIGHT, TK_WIPE_OUT, window->transition);
        MenuSummon_DrawGrowItemRows(window, TK_WIPE_OUT, window->firstRow, 0, -TK_ROW_HEIGHT);
        TkMn2DrawScissorWipeY(y, AEON_LIST_HEIGHT, TK_WIPE_IN, window->transition);
        MenuSummon_DrawGrowItemRows(window, TK_WIPE_IN, window->targetRow, 0, -(window->transition * AEON_LIST_HEIGHT) / TK_WIPE_FULL - TK_ROW_HEIGHT);
    }
    TkMn2DrawScissorClear();
    MenuSummon_DrawGrowCursor(window, g_TkMenuSummonGrowRowsPos[0] + 0xC, g_TkMenuSummonGrowRowsPos[1] + 1);
    TkMn2DrawVertBar(g_TkMenuSummonScrollBarRect[0], g_TkMenuSummonScrollBarRect[1], g_TkMenuSummonScrollBarRect[2], g_TkMenuSummonScrollBarRect[3], window->firstRow, window->extent, (u16)window->itemCount);
    x = MENU_SCREEN_W - 32 - TkMn2StringWidth(TOMenuGetSummonMes(AEON_TEXT_LEARN_TITLE));
    x -= g_TkMn2StatusLabelOfs[0];
    box.rect[1] = g_TkMn2StatusCommonPlate.rect[1];
    box.rect[3] = g_TkMn2StatusCommonPlate.rect[3];
    box.rect[2] = MENU_SCREEN_W - x;
    box.color0 = g_TkMn2StatusCommonPlate.color0;
    box.color1 = g_TkMn2StatusCommonPlate.color1;
    box.rect[0] = x;
    TkMn2DrawCommonWindow(&box);
    TkMn2DrawShapeXY(box.rect[0] + g_TkMn2StatusIconOfs[0], box.rect[1] + g_TkMn2StatusIconOfs[1], 0xF3);
    TkMn2DrawMesL(box.rect[0] + g_TkMn2StatusLabelOfs[0], box.rect[1] + g_TkMn2StatusLabelOfs[1], TOMenuGetSummonMes(AEON_TEXT_LEARN_TITLE), 0);
    TkMn2DrawStatusBG(TkMn2GetStatusBG(), 1);
    TkMn2DrawKickSyncPacket();
}

int MenuSummon_GrowSelectionFilled(Task *window)
{
    MenuListRow *row = SYS_TBL;

    row += window->selection;
    return row->b2 != TK_ROW_EMPTY;
}
int MenuSummon_GrowWindowCanClose(Task *window) { return 1; }

/* Triangle cycles through the same command pages as the aeon's status screen. */
enum {
    LEARN_START, LEARN_RESTORE, LEARN_CHOOSE,
    LEARN_OPEN_FIRST, LEARN_FIRST, LEARN_OPEN_SECOND, LEARN_SECOND,
    LEARN_OPEN_THIRD, LEARN_THIRD, LEARN_OPEN_LAST, LEARN_LAST
};

void MenuSummon_GrowWindowCtrl(Task *window)
{
    int pad = TOMenuGetControlPad();
    int trg;
    s32 *state;
    s32 st;

    TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    TkMn2CalcStatusBGRatio();
    state = &g_TkMenuSummonGrowState;
    st = g_TkMenuSummonGrowState;
again:
    switch (st) {
    case LEARN_START:
        *state = LEARN_CHOOSE;
        st = LEARN_CHOOSE;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case LEARN_RESTORE:
        TMn2SetStatusBGDiff(-TK_STATUS_BG_STEP);
        *state = LEARN_CHOOSE;
        /* fallthrough */
    case LEARN_CHOOSE:
        TkMenuCtrlSelFileWindow(window);
        if (window->selectionStep == 0 && (trg & OP_PAD_TRIANGLE) && pad == OP_PAD_TRIANGLE) {
            SndSepPlaySimple(MENU_SE_CURSOR);
            TkMenuSetHelpMessage(0);
            *state = LEARN_OPEN_FIRST;
            return;
        }
        if (window->selection < (u16)window->itemCount && window->selectionStep == 0) {
            TkMn2DrawSelItemsHelp(window);
            return;
        }
        break;
    case LEARN_OPEN_FIRST:
        TMn2SetStatusBGDiff(TK_STATUS_BG_STEP);
        TkMenuOpenStatusPageWindow(1, 1, AEON_GROUP_FIRST, 0);
        *state = LEARN_FIRST;
        break;
    case LEARN_FIRST:
        if (trg & OP_PAD_TRIANGLE) {
            SndSepPlaySimple(MENU_SE_CURSOR);
            TkMenuCloseStatusPageWindow(1);
            *state = LEARN_OPEN_SECOND;
        } else if (trg & OP_PAD_CROSS) {
            SndSepPlaySimple(MENU_SE_CANCEL);
            TkMenuCloseStatusPageWindow(1);
            *state = LEARN_RESTORE;
        }
        break;
    case LEARN_OPEN_SECOND:
        TkMenuOpenStatusPageWindow(1, 2, AEON_GROUP_SECOND, 0);
        *state = LEARN_SECOND;
        break;
    case LEARN_SECOND:
        if (trg & OP_PAD_TRIANGLE) {
            SndSepPlaySimple(MENU_SE_CURSOR);
            TkMenuCloseStatusPageWindow(2);
            *state = LEARN_OPEN_THIRD;
        } else if (trg & OP_PAD_CROSS) {
            SndSepPlaySimple(MENU_SE_CANCEL);
            TkMenuCloseStatusPageWindow(2);
            *state = LEARN_RESTORE;
        }
        break;
    case LEARN_OPEN_THIRD:
        TkMenuOpenStatusPageWindow(1, 3, AEON_GROUP_THIRD, 0);
        *state = LEARN_THIRD;
        break;
    case LEARN_THIRD:
        if (trg & OP_PAD_TRIANGLE) {
            SndSepPlaySimple(MENU_SE_CURSOR);
            TkMenuCloseStatusPageWindow(3);
            *state = LEARN_OPEN_LAST;
        } else if (trg & OP_PAD_CROSS) {
            SndSepPlaySimple(MENU_SE_CANCEL);
            TkMenuCloseStatusPageWindow(3);
            *state = LEARN_RESTORE;
        }
        break;
    case LEARN_OPEN_LAST:
        TkMenuOpenStatusPageWindow(1, 4, AEON_GROUP_LAST, 0);
        *state = LEARN_LAST;
        break;
    case LEARN_LAST:
        if (trg & OP_PAD_TRIANGLE) {
            SndSepPlaySimple(MENU_SE_CURSOR);
            TkMenuCloseStatusPageWindow(4);
            *state = LEARN_RESTORE;
        } else if (trg & OP_PAD_CROSS) {
            SndSepPlaySimple(MENU_SE_CANCEL);
            TkMenuCloseStatusPageWindow(4);
            *state = LEARN_RESTORE;
        }
        break;
    }
}

void MenuSummon_GrowWindowInit(Task *window)
{
    TkMn2RefreshList(TK_LIST_SUMMON_GROW);
    g_TkMenuSummonGrowState = LEARN_START;
    window->itemCount = TkMn2GetListCount();
}

static __inline__ void TkMenuSetWindowGroup(Task *window, int group, int extent)
{
    window->playSound = 0;
    window->group = group;
    window->extent = extent;
}

Task *TkMn2OpenSummonGrowWindow(void)
{
    Task *window = TkMenuMainAllocWindow();

    window->onRegister = MenuSummon_GrowWindowInit;
    TkMenuInitWindow(window, MenuSummon_GrowWindowCtrl, MenuSummon_GrowWindowDraw, MenuSummon_GrowWindowCanClose, 2);
    window->requiredSelections = 1;
    window->itemCount = TkMn2GetSummonGrowMax();
    TkMenuSetWindowGroup(window, TK_GROUP_SUBMENU, AEON_ROWS);
    window->openStep = TK_FADE_FULL / 24;
    TkMenuMainRegistWindow(window);
    g_TkMenuSummonGrowWindow = window;
    TkMn2InitStatusBG();
    TkMn2SeqStopScene(g_TkMenuSummonSeqScene15);
    TkMn2SeqStartScene(g_TkMenuSummonSeqScene16);
    return window;
}

void TkMn2RestartSummonGrowWindow(void)
{
    if (g_TkMenuSummonGrowWindow != 0) {
        TkMenuRestartSelFileWindow(g_TkMenuSummonGrowWindow);
    }
}

void TkMn2CloseSummonGrowWindow(void)
{
    Task *window = g_TkMenuSummonGrowWindow;

    if (window != 0) {
        window->closeRequested = 1;
        TkMn2SeqStopScene(g_TkMenuSummonSeqScene16);
    }
}

void MenuSummon_StatWindowCtrl(Task *window)
{
    TkMn2CalcStatusBGRatio();
    TkMenuCtrlSelFileWindow(window);
    if (window->selection < (u16)window->itemCount) {
        if (window->selectionStep == 0) {
            TkMenuSetHelpMessage(TOMenuGetSummonHelp(g_TkMenuSummonGrowStats[window->selection].helpId));
        }
    }
}

/* The offsets in g_TkMenuSummonGrowStats point to s32 fields for HP and MP and bytes for other stats. */
int MenuSummon_GetStat(PartySlot *player, AeonStat *stat, int current)
{
    u8 *base = (u8 *)player;
    switch (stat->width) {
    case 4:
        return *(s32 *)(base + (current ? stat->currentOffset : stat->baseOffset));
    case 1:
    default:
        return base[current ? stat->currentOffset : stat->baseOffset];
    }
}

extern s32 g_TkMenuSummonGrowUsableMask;

void MenuSummon_DrawGrowRow(Task *window, int x, int y, int index, int mode)
{
    int dim;
    int value;

    if (mode == TK_WIPE_STATIC) {
        y -= window->transition / (TK_WIPE_FULL / TK_ROW_HEIGHT);
    }
    if (index < 0 || index >= (u16)window->itemCount) {
        return;
    }
    TkMn2DrawShapeByKind(x, y, TK_PLATE_ABILITY);
    TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], TK_SHAPE_ROW_ICON);
    dim = ((g_TkMenuSummonGrowUsableMask >> index) & 1) ^ 1;
    TkMn2DrawMesL(x + 0x1D, y + 1, TOMenuGetSummonMes(g_TkMenuSummonGrowStats[index].helpId), dim);
    value = MenuSummon_GetStat(MsGetSavePlayerPtr(TkMenuGetCurrentSummon()), &g_TkMenuSummonGrowStats[index], AEON_CURRENT);
    TkMn2DrawValueMR(x + g_TkMenuSummonGrowValuePos[0], y + g_TkMenuSummonGrowValuePos[1], value, dim);
}

void MenuSummon_DrawGrowRows(Task *window, int mode, int firstRow, int x, int y)
{
    int i;

    x += g_TkMenuSummonGrowRowsPos[0];
    y += g_TkMenuSummonGrowRowsPos[1];
    for (i = -1; i <= AEON_ROWS; i++) {
        MenuSummon_DrawGrowRow(window, x, y, i + firstRow, mode);
        TkMn2DrawKickSyncPacket2();
        y += TK_ROW_HEIGHT;
    }
}

void MenuSummon_SetStat(PartySlot *player, AeonStat *stat, int current, int value)
{
    u8 *base = (u8 *)player;
    switch (stat->width) {
    case 4:
        *(s32 *)(base + (current ? stat->currentOffset : stat->baseOffset)) = value;
        break;
    case 1:
    default:
        base[current ? stat->currentOffset : stat->baseOffset] = value;
        break;
    }
}

/* The stat records immediately follow the learnable commands in the same table. */
BattleUpgrade *MenuSummon_GrowEntry(int statIndex) {
    BattleUpgrade *base = TkMn2GetSummonGrow() + statIndex;

    return base + TkMn2GetSummonGrowMax();
}

int Math_Clamp1To99(int x) {
    if (x < 1) {
        x = 1;
    }
    if (x > BTL_ITEM_STACK_MAX) {
        x = BTL_ITEM_STACK_MAX;
    }
    return x;
}

/* Price the increase from the current stat, then raise the base stat before recalculation. */
void MenuSummon_GrowStat(int statIndex, int aeonId)
{
    PartySlot *chr = MsGetSavePlayerPtr(aeonId);
    BattleUpgrade *upgrade;
    AeonStat *stat;
    int cost;
    u32 value;

    if (statIndex < AEON_STAT_COUNT) {
        upgrade = MenuSummon_GrowEntry(statIndex);
        stat = &g_TkMenuSummonGrowStats[statIndex];
        cost = Math_Clamp1To99(stat->materialCost(aeonId, MenuSummon_GetStat(chr, stat, AEON_CURRENT)));
        MsSaveItemUse(upgrade->materialId, -cost);
        value = MenuSummon_GetStat(chr, stat, AEON_BASE) + upgrade->amount;
        if (value > (u32)stat->limit) {
            value = (u32)stat->limit;
        }
        MenuSummon_SetStat(chr, stat, AEON_BASE, value);
    }
    TkMsSetSaveParam(aeonId);
}

s32 MenuSummon_GrowInfo(s32 statIndex, s32 aeonId, s32 *materialId, s32 *cost) {
    PartySlot *player;
    AeonStat *stat;
    s32 value;
    s32 canRaise;
    BattleUpgrade *upgrade;
    s32 item;

    canRaise = 0;
    *materialId = -1;
    *cost = 0;
    player = MsGetSavePlayerPtr(aeonId);
    if (statIndex < AEON_STAT_COUNT) {
        upgrade = MenuSummon_GrowEntry(statIndex);
        stat = &g_TkMenuSummonGrowStats[statIndex];
        item = upgrade->materialId;
        *materialId = item;
        value = MenuSummon_GetStat(player, stat, AEON_CURRENT);
        if (value < stat->limit) {
            canRaise = 1;
            *cost = Math_Clamp1To99(stat->materialCost(aeonId, value));
        } else {
            *cost = 0;
        }
    }
    return canRaise;
}

void MenuSummon_RefreshGrowMasks(int aeonId)
{
    extern s32 g_TkMenuSummonGrowUsableMask, g_TkMenuSummonGrowHasItemsMask;
    int materialId;
    int cost;
    int i;
    int canRaise;

    g_TkMenuSummonGrowUsableMask = 0;
    g_TkMenuSummonGrowHasItemsMask = 0;
    for (i = 0; i < AEON_STAT_COUNT; i++) {
        canRaise = MenuSummon_GrowInfo(i, aeonId, &materialId, &cost);
        if (MsGetSaveItemNum(materialId) >= cost) {
            g_TkMenuSummonGrowHasItemsMask |= 1 << i;
            if (canRaise != 0) {
                g_TkMenuSummonGrowUsableMask |= 1 << i;
            }
        }
    }
}

void MenuSummon_StatWindowDraw(Task *window)
{
    FlagRec box; /* DEBT(PADDING): unused local matching original stack frame size */
    s32 item;
    s32 cost;
    s32 chr;
    s16 y;

    TkVU1SyncPath_thunk();
    chr = TkMenuGetCurrentSummon();
    MenuSummon_GrowInfo(window->selection, chr, &item, &cost);
    if (item >= 0) {
        TkMn2ItemRequireWindow(g_TkMn2SummonItemPlate.rect[0], g_TkMn2SummonItemPlate.rect[1], item, cost, 0);
    }
    MenuStatus_DrawPage(0, 0, chr, 3, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos, TK_FADE_FULL);
    /* DEBT(TYPE): this call was compiled with an int prototype */
    EE_PROTO(int (*)(int, int, int, int, s32 *, s32 *, s32 *, s32 *), MenuStatus_DrawSummonPlate)(0, 0, chr, 3, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    TkMn2DrawSheetCellPlate(g_TkMenuSummonWindowFrameRectA[0], g_TkMenuSummonWindowFrameRectA[1], 0x11);
    if (item >= 0) {
        TkMn2DrawSheetCellPlate(g_TkMenuSummonWindowFrameRectB[0], g_TkMenuSummonWindowFrameRectB[1], 0x10);
    }
    y = g_TkMenuSummonGrowRowsPos[1];
    if (window->firstRow == window->targetRow) {
        TkMn2DrawScissorWipeY(y, AEON_LIST_HEIGHT, TK_WIPE_STATIC, window->transition);
        MenuSummon_DrawGrowRows(window, TK_WIPE_STATIC, window->firstRow, 0, -TK_ROW_HEIGHT);
    } else {
        TkMn2DrawScissorWipeY(y, AEON_LIST_HEIGHT, TK_WIPE_OUT, window->transition);
        MenuSummon_DrawGrowRows(window, TK_WIPE_OUT, window->firstRow, 0, -TK_ROW_HEIGHT);
        TkMn2DrawScissorWipeY(y, AEON_LIST_HEIGHT, TK_WIPE_IN, window->transition);
        MenuSummon_DrawGrowRows(window, TK_WIPE_IN, window->targetRow, 0, -(window->transition * AEON_LIST_HEIGHT) / TK_WIPE_FULL - TK_ROW_HEIGHT);
    }
    TkMn2DrawScissorClear();
    MenuSummon_DrawGrowCursor(window, g_TkMenuSummonGrowRowsPos[0] + 0xC, g_TkMenuSummonGrowRowsPos[1] + 1);
    TkMn2DrawVertBar(g_TkMenuSummonScrollBarRect[0], g_TkMenuSummonScrollBarRect[1], g_TkMenuSummonScrollBarRect[2], g_TkMenuSummonScrollBarRect[3], window->firstRow, window->extent, (u16)window->itemCount);
    TkMn2DrawStatusBG(TkMn2GetStatusBG(), 1);
    TkMn2DrawKickSyncPacket();
}

void MenuSummon_StatWindowInitNop(Task *window) {
}

int MenuSummon_StatWindowCanClose(Task *window) { return 1; }

int MenuSummon_StatWindowSelectionCheck(Task *window, int index, int action) { return 1; }

Task *MenuSummon_OpenStatWindow(void)
{
    int summon = TkMenuGetCurrentSummon();
    Task *window = TkMenuMainAllocWindow();

    window->onRegister = MenuSummon_StatWindowInitNop;
    TkMenuInitWindow(window, MenuSummon_StatWindowCtrl, MenuSummon_StatWindowDraw, MenuSummon_StatWindowCanClose, 2);
    window->control.check = MenuSummon_StatWindowSelectionCheck;
    window->requiredSelections = 1;
    window->itemCount = AEON_STAT_COUNT;
    window->group = TK_GROUP_SUBMENU;
    window->extent = AEON_ROWS;
    window->playSound = 0;
    window->selectionStep = 0;
    window->openStep = TK_FADE_FULL / 24;
    TkMenuMainRegistWindow(window);
    g_TkMenuSummonStatWindow = window;
    TkMn2InitStatusBG();
    MenuSummon_RefreshGrowMasks(summon);
    TkMn2SeqStopScene(g_TkMenuSummonSeqScene15);
    TkMn2SeqStartScene(g_TkMenuSummonSeqScene16);
    return window;
}

void TkMenuSummonCloseStatWindow(void)
{
    Task *window = g_TkMenuSummonStatWindow;

    if (window != 0) {
        window->closeRequested = 1;
        g_TkMenuSummonStatWindow = 0;
        TkMn2SeqStopScene(g_TkMenuSummonSeqScene16);
    }
}

void MenuSummon_RestartStatWindow(void)
{
    if (g_TkMenuSummonStatWindow != 0) {
        TkMenuRestartSelFileWindow(g_TkMenuSummonStatWindow);
    }
}

extern char g_TkMenuSummonLearnFmt[];
extern char g_TkMenuSummonSnd102Msg[];
extern char g_TkMenuSummonSnd103Msg[];
extern s32 g_TkMenuSummonGrowHasItemsMask;
void MenuSummon_OpenWindow(void);
void MenuSummon_RestartWindow(void);

enum {
    SUMMON_INIT, SUMMON_START, SUMMON_RESTORE_COMMAND, SUMMON_RETRY_COMMAND,
    SUMMON_PREPARE_COMMAND, SUMMON_ENABLE_COMMAND, SUMMON_CHOOSE_COMMAND,
    SUMMON_OPEN_LIST = 9, SUMMON_RESTART_LIST, SUMMON_PREPARE_LIST, SUMMON_ENABLE_LIST, SUMMON_CHOOSE_AEON,
    SUMMON_OPEN_STATUS, SUMMON_WAIT_STATUS, SUMMON_OPEN_LEARN, SUMMON_RESTART_LEARN,
    SUMMON_CHOOSE_ABILITY, SUMMON_ASK_LEARN, SUMMON_LEARN_ERROR, SUMMON_CONFIRM_LEARN,
    SUMMON_LEARNED, SUMMON_WAIT_LEARNED, SUMMON_OPEN_STATS, SUMMON_RESTART_STATS,
    SUMMON_CHOOSE_STAT, SUMMON_ASK_RAISE, SUMMON_STAT_ERROR, SUMMON_CONFIRM_RAISE,
    SUMMON_RAISED, SUMMON_WAIT_RAISED,
    SUMMON_LEAVE = 34, SUMMON_FINISH, SUMMON_RETURN
};

static inline void TkMenuSummonOpenGrowDialog(s32 *state)
{
    MenuListRow *row = SYS_TBL;
    u8 *message;
    u8 *yes;
    u8 *no;
    Task *dialog;

    row += g_TkMenuSummonGrowWindow->selection;
    TkMn2SetMacroParam(0, 0x13, TkMenuGetCurrentSummon());
    TkMn2SetMacroParam(1, 0x35, row->id);
    switch (row->b2) {
    case TK_ROW_GROW:
        message = TkMenuSummonMes(AEON_TEXT_CONFIRM_LEARN);
        yes = TkMenuSummonMes(AEON_TEXT_YES);
        no = TkMenuSummonMes(AEON_TEXT_NO);
        TkMenuOpenSubCmdWindow(message, yes, no);
        dialog = TOMenuGetYesNoWindow();
        dialog->layer = 3;
        dialog->playSound = 0;
        PLAY_SE(MENU_SE_CURSOR);
        *state = SUMMON_CONFIRM_LEARN;
        return;
    case TK_ROW_GROW_LEARNED:
        message = TkMenuSummonMes(AEON_TEXT_ALREADY_LEARNED);
        break;
    case TK_ROW_GROW_TOO_FEW:
        message = TkMenuSummonMes(AEON_TEXT_NEED_ITEMS);
        break;
    case TK_ROW_GROW_LOCKED:
    default:
        message = TkMenuSummonMes(AEON_TEXT_LOCKED);
        break;
    }
    TkMenuOpenSubCmdWindow(message, 0, 0);
    dialog = TOMenuGetYesNoWindow();
    dialog->layer = 3;
    PLAY_SE(MENU_SE_ERROR);
    *state = SUMMON_LEARN_ERROR;
}

void TkMenuCtrlSummon(Task *task)
{
    s32 *state = &task->control.step;
    s32 st;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    st = task->control.step;
again:
    switch (st) {
    case SUMMON_INIT:
        *state = SUMMON_START;
        break;
    case SUMMON_START:
        *state = SUMMON_OPEN_LIST;
        break;
    case SUMMON_RESTORE_COMMAND:
    case SUMMON_RETRY_COMMAND:
        TkMenuRestartSubCmdWindow2();
        *state = SUMMON_PREPARE_COMMAND;
        break;
    case SUMMON_PREPARE_COMMAND:
        *state = SUMMON_ENABLE_COMMAND;
        break;
    case SUMMON_ENABLE_COMMAND:
        *state = SUMMON_CHOOSE_COMMAND;
        break;
    case SUMMON_CHOOSE_COMMAND:
        if (g_TkMenuSubCmdWindow0->selectionStep < 0) {
            *state = SUMMON_LEAVE;
        }
        if (g_TkMenuSubCmdWindow0->selectionStep > 0) {
            *state = SUMMON_RESTART_LIST;
        }
        break;
    /* No transition into 7 or 32 is known. Each leads to an idle step. */
    case 7:
        *state = 8;
        break;
    case SUMMON_OPEN_LIST:
        MenuSummon_OpenWindow();
        *state = SUMMON_PREPARE_LIST;
        break;
    case SUMMON_RESTART_LIST:
        MenuSummon_RestartWindow();
        *state = SUMMON_PREPARE_LIST;
        break;
    case SUMMON_PREPARE_LIST:
        *state = SUMMON_ENABLE_LIST;
        break;
    case SUMMON_ENABLE_LIST:
        *state = SUMMON_CHOOSE_AEON;
        break;
    case SUMMON_CHOOSE_AEON:
        if (g_TkMenuSummonWindow->selectionStep < 0) {
            SndSepPlaySimple(MENU_SE_CANCEL);
            if (g_TkMenuSummonCmdCount >= 2) {
                *state = SUMMON_RETRY_COMMAND;
            } else {
                *state = SUMMON_LEAVE;
            }
        } else if (g_TkMenuSummonWindow->selectionStep > 0) {
            int chr = TkMenuGetCurrentSummon();
            int command = AEON_STATUS;
            if (g_TkMenuSubCmdWindow0 != 0) {
                command = g_TkMenuSummonCmdKinds[g_TkMenuSubCmdWindow0->selection];
            }
            switch (command) {
            case AEON_STATUS:
                SndSepPlaySimple(MENU_SE_CURSOR);
                TkMenuSummonCloseWindow();
                st = SUMMON_OPEN_STATUS;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            case AEON_LEARN:
                if (chr < BTL_YOJIMBO) {
                    SndSepPlaySimple(MENU_SE_CURSOR);
                    TkMenuSummonCloseWindow();
                    st = SUMMON_OPEN_LEARN;
                    goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                }
                SndSepPlaySimple(MENU_SE_ERROR);
                break;
            case AEON_RAISE_STAT:
                SndSepPlaySimple(MENU_SE_CURSOR);
                TkMenuSummonCloseWindow();
                st = SUMMON_OPEN_STATS;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        break;
    case SUMMON_OPEN_STATUS:
        MenuSummon_OpenStatusWindow();
        *state = SUMMON_WAIT_STATUS;
        break;
    case SUMMON_WAIT_STATUS:
        if (g_TkMenuSummonStatusWindow->selectionStep < 0) {
            MenuSummon_CloseStatusWindow();
            *state = SUMMON_OPEN_LIST;
            st = SUMMON_OPEN_LIST;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case SUMMON_OPEN_LEARN:
        TkMn2OpenSummonGrowWindow();
        *state = SUMMON_CHOOSE_ABILITY;
        break;
    case SUMMON_RESTART_LEARN:
        TkMn2RestartSummonGrowWindow();
        *state = SUMMON_CHOOSE_ABILITY;
        break;
    case SUMMON_CHOOSE_ABILITY:
        if (g_TkMenuSummonGrowWindow != 0) {
            if (g_TkMenuSummonGrowWindow->selectionStep < 0) {
                TkMn2CloseSummonGrowWindow();
                *state = SUMMON_OPEN_LIST;
                st = SUMMON_OPEN_LIST;
            } else if (g_TkMenuSummonGrowWindow->selectionStep != 0) {
                TkMn2InitStatusBG();
                st = SUMMON_ASK_LEARN;
            } else {
                break;
            }
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case SUMMON_ASK_LEARN:
        TkMenuSummonOpenGrowDialog(state);
        break;
    case SUMMON_CONFIRM_LEARN:
        {
            Task *yesNo = TOMenuGetYesNoWindow();
            if (yesNo->selectionStep < 0) {
                EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
                *state = SUMMON_RESTART_LEARN;
            } else if (yesNo->selectionStep != 0) {
                s16 sel = yesNo->selection;
                TOMenuCloseYesNoWindow();
                switch (sel) {
                case 0:
                    {
                        MenuListRow *row = SYS_TBL;
                        int chr;
                        BattleUpgrade *upgrade;
                        int result;
                        row += g_TkMenuSummonGrowWindow->selection;
                        chr = TkMenuGetCurrentSummon();
                        upgrade = &TkMn2GetSummonGrow()[row->b3];
                        result = MsSetSaveCommand(chr, row->id, 1);
                        MsSaveItemUse(upgrade->materialId, -upgrade->amount);
                        printf(g_TkMenuSummonLearnFmt, chr, row->id, row->id, result);
                        printf(g_TkMenuSummonSnd102Msg);
                        SndSepPlaySimple(MENU_SE_SUMMON_LEARN);
                        TkMn2RefreshList(TK_LIST_SUMMON_GROW);
                        st = SUMMON_LEARNED;
                        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                    }
                case 1:
                    MENU_CALL_AND_SET_STATE(PLAY_SE(MENU_SE_CURSOR), state, SUMMON_RESTART_LEARN);
                    break;
                }
            }
        }
        break;
    case SUMMON_LEARNED:
        TkMenuOpenSubCmdWindow(TkMenuSummonMes(AEON_TEXT_LEARNED), 0, 0);
        *state = SUMMON_WAIT_LEARNED;
        break;
    case SUMMON_LEARN_ERROR:
    case SUMMON_WAIT_LEARNED:
        {
            Task *yesNo = TOMenuGetYesNoWindow();
            if (yesNo != 0 && yesNo->selectionStep != 0) {
                EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
                *state = SUMMON_RESTART_LEARN;
            }
        }
        break;
    case SUMMON_OPEN_STATS:
        MenuSummon_OpenStatWindow();
        *state = SUMMON_CHOOSE_STAT;
        break;
    case SUMMON_RESTART_STATS:
        MenuSummon_RestartStatWindow();
        *state = SUMMON_CHOOSE_STAT;
        break;
    case SUMMON_CHOOSE_STAT:
        if (g_TkMenuSummonStatWindow->selectionStep < 0) {
            TkMenuSummonCloseStatWindow();
            *state = SUMMON_OPEN_LIST;
            st = SUMMON_OPEN_LIST;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (g_TkMenuSummonStatWindow->selectionStep != 0) {
            *state = SUMMON_ASK_RAISE;
        }
        break;
    case SUMMON_ASK_RAISE:
        {
            int statIndex = g_TkMenuSummonStatWindow->selection;
            BattleUpgrade *upgrade = MenuSummon_GrowEntry(statIndex);
            u8 *message;
            u8 *yes;
            u8 *no;
            Task *yesNo;
            TkMn2SetMacroParam(0, 0x13, TkMenuGetCurrentSummon());
            TkMn2SetMacroParam(1, 0, (sptr)TOMenuGetStatusMes(g_TkMenuSummonGrowStats[statIndex].nameId));
            TkMn2SetMacroParam(2, 1, upgrade->amount);
            if ((g_TkMenuSummonGrowUsableMask >> statIndex) & 1) {
                message = TkMenuSummonMes(AEON_TEXT_CONFIRM_STAT);
                yes = TkMenuSummonMes(AEON_TEXT_YES);
                no = TkMenuSummonMes(AEON_TEXT_NO);
                TkMenuOpenSubCmdWindow(message, yes, no);
                yesNo = TOMenuGetYesNoWindow();
                yesNo->layer = 3;
                yesNo->playSound = 0;
                MENU_CALL_AND_SET_STATE(PLAY_SE(MENU_SE_CURSOR), state, SUMMON_CONFIRM_RAISE);
            } else {
                if ((g_TkMenuSummonGrowHasItemsMask >> statIndex) & 1) {
                    message = TkMenuSummonMes(AEON_TEXT_STAT_MAX);
                } else {
                    message = TkMenuSummonMes(AEON_TEXT_NEED_ITEMS);
                }
                TkMenuOpenSubCmdWindow(message, 0, 0);
                yesNo = TOMenuGetYesNoWindow();
                yesNo->layer = 3;
                MENU_CALL_AND_SET_STATE(PLAY_SE(MENU_SE_ERROR), state, SUMMON_STAT_ERROR);
            }
        }
        break;
    case SUMMON_CONFIRM_RAISE:
        {
            Task *yesNo = TOMenuGetYesNoWindow();
            if (yesNo->selectionStep < 0) {
                EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
                *state = SUMMON_RESTART_STATS;
            } else if (yesNo->selectionStep != 0) {
                s16 sel = yesNo->selection;
                TOMenuCloseYesNoWindow();
                if (sel == 0) {
                    int statIndex = g_TkMenuSummonStatWindow->selection;
                    MenuSummon_GrowStat(statIndex, TkMenuGetCurrentSummon());
                    printf(g_TkMenuSummonSnd103Msg);
                    SndSepPlaySimple(MENU_SE_SUMMON_GROW);
                    MenuSummon_RefreshGrowMasks(TkMenuGetCurrentSummon());
                    *state = SUMMON_RAISED;
                } else {
                    MENU_CALL_AND_SET_STATE(PLAY_SE(MENU_SE_CURSOR), state, SUMMON_RESTART_STATS);
                }
            }
        }
        break;
    case SUMMON_RAISED:
        {
            int statIndex = g_TkMenuSummonStatWindow->selection;
            BattleUpgrade *upgrade = MenuSummon_GrowEntry(statIndex);
            Task *yesNo;
            TkMn2SetMacroParam(0, 0x13, TkMenuGetCurrentSummon());
            TkMn2SetMacroParam(1, 0, (sptr)TOMenuGetStatusMes(g_TkMenuSummonGrowStats[statIndex].nameId));
            TkMn2SetMacroParam(2, 1, upgrade->amount);
            TkMenuOpenSubCmdWindow(TkMenuSummonMes(AEON_TEXT_STAT_RAISED), 0, 0);
            yesNo = TOMenuGetYesNoWindow();
            yesNo->layer = 4;
            *state = SUMMON_WAIT_RAISED;
        }
        break;
    case SUMMON_STAT_ERROR:
    case SUMMON_WAIT_RAISED:
        {
            Task *yesNo = TOMenuGetYesNoWindow();
            if (yesNo != 0 && yesNo->selectionStep != 0) {
                EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
                *state = SUMMON_RESTART_STATS;
            }
        }
        break;
    case 32:
        *state = 33;
        break;
    case SUMMON_LEAVE:
        *state = SUMMON_FINISH;
        break;
    case SUMMON_FINISH:
        *state = SUMMON_RETURN;
        break;
    case SUMMON_RETURN:
        TkMenuMainSleepMenu(TK_MENU_SUMMON);
        TkMenuMainActiveMenu(TK_MENU_MAIN, 0);
        break;
    case 8:
    case 33:
        break;
    }
}

void MenuSummon_DrawNop(void) {
}

void MenuSummon_InitScene(void) { TkMenuSummonLoadLayout(); }

int MenuSummon_SubCmdSelectionCheck(Task *window, int index, int action) { return 1; }

void MenuSummon_Open(Task *task)
{
    u8 *labels[4];
    u8 *help[4];
    int count = 1;

    task->control.step = SUMMON_INIT;
    labels[0] = TkMenuSummonMes(AEON_STATUS);
    help[0] = TkMenuSummonHelp(AEON_STATUS);
    g_TkMenuSummonCmdKinds[0] = AEON_STATUS;
    if (MsImportantGet(AEON_LEARN_KEY) != 0 || MsImportantGet(AEON_LEARN_ANY_KEY) != 0) {
        labels[count] = TkMenuSummonMes(AEON_LEARN);
        help[count] = TkMenuSummonHelp(AEON_LEARN);
        g_TkMenuSummonCmdKinds[count] = AEON_LEARN;
        count++;
    }
    if (MsImportantGet(AEON_STAT_KEY) != 0) {
        labels[count] = TkMenuSummonMes(AEON_RAISE_STAT);
        help[count] = TkMenuSummonHelp(AEON_RAISE_STAT);
        g_TkMenuSummonCmdKinds[count] = AEON_RAISE_STAT;
        count++;
    }
    g_TkMenuSummonCmdCount = count;
    if (count >= 2) {
        TkMenuOpenSubCmdWindowStdWidth(MenuSummon_SubCmdSelectionCheck, labels, help, count, TK_SWITCH_SUMMON);
        MenuSubCmd_CenterOpen();
        TkMenuSetSubCmdWindowCursor(0);
    }
    g_TkMenuFaceSlideRatio = 0;
    g_TkMenuFaceSlideFromPos = TkMenuGetCurrentSummonPos();
    g_TkMenuFaceSlideToPos = TkMenuGetCurrentSummonPos();
    g_TkMenuFacePlayerPos = TkMenuGetCurrentSummonPos();
}

void MenuSummon_CloseAll(void)
{
    if (g_TkMenuSummonCmdCount >= 2) {
        TkMenuCloseSubCmdWindow();
    }
    TkMenuSummonCloseWindow();
    TkMn2SeqStopScene(g_TkMenuSummonSeqScene0);
    TkMn2SeqStopScene(g_TkMenuSummonSeqScene11);
    TkMn2SeqStopScene(g_TkMenuSummonSeqScene15);
    TkMn2SeqStopScene(g_TkMenuSummonSeqScene16);
}

void MenuSummon_RemoveNop(void) {
}

enum {
    AEON_PICK_START, AEON_PICK_OPEN, AEON_PICK_RESUME, AEON_PICK_INPUT,
    AEON_PICK_ACCEPT, AEON_PICK_DONE, AEON_PICK_CANCEL, AEON_PICK_CANCELLED
};

void MenuSummon_CmdWindowCtrl(Task *window)
{
    s32 *state = &window->state;
    u16 pad;
    u16 rep;
    u16 trg;

    pad = TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    TkMenuWindowStepFade(window);
    Menu_CursorEase(TK_SWITCH_SUMMON, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    switch (window->state) {
    case AEON_PICK_START:
        TkMenuRefreshSubCmdHelp();
        window->openStep = TK_FADE_FULL / 12;
        *state = AEON_PICK_OPEN;
        /* fallthrough */
    case AEON_PICK_OPEN:
        if (window->openRatio >= TK_FADE_FULL) {
            if (TOMenuGetFirstReadEndFlag() != 0) {
                *state = AEON_PICK_RESUME;
            }
        }
        /* fallthrough */
    case AEON_PICK_RESUME:
        *state = AEON_PICK_INPUT;
        break;
    case AEON_PICK_INPUT:
        if (trg & OP_PAD_CIRCLE) {
            if (window->control.check != 0) {
                if (window->control.check(window, window->selection, window->selectionStep) == 0) {
                    SndSepPlaySimple(MENU_SE_ERROR);
                    return;
                }
            }
            *state = AEON_PICK_ACCEPT;
        } else if (trg & OP_PAD_CROSS) {
            *state = AEON_PICK_CANCEL;
        } else if (TkMenuGetSummonListMax() >= 2) {
            if ((rep & OP_PAD_UP) || ((rep & OP_PAD_L1) && pad == OP_PAD_L1)) {
                PLAY_SE(MENU_SE_CURSOR);
                TkMenuSetPrevSummon();
                return;
            } else if ((rep & OP_PAD_DOWN) || ((rep & OP_PAD_R1) && pad == OP_PAD_R1)) {
                PLAY_SE(MENU_SE_CURSOR);
                TkMenuSetNextSummon();
                return;
            }
        }
        break;
    case AEON_PICK_ACCEPT:
        window->selectionStep = 1;
        window->openStep = -TK_FADE_FULL / 12;
        *state = AEON_PICK_DONE;
        break;
    case AEON_PICK_CANCEL:
        window->selectionStep = -2;
        window->openStep = -TK_FADE_FULL / 12;
        *state = AEON_PICK_CANCELLED;
        break;
    case AEON_PICK_DONE:
    case AEON_PICK_CANCELLED:
        break;
    }
}


void TkMn2DrawCrossSummonBattleCountPlate(int x, int y, int id)
{
    FlagRec box;
    PartySlot *summon = MsGetSavePlayerPtr(id);
    int textX, textY;

    box = g_TkMn2SummonBattleCountPlate;
    box.rect[0] = g_TkMn2SummonCountPlatePos[0] + x;
    box.rect[1] = g_TkMn2SummonCountPlatePos[1] + y;
    TkMn2DrawCommonWindow(&box);
    textX = g_TkMn2SummonCountPosA[0] + box.rect[0];
    textY = g_TkMn2SummonCountPosA[1] + box.rect[1];
    TkMn2DrawMesL(textX, textY, TkMenuStatusMes(0x18), 0x53);
    textX = g_TkMn2SummonCountPosB[0] + box.rect[0];
    textY = g_TkMn2SummonCountPosB[1] + box.rect[1];
    TkMn2SetMacroParam(4, 1, summon->recoveryBattles);
    TkMn2DrawMesExtL(textX, textY, TkMenuStatusMes(0x19), 0);
}

void TkMn2DrawSummonPlateCheckHP(int x, int y, int id)
{
    int hp = TkMenuGetHP(id);
    int damageClass = MenuPlayer_DamageClass(id);
    int disabled = 0;

    if (g_TkMenuSubCmdWindow0 != 0) {
        if (g_TkMenuSummonCmdKinds[g_TkMenuSubCmdWindow0->selection] == AEON_LEARN && id >= BTL_YOJIMBO) {
            damageClass = 1;
            disabled = 1;
        }
    }
    if (hp > 0) {
        TkMn2DrawChrHpMpPlate(x, y, id, damageClass);
    } else {
        TkMn2DrawChrNamePlate(x, y, id, disabled ? damageClass : 0x53);
        TkMn2DrawCrossSummonBattleCountPlate(x, y, id);
    }
}

void MenuSummon_DrawList(int slide, int unused, int selectionStep)
{
    int i = 0;
    int count = TkMenuGetSummonListMax();
    int x = g_TkMenuSummonListPos[0] + slide;
    int y = g_TkMenuSummonListPos[1];

    for (; i < count; i++) {
        TkMn2DrawSummonPlateCheckHP(x, y, TkMenuGetSummonFromIndex(i));
        if (i == TkMenuGetCurrentSummonPos()) {
            if (selectionStep >= 0) {
                TkMn2DrawHandCursor(x + g_TkMenuSummonListCursorPos[0], y + g_TkMenuSummonListCursorPos[1], 0);
            } else if (selectionStep == -1) {
                TkMn2DrawHandCursor(x + g_TkMenuSummonListCursorPos[0], y + g_TkMenuSummonListCursorPos[1], 1);
            }
        }
        y += g_TkMenuSummonListRowOffsetY;
    }
}

void MenuSummon_WindowDraw(Task *window)
{
    int slide;

    TkMenuGetCurrentSummon();
    slide = MenuMn2_Ease(window->openRatio, window->openStep) * 0x180 / TK_FADE_FULL;
    if (window->openStep < 0) {
        slide = 0;
    }
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2TransFaceTex(1);
    MenuSummon_DrawFaceSlide(g_TkMn2FaceSlideOfs[0], g_TkMn2FaceSlideOfs[1], g_TkMenuFaceSlideRatio, g_TkMenuFaceSlideFromPos, g_TkMenuFaceSlideToPos);
    MenuSummon_DrawList(slide, 0, window->selectionStep);
    TkMn2DrawKickSyncPacket();
}

void MenuSummon_WindowInitNop(Task *window) {
}

int MenuSummon_WindowCanClose(Task *window) { return 1; }

int MenuSummon_CmdSelectionCheck(Task *window, int index, int action)
{
    u8 kind = AEON_STATUS;
    int summon;
    int selectable;

    if (g_TkMenuSubCmdWindow0 != 0) {
        kind = g_TkMenuSummonCmdKinds[g_TkMenuSubCmdWindow0->selection];
    }
    summon = TkMenuGetCurrentSummon();
    selectable = 1;
    if (kind == AEON_LEARN) {
        if (summon >= BTL_YOJIMBO) {
            selectable = 0;
        }
    }
    return selectable;
}

void MenuSummon_OpenWindow(void)
{
    Task *window = TkMenuMainAllocWindow();

    window->onRegister = MenuSummon_WindowInitNop;
    g_TkMenuSummonWindow = window;
    window->update = MenuSummon_CmdWindowCtrl;
    window->draw = MenuSummon_WindowDraw;
    window->canClose = MenuSummon_WindowCanClose;
    {
        MenuSelectionCheck *check = &window->control.check;
        *check = MenuSummon_CmdSelectionCheck;
    }
    window->openStep = TK_FADE_FULL / 12;
    TkMenuMainRegistWindow(window);
    TkMn2SeqStartScene(g_TkMenuSummonSeqScene0);
    TkMn2SeqStartScene(g_TkMenuSummonSeqScene15);
}

void MenuSummon_RestartWindow(void)
{
    if (g_TkMenuSummonWindow) {
        if (g_TkMenuSummonCmdCount >= 2) {
            g_TkMenuSummonWindow->state = AEON_PICK_RESUME;
        } else {
            g_TkMenuSummonWindow->state = AEON_PICK_START;
        }
        g_TkMenuSummonWindow->selectionStep = 0;
        TkMn2InitStatusBG();
    }
}

void TkMenuSummonCloseWindow(void)
{
    if (g_TkMenuSummonWindow != 0) {
        g_TkMenuSummonWindow->closeRequested = 1;
        g_TkMenuSummonWindow = 0;
    }
}

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuSummonProcs PAL_DATA("tk_summon") = {
    .update = (int (*)())TkMenuCtrlSummon,
    .draw = (int (*)())MenuSummon_DrawNop,
    .onRegister = (void (*)(V5Proc *, int))MenuSummon_InitScene,
    .activate = (void (*)(V5Proc *, int))MenuSummon_Open,
    .sleep = (void (*)(V5Proc *))MenuSummon_CloseAll,
    .remove = (void (*)(V5Proc *))MenuSummon_RemoveNop,
};
#endif

#ifndef FFX_PARTIAL_EE
extern int NkzAeonGainHp(int, int);
extern int NkzAeonGainMp(int, int);
extern int NkzAeonGainStr(int, int);
extern int NkzAeonGainDef(int, int);
extern int NkzAeonGainMag(int, int);
extern int NkzAeonGainMDef(int, int);
extern int NkzAeonGainAgi(int, int);
extern int NkzAeonGainLuck(int, int);
extern int NkzAeonGainEva(int, int);
extern int NkzAeonGainAcc(int, int);

#define AEON_STAT(i, cost) { (i) + 2, (i) + 18, (i) + 7, offsetof(PartySlot, stats) + (i), \
                             offsetof(PartySlot, baseStats) + (i), 1, 255, cost }
AeonStat g_TkMenuSummonGrowStats[AEON_STAT_COUNT] PAL_DATA("aeon_stats") = {
    { 0, 16, 0, offsetof(PartySlot, maxHp), offsetof(PartySlot, baseHp), 4, BTL_HP_BREAK_CAP, NkzAeonGainHp },
    { 1, 17, 1, offsetof(PartySlot, maxMp), offsetof(PartySlot, baseMp), 4, BTL_MP_BREAK_CAP, NkzAeonGainMp },
    AEON_STAT(0, NkzAeonGainStr),
    AEON_STAT(1, NkzAeonGainDef),
    AEON_STAT(2, NkzAeonGainMag),
    AEON_STAT(3, NkzAeonGainMDef),
    AEON_STAT(4, NkzAeonGainAgi),
    AEON_STAT(5, NkzAeonGainLuck),
    AEON_STAT(6, NkzAeonGainEva),
    AEON_STAT(7, NkzAeonGainAcc)
};
#undef AEON_STAT
#endif

#ifndef FFX_PARTIAL_EE
/* TkMenuSummonLoadLayout reads one plate and four (x, y) offsets for item costs. */
FlagRec g_TkMn2SummonItemPlate PAL_DATA("summon_item_plate") = { 0 };
s16 g_TkMn2SummonReqCellOfs[2] PAL_DATA("summon_cost_cell") = { 0 };
s16 g_TkMn2SummonReqIconOfs[2] PAL_DATA("summon_cost_icon") = { 0 };
s16 g_TkMn2SummonReqValueOfs[2] PAL_DATA("summon_cost_value") = { 0 };
s16 g_TkMn2SummonReqRemainValueOfs[2] PAL_DATA("summon_cost_remain") = { 0 };
#endif
