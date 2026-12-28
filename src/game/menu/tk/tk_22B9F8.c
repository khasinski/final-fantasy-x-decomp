/* tu_254 0x22b9f8-0x22ce70: high; ~Tk (config/tu_map.tsv) */
/* Equip screen of the main menu. It shows the weapon or the armor of the current character with its abilities, and
 * lists the gear that can replace it. When the change lowers the current HP or MP, the player must confirm it first.
 * The file also holds the background job that loads new weapon and armor models onto the characters in the field;
 * this screen, the customize screen and the weapon shop queue it when they close. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/op_pad.h"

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

void MenuWeapon_BuildKindList(int player, int isArmor)
{
    TkMn2BuildItemList_thunk(0x14, isArmor);
    g_TkMenuWeaponKindCount = TkMn2GetListMax();
}

void MenuEquip_DrawWeaponAbilities(void)
{
    u8 *buf;
    int i;
    SaveEquipment *weapon;
    int x;
    int y;

    if (g_TkMenuEquipAbilityGear != 0xFF) {
        i = 0;
        weapon = MsGetSaveWeapon(g_TkMenuEquipAbilityGear, &buf);
        x = g_TkMenuEquipAbilityPos[0];
        y = g_TkMenuEquipAbilityPos[1];
        for (; i < weapon->slots; i++, y += 0x20) {
            TkMn2DrawShapeByKind(x, y, 0x10);
            TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
        }
        x = g_TkMenuEquipAbilityPos[0];
        y = g_TkMenuEquipAbilityPos[1];
        for (i = 0; i < 4; i++, y += 0x20) {
            int id = weapon->abilities[i];

            if (id != 0 && id != 0xFF) {
                TkMenuDrawMenuAbility(id, x, y, 0);
            }
        }
    }
}

int TkMenuEquip_DrawCursor(void)
{
    s16 pos[2];

    if (g_TkMenuEquipFade >= 0x1000) {
        TkMn2GetStatusWeaponMesPos(pos, g_TkMenuEquipIsArmor);
        TkMn2DrawHandCursor(pos[0], pos[1], g_TkMenuEquipListOpen);
    }
    NO_RESULT;
}

void MenuWeapon_DrawRow(Task *t, int x, int y, int index, int mode)
{
    u8 *buf;

    if (mode == 0) {
        y -= t->transition / 128;
    }
    if (index >= 0 && index < (u16)t->itemCount) {
        MenuListRow *e = SYS_TBL;

        e += index;
        TkMn2DrawShapeByKind(x, y, 0);
        TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
        if (e->id != 0) {
            MsGetSaveWeapon(e->id, &buf);
            TkMn2DrawMenuWeapon(e->id, x, y, 0);
        }
    }
}

void MenuWeapon_DrawListCursor(Task *window, int x, int y) { TkMn2DrawHandCursor(x, y + ((window->selection - window->firstRow) << 5), 0); }

void MenuWeapon_DrawRows(Task *t, int mode, int firstRow, int x, int y)
{
    int i;

    x += g_TkMenuEquipListPos[0];
    y += g_TkMenuEquipListPos[1];
    for (i = -1; i < 6; i++) {
        MenuWeapon_DrawRow(t, x, y, i + firstRow, mode);
        TkMn2DrawKickSyncPacket2();
        y += 0x20;
    }
}

void MenuWeapon_DrawList(Task *t)
{
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    if (t->firstRow == t->targetRow) {
        TkMn2DrawScissorWipeY(g_TkMenuEquipListPos[1], 0xA0, 0, t->transition);
        MenuWeapon_DrawRows(t, 0, t->firstRow, 0, -0x20);
    } else {
        TkMn2DrawScissorWipeY(g_TkMenuEquipListPos[1], 0xA0, 1, t->transition);
        MenuWeapon_DrawRows(t, 1, t->firstRow, 0, -0x20);
        TkMn2DrawScissorWipeY(g_TkMenuEquipListPos[1], 0xA0, 2, t->transition);
        MenuWeapon_DrawRows(t, 2, t->targetRow, 0, (-(t->transition * 0xA0)) / 4096 - 0x20);
    }
    TkMn2DrawScissorClear();
    MenuWeapon_DrawListCursor(t, g_TkMenuEquipListPos[0] + 0xC, g_TkMenuEquipListPos[1] + 1);
    TkMn2DrawVertBar(g_TkMenuEquipScrollBarRect[0], g_TkMenuEquipScrollBarRect[1], g_TkMenuEquipScrollBarRect[2], g_TkMenuEquipScrollBarRect[3], t->firstRow, t->extent, (u16)t->itemCount);
    TkMn2DrawKickSyncPacket();
}

int MenuEquip_WeaponWindowCanClose(Task *window) { return 1; }

void MenuEquip_WeaponWindowInit(Task *window) { window->state = 0; }

int MenuEquip_WeaponSelectionCheck(Task *window, int index, int action) { return 1; }

void MenuEquip_OpenWeaponWindow(int player, int isArmor)
{
    Task *t = TkMenuMainAllocWindow();

    MenuWeapon_BuildKindList(player, isArmor);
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
    MenuListRow *e = SYS_TBL;

    e += g_TkMenuEquipWeaponWindow->selection;
    if (e->id != 0) {
        g_TkMenuEquipAbilityGear = e->id;
    } else {
        g_TkMenuEquipAbilityGear = 0xFF;
    }
}


/* One step of loading the weapon models. A step that goes on at once calls the function again; the compiler makes a jump of it. */
static inline int MenuEquip_RefreshModelsStep(int *state, int step, EvGameState *prevCtrl, int total, int ret)
{
    switch (step) {
    case 0:
        g_TkMn2ArmsRefreshIndex = -1;
        /* fallthrough */
    case 1:
        *state = 9;
        /* fallthrough */
    case 9:
        g_TkMn2ArmsRefreshIndex++;
        if (g_TkMn2ArmsRefreshIndex < total) {
            Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
            int id = AtelGetBoundPcId(w);
            int ok = 0;

            if (w->bindingType == ATEL_BIND_CHARACTER && w->character != 0) {
                ok = 1;
                if ((u32)id >= 7) {
                    ok = 0;
                }
            }
            if (ok) {
                *state = 2;
                return MenuEquip_RefreshModelsStep(state, 2, prevCtrl, total, ret);
            } else {
                return MenuEquip_RefreshModelsStep(state, 9, prevCtrl, total, ret);
            }
        } else {
            return MenuEquip_RefreshModelsStep(state, 10, prevCtrl, total, ret);
        }
    case 2:
        return MenuEquip_RefreshModelsStep(state, 3, prevCtrl, total, ret);
    case 3: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        int id = AtelGetBoundPcId(w);
        if (!(w->attachmentMask & 1) || g_TkMenuEquipCharWeaponIds[id] == TkMenuGetWeapon(id)) {
            return MenuEquip_RefreshModelsStep(state, 6, prevCtrl, total, ret);
        }
        if (w->attachments.bindings.parts.characters[0] != 0) {
            TkCh_Dispose(w->attachments.bindings.parts.characters[0]);
        }
        ChN_DataDispose(w->attachments.modelIds[0], 0);
        w->attachments.bindings.parts.characters[0] = 0;
        w->attachments.modelIds[0] = MsGetSaveChrWeaponModel(id);
        Ch_DataRead(w->attachments.modelIds[0]);
        *state = 4;
    }
    case 4: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        if (Ch_DataReadSync(w->attachments.modelIds[0]) == 1) {
            break;
        }
        return MenuEquip_RefreshModelsStep(state, 5, prevCtrl, total, ret);
    }
    case 5: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        Chr *ch = TkCh_Allocate(w->attachments.modelIds[0]);
        w->attachments.bindings.parts.characters[0] = ch;
        Ch_SoundSetId(ch, 0xF);
        TkCh_BindToElem(w->bindingId, w->attachments.bindings.parts.characters[0], w->character, w->attachments.bindings.parts.elementIds[0], 0);
        Ch_EnClip(w->attachments.bindings.parts.characters[0], w->attachments.clipFlags[0].enabled);
        Ch_Vu1SetClipmode(w->attachments.bindings.parts.characters[0], w->attachments.clipFlags[0].mode);
        return MenuEquip_RefreshModelsStep(state, 6, prevCtrl, total, ret);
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
                    *state = 7;
                    break;
                }
            }
        }
        return MenuEquip_RefreshModelsStep(state, 9, prevCtrl, total, ret);
    }
    case 7: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        if (Ch_DataReadSync(w->attachments.modelIds[1]) == 1) {
            break;
        }
        return MenuEquip_RefreshModelsStep(state, 8, prevCtrl, total, ret);
    }
    case 8: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        Chr *ch = TkCh_Allocate(w->attachments.modelIds[1]);
        w->attachments.bindings.parts.characters[1] = ch;
        Ch_SoundSetId(ch, 0xF);
        TkCh_BindToElem(w->bindingId, w->attachments.bindings.parts.characters[1], w->character, w->attachments.bindings.parts.elementIds[1], 1);
        Ch_EnClip(w->attachments.bindings.parts.characters[1], w->attachments.clipFlags[1].enabled);
        Ch_Vu1SetClipmode(w->attachments.bindings.parts.characters[1], w->attachments.clipFlags[1].mode);
        return MenuEquip_RefreshModelsStep(state, 9, prevCtrl, total, ret);
    }
    case 10:
        ret = 1;
        break;
    }
    AtelSetCurrentCtrl(prevCtrl);
    return ret;
}

int TkMn2ArmsRefreshArms(int *state)
{
    int ret = 0;
    EvGameState *prevCtrl = AtelChangeCurrentCtrl(0);
    int total = AtelGetTotalActorNumber2();

    return MenuEquip_RefreshModelsStep(state, *state, prevCtrl, total, ret);
}
extern int g_TkMenuEquipOldGear;
extern char g_TkMenuEquipKeepHpFmt[];
extern char g_TkMenuEquipNowHpFmt[];
extern char g_TkMenuEquipMaskFmt[];
extern char g_TkMenuEquipNoWindowMsg[];
extern char g_TkMenuEquipModelQueueName[];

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
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
        if (padTrg & OP_PAD_CROSS) {
            PLAY_SE(0x80000004);
            *stp = 13;
            break;
        }
        if (padTrg & OP_PAD_CIRCLE) {
            PLAY_SE(0x80000001);
            *stp = 11;
            break;
        }
        if (padRep & (OP_PAD_UP | OP_PAD_DOWN)) {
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
        if ((padRep & OP_PAD_L1) && pad0 == OP_PAD_L1) {
            SndSepPlaySimple(0x80000004);
            TkMenuSetPrevPlayer();
            break;
        }
        if ((padRep & OP_PAD_R1) && pad0 == OP_PAD_R1) {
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
        MenuListRow *e;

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
        item = (e->id != 0) ? e->id : 0xFF;
        MsEquipSaveWeapon(chr, type, item);
        TkMsSetSaveParam(chr);
        printf(g_TkMenuEquipKeepHpFmt, g_TkMenuEquipKeptHP[chr]);
        printf(g_TkMenuEquipNowHpFmt, TkMenuGetHP(chr));
        flag = 0;
        if (g_TkMenuEquipKeptHP[chr] > TkMenuGetHP(chr)) {
            flag |= 1;
        }
        if (g_TkMenuEquipKeptMP[chr] > TkMenuGetMP(chr)) {
            flag |= 2;
        }
        printf(g_TkMenuEquipMaskFmt, flag);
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
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        MsEquipSaveWeapon(chr, type, g_TkMenuEquipOldGear);
        TkMsSetSaveParam(chr);
        TkMenuSetHP(chr, g_TkMenuEquipKeptHP[chr]);
        TkMenuSetMP(chr, g_TkMenuEquipKeptMP[chr]);
        TkMenuOpenSubCmdWindow(s_msg, s_yes, s_no);
        st = 21;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            if (w->selectionStep != 0) {
                int sel = w->results[0];
                TOMenuCloseYesNoWindow();
                switch (sel) {
                case 0:
                    st = 23;
                    goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                case 1:
                    st = 16;
                    goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                }
            }
            break;
        }
        printf(g_TkMenuEquipNoWindowMsg);
        break;
    }
    case 23: {
        int chr = TkMenuGetCurrentPlayer();
        int type = MenuEquip_IsArmorMode();
        MenuListRow *e = SYS_TBL;
        int item;
        e += g_TkMenuEquipWeaponWindow->results[0];
        item = (e->id != 0) ? e->id : 0xFF;
        MsEquipSaveWeapon(chr, type, item);
        TkMsSetSaveParam(chr);
        g_TkMenuEquipKeptHP[chr] = TkMenuGetHP(chr);
        g_TkMenuEquipKeptMP[chr] = TkMenuGetMP(chr);
        st = 24;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
    MenuStatus_DrawPage(0, 0, TkMenuGetCurrentPlayer(), 0, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos, g_TkMenuEquipFade);
    TkMn2DrawSheetCellPlate(g_TkMenuEquipFrameRectA[0], g_TkMenuEquipFrameRectA[1], 6);
    TkMn2DrawSheetCellPlate(g_TkMenuEquipFrameRectB[0], g_TkMenuEquipFrameRectB[1], 7);
    TkMenuEquip_DrawCursor();
    MenuEquip_DrawWeaponAbilities();
    TkMn2DrawKickSyncPacket();
}

void TkMenuEquipInitScene(void) { TkMenuEquipLoadLayout(); }

void MenuEquip_Open(Task *t)
{
    int i;
    int player;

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
    player = TkMenuGetCurrentPlayer();
    MenuWeapon_BuildKindList(player, MenuEquip_IsArmorMode());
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

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuEquipProcs __attribute__((section(".data.tk_equip"))) = {
    .update = (int (*)())TkMenuCtrlEquip,
    .draw = (int (*)())MenuEquip_Draw,
    .onRegister = (void (*)(V5Proc *, int))TkMenuEquipInitScene,
    .activate = (void (*)(V5Proc *, int))MenuEquip_Open,
    .sleep = (void (*)(V5Proc *))TkMenuEquipStopScenes,
    .remove = (void (*)(V5Proc *))MenuEquip_RemoveNop,
};
#endif
