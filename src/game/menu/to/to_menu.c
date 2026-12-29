/* tu_246 0x21fdd8-0x2207e8: low; ~TOMenuInit (config/tu_map.tsv) */
/* Opens the menu for the main loop and reads the pad for all menu screens. Opening loads the menu textures and runs
 * the TK menu until it closes, then swaps the message windows if the English setting has changed. The pad part gives
 * held, new and repeated buttons, uses the left stick as direction keys and can take the dummy pad input of the menu
 * code instead of the real pad. The end starts and stops the event script of the menu. */
#include "common.h"
#include "ffx/menu_work_addr.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_screens.h"
#include "ffx/op_pad.h"

enum {
    MENU_ATEL_CONTROLLER = 6,
    MENU_DRAW_ENV = 0,
    MENU_DRAW_MODE2 = 2,
    MENU_STICK_LOW = 0x18,
    MENU_STICK_HIGH = 0xE9,
    MENU_REPEAT_DELAY = 14,
    MENU_REPEAT_PERIOD = 5
};

void TOMenuInit(void)
{
#ifndef FFX_MSG_LEGACY
    g_TOMenuOpenFlag = 0;
    g_TkMenuTutoActive = 0;
#endif
    g_TOMenuOpenParam = 0;
    g_TOMenuQueueA.count = 0;
    g_TOMenuQueueB.count = 0;
    TOMenuClearControlPadBuff();
}

#ifdef FFX_MSG_EARLY
typedef struct MenuOpenTextIds {
    u16 id[4];
} MenuOpenTextIds;
extern const MenuOpenTextIds g_TOMenuOpenTextIds;
#endif

int TOMenuOpen(int openParam)
{
    u8 pad[0x90]; /* DEBT(PADDING): unused local area */
#ifdef FFX_MSG_EARLY
    /* The early code copies 0x601F, 0x6021, 0x6023 and a terminator
     * to the stack even though it never reads the local copy. */
    MenuOpenTextIds textIds = g_TOMenuOpenTextIds;
#endif

    if (AtelGetHyoukaMenuEnable() != 1 && openParam == 0) {
        return 1;
    }
    if (MsBattleGetStatus() != 0) {
        return 1;
    }
#ifndef FFX_MSG_EARLY
    g_TOMenuOpenEnglish = MsGetSaveConfigEnglish();
    g_TOMenuOpenFlag = 1;
#endif
    TOMenuClearControlPadBuff();
    TOSetExeMessageWindowArea(TO_AREA_MENU);
    g_TOMenuOpenParam = openParam;
    TOTransTextureMenu();
#ifdef FFX_TARGET_SEP28
    TOSeqInitScene(TO_SEQ_MENU);
#else
    TOSeqBuffFlashScene(TO_SEQ_MENU);
#endif
    TkMenuStart(openParam);
    TOMenuClearControlPadBuff();
    TOSetExeMessageWindowArea(TO_AREA_FIELD);
#ifndef FFX_MSG_EARLY
    if (g_TOMenuOpenEnglish != MsGetSaveConfigEnglish()) {
        TOSwapInternationalMessageWindow();
    }
    g_TOMenuOpenFlag = 0;
#endif
    return 0;
}

void func_0021FED8(void) {
}

void TODrawMenu(void)
{
    TOSetAddPkt();
    TOOpenPktbuff();
    g_TODrawMenuFuncTable[g_TODrawMenuMode]();
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOClosePktbuff();
    TODrawKick();
    sceGsSyncPath(0, 0);
    TOInitAddPkt();
}

void TOInitMenuGraph(void) {
    SgDBuffDc **out = &g_TOMenuDBuffDc;
    *out = Sg_GetDBuffDC(&g_TOMenuDrawBuffIdx);
}

void TOSwapMenuDrawBuff(void)
{
    sceGsSyncPath(0, 0);
    TkSyncV(0);
    FlushCache(0);
    sceGsSwapDBuffDc(g_TOMenuDBuffDc, g_TOMenuDrawBuffIdx);
    g_TOMenuDrawBuffIdx++;
}

/* Keep D-pad and stick repeats separate. Held D-pad directions take priority in the getters. */
void TOMenuGetPadStatus(void)
{
    u16 previousHold = toPad.stickHold;
    int button;

    toPad.hold = 0;
    toPad.trigger = 0;
    toPad.repeat = 0;
    toPad.stickHold = 0;
    toPad.stickTrigger = 0;
    toPad.stickRepeat = 0;
    if (TkMenuGetDummyControlerFlag() == 1) {
        TkMenuFlushDummyControler();
    }
    if (TkMenuGetDummyControlerFlag() == 1) {
        toPad.hold = TkMenuGetDummyControler();
        toPad.hold2 = TkMenuGetDummyControler();
        toPad.trigger = TkMenuGetDummyControlerT();
        toPad.trigger2 = TkMenuGetDummyControlerT();
        toPad.repeat = TkMenuGetDummyControlerR();
        toPad.repeat2 = TkMenuGetDummyControlerR();
        toPad.leftX = TOMenuGetDummyAnalogControler(OP_PAD_LEFT_X);
        toPad.leftY = TOMenuGetDummyAnalogControler(OP_PAD_LEFT_Y);
    } else {
        toPad.hold = TkGetControlerHist(0, 0, 0);
        toPad.trigger = TkGetControlerTrigHist(0, 0, 0);
        toPad.repeat = TkGetControlerReptHist(0, 0, 0);
        toPad.hold2 = TkGetControlerHist(0, 0, 0);
        toPad.hold2 |= TkGetControlerHist(0, 0, -1);
        toPad.trigger2 = TkGetControlerTrigHist(0, 0, 0);
        toPad.trigger2 |= TkGetControlerTrigHist(0, 0, -1);
        toPad.repeat2 = TkGetControlerReptHist(0, 0, 0);
        toPad.repeat2 |= TkGetControlerReptHist(0, 0, -1);
        toPad.leftX = TkGetControlerAnalogHist(0, 0, OP_PAD_LEFT_X, 0);
        toPad.leftY = TkGetControlerAnalogHist(0, 0, OP_PAD_LEFT_Y, 0);
        toPad.stickHold = toPad.hold & ~OP_PAD_DIRECTIONS;
        if (toPad.leftY < MENU_STICK_LOW) {
            toPad.stickHold |= OP_PAD_UP;
        }
        if (toPad.leftY >= MENU_STICK_HIGH) {
            toPad.stickHold |= OP_PAD_DOWN;
        }
        if (toPad.leftX < MENU_STICK_LOW) {
            toPad.stickHold |= OP_PAD_LEFT;
        }
        if (toPad.leftX >= MENU_STICK_HIGH) {
            toPad.stickHold |= OP_PAD_RIGHT;
        }
        toPad.stickTrigger = toPad.stickHold & (previousHold ^ toPad.stickHold);
        for (button = 0; button < 16; button++) {
            u16 bit = 1 << button;

            if (bit == OP_PAD_START || bit == OP_PAD_SELECT) {
                continue;
            }
            if (toPad.stickTrigger & bit) {
                if (toPad.repeatTimer[button] == 0) {
                    toPad.stickRepeat |= bit;
                }
            } else {
                toPad.repeatTimer[button]++;
            }
            if ((toPad.stickHold & bit) == 0) {
                toPad.repeatTimer[button] = 0;
            }
            if (toPad.repeatTimer[button] == MENU_REPEAT_DELAY) {
                toPad.stickRepeat |= bit;
                toPad.repeatTimer[button] = MENU_REPEAT_DELAY - MENU_REPEAT_PERIOD;
            }
        }
    }
}

void TOMenuClearControlPadBuff(void)
{
    memset(&toPad, 0, sizeof(toPad));
    toPad.leftX = 0x80;
    toPad.leftY = 0x80;
    toPad.b20 = 0x80;
    toPad.b21 = 0x80;
}

u16 TOMenuGetControlPad(void)
{
    if (TkMenuGetDummyControlerFlag() == 1) {
        return g_TOMenuPadHold;
    }
    if (toPad.hold & OP_PAD_DIRECTIONS) {
        return toPad.hold;
    }
    return toPad.stickHold;
}

u16 TOMenuGetControlPadTrg(void)
{
    if (TkMenuGetDummyControlerFlag() == 1) {
        return g_TOMenuPadTrigger;
    }
    if (toPad.hold & OP_PAD_DIRECTIONS) {
        return toPad.trigger;
    }
    return toPad.stickTrigger;
}

u16 TOMenuGetControlPadRep(void)
{
    if (TkMenuGetDummyControlerFlag() == 1) {
        return g_TOMenuPadRepeat;
    }
    if (toPad.hold & OP_PAD_DIRECTIONS) {
        return toPad.repeat;
    }
    return toPad.stickRepeat;
}

u16 TOMenuGetSimpleControlPad(void)
{
    return g_TOMenuPadHold;
}

u16 TOMenuGetSimpleControlPadTrg(void)
{
    return g_TOMenuPadTrigger;
}

u16 TOMenuGetSimpleControlPadRep(void)
{
    return g_TOMenuPadRepeat;
}

u16 TOMenuGetControlPad2(void)
{
    return g_TOMenuPadHold2;
}

u16 TOMenuGetControlPadTrg2(void)
{
    return g_TOMenuPadTrigger2;
}

u16 TOMenuGetControlPadRep2(void)
{
    return g_TOMenuPadRepeat2;
}

int TOMenuGetControlPadAnalogHist(int port, int slot, int axis, int history)
{
    if (TkMenuGetDummyControlerFlag() == 1) {
        return TOMenuGetDummyAnalogControler(axis) & 0xFF;
    }
    return TkGetControlerAnalogHist(port, slot, axis, history);
}

void TODrawMenuEnvOnly(void)
{
    SgDBuff db; /* not used; the original keeps 0x230 bytes on the stack, the size of this type */

    TOMkpSetEnvScreenScissor();
}

void TOGetMainMenuDataP(void)
{
    if (toPad.trigger & OP_PAD_CROSS) {
        g_TOMenuOpenParam = 0;
        SndPlayClick(TO_CLICK_CANCEL);
    }
    if (toPad.trigger & OP_PAD_L2) {
        SndPlayClick(TO_CLICK_CURSOR);
        g_TODrawMenuMode2Flag = 1;
        TOInitMessageWindow(7);
        g_TODrawMenuMode = MENU_DRAW_MODE2;
    } else {
        if (TOMenuGetControlPadRep() & OP_PAD_UP) {
            SndPlayClick(TO_CLICK_CURSOR);
        }
        if (TOMenuGetControlPadRep() & OP_PAD_DOWN) {
            SndPlayClick(TO_CLICK_CURSOR);
        }
    }
}

void TODrawMenuBack(void)
{
    TOOpenPktbuff();
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    TOClosePktbuff();
    TODrawKick();
    sceGsSyncPath(0, 0);
}

void TODrawMenuMode6Nop(void) {
}

void TODrawMenuMode2Nop(void) {
}

void TODrawMenuResetOnZero(int keepMode)
{
    if (keepMode == 0) {
        g_TODrawMenuMode2Flag = 0;
        g_TODrawMenuMode = MENU_DRAW_ENV;
    }
}

int TOMenuAtelStart(void)
{
    AtelCommonSetUp(MENU_ATEL_CONTROLLER, MENU_ATEL_WORK, MENU_ATEL_SCRIPT, MENU_ATEL_TEXT, 0, 0);
    g_TOMenuAtelActiveFlag = 1;
    NO_RESULT;
}

void TOMenuAtelFree(void)
{
    if (g_TOMenuAtelActiveFlag != 0) {
        AtelCtrlRemove(MENU_ATEL_CONTROLLER);
        g_TOMenuAtelActiveFlag = 0;
    }
}

void TOMenuAtelReq(int level, int receiver, int entry)
{
    EvGameState *previous = AtelChangeCurrentCtrl(MENU_ATEL_CONTROLLER);

    AtelRegistSignalWithoutSameTag(0xFFFF, receiver, 0, level, entry);
    AtelSetCurrentCtrl(previous);
}

s32 TOMenuGetOpenParam(void)
{
    return g_TOMenuOpenParam;
}

void TOMenuToggleOpenParamHigh(s32 bits)
{
    g_TOMenuOpenParam = (bits ^ g_TOMenuOpenParam) & 0xFFFF0000;
}

int TOMenuQueuePushA(int firstArg, int secondArg)
{
    if (g_TOMenuQueueA.count >= 4) {
        return 0;
    }
    g_TOMenuQueueA.secondArg[g_TOMenuQueueA.count] = secondArg;
    g_TOMenuQueueA.firstArg[g_TOMenuQueueA.count] = firstArg;
    g_TOMenuQueueA.count++;
    return 1;
}

int TOMenuQueuePushB(int firstArg, int secondArg)
{
    if (g_TOMenuQueueB.count >= 4) {
        return 0;
    }
    g_TOMenuQueueB.secondArg[g_TOMenuQueueB.count] = secondArg;
    g_TOMenuQueueB.firstArg[g_TOMenuQueueB.count] = firstArg;
    g_TOMenuQueueB.count++;
    return 1;
}

#ifndef FFX_PARTIAL_EE
void (*g_TODrawMenuFuncTable[7])(void) PAL_DATA("menu_draw") = {
    TODrawMenuEnvOnly, TODrawMenuEnvOnly, TODrawMenuMode2Nop, 0,
    TOGetMainMenuDataP, TOGetMainMenuDataP, TODrawMenuMode6Nop
};
#endif
