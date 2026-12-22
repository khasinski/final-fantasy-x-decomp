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

extern char g_TOBtlWindowSeqDumm79[];

void TOBtlInitChrNum(void);
void TOBtlInitStatusWin(void);
void TOBtlInitEnemyLimit(void);
void TOBtlInitInfoWin(void);
void TOBtlInitInfoWinMes(void);
void TOBtlClearHelpText(void);
void TOBtlInitSimpleHelpMes(int a);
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
            /* DEBT(CAST): add the column and row offsets before the base address. */
            func_002EF0D0((u8 *)g_TOBtlCursorSaveTable + (j * sizeof(BattleCursorSave) + i * sizeof(g_TOBtlCursorSaveTable[0])),
                          0, sizeof(BattleCursorSave));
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
    func_002EF0D0(g_TOBtlMenuWindowStack, 0, 0x660);
    func_002EF0D0(&toTarget, 0, sizeof(toTarget));
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 10; j++) {
            g_TOBtlCursorSaveTable[i][j].targetMask = 0;
        }
    }
    g_TOBtlActiveChrIdx = 0xFF;
    D_003249AA = 1;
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
    BattleMenuWindow *r;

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
                r = &g_TOBtlMenuWindowStack[i];
                if (r->initialize != 0) {
                    r->initialize(r);
                }
                r->state++;
                break;
            case 3:
                r = &g_TOBtlMenuWindowStack[i];
                if (r->open(r) == 1) {
                    r->state++;
                }
                break;
            case 4: {
                BattleMenuWindow *q = &g_TOBtlMenuWindowStack[i];

                q->update(q);
                break;
            }
            case 1:
            case 5:
                g_TOBtlMenuWindowStack[i].state++;
                break;
            case 6:
                r = &g_TOBtlMenuWindowStack[i];
                if (r->close(r) == 1) {
                    r->state = 0;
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
    if (D_003249AA == 1) {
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
void TOBtlInitChrNum(void);
void TOBtlInitStatusWin(void);
void TOBtlClearHelpText(void);
void TOBtlInitInfoWin(void);
void TOBtlInitLimitTimer(void);
int TOBtlSetNextAction(int, int);

void TOSetBtlActiveChr(int id)
{
    if (MsBattleGetStatus() == 1 && g_TOBtlActiveChrMask == 0) {
        func_002EF0D0(D_00690678,0,0x20);
        D_00690698=0;
        g_TOBtlTwoSelectMode=0;
        g_TOBtlGilInputAmount=0;
        func_002EF0D0(g_TOBtlMenuWindowStack,0,0x660);
        g_BtlActionDepth=-1;
        func_002EF0D0(D_00692040,0,8);
        func_002EF0D0(&g_TOBtlPendingCommand, 0, sizeof(g_TOBtlPendingCommand));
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
        g_TOBtlActiveChrMask |= 1 << id;
        g_TOBtlActiveChrIdx = id;
        TOBtlSetNextAction(id,0xFE);
    }
}

extern u16 g_TOBtlReservedMp;
void TOBtlSetCommand(int idx, int a1, int cmd);
void TOBtlSetTarget(int i, int a, int b);
void TOBtlSetDefaultCursorPos(void);
void TOBtlFinishCommand(void);
int TOCheckBtlCommandUse(int owner, int item);
extern void _int_MsSetUseItem(int) __asm__("MsSetUseItem");


int TOBtlSetNextAction(int id, int cmd_arg)
{
    int i;
    int cmd = cmd_arg;

    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget == 1) {
        if (g_TOBtlMenuWindowStack[g_BtlActionDepth].h96 >= g_TOBtlMenuWindowStack[g_BtlActionDepth].h94) {
            TOBtlFinishCommand();
            return 1;
        }
        {
            cmd = 0x3115;
            __builtin_memcpy(&g_TOBtlSavedTargetSelection, &toTarget, sizeof(toTarget));
        }
        if (g_TOBtlTwoSelectMode == 0x10000) {
            u8 *buf;
            BattleActionData *com = MsGetComData(g_TOBtlMenuWindowStack[g_BtlActionDepth].commandId, &buf);
            D_00692040[3] = MsGetCommandMP(g_TOBtlMenuWindowStack[g_BtlActionDepth].owner, com);
        }
    }

    {
        int res;
        switch (cmd) {
        case 0xFFFE:
            res = 0xD;
            break;
        case 0xFFFF:
            res = 0xC;
            break;
        default:
            res = TOCheckBtlCommandUse(id, cmd);
            if (res < 0) {
                return 0;
            }
            break;
        }

        if (res == 0xFF) {
            TOBtlFinishCommand();
            return 1;
        }

        if (g_BtlActionDepth >= 0) {
            g_TOBtlMenuWindowStack[g_BtlActionDepth].state = 6;
            g_TOBtlMenuWindowStack[g_BtlActionDepth].selectedItems[g_TOBtlMenuWindowStack[g_BtlActionDepth].selectionIndex] = cmd;
        }
        g_BtlActionDepth++;
        func_002EF0D0(&g_TOBtlMenuWindowStack[g_BtlActionDepth], 0, sizeof(BattleMenuWindow));
        g_TOBtlMenuWindowStack[g_BtlActionDepth].selectedItems[0] = 0xFF;
        g_TOBtlMenuWindowStack[g_BtlActionDepth].owner = id;
        g_TOBtlMenuWindowStack[g_BtlActionDepth].commandId = cmd;
        if (g_BtlActionDepth == 0) {
            g_TOBtlMenuWindowStack[g_BtlActionDepth].h96 = 0;
            g_TOBtlMenuWindowStack[g_BtlActionDepth].h94 = 1;
        } else {
            int prev = g_BtlActionDepth - 1;
            g_TOBtlMenuWindowStack[g_BtlActionDepth].h94 = g_TOBtlMenuWindowStack[prev].h94;
            g_TOBtlMenuWindowStack[g_BtlActionDepth].h96 = g_TOBtlMenuWindowStack[prev].h96;
        }
        g_TOBtlMenuWindowStack[g_BtlActionDepth].state = 1;
        if (res < 0x81) {
            TOBtlSetCommand(g_BtlActionDepth, id, cmd);
        }
        if (res == 0xFE) {
            TOBtlSetTarget(g_BtlActionDepth, id, cmd);
        }
    }
    if (MsGetSaveConfigCursorSave() == 1
        && ((s8 *)g_TOBtlCursorMemorySetFlags)[g_TOBtlActiveChrIdx] == 1
        && (u16)(g_TOBtlMenuWindowStack[1].commandId + 2) >= 2) {
        int idx = g_BtlActionDepth;
        {
            register BattleMenuWindow *r __asm__("$4") = &g_TOBtlMenuWindowStack[idx]; /* DEBT(REG): test the window owner through a0 before restoring the cursor */
            __asm__("" :  : "r"(idx), "r"(r)); /* DEBT(ORDER): materialize the index before computing the window address */
            if (r->owner < 0x12) {
                TOBtlSetDefaultCursorPos();
            }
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
    BattleMenuWindow *rec;
    BattleMenuWindow *prev;

    if (g_BtlActionDepth <= 0) {
        return 0;
    }
    rec = &g_TOBtlMenuWindowStack[g_BtlActionDepth];
    rec->state = 5;
    rec->owner = g_TOBtlActiveChrIdx;
    rec->selectedItems[0] = 0xFF;
    if (rec->commandId == 0x311E) {
        g_TOBtlTwoSelectMode = 0;
    }
    if (rec->commandId == 0x3029) {
        g_TOBtlTwoSelectMode = 0;
    }
    if (rec->isTarget == 1) {
        int idx = g_BtlActionDepth - 1;
        rec->h96 = g_TOBtlMenuWindowStack[idx].h96;
    }
    g_BtlActionDepth--;
    prev = &g_TOBtlMenuWindowStack[g_BtlActionDepth];
    prev->state = 2;
    if (prev->selectionIndex >= prev->selectionCount && prev->selectionIndex > 0) {
        prev->selectionIndex--;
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
    func_002EF0D0(D_00690678, 0, 0x20);
    D_00690698 = 0;
}

extern u32 g_TOBtlTargetSelectedMask;

void TOControlMsSetMenuCommand(void)
{
    int i;
    int cnt;
    int sub;
    u32 mask;

    for (i = 0; i < 3; i++) {
        g_TOBtlPendingCommand.actions[i].commandIds[0] = 0xFF;
        g_TOBtlPendingCommand.actions[i].commandIds[1] = 0xFF;
        g_TOBtlPendingCommand.actions[i].targets = 0;
    }
    cnt = 0;
    sub = 0;
    for (i = 0; i <= g_BtlActionDepth; i++) {
        int h = g_TOBtlMenuWindowStack[i].selectedItems[0];
        if ((u16)h == 0xFFFF) {
            continue;
        }
        if ((u16)h == 0xFFFE) {
            continue;
        }
        if (g_TOBtlMenuWindowStack[i].isTarget == 0) {
            if (sub >= 2) {
                g_TOBtlPendingCommand.actions[cnt].commandIds[0] = g_TOBtlPendingCommand.actions[cnt].commandIds[1];
                sub--;
            }
            g_TOBtlPendingCommand.actions[cnt].commandIds[sub] = h;
            sub++;
        } else {
            g_TOBtlPendingCommand.actions[cnt].targets = g_TOBtlMenuWindowStack[i].targetMask;
            cnt++;
            sub = 0;
        }
    }
    if (g_TOBtlTwoSelectMode == 0x100) {
        BattleMenuWindow *rec = g_TOBtlMenuWindowStack;
        g_TOBtlPendingCommand.actions[0].commandIds[0] = 0x311E;
        g_TOBtlPendingCommand.actions[0].commandIds[1] = rec[2].selectedItems[0];
        g_TOBtlPendingCommand.actions[1].commandIds[0] = rec[2].selectedItems[1];
        cnt = 2;
    }
    if (cnt == 0) {
        cnt = 1;
    }
    g_TOBtlPendingCommand.id = (u8)g_TOBtlMenuWindowStack[0].owner;
    g_TOBtlPendingCommand.actionCount = (u8)cnt;
    MsSetMenuCommand(&g_TOBtlPendingCommand);
    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget == 0) {
        mask = 1 << g_TOBtlMenuWindowStack[g_BtlActionDepth].owner;
    } else {
        mask = g_TOBtlTargetSelectedMask;
    }
    if (g_TOBtlPendingCommand.actions[0].commandIds[1] == 0xFF) {
        TOBtlCtrlCtbWindow((s16)g_TOBtlPendingCommand.actions[0].commandIds[0], mask);
    } else {
        TOBtlCtrlCtbWindow((s16)g_TOBtlPendingCommand.actions[0].commandIds[1], mask);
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

void TOMakeClampedRect(U3Rect *r, int x, int y, int w, int h)
{
    r->x1 = x + w;
    r->x0 = x;
    r->y0 = y;
    r->y1 = y + h;
    r->x0 = (r->x0 > 0x1FF) ? 0x1FF : (r->x0 >= 0) ? r->x0 : 0;
    r->y0 = (r->y0 > 0x19F) ? 0x19F : (r->y0 >= 0) ? r->y0 : 0;
    r->x1 = (r->x1 > 0x1FF) ? 0x1FF : (r->x1 >= 0) ? r->x1 : 0;
    r->y1 = (r->y1 > 0x19F) ? 0x19F : (r->y1 >= 0) ? r->y1 : 0;
}

void func_002156B0(s16 v)
{
    D_003249A8 = v;
}

void TOBtlSetStatusWinDisp(s8 v)
{
    D_003249AA = v;
}

int MsGetCommandUse(int, int);
int MsCheckUseCommand(int, BattleActionData *, int);
int TOCheckBtlCommandUse(int owner, int item)
{
    struct { u8 *text; int count; } output;
    BattleActionData *cmd;
    int kind;
    if (item == 0xFE) {
        return 0;
    }
    if (item == 0xFF) {
        return -2;
    }
    cmd = MsGetComData(item, &output.text);
    if (MsGetCommandUse(owner, item) == 1) {
        return -1;
    }
    if (MsCheckUseCommand(owner, cmd, g_TOBtlReservedMp) == -1) {
        return -2;
    }
    kind = cmd->menuFlags & 0xF8;
    if (kind == 8 || kind == 16) {
        TOGetSaveWindow(owner, cmd->submenu, &output.count);
        if (output.count == 0) {
            return kind != 8 ? -3 : -4;
        }
        return cmd->submenu;
    }
    if (cmd->targeting & 1) {
        return 0xFE;
    }
    return g_TOBtlTwoSelectMode == 0x100 ? 0xFE : 0xFF;
}

s32 TOCheckBtlCommandTarget(s32 a, s32 b) {
    s32 temp_3;

    __asm__("" : : : "memory"); /* DEBT(ORDER): keep setup calls after the entry barrier */
    TOBtlInitTargetWork(a, b);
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
        temp_3 = toTarget.participantMask & toTarget.cursorMask & toTarget.event0Mask;
        toTarget.allyCount = 1;
        toTarget.cursor = 0;
        toTarget.allyGroups[0] = temp_3;
        toTarget.selectedMask = temp_3;
        toTarget.selectedId = 0xFF;
    }
    return 1;
}

u16 *TOGetSaveWindow(int id, int mode, s32 *out)
{
    s32 n = 0;
    u16 *buf = MsGetSaveWindow(id, mode, &n);

    switch (mode) {
    case 6:
    case 17:
    case 20:
        *out = n;
        break;
    case 7:
    case 15:
        for (; n > 0 && buf[n - 1] == 0xFF; n--) {
        }
        *out = n;
        if (*out <= 0) {
            *out = 1;
        }
        break;
    default:
        for (; n > 0 && buf[n - 1] == 0xFF; n--) {
        }
        *out = n;
        break;
    }
    return buf;
}


void TOBtlSetCommand(int idx, int a1, int cmd)
{
    BattleMenuWindow *r = &g_TOBtlMenuWindowStack[idx];

    r->isTarget = 0;
    switch (cmd) {
    case 0xFE:
        r->selectionIndex = 0;
        r->kind = 0;
        r->selectionCount = 1;
        break;
    case 0xFFFE:
        r->kind = 0xD;
        r->selectionCount = 1;
        r->selectionIndex = 0;
        break;
    case 0xFFFF:
        r->kind = 0xC;
        r->selectionCount = 1;
        r->selectionIndex = 0;
        break;
    default:
        {
            u8 *buf;
            BattleActionData *com = MsGetComData(cmd, &buf);
            BattleMenuWindow *r2 = &g_TOBtlMenuWindowStack[idx];
            BattleMenuWindow *cur = &g_TOBtlMenuWindowStack[g_BtlActionDepth];

            r2->kind = com->submenu;
            r2->selectionIndex = 0;
            r2->selectionCount = 1;
            if (*(volatile u16 *)&cur->commandId == 0x311E) { /* DEBT(ORDER): reload commandId after writing selectionCount */
                g_TOBtlTwoSelectMode = 0x100;
                cur->selectionCount = 2;
            }
            if (cur->commandId == 0x3029) {
                g_TOBtlTwoSelectMode = 0x10000;
                cur->h94 = 2;
            }
        }
        break;
    }
    {
        BattleMenuWindow *r3 = &g_TOBtlMenuWindowStack[idx];
        TOBtlSetWindowItems(r3, r3->kind);
        TOBtlSetWindowLayout(r3);
        TOBtlSetCallback(r3);
    }
}

void TOBtlSetTarget(int i, int a, int b)
{
    BattleMenuWindow *r = &g_TOBtlMenuWindowStack[i];

    r->isTarget = 1;
    TOCheckBtlCommandTarget(a, b);
    r->cursor = toTarget.cursor;
    r->targetMask = toTarget.selectedMask;
    r->h96++;
    TOBtlSetTargetCallback(r);
}

void TOBtlSetWindowItems(BattleMenuWindow *o, int b)
{
    o->items = TOGetSaveWindow(o->owner, b, &o->count);
    o->draw = TOBtlPadScrollNop;
}

void TOBtlScanCommandWH(BattleMenuWindow *o)
{
    s16 w0;
    s16 h0;
    s16 w1;
    s16 h1;
    u8 *strBase;
    s32 cnt;
    register int maxW __asm__("$21") = 0; /* DEBT(REG): retain the maximum label width in s5 across text measurements */
    register int i __asm__("$20"); /* DEBT(REG): share s4 between the item and field loops */

    for (i = 0; i < o->count; i++) {
        s16 cmd = o->items[i];
        BattleActionData *com;

        if (cmd == 0xFF) {
            continue;
        }
        com = MsGetComData(cmd, &strBase);
        if ((com->menuFlags & 0xF8) == 8) {
            TOGetSaveWindow(o->owner, com->submenu, &cnt);
            if (cnt == 0) {
                continue;
            }
        }
        _TOGetMessageWH(-1, strBase + com->name.parts[0].offset, &w0, &h0, 0, 0);
        if (maxW < w0) {
            maxW = w0;
        }
    }
    w0 = maxW;
    i = 0;
    if (o->nfields > 0) {
        int cond;
        do {
            u16 entry = o->fields[i];
            int param = entry & 0xFF;

            switch (entry >> 8) {
            case 3:
                w0 += 12;
                break;
            case 2:
            case 4: {
                int t = (u16)w0 + param * 12;
                w0 = t + 5;
                break;
            }
            case 1:
            case 7:
                w0 += 20;
                break;
            case 17: {
                u16 x;
                u16 t;
                i = 0;
                if (o->nlabels > 0) {
                    do {
                        _TOGetMessageWH(-1, o->label[i], &w1, &h1, 0, 0);
                        t = w1;
                    } while (++i < (cond = o->nlabels));
                } else {
                    t = w1;
                }
                x = w0;
                w0 = x + t;
                break;
            }
            case 5:
            case 6:
            case 18:
                w0 += param * 12;
                break;
            }
            i++;
            cond = i < o->nfields;
        } while (cond);
    }
    {
        int finalW = w0;
        o->nameWidth = maxW;
        o->colWidth = finalW;
        o->h64 = 18;
    }
}

void TOBtlPadScrollDown(BattleMenuWindow *o);
void TOBtlPadScrollUp(BattleMenuWindow *o);

void _TOBtlGetMainPad(BattleMenuWindow *wk)
{
    s32 winCnt;
    s16 oldCur;

    if (g_TOBtlActiveChrMask == 0) {
        return;
    }
    if (wk->draw != TOBtlPadScrollNop) {
        return;
    }

    if (D_003238D0.h14 & 0x10) {
        int skip = MsMenuGetChrSkipCommand(wk->owner);
        if (skip != 0) {
            g_TOBtlPendingCommand.id = wk->owner;
            g_TOBtlPendingCommand.actionCount = 1;
            g_TOBtlPendingCommand.actions[0].commandIds[0] = skip;
            g_TOBtlPendingCommand.actions[0].commandIds[1] = 0xFF;
            g_TOBtlTargetSelectedMask = 1 << wk->owner;
            g_TOBtlPendingCommand.actions[0].targets = 1 << wk->owner;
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

    if (D_003238D0.h14 & 4) {
        if (MsGetSaveChrSummon(wk->owner) != 0) {
            SndPlayClick(3);
            return;
        }
        if (TOBtlSetNextAction(wk->owner, 0x3002) == 1) {
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
        return;
    }

    if (D_003238D0.h14 & 0x8000) {
        if (MsCheckLeftWindow(wk->owner) > 0) {
            TOBtlSetNextAction(wk->owner, 0xFFFF);
            SndPlayClick(1);
            return;
        }
    }

    if (D_003238D0.h14 & 0x2000) {
        TOGetSaveWindow(wk->owner, 0xD, &winCnt);
        if (winCnt == 0) {
            SndPlayClick(3);
            return;
        }
        TOBtlSetNextAction(wk->owner, 0xFFFE);
        SndPlayClick(1);
        return;
    }

    oldCur = wk->cursor;
    if (D_003238D0.h16 & 0x1000) {
        wk->cursor -= wk->cols;
    }
    if (D_003238D0.h16 & 0x4000) {
        wk->cursor += wk->cols;
    }
    if (wk->cursor < 0) {
        wk->cursor += wk->cols;
    }
    if (wk->cursor >= wk->h44) {
        if (wk->cursor / wk->cols > (wk->h44 - 1) / wk->cols) {
            wk->cursor -= wk->cols;
        } else {
            wk->cursor = wk->h44 - 1;
        }
    }

    wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
    wk->selectedRows[wk->selectionIndex] = wk->cursor;

    if (D_003238D0.h14 & 0x40) {
        if (wk->selectionIndex > 0) {
            wk->selectedItems[wk->selectionIndex] = 0xFF;
            wk->selectedRows[wk->selectionIndex] = 0xFF;
            wk->selectionIndex--;
            wk->cursor = wk->selectedRows[wk->selectionIndex];
            wk->h1E = wk->selectedItems[wk->selectionIndex];
            MsSetUseItem(0);
            SndPlayClick(4);
            return;
        }
        if (g_BtlActionDepth > 0) {
            TOBtlSetPrevAction();
            wk->state++;
            SndPlayClick(4);
            return;
        }
        return;
    }

    if (D_003238D0.h14 & 0x20) {
        if (TOCheckBtlCommandUse(wk->owner, wk->selectedItems[wk->selectionIndex]) < 0) {
            SndPlayClick(3);
            return;
        }
        wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
        wk->selectedRows[wk->selectionIndex] = wk->cursor;
        wk->selectionIndex++;
        if (wk->selectionIndex < wk->selectionCount) {
            _int_MsSetUseItem(wk->selectedItems[0]);
            SndPlayClick(1);
            return;
        }
        if (TOBtlSetNextAction(wk->owner, wk->items[wk->cursor]) == 1) {
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
        return;
    }

    if (wk->cursor < wk->top) {
        wk->top -= wk->cols;
        wk->draw = TOBtlPadScrollDown;
    }
    if (wk->cursor >= wk->top + wk->rows * wk->cols) {
        wk->top += wk->cols;
        wk->draw = TOBtlPadScrollUp;
    }
    if (wk->rows * wk->cols < wk->h44) {
        winCnt = ((wk->h44 + wk->cols - 1) / wk->cols - wk->rows) * wk->cols;
        wk->top = (wk->top > winCnt) ? winCnt : (wk->top < 0 ? 0 : wk->top);
    } else {
        wk->top = 0;
    }

    if (wk->cursor != oldCur) {
        wk->h1E = wk->items[wk->cursor];
        wk->selectedRows[wk->selectionIndex] = wk->cursor;
        wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
        SndPlayClick(1);
    }
}

void _TOBtlGetStdPad(BattleMenuWindow *wk)
{
    s32 winCnt;
    s16 oldCur;

    if (g_TOBtlActiveChrMask == 0) {
        return;
    }
    if (wk->draw != TOBtlPadScrollNop) {
        return;
    }

    if (g_BtlActionDepth == 0 && (D_003238D0.h14 & 0x10)) {
        int skip = MsMenuGetChrSkipCommand(wk->owner);
        if (skip != 0) {
            SndPlayClick(1);
            g_TOBtlPendingCommand.id = wk->owner;
            g_TOBtlPendingCommand.actionCount = 1;
            g_TOBtlPendingCommand.actions[0].commandIds[0] = skip;
            g_TOBtlPendingCommand.actions[0].commandIds[1] = 0xFF;
            g_TOBtlTargetSelectedMask = 1 << wk->owner;
            g_TOBtlPendingCommand.actions[0].targets = 1 << wk->owner;
            MsSetBtlCommand(&g_TOBtlPendingCommand, 0, 0);
            TOClearBtlActiveChr(g_TOBtlActiveChrIdx);
            TOBtlCloseHelpWin();
            TOSeqInitAllScene(2);
            g_TOBtlActiveChrIdx = 0xFF;
            return;
        }
        SndPlayClick(3);
    }

    if (D_003238D0.h14 & 4) {
        if (g_BtlActionDepth != 0) {
            SndPlayClick(3);
            return;
        }
        if (MsGetSaveChrSummon(wk->owner) != 0) {
            SndPlayClick(3);
            return;
        }
        if (TOBtlSetNextAction(wk->owner, 0x3002) == 1) {
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
        return;
    }

    if (g_BtlActionDepth == 0) {
        if (D_003238D0.h14 & 0x8000) {
            if (MsCheckLeftWindow(wk->owner) > 0) {
                TOBtlSetNextAction(wk->owner, 0xFFFF);
                SndPlayClick(1);
                return;
            }
        }
        if (D_003238D0.h14 & 0x2000) {
            TOGetSaveWindow(wk->owner, 0xD, &winCnt);
            if (winCnt == 0) {
                SndPlayClick(3);
                return;
            }
            TOBtlSetNextAction(wk->owner, 0xFFFE);
            SndPlayClick(1);
            return;
        }
    }

    oldCur = wk->cursor;
    if ((D_003238D0.h12 & 0x9000) != 0x9000
        && (D_003238D0.h12 & 0x3000) != 0x3000
        && (D_003238D0.h12 & 0xC000) != 0xC000
        && (D_003238D0.h12 & 0x6000) != 0x6000) {
        if (D_003238D0.h16 == 0x1000) {
            wk->cursor -= wk->cols;
        }
        if (D_003238D0.h16 == 0x4000) {
            wk->cursor += wk->cols;
        }
        if (D_003238D0.h16 == 0x8000) {
            wk->cursor--;
        }
        if (D_003238D0.h16 == 0x2000) {
            wk->cursor++;
        }
        if (D_003238D0.h16 == 0x1000 || D_003238D0.h16 == 0x4000) {
            if (wk->cursor < 0) {
                wk->cursor += wk->cols;
            }
            if (wk->cursor >= wk->h44) {
                if (wk->cursor / wk->cols > (wk->h44 - 1) / wk->cols) {
                    wk->cursor -= wk->cols;
                } else {
                    wk->cursor = wk->h44 - 1;
                }
            }
        }
        if (D_003238D0.h16 == 0x8000 || D_003238D0.h16 == 0x2000) {
            if (wk->cursor < 0) {
                wk->cursor = 0;
            }
            if (wk->cursor >= wk->h44) {
                wk->cursor = wk->h44 - 1;
            }
        }
    }

    wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
    wk->selectedRows[wk->selectionIndex] = wk->cursor;

    if (D_003238D0.h14 & 0x40) {
        if (wk->selectionIndex > 0) {
            wk->selectedItems[wk->selectionIndex] = 0xFF;
            wk->selectedRows[wk->selectionIndex] = 0xFF;
            wk->selectionIndex--;
            wk->cursor = wk->selectedRows[wk->selectionIndex];
            wk->h1E = wk->selectedItems[wk->selectionIndex];
            MsSetUseItem(0);
            SndPlayClick(4);
            return;
        }
        if (g_BtlActionDepth > 0) {
            TOBtlSetPrevAction();
            wk->state++;
            SndPlayClick(4);
            return;
        }
        return;
    }

    if (D_003238D0.h14 & 0x20) {
        if (TOCheckBtlCommandUse(wk->owner, wk->selectedItems[wk->selectionIndex]) < 0) {
            SndPlayClick(3);
            return;
        }
        wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
        wk->selectedRows[wk->selectionIndex] = wk->cursor;
        wk->selectionIndex++;
        if (wk->selectionIndex < wk->selectionCount) {
            _int_MsSetUseItem(wk->selectedItems[0]);
            SndPlayClick(1);
            return;
        }
        if (TOBtlSetNextAction(wk->owner, wk->items[wk->cursor]) == 1) {
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
        return;
    }

    if (wk->cursor < wk->top) {
        wk->top -= wk->cols;
        wk->draw = TOBtlPadScrollDown;
    }
    if (wk->cursor >= wk->top + wk->rows * wk->cols) {
        wk->top += wk->cols;
        wk->draw = TOBtlPadScrollUp;
    }
    if (wk->rows * wk->cols < wk->h44) {
        winCnt = ((wk->h44 + wk->cols - 1) / wk->cols - wk->rows) * wk->cols;
        wk->top = (wk->top > winCnt) ? winCnt : (wk->top < 0 ? 0 : wk->top);
    } else {
        wk->top = 0;
    }

    if (wk->cursor != oldCur) {
        wk->h1E = wk->items[wk->cursor];
        wk->selectedRows[wk->selectionIndex] = wk->cursor;
        wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
        SndPlayClick(1);
    }
}

void _TOGetPadStatusPrepare(BattleMenuWindow *wk)
{
    s16 oldCur;

    if (g_TOBtlActiveChrMask == 0) {
        return;
    }
    if (wk->draw != TOBtlPadScrollNop) {
        return;
    }

    if (D_003238D0.h14 & 0x40) {
        if (wk->selectionIndex > 0) {
            wk->selectedItems[wk->selectionIndex] = 0xFF;
            wk->selectedRows[wk->selectionIndex] = 0xFF;
            wk->selectionIndex--;
            wk->cursor = wk->selectedRows[wk->selectionIndex];
            wk->h1E = wk->selectedItems[wk->selectionIndex];
            MsSetUseItem(0);
            SndPlayClick(4);
            return;
        }
        if (g_BtlActionDepth > 0) {
            TOBtlSetPrevAction();
            wk->state++;
            SndPlayClick(4);
            return;
        }
        return;
    }

    if (D_003238D0.h14 & 0x20) {
        if (TOCheckBtlCommandUse(wk->owner, wk->items[wk->cursor]) < 0) {
            SndPlayClick(3);
            return;
        }
        wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
        wk->selectedRows[wk->selectionIndex] = wk->cursor;
        wk->selectionIndex++;
        if (wk->selectionIndex < wk->selectionCount) {
            _int_MsSetUseItem(wk->selectedItems[0]);
            SndPlayClick(1);
            return;
        }
        if (TOBtlSetNextAction(wk->owner, wk->items[wk->cursor]) == 1) {
            SndPlayClick(1);
            return;
        }
        SndPlayClick(3);
        return;
    }

    if (D_003238D0.h14 & 4) {
        SndPlayClick(3);
        return;
    }

    oldCur = wk->cursor;
    if ((D_003238D0.h12 & 0x9000) != 0x9000
        && (D_003238D0.h12 & 0x3000) != 0x3000
        && (D_003238D0.h12 & 0xC000) != 0xC000
        && (D_003238D0.h12 & 0x6000) != 0x6000) {
        if (D_003238D0.h16 == 0x1000) {
            wk->cursor -= wk->cols;
        }
        if (D_003238D0.h16 == 0x4000) {
            wk->cursor += wk->cols;
        }
        if (D_003238D0.h16 == 0x8000) {
            wk->cursor--;
        }
        if (D_003238D0.h16 == 0x2000) {
            wk->cursor++;
        }
        if (D_003238D0.h16 == 0x1000 || D_003238D0.h16 == 0x4000) {
            if (wk->cursor < 0) {
                wk->cursor += wk->cols;
            }
            if (wk->cursor >= wk->h44) {
                if (wk->cursor / wk->cols > (wk->h44 - 1) / wk->cols) {
                    wk->cursor -= wk->cols;
                } else {
                    wk->cursor = wk->h44 - 1;
                }
            }
        }
        if (D_003238D0.h16 == 0x8000 || D_003238D0.h16 == 0x2000) {
            if (wk->cursor < 0) {
                wk->cursor = 0;
            }
            if (wk->cursor >= wk->h44) {
                wk->cursor = wk->h44 - 1;
            }
        }
    }

    wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
    wk->selectedRows[wk->selectionIndex] = wk->cursor;

    if (wk->cursor < wk->top) {
        wk->top -= wk->cols;
        wk->draw = TOBtlPadScrollDown;
    }
    if (wk->cursor >= wk->top + wk->rows * wk->cols) {
        wk->top += wk->cols;
        wk->draw = TOBtlPadScrollUp;
    }
    if (wk->rows * wk->cols < wk->h44) {
        int maxTop = ((wk->h44 + wk->cols - 1) / wk->cols - wk->rows) * wk->cols;
        wk->top = (wk->top > maxTop) ? maxTop : (wk->top < 0 ? 0 : wk->top);
    } else {
        wk->top = 0;
    }

    if (wk->cursor != oldCur) {
        wk->h1E = wk->items[wk->cursor];
        SndPlayClick(1);
    }
}

void func_00216EE8(void) {
}

void func_00216EF0(void) {
}

void _TOBtlDrawTargetCursor(void)
{
    s32 x;
    s32 y;
    int i;

    for (i = 0; i < 28; i++) {
        if ((toTarget.selectedMask >> i) & 1) {
            MsGetChrTargetPos(i, &x, &y);
            TOMkpSetEnvWindowSheet();
            if (i < 20) {
                TOMakePktShapeCursor(4, x, y);
            } else {
                TOMakePktShapeCursor(5, x, y);
            }
        }
    }
}
