/* tu_246 0x21fdd8-0x2207e8: low; ~TOMenuInit (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_work_addr.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"

void TOMenuInit(void)
{
    g_TOMenuOpenFlag = 0;
    g_TkMenuTutoActive = 0;
    g_TOMenuOpenParam = 0;
    g_TOMenuQueueA.count = 0;
    g_TOMenuQueueB.count = 0;
    TOMenuClearControlPadBuff();
}

int TOMenuOpen(int a)
{
    u8 pad[0x90]; /* DEBT(PADDING): unused local area */

    if (AtelGetHyoukaMenuEnable() != 1 && a == 0) {
        return 1;
    }
    if (MsBattleGetStatus() != 0) {
        return 1;
    }
    g_TOMenuOpenEnglish = MsGetSaveConfigEnglish();
    g_TOMenuOpenFlag = 1;
    TOMenuClearControlPadBuff();
    TOSetExeMessageWindowArea(2);
    g_TOMenuOpenParam = a;
    TOTransTextureMenu();
    TOSeqBuffFlashScene(1);
    TkMenuStart(a);
    TOMenuClearControlPadBuff();
    TOSetExeMessageWindowArea(0);
    if (g_TOMenuOpenEnglish != MsGetSaveConfigEnglish()) {
        TOSwapInternationalMessageWindow();
    }
    g_TOMenuOpenFlag = 0;
    return 0;
}

void func_0021FED8(void) {
}

void TODrawMenu(void)
{
    TOSetAddPkt();
    TOOpenPktbuff();
    g_TODrawMenuFuncTable[g_TODrawMenuMode]();
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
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

void TOMenuGetPadStatus(void)
{
    u16 prev = toPad.stickHold;
    int i;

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
        toPad.leftX = TOMenuGetDummyAnalogControler(2);
        toPad.leftY = TOMenuGetDummyAnalogControler(3);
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
        toPad.leftX = TkGetControlerAnalogHist(0, 0, 2, 0);
        toPad.leftY = TkGetControlerAnalogHist(0, 0, 3, 0);
        toPad.stickHold = toPad.hold & 0xFFF;
        if (toPad.leftY < 0x18) {
            toPad.stickHold |= 0x1000;
        }
        if (toPad.leftY >= 0xE9) {
            toPad.stickHold |= 0x4000;
        }
        if (toPad.leftX < 0x18) {
            toPad.stickHold |= 0x8000;
        }
        if (toPad.leftX >= 0xE9) {
            toPad.stickHold |= 0x2000;
        }
        toPad.stickTrigger = toPad.stickHold & (prev ^ toPad.stickHold);
        for (i = 0; i < 16; i++) {
            u16 bit = 1 << i;

            if (bit == 0x800 || bit == 0x100) {
                continue;
            }
            if (toPad.stickTrigger & bit) {
                if (toPad.repeatTimer[i] == 0) {
                    toPad.stickRepeat |= bit;
                }
            } else {
                toPad.repeatTimer[i]++;
            }
            if ((toPad.stickHold & bit) == 0) {
                toPad.repeatTimer[i] = 0;
            }
            if (toPad.repeatTimer[i] == 14) {
                toPad.stickRepeat |= bit;
                toPad.repeatTimer[i] = 9;
            }
        }
    }
}

void TOMenuClearControlPadBuff(void)
{
    memset(&toPad, 0, 0x40);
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
    if (toPad.hold & 0xF000) {
        return toPad.hold;
    }
    return toPad.stickHold;
}

u16 TOMenuGetControlPadTrg(void)
{
    if (TkMenuGetDummyControlerFlag() == 1) {
        return g_TOMenuPadTrigger;
    }
    if (toPad.hold & 0xF000) {
        return toPad.trigger;
    }
    return toPad.stickTrigger;
}

u16 TOMenuGetControlPadRep(void)
{
    if (TkMenuGetDummyControlerFlag() == 1) {
        return g_TOMenuPadRepeat;
    }
    if (toPad.hold & 0xF000) {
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

int TOMenuGetControlPadAnalogHist(int a, int b, int c, int d)
{
    if (TkMenuGetDummyControlerFlag() == 1) {
        return TOMenuGetDummyAnalogControler(c) & 0xFF;
    }
    return TkGetControlerAnalogHist(a, b, c, d);
}

void TODrawMenuEnvOnly(void)
{
    SgDBuff db; /* not used; the original keeps 0x230 bytes on the stack, the size of this type */

    TOMkpSetEnvScreenScissor();
}

void TOGetMainMenuDataP(void)
{
    if (toPad.trigger & 0x40) {
        g_TOMenuOpenParam = 0;
        SndPlayClick(4);
    }
    if (toPad.trigger & 1) {
        SndPlayClick(1);
        D_00692C3C = 1;
        TOInitMessageWindow(7);
        g_TODrawMenuMode = 2;
    } else {
        if (TOMenuGetControlPadRep() & 0x1000) {
            SndPlayClick(1);
        }
        if (TOMenuGetControlPadRep() & 0x4000) {
            SndPlayClick(1);
        }
    }
}

void TODrawMenuBack(void)
{
    TOOpenPktbuff();
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOClosePktbuff();
    TODrawKick();
    sceGsSyncPath(0, 0);
}

void TODrawMenuMode6Nop(void) {
}

void TODrawMenuMode2Nop(void) {
}

void TODrawMenuResetOnZero(int a)
{
    if (a == 0) {
        D_00692C3C = 0;
        g_TODrawMenuMode = 0;
    }
}

int TOMenuAtelStart(void)
{
    AtelCommonSetUp(6, MENU_ATEL_WORK, MENU_ATEL_SCRIPT, MENU_ATEL_TEXT, 0, 0);
    g_TOMenuAtelActiveFlag = 1;
    NO_RESULT;
}

void TOMenuAtelFree(void)
{
    if (g_TOMenuAtelActiveFlag != 0) {
        AtelCtrlRemove(6);
        g_TOMenuAtelActiveFlag = 0;
    }
}

void TOMenuAtelReq(int a, int b, int c)
{
    EvGameState *h = AtelChangeCurrentCtrl(6);

    AtelRegistSignalWithoutSameTag(0xFFFF, b, 0, a, c);
    AtelSetCurrentCtrl(h);
}

s32 TOMenuGetOpenParam(void)
{
    return g_TOMenuOpenParam;
}

void TOMenuToggleOpenParamHigh(s32 v)
{
    g_TOMenuOpenParam = (v ^ g_TOMenuOpenParam) & 0xFFFF0000;
}

int TOMenuQueuePushA(int a, int b)
{
    if (g_TOMenuQueueA.count >= 4) {
        return 0;
    }
    g_TOMenuQueueA.secondArg[g_TOMenuQueueA.count] = b;
    g_TOMenuQueueA.firstArg[g_TOMenuQueueA.count] = a;
    g_TOMenuQueueA.count++;
    return 1;
}

int TOMenuQueuePushB(int a, int b)
{
    if (g_TOMenuQueueB.count >= 4) {
        return 0;
    }
    g_TOMenuQueueB.secondArg[g_TOMenuQueueB.count] = b;
    g_TOMenuQueueB.firstArg[g_TOMenuQueueB.count] = a;
    g_TOMenuQueueB.count++;
    return 1;
}
