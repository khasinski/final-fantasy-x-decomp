/* tu_254 0x22b9f8-0x22ce70: high; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

void TkMenuDrawMenuAbility(int id, int x, int y, int a);
void TkMn2DrawMenuWeapon(int id, int x, int y, int a);
void TkMn2DrawScissorWipeY(int a, int b, int c, int d);
extern s32 g_TkMenuEquipKeptHP[];
extern s32 g_TkMenuEquipKeptMP[];
extern s32 g_TkMenuEquipFadeStep;

void TkMenuEquipLoadLayout(void)
{
    TkMn2SeqGetRect(g_TkMenuEquipSeqRectSomojiplt, g_TkMenuEquipFrameRectA);
    TkMn2SeqGetPos(g_TkMenuEquipSeqPosSobiplt, g_TkMenuEquipListPos);
    TkMn2SeqGetRect(g_TkMenuEquipSeqRectSomojiplt2, g_TkMenuEquipFrameRectB);
    TkMn2SeqGetPos(g_TkMenuEquipSeqPosSoabplt, g_TkMenuEquipAbilityPos);
    TkMn2SeqGetRect(g_TkMenuEquipSeqRectSoscrol, g_TkMenuEquipScrollBarRect);
}

void MenuWeapon_BuildKindList(int a, int b)
{
    TkMn2BuildItemList_thunk(0x14);
    g_TkMenuWeaponKindCount = TkMn2GetListMax();
}

void MenuEquip_DrawWeaponAbilities(void)
{
    s32 buf;
    int i;
    SaveEquipment *w;
    int x;
    int y;

    if (g_TkMenuEquipAbilityGear != 0xFF) {
        i = 0;
        w = MsGetSaveWeapon(g_TkMenuEquipAbilityGear, &buf);
        x = g_TkMenuEquipAbilityPos[0];
        y = g_TkMenuEquipAbilityPos[1];
        for (; i < w->slots; i++, y += 0x20) {
            TkMn2DrawShapeByKind(x, y, 0x10);
            TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
        }
        x = g_TkMenuEquipAbilityPos[0];
        y = g_TkMenuEquipAbilityPos[1];
        for (i = 0; i < 4; i++, y += 0x20) {
            int id = w->abilities[i];

            if (id != 0 && id != 0xFF) {
                TkMenuDrawMenuAbility(id, x, y, 0);
            }
        }
    }
}

void TkMenuEquip_DrawCursor(void)
{
    s16 v[2];

    if (g_TkMenuEquipFade >= 0x1000) {
        TkMn2GetStatusWeaponMesPos(v, g_TkMenuEquipIsArmor);
        TkMn2DrawHandCursor(v[0], v[1], g_TkMenuEquipListOpen);
    }
}

void MenuWeapon_DrawRow(Task *t, int x, int y, int i, int b)
{
    s32 buf;

    if (b == 0) {
        y -= t->transition / 128;
    }
    if (i >= 0 && i < (u16)t->itemCount) {
        SysEntry *e = SYS_TBL;

        e += i;
        TkMn2DrawShapeByKind(x, y, 0);
        TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
        if (e->h0 != 0) {
            MsGetSaveWeapon(e->h0, &buf);
            TkMn2DrawMenuWeapon(e->h0, x, y, 0);
        }
    }
}

void MenuWeapon_DrawListCursor(Task *o, int a1, int a2) { TkMn2DrawHandCursor(a1, a2 + ((o->selection - o->firstRow) << 5), 0); }

void MenuWeapon_DrawRows(int a, int b, int c, int x, int y)
{
    int i;

    x += g_TkMenuEquipListPos[0];
    y += g_TkMenuEquipListPos[1];
    for (i = -1; i < 6; i++) {
        MenuWeapon_DrawRow((Task *)a, x, y, i + c, b);
        TkMn2DrawKickSyncPacket2_int();
        y += 0x20;
    }
}

void MenuWeapon_DrawList(Task *t)
{
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    if (t->firstRow == t->targetRow) {
        TkMn2DrawScissorWipeY(g_TkMenuEquipListPos[1], 0xA0, 0, t->transition);
        MenuWeapon_DrawRows((int)t, 0, t->firstRow, 0, -0x20);
    } else {
        TkMn2DrawScissorWipeY(g_TkMenuEquipListPos[1], 0xA0, 1, t->transition);
        MenuWeapon_DrawRows((int)t, 1, t->firstRow, 0, -0x20);
        TkMn2DrawScissorWipeY(g_TkMenuEquipListPos[1], 0xA0, 2, t->transition);
        MenuWeapon_DrawRows((int)t, 2, t->targetRow, 0, (-(t->transition * 0xA0)) / 4096 - 0x20);
    }
    TkMn2DrawScissorClear();
    MenuWeapon_DrawListCursor(t, g_TkMenuEquipListPos[0] + 0xC, g_TkMenuEquipListPos[1] + 1);
    TkMn2DrawVertBar(g_TkMenuEquipScrollBarRect[0], g_TkMenuEquipScrollBarRect[1], g_TkMenuEquipScrollBarRect[2], g_TkMenuEquipScrollBarRect[3], t->firstRow, t->extent, (u16)t->itemCount);
    TkMn2DrawKickSyncPacket();
}

int MenuEquip_WeaponWindowCanClose(Task *window) { return 1; }

void MenuEquip_WeaponWindowInit(Task *o) { o->state = 0; }

int MenuEquip_WeaponSelectionCheck(Task *window, int index, int action) { return 1; }

void MenuEquip_OpenWeaponWindow(int a, int b)
{
    Task *t = TkMenuMainAllocWindow();

    MenuWeapon_BuildKindList(a, b);
    t->owner = 2;
    t->layer = 1;
    t->requiredSelections = 1;
    t->update = TkMenuCtrlSelFileWindow;
    t->draw = MenuWeapon_DrawList;
    t->canClose = MenuEquip_WeaponWindowCanClose;
    t->control.check = MenuEquip_WeaponSelectionCheck;
    t->onRegister = MenuEquip_WeaponWindowInit;
    t->itemCount = g_TkMenuWeaponKindCount;
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->group = 3;
    t->extent = 5;
    t->x = 0x1D;
    t->y = 0x32;
    t->playSound = 0;
    TkMenuMainRegistWindow(t);
    g_TkMenuEquipWeaponWindow = t;
}

void TkMenuEquipClearWindow(void)
{
    if (g_TkMenuEquipWeaponWindow != 0) {
        g_TkMenuEquipWeaponWindow->selectionStep = 0;
        g_TkMenuEquipWeaponWindow->state = 0;
    }
}

void TkMenuEquipCloseWindow(void)
{
    if (g_TkMenuEquipWeaponWindow != 0) {
        g_TkMenuEquipWeaponWindow->closeRequested = 1;
        g_TkMenuEquipWeaponWindow = 0;
    }
}

s32 MenuEquip_IsArmorMode(void)
{
    return g_TkMenuEquipIsArmor != 0;
}

void MenuEquip_PickItem(void)
{
    SysEntry *e = SYS_TBL;

    e += g_TkMenuEquipWeaponWindow->selection;
    if (e->h0 != 0) {
        g_TkMenuEquipAbilityGear = e->h0;
    } else {
        g_TkMenuEquipAbilityGear = 0xFF;
    }
}

int AtelGetTotalActorNumber2(void);
int MsGetSaveChrWeaponModel(int);
int MsGetSaveChrArmorModel(int);

int TkMn2ArmsRefreshArms(int *stp)
{
    int ret = 0;
    EvGameState *prevCtrl = AtelChangeCurrentCtrl(0);
    int total = AtelGetTotalActorNumber2();
    int st = *stp;

again:
    switch (st) {
    case 0:
        g_TkMn2ArmsRefreshIndex = -1;
        /* fallthrough */
    case 1:
        *stp = 9;
        /* fallthrough */
    case 9:
        g_TkMn2ArmsRefreshIndex++;
        if (g_TkMn2ArmsRefreshIndex < total) {
            Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
            int id = AtelGetBoundPcId(w);
            register int ok __asm__("$5") = 0; /* DEBT(REG): keep the eligibility flag in a1 and actor ID in a0. */
            if (w->bindingType == ATEL_BIND_CHARACTER && w->character != 0) {
                ok = (u32)id < 7;
            }
            if (ok) {
                *stp = 2;
                st = 2;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            } else {
                st = 9;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        } else {
            st = 10;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 2:
        st = 3;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 3: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        int id = AtelGetBoundPcId(w);
        if (w->attachmentMask & 1) {
            if (g_TkMenuEquipCharWeaponIds[id] != TkMenuGetWeapon(id)) {
                if (w->attachments.bindings.parts.characters[0] != 0) {
                    TkCh_Dispose(w->attachments.bindings.parts.characters[0]);
                }
                ChN_DataDispose(w->attachments.modelIds[0], 0);
                w->attachments.bindings.parts.characters[0] = 0;
                w->attachments.modelIds[0] = MsGetSaveChrWeaponModel(id);
                Ch_DataRead(w->attachments.modelIds[0]);
                *stp = 4;
                goto case_4; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            st = 6;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        st = 6;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 4:
    case_4: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        if (Ch_DataReadSync(w->attachments.modelIds[0]) == 1) {
            break;
        }
        st = 5;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 5: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        Chr *ch = TkCh_Allocate(w->attachments.modelIds[0]);
        w->attachments.bindings.parts.characters[0] = ch;
        Ch_SoundSetId(ch, 0xF);
        TkCh_BindToElem(w->bindingId, w->attachments.bindings.parts.characters[0], w->character, w->attachments.bindings.parts.elementIds[0], 0);
        Ch_EnClip(w->attachments.bindings.parts.characters[0], w->attachments.clipFlags[0].enabled);
        Ch_Vu1SetClipmode(w->attachments.bindings.parts.characters[0], w->attachments.clipFlags[0].mode);
        st = 6;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 6: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        int id = AtelGetBoundPcId(w);
        if (w->attachmentMask & 2) {
            if (g_TkMenuEquipCharArmorIds[id] != TkMenuGetArmor(id)) {
                if (w->attachments.bindings.parts.characters[1] != 0) {
                    TkCh_Dispose(w->attachments.bindings.parts.characters[1]);
                }
                if (w->attachments.modelIds[1] != 0) {
                    ChN_DataDispose(w->attachments.modelIds[1], 0);
                }
                w->attachments.bindings.parts.characters[1] = 0;
                w->attachments.modelIds[1] = MsGetSaveChrArmorModel(id);
                if (w->attachments.modelIds[1] != 0) {
                    Ch_DataRead(w->attachments.modelIds[1]);
                    *stp = 7;
                    break;
                }
                st = 9;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            st = 9;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        st = 9;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 7: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        if (Ch_DataReadSync(w->attachments.modelIds[1]) == 1) {
            break;
        }
        st = 8;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 8: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        Chr *ch = TkCh_Allocate(w->attachments.modelIds[1]);
        w->attachments.bindings.parts.characters[1] = ch;
        Ch_SoundSetId(ch, 0xF);
        TkCh_BindToElem(w->bindingId, w->attachments.bindings.parts.characters[1], w->character, w->attachments.bindings.parts.elementIds[1], 1);
        Ch_EnClip(w->attachments.bindings.parts.characters[1], w->attachments.clipFlags[1].enabled);
        Ch_Vu1SetClipmode(w->attachments.bindings.parts.characters[1], w->attachments.clipFlags[1].mode);
        st = 9;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 10:
        ret = 1;
        break;
    }
    AtelSetCurrentCtrl(prevCtrl);
    return ret;
}

extern int g_TkMenuEquipOldGear;
extern char g_TkMenuEquipKeepHpFmt[];
extern char g_TkMenuEquipNowHpFmt[];
extern char g_TkMenuEquipMaskFmt[];
extern char g_TkMenuEquipNoWindowMsg[];
extern char g_TkMenuEquipModelQueueName[];
int AtelCheckCallbackQue(int);
void TkMenuRestartSubCmdWindow2(void);
u8 *TkMenuMainHelp(int);
void TkMenuSetHelpMessage(u8 *);
int TkMenuGetPlayerListMax(void);
int TkMenuGetPlayerSwitchEnabled(void);
void TkMenuSetPrevPlayer(void);
void TkMenuSetNextPlayer(void);
void TkMenuSetHP(int, int);
void TkMenuSetMP(int, int);
Task *TOMenuGetYesNoWindow(void);
void TOMenuCloseYesNoWindow(void);
void TkMsSetSaveParamAll(void);
void TkMenuMainSleepMenu(int);

void TkMenuCtrlEquip(Task *t)
{
    int pad0;
    int padTrg;
    int padRep;
    int *stp;
    int st;

    pad0 = TOMenuGetControlPad();
    padRep = TOMenuGetControlPadRep();
    padTrg = TOMenuGetControlPadTrg();
    Menu_CursorEase(0, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    g_TkMenuEquipFade += g_TkMenuEquipFadeStep;
    if (g_TkMenuEquipFade > 0x1000) {
        g_TkMenuEquipFade = 0x1000;
    }
    if (g_TkMenuEquipFade < 0) {
        g_TkMenuEquipFade = 0;
    }
    st = t->control.step;
    stp = &t->control.step;
again:
    switch (st) {
    case 0:
        if (g_TkMenuEquipIsArmor != 0) {
            g_TkMenuEquipAbilityGear = TkMenuGetArmor(TkMenuGetCurrentPlayer());
        } else {
            g_TkMenuEquipAbilityGear = TkMenuGetWeapon(TkMenuGetCurrentPlayer());
        }
        st = 1;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 1:
        if (g_TkMenuEquipFade < 0x1000) {
            break;
        }
        *stp = 2;
        break;
    case 2:
        if (AtelCheckCallbackQue(0) != 0) {
            break;
        }
        *stp = 3;
        st = 3;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 4:
        TkMenuRestartSubCmdWindow2();
        *stp = 5;
        break;
    case 3:
        *stp = 5;
        break;
    case 5:
        *stp = 6;
        break;
    case 7:
        TkMenuSetHelpMessage(TkMenuMainHelp(2));
        *stp = 8;
        break;
    case 6:
        *stp = 8;
        break;
    case 8:
        *stp = 9;
        break;
    case 9:
        *stp = 10;
        break;
    case 10:
        if (g_TkMenuEquipIsArmor != 0) {
            g_TkMenuEquipAbilityGear = TkMenuGetArmor(TkMenuGetCurrentPlayer());
        } else {
            g_TkMenuEquipAbilityGear = TkMenuGetWeapon(TkMenuGetCurrentPlayer());
        }
        if (padTrg & 0x40) {
            PLAY_SE(0x80000004);
            *stp = 13;
            break;
        }
        if (padTrg & 0x20) {
            PLAY_SE(0x80000001);
            *stp = 11;
            break;
        }
        if (padRep & 0x5000) {
            PLAY_SE(0x80000001);
            g_TkMenuEquipIsArmor = (g_TkMenuEquipIsArmor == 0);
            break;
        }
        if (TkMenuGetPlayerListMax() < 2) {
            break;
        }
        if (TkMenuGetPlayerSwitchEnabled() == 0) {
            break;
        }
        if ((padRep & 4) && pad0 == 4) {
            SndSepPlaySimple(0x80000004);
            TkMenuSetPrevPlayer();
            break;
        }
        if ((padRep & 8) && pad0 == 8) {
            SndSepPlaySimple(0x80000004);
            TkMenuSetNextPlayer();
            break;
        }
        break;
    case 11:
        *stp = 12;
        /* fallthrough */
    case 12:
        *stp = 15;
        break;
    case 13:
        *stp = 14;
        break;
    case 14:
        *stp = 28;
        break;
    case 15: {
        int type = MenuEquip_IsArmorMode();
        MenuEquip_OpenWeaponWindow(TkMenuGetCurrentPlayer(), type);
        g_TkMenuEquipListOpen = 1;
        *stp = 17;
        break;
    }
    case 16:
        TkMenuEquipClearWindow();
        *stp = 17;
        break;
    case 17:
        *stp = 18;
        break;
    case 18:
        *stp = 19;
        break;
    case 19:
        MenuEquip_PickItem();
        if (g_TkMenuEquipWeaponWindow->selectionStep > 0) {
            *stp = 20;
            break;
        }
        if (g_TkMenuEquipWeaponWindow->selectionStep < 0) {
            *stp = 26;
        }
        break;
    case 20: {
        int chr = TkMenuGetCurrentPlayer();
        int type;
        int item;
        int flag;
        u8 *s_yes;
        u8 *s_no;
        u8 *s_msg;
        SysEntry *e;

        switch (g_TkMenuEquipIsArmor) {
        case 0:
            g_TkMenuEquipOldGear = TkMenuGetWeapon(chr);
            break;
        case 1:
            g_TkMenuEquipOldGear = TkMenuGetArmor(chr);
            break;
        }
        type = MenuEquip_IsArmorMode();
        e = SYS_TBL;
        e += g_TkMenuEquipWeaponWindow->results[0];
        item = (e->h0 != 0) ? e->h0 : 0xFF;
        MsEquipSaveWeapon(chr, type, item);
        TkMsSetSaveParam(chr);
        func_002EF240(g_TkMenuEquipKeepHpFmt, g_TkMenuEquipKeptHP[chr]);
        func_002EF240(g_TkMenuEquipNowHpFmt, TkMenuGetHP(chr));
        flag = 0;
        if (g_TkMenuEquipKeptHP[chr] > TkMenuGetHP(chr)) {
            flag |= 1;
        }
        if (g_TkMenuEquipKeptMP[chr] > TkMenuGetMP(chr)) {
            flag |= 2;
        }
        func_002EF240(g_TkMenuEquipMaskFmt, flag);
        s_yes = TkMn2ArmsMes(0x11);
        s_no = TkMn2ArmsMes(0x12);
        switch (flag) {
        case 1:
            s_msg = TkMn2ArmsMes(0xE);
            break;
        case 2:
            s_msg = TkMn2ArmsMes(0xF);
            break;
        case 3:
            s_msg = TkMn2ArmsMes(0x10);
            break;
        default:
            st = 23;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        MsEquipSaveWeapon(chr, type, g_TkMenuEquipOldGear);
        TkMsSetSaveParam(chr);
        TkMenuSetHP(chr, g_TkMenuEquipKeptHP[chr]);
        TkMenuSetMP(chr, g_TkMenuEquipKeptMP[chr]);
        TkMenuOpenSubCmdWindow(s_msg, s_yes, s_no);
        st = 21;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 21:
        *stp = 22;
        /* fallthrough */
    case 22: {
        Task *w = TOMenuGetYesNoWindow();
        if (w != 0) {
            if (w->selectionStep < 0) {
                TOMenuCloseYesNoWindow();
                st = 16;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (w->selectionStep != 0) {
                int sel = w->results[0];
                TOMenuCloseYesNoWindow();
                switch (sel) {
                case 0:
                    st = 23;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                case 1:
                    st = 16;
                    goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            break;
        }
        func_002EF240(g_TkMenuEquipNoWindowMsg);
        break;
    }
    case 23: {
        int chr = TkMenuGetCurrentPlayer();
        int type = MenuEquip_IsArmorMode();
        SysEntry *e = SYS_TBL;
        int item;
        e += g_TkMenuEquipWeaponWindow->results[0];
        item = (e->h0 != 0) ? e->h0 : 0xFF;
        MsEquipSaveWeapon(chr, type, item);
        TkMsSetSaveParam(chr);
        g_TkMenuEquipKeptHP[chr] = TkMenuGetHP(chr);
        g_TkMenuEquipKeptMP[chr] = TkMenuGetMP(chr);
        st = 24;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 24:
        SndSepPlaySimple(0x80000038);
        TkMenuEquipCloseWindow();
        *stp = 25;
        break;
    case 26:
        TkMenuEquipCloseWindow();
        *stp = 27;
        break;
    case 25:
        g_TkMenuEquipListOpen = 0;
        *stp = 7;
        break;
    case 27:
        g_TkMenuEquipListOpen = 0;
        *stp = 7;
        break;
    case 28:
        *stp = 29;
        break;
    case 29:
        *stp = 30;
        break;
    case 30:
        TkMsSetSaveParamAll();
        AtelRegistCallbackQue2(0, TkMn2ArmsRefreshArms, g_TkMenuEquipModelQueueName);
        TkMenuMainSleepMenu(4);
        TkMenuMainActiveMenu(1, 0);
        break;
    }
}

void MenuEquip_Draw(void)
{
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    CALL_MenuStatus_DrawPage_INT(0, 0, TkMenuGetCurrentPlayer(), 0, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos, g_TkMenuEquipFade);
    TkMn2DrawSheetCellPlate(g_TkMenuEquipFrameRectA[0], g_TkMenuEquipFrameRectA[1], 6);
    TkMn2DrawSheetCellPlate(g_TkMenuEquipFrameRectB[0], g_TkMenuEquipFrameRectB[1], 7);
    CALL_TkMenuEquip_DrawCursor_INT();
    MenuEquip_DrawWeaponAbilities();
    TkMn2DrawKickSyncPacket();
}

void TkMenuEquipInitScene(void) { TkMenuEquipLoadLayout(); }

void MenuEquip_Open(Task *t)
{
    int i;
    int p;

    t->control.step = 0;
    g_TkMenuEquipListOpen = 0;
    g_TkMenuEquipAbilityGear = 0xFF;
    g_TkMenuFaceSlideRatio = 0;
    g_TkMenuFaceSlideFromPos = TkMenuGetCurrentPlayerPos();
    g_TkMenuFaceSlideToPos = TkMenuGetCurrentPlayerPos();
    g_TkMenuFacePlayerPos = TkMenuGetCurrentPlayerPos();
    for (i = 0; i < 7; i++) {
        g_TkMenuEquipCharArmorIds[i] = TkMenuGetArmor(i);
        g_TkMenuEquipCharWeaponIds[i] = TkMenuGetWeapon(i);
        g_TkMenuEquipKeptHP[i] = TkMenuGetHP(i);
        g_TkMenuEquipKeptMP[i] = TkMenuGetMP(i);
    }
    g_TkMenuEquipIsArmor = 0;
    p = TkMenuGetCurrentPlayer();
    MenuWeapon_BuildKindList(p, MenuEquip_IsArmorMode());
    g_TkMenuEquipFadeStep = 0x155;
    g_TkMenuEquipFade = 0;
    TkMn2SeqStartScene(g_TkMenuEquipSeqScene0);
    TkMn2SeqStartScene(g_TkMenuEquipSeqScene11);
    TkMn2SeqStartScene(g_TkMenuEquipSeqScene20);
}

void TkMenuEquipStopScenes(void)
{
    TkMn2SeqStopScene(g_TkMenuEquipSeqScene0);
    TkMn2SeqStopScene(g_TkMenuEquipSeqScene11);
    TkMn2SeqStopScene(g_TkMenuEquipSeqScene20);
}

void MenuEquip_RemoveNop(void) {
}
