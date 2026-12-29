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
#include "ffx/menu_screens.h"
#include "ffx/battle_ids.h"

enum { EQUIP_ROWS = 5, EQUIP_LIST_HEIGHT = EQUIP_ROWS * TK_ROW_HEIGHT };

/* Prompt and choices in the arms message bank. */
enum {
    ARMS_TEXT_LOSE_HP = 14, ARMS_TEXT_LOSE_MP, ARMS_TEXT_LOSE_BOTH,
    ARMS_TEXT_YES, ARMS_TEXT_NO
};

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
    TkMn2BuildItemList_thunk(TK_LIST_EQUIP, isArmor);
    g_TkMenuWeaponKindCount = TkMn2GetListMax();
}

void MenuEquip_DrawWeaponAbilities(void)
{
    u8 *buf;
    int i;
    SaveEquipment *weapon;
    int x;
    int y;

    if (g_TkMenuEquipAbilityGear != BTL_EMPTY_SLOT) {
        i = 0;
        weapon = MsGetSaveWeapon(g_TkMenuEquipAbilityGear, &buf);
        x = g_TkMenuEquipAbilityPos[0];
        y = g_TkMenuEquipAbilityPos[1];
        for (; i < weapon->slots; i++, y += TK_ROW_HEIGHT) {
            TkMn2DrawShapeByKind(x, y, TK_PLATE_ABILITY);
            TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], TK_SHAPE_ROW_ICON);
        }
        x = g_TkMenuEquipAbilityPos[0];
        y = g_TkMenuEquipAbilityPos[1];
        for (i = 0; i < 4; i++, y += TK_ROW_HEIGHT) {
            int id = weapon->abilities[i];

            if (id != 0 && id != BTL_EMPTY_SLOT) {
                TkMenuDrawMenuAbility(id, x, y, 0);
            }
        }
    }
}

int TkMenuEquip_DrawCursor(void)
{
    s16 pos[2];

    if (g_TkMenuEquipFade >= TK_FADE_FULL) {
        TkMn2GetStatusWeaponMesPos(pos, g_TkMenuEquipIsArmor);
        TkMn2DrawHandCursor(pos[0], pos[1], g_TkMenuEquipListOpen);
    }
    NO_RESULT;
}

void MenuWeapon_DrawRow(Task *t, int x, int y, int index, int mode)
{
    u8 *buf;

    if (mode == TK_WIPE_STATIC) {
        y -= t->transition / (TK_WIPE_FULL / TK_ROW_HEIGHT);
    }
    if (index >= 0 && index < (u16)t->itemCount) {
        MenuListRow *e = SYS_TBL;

        e += index;
        TkMn2DrawShapeByKind(x, y, TK_PLATE_GEAR);
        TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], TK_SHAPE_ROW_ICON);
        if (e->id != 0) {
            MsGetSaveWeapon(e->id, &buf);
            TkMn2DrawMenuWeapon(e->id, x, y, 0);
        }
    }
}

void MenuWeapon_DrawListCursor(Task *window, int x, int y)
{
    TkMn2DrawHandCursor(x, y + (window->selection - window->firstRow) * TK_ROW_HEIGHT, 0);
}

void MenuWeapon_DrawRows(Task *t, int mode, int firstRow, int x, int y)
{
    int i;

    x += g_TkMenuEquipListPos[0];
    y += g_TkMenuEquipListPos[1];
    /* Include a row on either side while the list scrolls. */
    for (i = -1; i <= EQUIP_ROWS; i++) {
        MenuWeapon_DrawRow(t, x, y, i + firstRow, mode);
        TkMn2DrawKickSyncPacket2();
        y += TK_ROW_HEIGHT;
    }
}

void MenuWeapon_DrawList(Task *t)
{
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    if (t->firstRow == t->targetRow) {
        TkMn2DrawScissorWipeY(g_TkMenuEquipListPos[1], EQUIP_LIST_HEIGHT, TK_WIPE_STATIC, t->transition);
        MenuWeapon_DrawRows(t, TK_WIPE_STATIC, t->firstRow, 0, -TK_ROW_HEIGHT);
    } else {
        TkMn2DrawScissorWipeY(g_TkMenuEquipListPos[1], EQUIP_LIST_HEIGHT, TK_WIPE_OUT, t->transition);
        MenuWeapon_DrawRows(t, TK_WIPE_OUT, t->firstRow, 0, -TK_ROW_HEIGHT);
        TkMn2DrawScissorWipeY(g_TkMenuEquipListPos[1], EQUIP_LIST_HEIGHT, TK_WIPE_IN, t->transition);
        MenuWeapon_DrawRows(t, TK_WIPE_IN, t->targetRow, 0, -(t->transition * EQUIP_LIST_HEIGHT) / TK_WIPE_FULL - TK_ROW_HEIGHT);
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
    t->group = TK_GROUP_SUBMENU;
    t->extent = EQUIP_ROWS;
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
        g_TkMenuEquipAbilityGear = BTL_EMPTY_SLOT;
    }
}


enum {
    ARMS_INIT, ARMS_START_SCAN, ARMS_BEGIN_ACTOR,
    ARMS_READ_WEAPON, ARMS_WAIT_WEAPON, ARMS_BIND_WEAPON,
    ARMS_READ_ARMOR, ARMS_WAIT_ARMOR, ARMS_BIND_ARMOR,
    ARMS_NEXT_ACTOR, ARMS_DONE
};

/* Scan bound field actors, replacing weapon (attachment 0) and armor (1) only if changed.
 * The task saves its step when waiting for a model. Immediate steps compile to tail jumps. */
static inline int MenuEquip_RefreshModelsStep(int *state, int step, EvGameState *prevCtrl, int total, int ret)
{
    switch (step) {
    case ARMS_INIT:
        g_TkMn2ArmsRefreshIndex = -1;
        /* fallthrough */
    case ARMS_START_SCAN:
        *state = ARMS_NEXT_ACTOR;
        /* fallthrough */
    case ARMS_NEXT_ACTOR:
        g_TkMn2ArmsRefreshIndex++;
        if (g_TkMn2ArmsRefreshIndex < total) {
            Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
            int id = AtelGetBoundPcId(w);
            int ok = 0;

            if (w->bindingType == ATEL_BIND_CHARACTER && w->character != 0) {
                ok = 1;
                if ((u32)id >= BTL_MAIN_PARTY) {
                    ok = 0;
                }
            }
            if (ok) {
                *state = ARMS_BEGIN_ACTOR;
                return MenuEquip_RefreshModelsStep(state, ARMS_BEGIN_ACTOR, prevCtrl, total, ret);
            } else {
                return MenuEquip_RefreshModelsStep(state, ARMS_NEXT_ACTOR, prevCtrl, total, ret);
            }
        } else {
            return MenuEquip_RefreshModelsStep(state, ARMS_DONE, prevCtrl, total, ret);
        }
    case ARMS_BEGIN_ACTOR:
        return MenuEquip_RefreshModelsStep(state, ARMS_READ_WEAPON, prevCtrl, total, ret);
    case ARMS_READ_WEAPON: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        int id = AtelGetBoundPcId(w);
        if (!(w->attachmentMask & 1) || g_TkMenuEquipCharWeaponIds[id] == TkMenuGetWeapon(id)) {
            return MenuEquip_RefreshModelsStep(state, ARMS_READ_ARMOR, prevCtrl, total, ret);
        }
        if (w->attachments.bindings.parts.characters[0] != 0) {
            TkCh_Dispose(w->attachments.bindings.parts.characters[0]);
        }
        ChN_DataDispose(w->attachments.modelIds[0], 0);
        w->attachments.bindings.parts.characters[0] = 0;
        w->attachments.modelIds[0] = MsGetSaveChrWeaponModel(id);
        Ch_DataRead(w->attachments.modelIds[0]);
        *state = ARMS_WAIT_WEAPON;
    }
    /* fallthrough */
    case ARMS_WAIT_WEAPON: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        if (Ch_DataReadSync(w->attachments.modelIds[0]) == 1) {
            break;
        }
        return MenuEquip_RefreshModelsStep(state, ARMS_BIND_WEAPON, prevCtrl, total, ret);
    }
    case ARMS_BIND_WEAPON: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        Chr *ch = TkCh_Allocate(w->attachments.modelIds[0]);
        w->attachments.bindings.parts.characters[0] = ch;
        Ch_SoundSetId(ch, 0xF);
        TkCh_BindToElem(w->bindingId, w->attachments.bindings.parts.characters[0], w->character, w->attachments.bindings.parts.elementIds[0], 0);
        Ch_EnClip(w->attachments.bindings.parts.characters[0], w->attachments.clipFlags[0].enabled);
        Ch_Vu1SetClipmode(w->attachments.bindings.parts.characters[0], w->attachments.clipFlags[0].mode);
        return MenuEquip_RefreshModelsStep(state, ARMS_READ_ARMOR, prevCtrl, total, ret);
    }
    case ARMS_READ_ARMOR: {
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
                    *state = ARMS_WAIT_ARMOR;
                    break;
                }
            }
        }
        return MenuEquip_RefreshModelsStep(state, ARMS_NEXT_ACTOR, prevCtrl, total, ret);
    }
    case ARMS_WAIT_ARMOR: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        if (Ch_DataReadSync(w->attachments.modelIds[1]) == 1) {
            break;
        }
        return MenuEquip_RefreshModelsStep(state, ARMS_BIND_ARMOR, prevCtrl, total, ret);
    }
    case ARMS_BIND_ARMOR: {
        Actor *w = AtelGetBasicWork(g_TkMn2ArmsRefreshIndex);
        Chr *ch = TkCh_Allocate(w->attachments.modelIds[1]);
        w->attachments.bindings.parts.characters[1] = ch;
        Ch_SoundSetId(ch, 0xF);
        TkCh_BindToElem(w->bindingId, w->attachments.bindings.parts.characters[1], w->character, w->attachments.bindings.parts.elementIds[1], 1);
        Ch_EnClip(w->attachments.bindings.parts.characters[1], w->attachments.clipFlags[1].enabled);
        Ch_Vu1SetClipmode(w->attachments.bindings.parts.characters[1], w->attachments.clipFlags[1].mode);
        return MenuEquip_RefreshModelsStep(state, ARMS_NEXT_ACTOR, prevCtrl, total, ret);
    }
    case ARMS_DONE:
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

enum {
    EQUIP_INIT, EQUIP_FADE_IN, EQUIP_WAIT_MODELS,
    EQUIP_ENTER, EQUIP_RESUME, EQUIP_PREPARE, EQUIP_SHOW, EQUIP_RESTORE_HELP,
    EQUIP_READY, EQUIP_ENABLE, EQUIP_CHOOSE_SLOT,
    EQUIP_ACCEPT_SLOT, EQUIP_PREPARE_LIST, EQUIP_CANCEL_SLOT, EQUIP_LEAVE,
    EQUIP_OPEN_LIST, EQUIP_RETRY_LIST, EQUIP_LIST_READY, EQUIP_LIST_ENABLE,
    EQUIP_CHOOSE_GEAR, EQUIP_PREVIEW, EQUIP_PROMPT, EQUIP_CONFIRM,
    EQUIP_APPLY, EQUIP_CLOSE_LIST, EQUIP_RETURN, EQUIP_CANCEL_LIST, EQUIP_BACK,
    EQUIP_EXIT, EQUIP_FINISH, EQUIP_REFRESH_MODELS
};

/* A local step resumes immediately. A write through stp schedules a step for the next update. */
void TkMenuCtrlEquip(Task *t)
{
    int padHeld;
    int padTrg;
    int padRep;
    int *stp;
    int st;

    padHeld = TOMenuGetControlPad();
    padRep = TOMenuGetControlPadRep();
    padTrg = TOMenuGetControlPadTrg();
    Menu_CursorEase(0, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    g_TkMenuEquipFade += g_TkMenuEquipFadeStep;
    if (g_TkMenuEquipFade > TK_FADE_FULL) {
        g_TkMenuEquipFade = TK_FADE_FULL;
    }
    if (g_TkMenuEquipFade < 0) {
        g_TkMenuEquipFade = 0;
    }
    st = t->control.step;
    stp = &t->control.step;
again:
    switch (st) {
    case EQUIP_INIT:
        if (g_TkMenuEquipIsArmor != 0) {
            g_TkMenuEquipAbilityGear = TkMenuGetArmor(TkMenuGetCurrentPlayer());
        } else {
            g_TkMenuEquipAbilityGear = TkMenuGetWeapon(TkMenuGetCurrentPlayer());
        }
        st = EQUIP_FADE_IN;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case EQUIP_FADE_IN:
        if (g_TkMenuEquipFade < TK_FADE_FULL) {
            break;
        }
        *stp = EQUIP_WAIT_MODELS;
        break;
    case EQUIP_WAIT_MODELS:
        if (AtelCheckCallbackQue(0) != 0) {
            break;
        }
        *stp = EQUIP_ENTER;
        st = EQUIP_ENTER;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case EQUIP_RESUME:
        TkMenuRestartSubCmdWindow2();
        *stp = EQUIP_PREPARE;
        break;
    case EQUIP_ENTER:
        *stp = EQUIP_PREPARE;
        break;
    case EQUIP_PREPARE:
        *stp = EQUIP_SHOW;
        break;
    case EQUIP_RESTORE_HELP:
        TkMenuSetHelpMessage(TkMenuMainHelp(TK_OPTION_EQUIP));
        *stp = EQUIP_READY;
        break;
    case EQUIP_SHOW:
        *stp = EQUIP_READY;
        break;
    case EQUIP_READY:
        *stp = EQUIP_ENABLE;
        break;
    case EQUIP_ENABLE:
        *stp = EQUIP_CHOOSE_SLOT;
        break;
    case EQUIP_CHOOSE_SLOT:
        if (g_TkMenuEquipIsArmor != 0) {
            g_TkMenuEquipAbilityGear = TkMenuGetArmor(TkMenuGetCurrentPlayer());
        } else {
            g_TkMenuEquipAbilityGear = TkMenuGetWeapon(TkMenuGetCurrentPlayer());
        }
        if (padTrg & OP_PAD_CROSS) {
            PLAY_SE(MENU_SE_CANCEL);
            *stp = EQUIP_CANCEL_SLOT;
            break;
        }
        if (padTrg & OP_PAD_CIRCLE) {
            PLAY_SE(MENU_SE_CURSOR);
            *stp = EQUIP_ACCEPT_SLOT;
            break;
        }
        if (padRep & (OP_PAD_UP | OP_PAD_DOWN)) {
            PLAY_SE(MENU_SE_CURSOR);
            g_TkMenuEquipIsArmor = (g_TkMenuEquipIsArmor == 0);
            break;
        }
        if (TkMenuGetPlayerListMax() < 2) {
            break;
        }
        if (TkMenuGetPlayerSwitchEnabled() == 0) {
            break;
        }
        if ((padRep & OP_PAD_L1) && padHeld == OP_PAD_L1) {
            SndSepPlaySimple(MENU_SE_CANCEL);
            TkMenuSetPrevPlayer();
            break;
        }
        if ((padRep & OP_PAD_R1) && padHeld == OP_PAD_R1) {
            SndSepPlaySimple(MENU_SE_CANCEL);
            TkMenuSetNextPlayer();
            break;
        }
        break;
    case EQUIP_ACCEPT_SLOT:
        *stp = EQUIP_PREPARE_LIST;
        /* fallthrough */
    case EQUIP_PREPARE_LIST:
        *stp = EQUIP_OPEN_LIST;
        break;
    case EQUIP_CANCEL_SLOT:
        *stp = EQUIP_LEAVE;
        break;
    case EQUIP_LEAVE:
        *stp = EQUIP_EXIT;
        break;
    case EQUIP_OPEN_LIST: {
        int type = MenuEquip_IsArmorMode();
        MenuEquip_OpenWeaponWindow(TkMenuGetCurrentPlayer(), type);
        g_TkMenuEquipListOpen = 1;
        *stp = EQUIP_LIST_READY;
        break;
    }
    case EQUIP_RETRY_LIST:
        TkMenuEquipClearWindow();
        *stp = EQUIP_LIST_READY;
        break;
    case EQUIP_LIST_READY:
        *stp = EQUIP_LIST_ENABLE;
        break;
    case EQUIP_LIST_ENABLE:
        *stp = EQUIP_CHOOSE_GEAR;
        break;
    case EQUIP_CHOOSE_GEAR:
        MenuEquip_PickItem();
        if (g_TkMenuEquipWeaponWindow->selectionStep > 0) {
            *stp = EQUIP_PREVIEW;
            break;
        }
        if (g_TkMenuEquipWeaponWindow->selectionStep < 0) {
            *stp = EQUIP_CANCEL_LIST;
        }
        break;
    case EQUIP_PREVIEW: {
        int chr = TkMenuGetCurrentPlayer();
        int type;
        int item;
        int loss;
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
        item = (e->id != 0) ? e->id : BTL_EMPTY_SLOT;
        /* Recalculate with the new gear, then restore both gauges before asking about a loss. */
        MsEquipSaveWeapon(chr, type, item);
        TkMsSetSaveParam(chr);
        printf(g_TkMenuEquipKeepHpFmt, g_TkMenuEquipKeptHP[chr]);
        printf(g_TkMenuEquipNowHpFmt, TkMenuGetHP(chr));
        loss = 0;
        if (g_TkMenuEquipKeptHP[chr] > TkMenuGetHP(chr)) {
            loss |= EQUIP_LOSES_HP;
        }
        if (g_TkMenuEquipKeptMP[chr] > TkMenuGetMP(chr)) {
            loss |= EQUIP_LOSES_MP;
        }
        printf(g_TkMenuEquipMaskFmt, loss);
        s_yes = TkMn2ArmsMes(ARMS_TEXT_YES);
        s_no = TkMn2ArmsMes(ARMS_TEXT_NO);
        switch (loss) {
        case EQUIP_LOSES_HP:
            s_msg = TkMn2ArmsMes(ARMS_TEXT_LOSE_HP);
            break;
        case EQUIP_LOSES_MP:
            s_msg = TkMn2ArmsMes(ARMS_TEXT_LOSE_MP);
            break;
        case EQUIP_LOSES_HP | EQUIP_LOSES_MP:
            s_msg = TkMn2ArmsMes(ARMS_TEXT_LOSE_BOTH);
            break;
        default:
            st = EQUIP_APPLY;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        MsEquipSaveWeapon(chr, type, g_TkMenuEquipOldGear);
        TkMsSetSaveParam(chr);
        TkMenuSetHP(chr, g_TkMenuEquipKeptHP[chr]);
        TkMenuSetMP(chr, g_TkMenuEquipKeptMP[chr]);
        TkMenuOpenSubCmdWindow(s_msg, s_yes, s_no);
        st = EQUIP_PROMPT;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
    case EQUIP_PROMPT:
        *stp = EQUIP_CONFIRM;
        /* fallthrough */
    case EQUIP_CONFIRM: {
        Task *w = TOMenuGetYesNoWindow();
        if (w != 0) {
            if (w->selectionStep < 0) {
                TOMenuCloseYesNoWindow();
                st = EQUIP_RETRY_LIST;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            if (w->selectionStep != 0) {
                int sel = w->results[0];
                TOMenuCloseYesNoWindow();
                switch (sel) {
                case 0:
                    st = EQUIP_APPLY;
                    goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                case 1:
                    st = EQUIP_RETRY_LIST;
                    goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
                }
            }
            break;
        }
        printf(g_TkMenuEquipNoWindowMsg);
        break;
    }
    case EQUIP_APPLY: {
        int chr = TkMenuGetCurrentPlayer();
        int type = MenuEquip_IsArmorMode();
        MenuListRow *e = SYS_TBL;
        int item;
        e += g_TkMenuEquipWeaponWindow->results[0];
        item = (e->id != 0) ? e->id : BTL_EMPTY_SLOT;
        MsEquipSaveWeapon(chr, type, item);
        TkMsSetSaveParam(chr);
        g_TkMenuEquipKeptHP[chr] = TkMenuGetHP(chr);
        g_TkMenuEquipKeptMP[chr] = TkMenuGetMP(chr);
        st = EQUIP_CLOSE_LIST;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
    case EQUIP_CLOSE_LIST:
        SndSepPlaySimple(MENU_SE_EQUIP);
        TkMenuEquipCloseWindow();
        *stp = EQUIP_RETURN;
        break;
    case EQUIP_CANCEL_LIST:
        TkMenuEquipCloseWindow();
        *stp = EQUIP_BACK;
        break;
    case EQUIP_RETURN:
        g_TkMenuEquipListOpen = 0;
        *stp = EQUIP_RESTORE_HELP;
        break;
    case EQUIP_BACK:
        g_TkMenuEquipListOpen = 0;
        *stp = EQUIP_RESTORE_HELP;
        break;
    case EQUIP_EXIT:
        *stp = EQUIP_FINISH;
        break;
    case EQUIP_FINISH:
        *stp = EQUIP_REFRESH_MODELS;
        break;
    case EQUIP_REFRESH_MODELS:
        TkMsSetSaveParamAll();
        AtelRegistCallbackQue2(0, TkMn2ArmsRefreshArms, g_TkMenuEquipModelQueueName);
        TkMenuMainSleepMenu(TK_MENU_EQUIP);
        TkMenuMainActiveMenu(TK_MENU_MAIN, 0);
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

    t->control.step = EQUIP_INIT;
    g_TkMenuEquipListOpen = 0;
    g_TkMenuEquipAbilityGear = BTL_EMPTY_SLOT;
    g_TkMenuFaceSlideRatio = 0;
    g_TkMenuFaceSlideFromPos = TkMenuGetCurrentPlayerPos();
    g_TkMenuFaceSlideToPos = TkMenuGetCurrentPlayerPos();
    g_TkMenuFacePlayerPos = TkMenuGetCurrentPlayerPos();
    for (i = 0; i < BTL_MAIN_PARTY; i++) {
        g_TkMenuEquipCharArmorIds[i] = TkMenuGetArmor(i);
        g_TkMenuEquipCharWeaponIds[i] = TkMenuGetWeapon(i);
        g_TkMenuEquipKeptHP[i] = TkMenuGetHP(i);
        g_TkMenuEquipKeptMP[i] = TkMenuGetMP(i);
    }
    g_TkMenuEquipIsArmor = 0;
    player = TkMenuGetCurrentPlayer();
    MenuWeapon_BuildKindList(player, MenuEquip_IsArmorMode());
    g_TkMenuEquipFadeStep = TK_FADE_FULL / 12;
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
V5Proc g_TkMenuEquipProcs PAL_DATA("tk_equip") = {
    .update = (int (*)())TkMenuCtrlEquip,
    .draw = (int (*)())MenuEquip_Draw,
    .onRegister = (void (*)(V5Proc *, int))TkMenuEquipInitScene,
    .activate = (void (*)(V5Proc *, int))MenuEquip_Open,
    .sleep = (void (*)(V5Proc *))TkMenuEquipStopScenes,
    .remove = (void (*)(V5Proc *))MenuEquip_RemoveNop,
};
#endif
