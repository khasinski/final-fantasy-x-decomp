/* tu_255 0x22ce70-0x22fb30: high; ~Tk (config/tu_map.tsv) */
#define SndSepPlaySimple _hdr_SndSepPlaySimple
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_transition.h"
#include "ffx/menu_popup.h"
#include "ffx/tk_sprite.h"
#undef SndSepPlaySimple

int SndSepPlaySimple(u32 id); /* DEBT(TYPE): implicit int in C89 reserves $v0 after call */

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
    g_TkMenuSummonListRowOffsetY = V5_TkMn2SeqGetNum_int(g_TkMenuSummonSeqNum5nameplt);
}

void MenuSummon_StatusWindowCtrl(Task *o)
{
    s32 *state = &o->state;
    u16 a;
    u16 b;
    u16 c;
    int n;
    int se;

    a = TOMenuGetControlPad();
    b = TOMenuGetControlPadRep();
    c = TOMenuGetControlPadTrg();
    Menu_CursorEase(1, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    TkMn2CalcStatusBGRatio();
    n = TkMenuGetCurrentSummon();
    switch (o->state) {
    case 0:
        *state = 1;
    case 1:
        *state = 2;
    case 2:
        *state = 4;
        break;
    case 3:
        SET_ANGLE_I(-0x155);
        TkMn2SeqStopScene(g_TkMenuSummonSeqScene24);
        *state = 4;
        break;
    case 4:
        if (n < 0x12) {
            if (n >= 0xE) {
                goto skip7; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        if (c & 0x20) {
            PLAY_SE(0x80000001);
            *state = 7;
            break;
        }
    skip7:
        if (c & 0x40) {
            PLAY_SE(0x80000004);
            *state = 0xF;
        }
        if (TkMenuGetSummonListMax() >= 2) {
            if (TkMenuGetPlayerSwitchEnabled() != 0) {
                if ((b & 4) && a == 4) {
                    PLAY_SE(0x80000004);
                    TkMenuSetPrevSummon();
                    TkMenuFlushSummonCommand(TkMenuGetCurrentSummon());
                    return;
                } else if ((b & 8) && a == 8) {
                    PLAY_SE(0x80000004);
                    TkMenuSetNextSummon();
                    TkMenuFlushSummonCommand(TkMenuGetCurrentSummon());
                    return;
                }
            }
        }
        break;
    case 5:
        *state = 6;
        break;
    case 7:
        SET_ANGLE_I(0x155);
        TkMn2SeqStartScene(g_TkMenuSummonSeqScene24);
        TkMenuOpenStatusPageWindow(1, 1, 0x42, 0);
        *state = 8;
        break;
    case 8:
        if (c & 0x20) {
            PLAY_SE(0x80000001);
            TkMenuCloseStatusPageWindow(1);
            *state = 9;
        } else if (c & 0x40) {
            PLAY_SE(0x80000004);
            TkMenuCloseStatusPageWindow(1);
            *state = 3;
        }
        break;
    case 9:
        TkMenuOpenStatusPageWindow(1, 2, 0x43, 0);
        *state = 10;
        break;
    case 10:
        if (c & 0x20) {
            PLAY_SE(0x80000001);
            TkMenuCloseStatusPageWindow(2);
            *state = 11;
        } else if (c & 0x40) {
            PLAY_SE(0x80000004);
            TkMenuCloseStatusPageWindow(2);
            *state = 3;
        }
        break;
    case 11:
        TkMenuOpenStatusPageWindow(1, 3, 0x47, 0);
        *state = 12;
        break;
    case 12:
        if (c & 0x20) {
            PLAY_SE(0x80000001);
            TkMenuCloseStatusPageWindow(3);
            *state = 13;
        } else if (c & 0x40) {
            PLAY_SE(0x80000004);
            TkMenuCloseStatusPageWindow(3);
            *state = 3;
        }
        break;
    case 13:
        TkMenuOpenStatusPageWindow(1, 4, 0x46, 0);
        *state = 14;
        break;
    case 14:
        if (c & 0x20) {
            se = 0x80000001;
        } else if (c & 0x40) {
            se = 0x80000004;
        } else {
            break;
        }
        PLAY_SE(se);
        TkMenuCloseStatusPageWindow(4);
        *state = 3;
        break;
    case 15:
        o->selectionStep = -1;
        *state = 16;
        break;
    case 6:
    case 16:
        break;
    }
}

void MenuSummon_StatusWindowDraw(void)
{
    int k = TkMenuGetCurrentSummon();

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkMn2DrawInitPacket();
    MenuStatus_DrawPage(0, 0, k, 1, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos, 0x1000);
    TkMn2MainStatusPlayerStatus(0, 0, k, 0x1000);
    ((void (*)(int, int, int, int, s32 *, s32 *, s32 *, s32 *))MenuStatus_DrawSummonPlate)(0, 0, k, 1, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos); /* DEBT(TYPE): callee reads only the first four arguments */
    TkMn2DrawStatusBG(TkMn2GetStatusBG(), 1);
    TkMn2DrawKickSyncPacket();
}

int MenuSummon_StatusWindowCanClose(void) { return 1; }

void TkMenuFlushSummonCommand(int);

void MenuSummon_OpenStatusWindow(void)
{
    Task *t = (Task *)TkMenuMainAllocWindow();

    g_TkMenuSummonStatusWindow = t;
    *(void **)((u8 *)t + 0x0C) = MenuSummon_StatusWindowCtrl;
    *(void **)((u8 *)t + 0x10) = MenuSummon_StatusWindowDraw;
    *(void **)((u8 *)t + 0x14) = MenuSummon_StatusWindowCanClose;
    ((u8 *)t)[0x36] = 3;
    ((u8 *)t)[0x45] = 0;
    g_TkMenuFaceSlideRatio = 0;
    g_TkMenuFaceSlideFromPos = TkMenuGetCurrentSummonPos();
    g_TkMenuFaceSlideToPos = TkMenuGetCurrentSummonPos();
    g_TkMenuFacePlayerPos = TkMenuGetCurrentSummonPos();
    TkMenuMainRegistWindow(t);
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
void TkMn2DrawShapeByKind(int x, int y, int k);

void MenuSummon_DrawGrowItemRow(int a, int x, int y, int i, int b)
{
    Task *t = (Task *)a;

    if (b == 0) {
        y -= t->transition / 128;
    }
    if (i >= 0 && i < (u16)t->itemCount) {
        SysEntry *e;

        TkMn2DrawShapeByKind(x, y, 0x10);
        ((int (*)(int, int, int))TkMn2DrawShapeXY)(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
        e = SYS_TBL;
        e += i;
        if (e->b2 != 0) {
            TkMenuDrawMenuCommand(e->h0, x, y, e->b2 != 4);
        }
    }
}

void MenuSummon_DrawGrowItemRows(int a, int b, int c, int x, int y)
{
    int i;

    x += g_TkMenuSummonGrowRowsPos[0];
    y += g_TkMenuSummonGrowRowsPos[1];
    for (i = -1; i < 10; i++) {
        MenuSummon_DrawGrowItemRow(a, x, y, i + c, b);
        TkMn2DrawKickSyncPacket2_int();
        y += 0x20;
    }
}

void MenuSummon_DrawGrowCursor(Task *o, int a1, int a2) { TkMn2DrawHandCursor(a1, a2 + ((o->selection - o->firstRow) << 5), 0); }

typedef struct {
    s16 rect[4];
    s32 w8;
    s32 wC;
} Box16;

void TkMn2DrawCommonWindow(FlagRec *a);
void TkMn2ItemRequireWindow(int x, int y, int id, int a3, int a4);
void TkMn2DrawScissorWipeY(int y, int h, int mode, int a3);
void TkMn2DrawVertBar(int a, int b, int c, int d, int e, int f, int g);

void MenuSummon_GrowWindowDraw(Task *t)
{
    FlagRec box;
    s32 chr;
    SysEntry *e;
    s32 item;
    u8 cnt;
    int x;
    s16 y;

    TkVU1SyncPath_thunk();
    chr = TkMenuGetCurrentSummon();
    e = SYS_TBL;
    e += t->selection;
    if (e->b2 != 0) {
        BattleUpgrade *g = &TkMn2GetSummonGrow()[e->b3];
        item = g->materialId;
        cnt = g->amount;
    } else {
        item = -1;
        cnt = 0;
    }
    if (item >= 0) {
        TkMn2ItemRequireWindow(g_TkMn2SummonItemPlate.rect[0], g_TkMn2SummonItemPlate.rect[1], item, cnt, 0);
    }
    MenuStatus_DrawPage(0, 0, chr, 3, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos, 0x1000);
    /* DEBT(CAST): header declares fewer args for MenuStatus_DrawSummonPlate */
    ((int (*)(int, int, int, int, s32 *, s32 *, s32 *, s32 *))MenuStatus_DrawSummonPlate)(0, 0, chr, 3, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    TkMn2DrawSheetCellPlate(g_TkMenuSummonWindowFrameRectA[0], g_TkMenuSummonWindowFrameRectA[1], 0xF);
    if (item >= 0) {
        TkMn2DrawSheetCellPlate(g_TkMenuSummonWindowFrameRectB[0], g_TkMenuSummonWindowFrameRectB[1], 0x10);
    }
    y = g_TkMenuSummonGrowRowsPos[1];
    if (t->firstRow == t->targetRow) {
        TkMn2DrawScissorWipeY(y, 0x120, 0, t->transition);
        MenuSummon_DrawGrowItemRows((int)t, 0, t->firstRow, 0, -0x20);
    } else {
        TkMn2DrawScissorWipeY(y, 0x120, 1, t->transition);
        MenuSummon_DrawGrowItemRows((int)t, 1, t->firstRow, 0, -0x20);
        TkMn2DrawScissorWipeY(y, 0x120, 2, t->transition);
        MenuSummon_DrawGrowItemRows((int)t, 2, t->targetRow, 0, -(t->transition * 0x120) / 0x1000 - 0x20);
    }
    TkMn2DrawScissorClear();
    MenuSummon_DrawGrowCursor(t, g_TkMenuSummonGrowRowsPos[0] + 0xC, g_TkMenuSummonGrowRowsPos[1] + 1);
    TkMn2DrawVertBar(g_TkMenuSummonScrollBarRect[0], g_TkMenuSummonScrollBarRect[1], g_TkMenuSummonScrollBarRect[2], g_TkMenuSummonScrollBarRect[3], t->firstRow, t->extent, (u16)t->itemCount);
    x = 0x1E0 - TkMn2StringWidth(TOMenuGetSummonMes(5));
    x -= g_TkMn2StatusLabelOfs[0];
    box.rect[1] = g_TkMn2StatusCommonPlate.rect[1];
    box.rect[3] = g_TkMn2StatusCommonPlate.rect[3];
    box.rect[2] = 0x200 - x;
    box.x08 = g_TkMn2StatusCommonPlate.x08;
    box.x0C = g_TkMn2StatusCommonPlate.x0C;
    box.rect[0] = x;
    TkMn2DrawCommonWindow(&box);
    ((int (*)(int, int, int))TkMn2DrawShapeXY)(box.rect[0] + g_TkMn2StatusIconOfs[0], box.rect[1] + g_TkMn2StatusIconOfs[1], 0xF3);
    TkMn2DrawMesL(box.rect[0] + g_TkMn2StatusLabelOfs[0], box.rect[1] + g_TkMn2StatusLabelOfs[1], TOMenuGetSummonMes(5), 0);
    TkMn2DrawStatusBG(TkMn2GetStatusBG(), 1);
    TkMn2DrawKickSyncPacket();
}

int MenuSummon_GrowSelectionFilled(Task *t)
{
    SysEntry *e = SYS_TBL;

    e += t->selection;
    return e->b2 != 0;
}
int MenuSummon_GrowWindowCanClose(Task *window) { return 1; }

void MenuSummon_GrowWindowCtrl(Task *t)
{
    int hold = TOMenuGetControlPad();
    int trg;
    s32 *st;
    s32 s;

    TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    ((int (*)(void))TkMn2CalcStatusBGRatio)();
    st = &g_TkMenuSummonGrowState;
    s = g_TkMenuSummonGrowState;
again:
    switch (s) {
    case 0:
        *st = 2;
        s = 2;
        goto again; /* DEBT(GOTO): re-enter switch on state 0 -> 2 */
    case 1:
        SET_ANGLE_I(-0x155);
        *st = 2;
    case 2:
        TkMenuCtrlSelFileWindow(t);
        if (t->selectionStep == 0 && (trg & 0x10) && hold == 0x10) {
            SndSepPlaySimple(0x80000001);
            TkMenuSetHelpMessage(0);
            *st = 3;
            return;
        }
        if (t->selection < (u16)t->itemCount && t->selectionStep == 0) {
            TkMn2DrawSelItemsHelp(t);
            return;
        }
        break;
    case 3:
        TMn2SetStatusBGDiff(0x155);
        TkMenuOpenStatusPageWindow(1, 1, 0x42, 0);
        *st = 4;
        break;
    case 4:
        if (trg & 0x10) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(1);
            *st = 5;
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(1);
            *st = 1;
        }
        break;
    case 5:
        TkMenuOpenStatusPageWindow(1, 2, 0x43, 0);
        *st = 6;
        break;
    case 6:
        if (trg & 0x10) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(2);
            *st = 7;
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(2);
            *st = 1;
        }
        break;
    case 7:
        TkMenuOpenStatusPageWindow(1, 3, 0x47, 0);
        *st = 8;
        break;
    case 8:
        if (trg & 0x10) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(3);
            *st = 9;
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(3);
            *st = 1;
        }
        break;
    case 9:
        TkMenuOpenStatusPageWindow(1, 4, 0x46, 0);
        *st = 10;
        break;
    case 10:
        if (trg & 0x10) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(4);
            *st = 1;
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(4);
            *st = 1;
        }
        break;
    }
}

void MenuSummon_GrowWindowInit(Task *t)
{
    TkMn2RefreshList(3);
    g_TkMenuSummonGrowState = 0;
    t->itemCount = TkMn2GetListCount();
}

Task *TkMn2OpenSummonGrowWindow(void)
{
    int two;
    int one;
    int three;
    int nine;
    Task *t = TkMenuMainAllocWindow();

    two = 2; /* DEBT(FAKE): early constant loads */
    t->selection = 0;
    one = 1;
    t->firstRow = 0;
    t->targetRow = 0;
    t->onRegister = MenuSummon_GrowWindowInit;
    t->update = MenuSummon_GrowWindowCtrl;
    t->draw = MenuSummon_GrowWindowDraw;
    t->canClose = MenuSummon_GrowWindowCanClose;
    t->layer = two;
    t->requiredSelections = one;
    t->itemCount = TkMn2GetSummonGrowMax();
    three = 3;
    nine = 9;
    t->playSound = 0;
    t->group = three;
    t->extent = nine;
    t->openStep = 0xAA;
    TkMenuMainRegistWindow(t);
    g_TkMenuSummonGrowWindow = t;
    TkMn2InitStatusBG();
    TkMn2SeqStopScene(g_TkMenuSummonSeqScene15);
    TkMn2SeqStartScene(g_TkMenuSummonSeqScene16);
    return t;
}

void TkMn2RestartSummonGrowWindow(void)
{
    if (g_TkMenuSummonGrowWindow != 0) {
        TkMenuRestartSelFileWindow(g_TkMenuSummonGrowWindow);
    }
}

void TkMn2CloseSummonGrowWindow(void)
{
    Task *t = g_TkMenuSummonGrowWindow;

    if (t != 0) {
        t->closeRequested = 1;
        TkMn2SeqStopScene(g_TkMenuSummonSeqScene16);
    }
}

void MenuSummon_WindowCtrl(Task *t)
{
    TkMn2CalcStatusBGRatio();
    TkMenuCtrlSelFileWindow(t);
    if (t->selection < (u16)t->itemCount) {
        if (t->selectionStep == 0) {
            TkMenuSetHelpMessage(TOMenuGetSummonHelp(D_00325900[t->selection].helpId));
        }
    }
}

int MenuSummon_GetStat(PartySlot *player, AeonStat *d, int current)
{
    u8 *base = (u8 *)player;
    switch (d->width) {
    case 4:
        return *(s32 *)(base + (current ? d->currentOffset : d->baseOffset));
    case 1:
    default:
        return base[current ? d->currentOffset : d->baseOffset];
    }
}

extern s32 g_TkMenuSummonGrowUsableMask;

void MenuSummon_DrawGrowRow(Task *t, int x, int y, int idx, int flg)
{
    int dis;
    int val;

    if (flg == 0) {
        y -= t->transition / 0x80;
    }
    if (idx < 0 || idx >= (u16)t->itemCount) {
        return;
    }
    TkMn2DrawShapeByKind(x, y, 0x10);
    TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
    dis = ((g_TkMenuSummonGrowUsableMask >> idx) & 1) ^ 1;
    TkMn2DrawMesL(x + 0x1D, y + 1, TOMenuGetSummonMes(D_00325900[idx].helpId), dis);
    val = MenuSummon_GetStat(MsGetSavePlayerPtr(TkMenuGetCurrentSummon()), &D_00325900[idx], 1);
    TkMn2DrawValueMR(x + g_TkMenuSummonGrowValuePos[0], y + g_TkMenuSummonGrowValuePos[1], val, dis);
}

void MenuSummon_DrawGrowRows(Task *t, int b, int c, int x, int y)
{
    int i;

    x += g_TkMenuSummonGrowRowsPos[0];
    y += g_TkMenuSummonGrowRowsPos[1];
    for (i = -1; i < 10; i++) {
        MenuSummon_DrawGrowRow(t, x, y, i + c, b);
        TkMn2DrawKickSyncPacket2_int();
        y += 0x20;
    }
}

void MenuSummon_SetStat(PartySlot *player, AeonStat *d, int current, int v)
{
    u8 *base = (u8 *)player;
    switch (d->width) {
    case 4:
        *(s32 *)(base + (current ? d->currentOffset : d->baseOffset)) = v;
        break;
    case 1:
    default:
        base[current ? d->currentOffset : d->baseOffset] = v;
        break;
    }
}

BattleUpgrade *MenuSummon_GrowEntry(int a0) {
    BattleUpgrade *base = TkMn2GetSummonGrow() + a0;

    return base + TkMn2GetSummonGrowMax();
}

int Math_Clamp1To99(int x) {
    if (x < 1) {
        x = 1;
    }
    if (x > 99) {
        x = 99;
    }
    return x;
}

void MenuSummon_GrowStat(int statIndex, int aeonId)
{
    PartySlot *chr = MsGetSavePlayerPtr(aeonId);
    BattleUpgrade *upgrade;
    AeonStat *stat;
    int cost;
    u32 val;

    if (statIndex < 10) {
        upgrade = MenuSummon_GrowEntry(statIndex);
        stat = &D_00325900[statIndex];
        cost = Math_Clamp1To99(stat->materialCost(aeonId, MenuSummon_GetStat(chr, stat, 1)));
        MsSaveItemUse(upgrade->materialId, -cost);
        val = MenuSummon_GetStat(chr, stat, 0) + upgrade->amount;
        if (val > (u32)stat->limit) {
            val = (u32)stat->limit;
        }
        MenuSummon_SetStat(chr, stat, 0, val);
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
    if (statIndex < 0xA) {
        upgrade = MenuSummon_GrowEntry(statIndex);
        stat = &D_00325900[statIndex];
        item = upgrade->materialId;
        *materialId = item;
        value = MenuSummon_GetStat(player, stat, 1);
        if (value < stat->limit) {
            canRaise = 1;
            *cost = Math_Clamp1To99(stat->materialCost(aeonId, value));
        } else {
            *cost = 0;
        }
    }
    return canRaise;
}

void MenuSummon_RefreshGrowMasks(int a0)
{
    extern s32 g_TkMenuSummonGrowUsableMask, g_TkMenuSummonGrowHasItemsMask;
    int sp0;
    int sp4;
    int i;
    int ok;

    g_TkMenuSummonGrowUsableMask = 0;
    g_TkMenuSummonGrowHasItemsMask = 0;
    for (i = 0; i < 10; i++) {
        ok = MenuSummon_GrowInfo(i, a0, &sp0, &sp4);
        if (MsGetSaveItemNum(sp0) >= sp4) {
            g_TkMenuSummonGrowHasItemsMask |= 1 << i;
            if (ok != 0) {
                g_TkMenuSummonGrowUsableMask |= 1 << i;
            }
        }
    }
}

void MenuSummon_Window2Draw(Task *t)
{
    FlagRec box; /* DEBT(PADDING): unused local matching original stack frame size */
    s32 item;
    s32 cnt;
    s32 chr;
    s16 y;

    TkVU1SyncPath_thunk();
    chr = TkMenuGetCurrentSummon();
    MenuSummon_GrowInfo(t->selection, chr, &item, &cnt);
    if (item >= 0) {
        TkMn2ItemRequireWindow(g_TkMn2SummonItemPlate.rect[0], g_TkMn2SummonItemPlate.rect[1], item, cnt, 0);
    }
    MenuStatus_DrawPage(0, 0, chr, 3, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos, 0x1000);
    /* DEBT(CAST): header declares fewer args for MenuStatus_DrawSummonPlate */
    ((int (*)(int, int, int, int, s32 *, s32 *, s32 *, s32 *))MenuStatus_DrawSummonPlate)(0, 0, chr, 3, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    TkMn2DrawSheetCellPlate(g_TkMenuSummonWindowFrameRectA[0], g_TkMenuSummonWindowFrameRectA[1], 0x11);
    if (item >= 0) {
        TkMn2DrawSheetCellPlate(g_TkMenuSummonWindowFrameRectB[0], g_TkMenuSummonWindowFrameRectB[1], 0x10);
    }
    y = g_TkMenuSummonGrowRowsPos[1];
    if (t->firstRow == t->targetRow) {
        TkMn2DrawScissorWipeY(y, 0x120, 0, t->transition);
        MenuSummon_DrawGrowRows(t, 0, t->firstRow, 0, -0x20);
    } else {
        TkMn2DrawScissorWipeY(y, 0x120, 1, t->transition);
        MenuSummon_DrawGrowRows(t, 1, t->firstRow, 0, -0x20);
        TkMn2DrawScissorWipeY(y, 0x120, 2, t->transition);
        MenuSummon_DrawGrowRows(t, 2, t->targetRow, 0, -(t->transition * 0x120) / 0x1000 - 0x20);
    }
    TkMn2DrawScissorClear();
    MenuSummon_DrawGrowCursor(t, g_TkMenuSummonGrowRowsPos[0] + 0xC, g_TkMenuSummonGrowRowsPos[1] + 1);
    TkMn2DrawVertBar(g_TkMenuSummonScrollBarRect[0], g_TkMenuSummonScrollBarRect[1], g_TkMenuSummonScrollBarRect[2], g_TkMenuSummonScrollBarRect[3], t->firstRow, t->extent, (u16)t->itemCount);
    TkMn2DrawStatusBG(TkMn2GetStatusBG(), 1);
    TkMn2DrawKickSyncPacket();
}

void MenuSummon_Window2InitNop(Task *window) {
}

int MenuSummon_Window2CanClose(Task *window) { return 1; }

int MenuSummon_Window2SelectionCheck(Task *window, int index, int action) { return 1; }

Task *MenuSummon_OpenWindow2(void)
{
    int two;
    int one;
    int k = TkMenuGetCurrentSummon();
    Task *t = TkMenuMainAllocWindow();

    two = 2;
    t->selection = 0;
    one = 1;
    t->firstRow = 0;
    t->targetRow = 0;
    t->onRegister = MenuSummon_Window2InitNop;
    t->update = MenuSummon_WindowCtrl;
    t->draw = MenuSummon_Window2Draw;
    t->canClose = MenuSummon_Window2CanClose;
    t->layer = two;
    t->control.check = MenuSummon_Window2SelectionCheck;
    t->requiredSelections = one;
    t->itemCount = 10;
    t->group = 3;
    t->extent = 9;
    t->playSound = 0;
    t->selectionStep = 0;
    t->openStep = 0xAA;
    TkMenuMainRegistWindow(t);
    g_TkMenuSummonWindow2 = t;
    TkMn2InitStatusBG();
    MenuSummon_RefreshGrowMasks(k);
    TkMn2SeqStopScene(g_TkMenuSummonSeqScene15);
    TkMn2SeqStartScene(g_TkMenuSummonSeqScene16);
    return t;
}

void TkMenuSummonCloseWindow2(void)
{
    Task *t = g_TkMenuSummonWindow2;

    if (t != 0) {
        t->closeRequested = 1;
        g_TkMenuSummonWindow2 = 0;
        TkMn2SeqStopScene(g_TkMenuSummonSeqScene16);
    }
}

void MenuSummon_RestartWindow2(void)
{
    if (g_TkMenuSummonWindow2 != 0) {
        TkMenuRestartSelFileWindow(g_TkMenuSummonWindow2);
    }
}

extern char g_TkMenuSummonLearnFmt[];
extern char g_TkMenuSummonSnd102Msg[];
extern char g_TkMenuSummonSnd103Msg[];
extern s32 g_TkMenuSummonGrowHasItemsMask;
int MsSetSaveCommand(int, int, int);
void TkMenuRestartSubCmdWindow2(void);
void MenuSummon_OpenWindow(void);
void MenuSummon_RestartWindow(void);
u8 *TOMenuGetStatusMes(int);
int func_002EF240(const char *, ...);
int _ret_TOMenuCloseYesNoWindow(void) __asm__("TOMenuCloseYesNoWindow");

void TkMenuCtrlSummon(Task *t)
{
    s32 *st = &t->control.step;
    s32 s;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    s = t->control.step;
again:
    switch (s) {
    case 0:
        *st = 1;
        break;
    case 1:
        *st = 9;
        break;
    case 2:
    case 3:
        TkMenuRestartSubCmdWindow2();
        *st = 4;
        break;
    case 4:
        *st = 5;
        break;
    case 5:
        *st = 6;
        break;
    case 6:
        if (g_TkMenuSubCmdWindow0->selectionStep < 0) {
            *st = 0x22;
        }
        if (g_TkMenuSubCmdWindow0->selectionStep > 0) {
            *st = 0xA;
        }
        break;
    case 7:
        *st = 8;
        break;
    case 9:
        MenuSummon_OpenWindow();
        *st = 0xB;
        break;
    case 10:
        MenuSummon_RestartWindow();
        *st = 0xB;
        break;
    case 11:
        *st = 0xC;
        break;
    case 12:
        *st = 0xD;
        break;
    case 13:
        if (g_TkMenuSummonWindow->selectionStep < 0) {
            SndSepPlaySimple(0x80000004);
            if (g_TkMenuSummonCmdCount >= 2) {
                *st = 3;
            } else {
                *st = 0x22;
            }
        } else if (g_TkMenuSummonWindow->selectionStep > 0) {
            int chr = TkMenuGetCurrentSummon();
            int sel = 0;
            if (g_TkMenuSubCmdWindow0 != 0) {
                sel = g_TkMenuSummonCmdKinds[g_TkMenuSubCmdWindow0->selection];
            }
            switch (sel) {
            case 0:
                SndSepPlaySimple(0x80000001);
                TkMenuSummonCloseWindow();
                s = 0xE;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            case 1:
                if (chr < 0xE) {
                    SndSepPlaySimple(0x80000001);
                    TkMenuSummonCloseWindow();
                    s = 0x10;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                SndSepPlaySimple(0x80000003);
                break;
            case 2:
                SndSepPlaySimple(0x80000001);
                TkMenuSummonCloseWindow();
                s = 0x18;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        break;
    case 14:
        MenuSummon_OpenStatusWindow();
        *st = 0xF;
        break;
    case 15:
        if (g_TkMenuSummonStatusWindow->selectionStep < 0) {
            MenuSummon_CloseStatusWindow();
            *st = 9;
            s = 9;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 16:
        TkMn2OpenSummonGrowWindow();
        *st = 0x12;
        break;
    case 17:
        TkMn2RestartSummonGrowWindow();
        *st = 0x12;
        break;
    case 18:
        if (g_TkMenuSummonGrowWindow != 0) {
            if (g_TkMenuSummonGrowWindow->selectionStep < 0) {
                TkMn2CloseSummonGrowWindow();
                *st = 9;
                s = 9;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (g_TkMenuSummonGrowWindow->selectionStep != 0) {
                TkMn2InitStatusBG();
                s = 0x13;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        break;
    case 19:
        {
            SysEntry *e = SYS_TBL;
            u8 *m0;
            u8 *m1;
            u8 *m2;
            Task *yn;
            e += g_TkMenuSummonGrowWindow->selection;
            TkMn2SetMacroParam(0, 0x13, TkMenuGetCurrentSummon());
            TkMn2SetMacroParam(1, 0x35, (int)e->h0);
            switch (e->b2) {
            case 4:
                m0 = TkMenuSummonMes(0xA);
                m1 = TkMenuSummonMes(0xB);
                m2 = TkMenuSummonMes(0xC);
                TkMenuOpenSubCmdWindow(m0, m1, m2);
                    yn = TOMenuGetYesNoWindow();
                    yn->layer = 3;
                    yn->playSound = 0;
                    MENU_CALL_AND_SET_STATE(SndSepPlaySimple(0x80000001), st, 0x15);
                    break;
            case 5:
                m0 = TkMenuSummonMes(8);
                goto show_err; /* DEBT(GOTO): preserve ee-gcc CFG */
            case 7:
                m0 = TkMenuSummonMes(6);
                goto show_err; /* DEBT(GOTO): preserve ee-gcc CFG */
            case 6:
            default:
                m0 = TkMenuSummonMes(7);
            show_err:
                TkMenuOpenSubCmdWindow(m0, 0, 0);
                yn = TOMenuGetYesNoWindow();
                yn->layer = 3;
                MENU_CALL_AND_SET_STATE(SndSepPlaySimple(0x80000003), st, 0x14);
                break;
            }
        }
        break;
    case 21:
        {
            Task *yn = TOMenuGetYesNoWindow();
            if (yn->selectionStep < 0) {
                _ret_TOMenuCloseYesNoWindow();
                *st = 0x11;
            } else if (yn->selectionStep != 0) {
                s16 sel = yn->selection;
                _ret_TOMenuCloseYesNoWindow();
                switch (sel) {
                case 0:
                    {
                        SysEntry *e = SYS_TBL;
                        int chr;
                        BattleUpgrade *g;
                        int r;
                        e += g_TkMenuSummonGrowWindow->selection;
                        chr = TkMenuGetCurrentSummon();
                        g = &TkMn2GetSummonGrow()[e->b3];
                        r = MsSetSaveCommand(chr, e->h0, 1);
                        MsSaveItemUse(g->materialId, -g->amount);
                        func_002EF240(g_TkMenuSummonLearnFmt, chr, e->h0, e->h0, r);
                        func_002EF240(g_TkMenuSummonSnd102Msg);
                        SndSepPlaySimple(0x80000066);
                        TkMn2RefreshList(3);
                        s = 0x16;
                        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                case 1:
                    MENU_CALL_AND_SET_STATE(SndSepPlaySimple(0x80000001), st, 0x11);
                    break;
                }
            }
        }
        break;
    case 22:
        TkMenuOpenSubCmdWindow(TkMenuSummonMes(0xD), 0, 0);
        *st = 0x17;
        break;
    case 20:
    case 23:
        {
            Task *yn = TOMenuGetYesNoWindow();
            if (yn != 0 && yn->selectionStep != 0) {
                _ret_TOMenuCloseYesNoWindow();
                *st = 0x11;
            }
        }
        break;
    case 24:
        MenuSummon_OpenWindow2();
        *st = 0x1A;
        break;
    case 25:
        MenuSummon_RestartWindow2();
        *st = 0x1A;
        break;
    case 26:
        if (g_TkMenuSummonWindow2->selectionStep < 0) {
            TkMenuSummonCloseWindow2();
            *st = 9;
            s = 9;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (g_TkMenuSummonWindow2->selectionStep != 0) {
            *st = 0x1B;
        }
        break;
    case 27:
        {
            int idx = g_TkMenuSummonWindow2->selection;
            BattleUpgrade *p = MenuSummon_GrowEntry(idx);
            u8 *m0;
            u8 *m1;
            u8 *m2;
            Task *yn;
            TkMn2SetMacroParam(0, 0x13, TkMenuGetCurrentSummon());
            TkMn2SetMacroParam(1, 0, (sptr)TOMenuGetStatusMes(D_00325900[idx].nameId));
            TkMn2SetMacroParam(2, 1, (int)p->amount);
            if ((g_TkMenuSummonGrowUsableMask >> idx) & 1) {
                m0 = TkMenuSummonMes(0xE);
                m1 = TkMenuSummonMes(0xB);
                m2 = TkMenuSummonMes(0xC);
                TkMenuOpenSubCmdWindow(m0, m1, m2);
                yn = TOMenuGetYesNoWindow();
                yn->layer = 3;
                yn->playSound = 0;
                MENU_CALL_AND_SET_STATE(SndSepPlaySimple(0x80000001), st, 0x1D);
            } else {
                if ((g_TkMenuSummonGrowHasItemsMask >> idx) & 1) {
                    m0 = TkMenuSummonMes(9);
                } else {
                    m0 = TkMenuSummonMes(6);
                }
                TkMenuOpenSubCmdWindow(m0, 0, 0);
                yn = TOMenuGetYesNoWindow();
                yn->layer = 3;
                MENU_CALL_AND_SET_STATE(SndSepPlaySimple(0x80000003), st, 0x1C);
            }
        }
        break;
    case 29:
        {
            Task *yn = TOMenuGetYesNoWindow();
            if (yn->selectionStep < 0) {
                _ret_TOMenuCloseYesNoWindow();
                *st = 0x19;
            } else if (yn->selectionStep != 0) {
                s16 sel = yn->selection;
                _ret_TOMenuCloseYesNoWindow();
                if (sel == 0) {
                    int idx = g_TkMenuSummonWindow2->selection;
                    MenuSummon_GrowStat(idx, TkMenuGetCurrentSummon());
                    func_002EF240(g_TkMenuSummonSnd103Msg);
                    SndSepPlaySimple(0x80000067);
                    MenuSummon_RefreshGrowMasks(TkMenuGetCurrentSummon());
                    *st = 0x1E;
                } else {
                    MENU_CALL_AND_SET_STATE(SndSepPlaySimple(0x80000001), st, 0x19);
                }
            }
        }
        break;
    case 30:
        {
            int idx = g_TkMenuSummonWindow2->selection;
            BattleUpgrade *p = MenuSummon_GrowEntry(idx);
            Task *yn;
            TkMn2SetMacroParam(0, 0x13, TkMenuGetCurrentSummon());
            TkMn2SetMacroParam(1, 0, (sptr)TOMenuGetStatusMes(D_00325900[idx].nameId));
            TkMn2SetMacroParam(2, 1, (int)p->amount);
            TkMenuOpenSubCmdWindow(TkMenuSummonMes(0xF), 0, 0);
            yn = TOMenuGetYesNoWindow();
            yn->layer = 4;
            *st = 0x1F;
        }
        break;
    case 28:
    case 31:
        {
            Task *yn = TOMenuGetYesNoWindow();
            if (yn != 0 && yn->selectionStep != 0) {
                _ret_TOMenuCloseYesNoWindow();
                *st = 0x19;
            }
        }
        break;
    case 32:
        *st = 0x21;
        break;
    case 34:
        *st = 0x23;
        break;
    case 35:
        *st = 0x24;
        break;
    case 36:
        TkMenuMainSleepMenu(7);
        TkMenuMainActiveMenu(1, 0);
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

void MenuSubCmd_CenterOpen(void);
void TkMenuSetSubCmdWindowCursor(int a);

void MenuSummon_Open(Task *t)
{
    u8 *labels[4];
    u8 *help[4];
    int n = 1;

    t->control.step = 0;
    labels[0] = TkMenuSummonMes(0);
    help[0] = TkMenuSummonHelp(0);
    g_TkMenuSummonCmdKinds[0] = 0;
    if (MsImportantGet(0xA01E) != 0 || MsImportantGet(0xA022) != 0) {
        labels[n] = TkMenuSummonMes(1);
        help[n] = TkMenuSummonHelp(1);
        g_TkMenuSummonCmdKinds[n] = 1;
        n++;
    }
    if (MsImportantGet(0xA01F) != 0) {
        labels[n] = TkMenuSummonMes(2);
        help[n] = TkMenuSummonHelp(2);
        g_TkMenuSummonCmdKinds[n] = 2;
        n++;
    }
    g_TkMenuSummonCmdCount = n;
    if (n >= 2) {
        TkMenuOpenSubCmdWindowStdWidth(MenuSummon_SubCmdSelectionCheck, labels, help, n, 1);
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

void MenuSummon_CmdWindowCtrl(Task *o)
{
    s32 *state = &o->state;
    u16 a;
    u16 b;
    u16 c;

    a = TOMenuGetControlPad();
    b = TOMenuGetControlPadRep();
    c = TOMenuGetControlPadTrg();
    TkMenuWindowStepFade(o);
    Menu_CursorEase(1, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    switch (o->state) {
    case 0:
        ((int (*)(void))TkMenuRefreshSubCmdHelp)(); /* DEBT(TYPE): int view of a void function */
        o->openStep = 0x155;
        *state = 1;
    case 1:
        if (o->openRatio >= 0x1000) {
            if (TOMenuGetFirstReadEndFlag() != 0) {
                *state = 2;
            }
        }
    case 2:
        *state = 3;
        break;
    case 3:
        if (c & 0x20) {
            if (o->control.check != 0) {
                if (o->control.check(o, o->selection, o->selectionStep) == 0) {
                    SndSepPlaySimple(0x80000003);
                    return;
                }
            }
            *state = 4;
        } else if (c & 0x40) {
            *state = 6;
        } else if (TkMenuGetSummonListMax() >= 2) {
            if ((b & 0x1000) || ((b & 4) && a == 4)) {
                PLAY_SE(0x80000001);
                TkMenuSetPrevSummon();
                return;
            } else if ((b & 0x4000) || ((b & 8) && a == 8)) {
                PLAY_SE(0x80000001);
                TkMenuSetNextSummon();
                return;
            }
        }
        break;
    case 4:
        o->selectionStep = 1;
        o->openStep = -0x155;
        *state = 5;
        break;
    case 6:
        o->selectionStep = -2;
        o->openStep = -0x155;
        *state = 7;
        break;
    case 5:
    case 7:
        break;
    }
}

void TkMn2DrawCommonWindow(FlagRec *a);
u8 TkMenuGetSummonFromIndex(int i);

void TkMn2DrawCrossSummonBattleCountPlate(int x, int y, int id)
{
    FlagRec box;
    PartySlot *p = MsGetSavePlayerPtr(id);
    int dx, dy;

    box = g_TkMn2SummonBattleCountPlate;
    box.rect[0] = g_TkMn2SummonCountPlatePos[0] + x;
    box.rect[1] = g_TkMn2SummonCountPlatePos[1] + y;
    TkMn2DrawCommonWindow(&box);
    dx = g_TkMn2SummonCountPosA[0] + box.rect[0];
    dy = g_TkMn2SummonCountPosA[1] + box.rect[1];
    TkMn2DrawMesL(dx, dy, TkMenuStatusMes(0x18), 0x53);
    dx = g_TkMn2SummonCountPosB[0] + box.rect[0];
    dy = g_TkMn2SummonCountPosB[1] + box.rect[1];
    TkMn2SetMacroParam(4, 1, (int)((u8 *)p)[0x3D]);
    TkMn2DrawMesExtL(dx, dy, TkMenuStatusMes(0x19), 0);
}

void TkMn2DrawSummonPlateCheckHP(int x, int y, int id)
{
    int hp = TkMenuGetHP(id);
    int st = MenuPlayer_DamageClass(id);
    int flag = 0;

    if (g_TkMenuSubCmdWindow0 != 0) {
        if (g_TkMenuSummonCmdKinds[g_TkMenuSubCmdWindow0->selection] == 1 && id >= 14) {
            st = 1;
            flag = 1;
        }
    }
    if (hp > 0) {
        TkMn2DrawChrHpMpPlate(x, y, id, st);
    } else {
        TkMn2DrawChrNamePlate(x, y, id, flag ? st : 0x53);
        TkMn2DrawCrossSummonBattleCountPlate(x, y, id);
    }
}

void MenuSummon_DrawList(int v, int a, int b)
{
    int i = 0;
    int max = TkMenuGetSummonListMax();
    int x = g_TkMenuSummonListPos[0] + v;
    int y = g_TkMenuSummonListPos[1];

    for (; i < max; i++) {
        TkMn2DrawSummonPlateCheckHP(x, y, TkMenuGetSummonFromIndex(i));
        if (i == TkMenuGetCurrentSummonPos()) {
            if (b >= 0) {
                TkMn2DrawHandCursor(x + g_TkMenuSummonListCursorPos[0], y + g_TkMenuSummonListCursorPos[1], 0);
            } else if (b == -1) {
                TkMn2DrawHandCursor(x + g_TkMenuSummonListCursorPos[0], y + g_TkMenuSummonListCursorPos[1], 1);
            }
        }
        y += g_TkMenuSummonListRowOffsetY;
    }
}

void MenuSummon_WindowDraw(Task *t)
{
    int v;

    TkMenuGetCurrentSummon();
    v = MenuMn2_Ease(t->openRatio, t->openStep) * 0x180 / 4096;
    if (t->openStep < 0) {
        v = 0;
    }
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2TransFaceTex(1);
    MenuSummon_DrawFaceSlide(g_TkMn2FaceSlideOfs[0], g_TkMn2FaceSlideOfs[1], g_TkMenuFaceSlideRatio, g_TkMenuFaceSlideFromPos, g_TkMenuFaceSlideToPos);
    MenuSummon_DrawList(v, 0, t->selectionStep);
    TkMn2DrawKickSyncPacket();
}

void MenuSummon_WindowInitNop(Task *window) {
}

int MenuSummon_WindowCanClose(Task *window) { return 1; }

int MenuSummon_CmdSelectionCheck(Task *window, int index, int action)
{
    u8 k = 0;
    int r;
    int ret;

    if (g_TkMenuSubCmdWindow0 != 0) {
        k = g_TkMenuSummonCmdKinds[g_TkMenuSubCmdWindow0->selection];
    }
    r = TkMenuGetCurrentSummon();
    ret = 1;
    if (k == 1) {
        if (r >= 14) {
            ret = 0;
        }
    }
    return ret;
}

void MenuSummon_OpenWindow(void)
{
    Task *t = TkMenuMainAllocWindow();

    t->onRegister = MenuSummon_WindowInitNop;
    g_TkMenuSummonWindow = t;
    t->update = MenuSummon_CmdWindowCtrl;
    t->draw = MenuSummon_WindowDraw;
    t->canClose = MenuSummon_WindowCanClose;
    {
        MenuSelectionCheck *check = &t->control.check;
        *check = MenuSummon_CmdSelectionCheck;
    }
    t->openStep = 0x155;
    TkMenuMainRegistWindow(t);
    TkMn2SeqStartScene(g_TkMenuSummonSeqScene0);
    TkMn2SeqStartScene(g_TkMenuSummonSeqScene15);
}

void MenuSummon_RestartWindow(void)
{
    if (g_TkMenuSummonWindow) {
        if (g_TkMenuSummonCmdCount >= 2) {
            g_TkMenuSummonWindow->state = 2;
        } else {
            g_TkMenuSummonWindow->state = 0;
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
