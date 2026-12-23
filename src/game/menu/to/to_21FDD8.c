/* tu_246 0x21fdd8-0x2207e8: low; ~TOMenuInit (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"

void TOMenuInit(void)
{
    g_TOMenuOpenFlag = 0;
    D_00323954 = 0;
    g_TOMenuOpenParam = 0;
    D_00692C00.count = 0;
    D_00692C20.count = 0;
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
    func_002DA610(0, 0);
    TOInitAddPkt();
}

void TOInitMenuGraph(void) {
    SgDBuffDc **out = &g_TOMenuDBuffDc;
    *out = Sg_GetDBuffDC(&g_TOMenuDrawBuffIdx);
}

void TOSwapMenuDrawBuff(void)
{
    func_002DA610(0, 0);
    TkSyncV(0);
    FlushCache(0);
    sceGsSwapDBuffDc(g_TOMenuDBuffDc, g_TOMenuDrawBuffIdx);
    g_TOMenuDrawBuffIdx++;
}

void TOMenuGetPadStatus(void)
{
    u16 prev = D_003238D0.stickHold;
    int i;

    D_003238D0.hold = 0;
    D_003238D0.trigger = 0;
    D_003238D0.repeat = 0;
    D_003238D0.stickHold = 0;
    D_003238D0.stickTrigger = 0;
    D_003238D0.stickRepeat = 0;
    if (TkMenuGetDummyControlerFlag() == 1) {
        TkMenuFlushDummyControler();
    }
    if (TkMenuGetDummyControlerFlag() == 1) {
        D_003238D0.hold = TkMenuGetDummyControler();
        D_003238D0.hold2 = TkMenuGetDummyControler();
        D_003238D0.trigger = TkMenuGetDummyControlerT();
        D_003238D0.trigger2 = TkMenuGetDummyControlerT();
        D_003238D0.repeat = TkMenuGetDummyControlerR();
        D_003238D0.repeat2 = TkMenuGetDummyControlerR();
        D_003238D0.leftX = TOMenuGetDummyAnalogControler(2);
        D_003238D0.leftY = TOMenuGetDummyAnalogControler(3);
    } else {
        D_003238D0.hold = TkGetControlerHist(0, 0, 0);
        D_003238D0.trigger = TkGetControlerTrigHist(0, 0, 0);
        D_003238D0.repeat = TkGetControlerReptHist(0, 0, 0);
        D_003238D0.hold2 = TkGetControlerHist(0, 0, 0);
        D_003238D0.hold2 |= TkGetControlerHist(0, 0, -1);
        D_003238D0.trigger2 = TkGetControlerTrigHist(0, 0, 0);
        D_003238D0.trigger2 |= TkGetControlerTrigHist(0, 0, -1);
        D_003238D0.repeat2 = TkGetControlerReptHist(0, 0, 0);
        D_003238D0.repeat2 |= TkGetControlerReptHist(0, 0, -1);
        D_003238D0.leftX = TkGetControlerAnalogHist(0, 0, 2, 0);
        D_003238D0.leftY = TkGetControlerAnalogHist(0, 0, 3, 0);
        D_003238D0.stickHold = D_003238D0.hold & 0xFFF;
        if (D_003238D0.leftY < 0x18) {
            D_003238D0.stickHold |= 0x1000;
        }
        if (D_003238D0.leftY >= 0xE9) {
            D_003238D0.stickHold |= 0x4000;
        }
        if (D_003238D0.leftX < 0x18) {
            D_003238D0.stickHold |= 0x8000;
        }
        if (D_003238D0.leftX >= 0xE9) {
            D_003238D0.stickHold |= 0x2000;
        }
        D_003238D0.stickTrigger = D_003238D0.stickHold & (prev ^ D_003238D0.stickHold);
        for (i = 0; i < 16; i++) {
            u16 bit = 1 << i;

            if (bit == 0x800 || bit == 0x100) {
                continue;
            }
            if (D_003238D0.stickTrigger & bit) {
                if (D_003238D0.repeatTimer[i] == 0) {
                    D_003238D0.stickRepeat |= bit;
                }
            } else {
                D_003238D0.repeatTimer[i]++;
            }
            if ((D_003238D0.stickHold & bit) == 0) {
                D_003238D0.repeatTimer[i] = 0;
            }
            if (D_003238D0.repeatTimer[i] == 14) {
                D_003238D0.stickRepeat |= bit;
                D_003238D0.repeatTimer[i] = 9;
            }
        }
    }
}

void TOMenuClearControlPadBuff(void)
{
    memset(&D_003238D0, 0, 0x40);
    D_003238D0.leftX = 0x80;
    D_003238D0.leftY = 0x80;
    D_003238D0.b20 = 0x80;
    D_003238D0.b21 = 0x80;
}

u16 TOMenuGetControlPad(void)
{
    if (TkMenuGetDummyControlerFlag() == 1) {
        return g_TOMenuPadHold;
    }
    if (D_003238D0.hold & 0xF000) {
        return D_003238D0.hold;
    }
    return D_003238D0.stickHold;
}

u16 TOMenuGetControlPadTrg(void)
{
    if (TkMenuGetDummyControlerFlag() == 1) {
        return g_TOMenuPadTrigger;
    }
    if (D_003238D0.hold & 0xF000) {
        return D_003238D0.trigger;
    }
    return D_003238D0.stickTrigger;
}

u16 TOMenuGetControlPadRep(void)
{
    if (TkMenuGetDummyControlerFlag() == 1) {
        return g_TOMenuPadRepeat;
    }
    if (D_003238D0.hold & 0xF000) {
        return D_003238D0.repeat;
    }
    return D_003238D0.stickRepeat;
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
    if (D_003238D0.trigger & 0x40) {
        g_TOMenuOpenParam = 0;
        SndPlayClick(4);
    }
    if (D_003238D0.trigger & 1) {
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
    func_002DA610(0, 0);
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
    AtelCommonSetUp(6, (u8 *)0x1D34B00, (ScrBlobQ *)0x1D36B00, (AtelTextEntry *)0x1D3EB00, 0, 0);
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
    if (D_00692C00.count >= 4) {
        return 0;
    }
    D_00692C00.h[D_00692C00.count] = b;
    D_00692C00.w[D_00692C00.count] = a;
    D_00692C00.count++;
    return 1;
}

int TOMenuQueuePushB(int a, int b)
{
    if (D_00692C20.count >= 4) {
        return 0;
    }
    D_00692C20.h[D_00692C20.count] = b;
    D_00692C20.w[D_00692C20.count] = a;
    D_00692C20.count++;
    return 1;
}
