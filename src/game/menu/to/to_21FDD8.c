/* tu_246 0x21fdd8-0x2207e8: low; ~TOMenuInit (config/tu_map.tsv) */
#define TOInitMenuGraph _hdr_TOInitMenuGraph
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#undef TOInitMenuGraph

void TOMenuInit(void)
{
    g_TOMenuOpenFlag = 0;
    D_00323954 = 0;
    g_TOMenuOpenParam = 0;
    D_00692C00.n = 0;
    D_00692C20.n = 0;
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

typedef struct {
    u8 pad00[2];
    s8 rep[16];
    u16 h12;
    u16 h14;
    u16 h16;
    u16 h18;
    u16 h1A;
    u16 h1C;
    u8 b1E;
    u8 b1F;
    u8 b20;
    u8 b21;
    u16 h22;
    u16 h24;
    u16 h26;
    u8 pad28[0x18];
} PadBlockFull;

extern PadBlockFull _pad_D_003238D0 __asm__("D_003238D0");

void TOMenuGetPadStatus(void)
{
    u16 prev = _pad_D_003238D0.h22;
    int i;

    _pad_D_003238D0.h12 = 0;
    _pad_D_003238D0.h14 = 0;
    _pad_D_003238D0.h16 = 0;
    _pad_D_003238D0.h22 = 0;
    _pad_D_003238D0.h24 = 0;
    _pad_D_003238D0.h26 = 0;
    if (TkMenuGetDummyControlerFlag() == 1) {
        TkMenuFlushDummyControler();
    }
    if (TkMenuGetDummyControlerFlag() == 1) {
        _pad_D_003238D0.h12 = TkMenuGetDummyControler();
        _pad_D_003238D0.h18 = TkMenuGetDummyControler();
        _pad_D_003238D0.h14 = TkMenuGetDummyControlerT();
        _pad_D_003238D0.h1A = TkMenuGetDummyControlerT();
        _pad_D_003238D0.h16 = TkMenuGetDummyControlerR();
        _pad_D_003238D0.h1C = TkMenuGetDummyControlerR();
        _pad_D_003238D0.b1E = TOMenuGetDummyAnalogControler(2);
        _pad_D_003238D0.b1F = TOMenuGetDummyAnalogControler(3);
    } else {
        _pad_D_003238D0.h12 = TkGetControlerHist(0, 0, 0);
        _pad_D_003238D0.h14 = TkGetControlerTrigHist(0, 0, 0);
        _pad_D_003238D0.h16 = TkGetControlerReptHist(0, 0, 0);
        _pad_D_003238D0.h18 = TkGetControlerHist(0, 0, 0);
        _pad_D_003238D0.h18 |= TkGetControlerHist(0, 0, -1);
        _pad_D_003238D0.h1A = TkGetControlerTrigHist(0, 0, 0);
        _pad_D_003238D0.h1A |= TkGetControlerTrigHist(0, 0, -1);
        _pad_D_003238D0.h1C = TkGetControlerReptHist(0, 0, 0);
        _pad_D_003238D0.h1C |= TkGetControlerReptHist(0, 0, -1);
        _pad_D_003238D0.b1E = TkGetControlerAnalogHist(0, 0, 2, 0);
        _pad_D_003238D0.b1F = TkGetControlerAnalogHist(0, 0, 3, 0);
        _pad_D_003238D0.h22 = _pad_D_003238D0.h12 & 0xFFF;
        if (_pad_D_003238D0.b1F < 0x18) {
            _pad_D_003238D0.h22 |= 0x1000;
        }
        if (_pad_D_003238D0.b1F >= 0xE9) {
            _pad_D_003238D0.h22 |= 0x4000;
        }
        if (_pad_D_003238D0.b1E < 0x18) {
            _pad_D_003238D0.h22 |= 0x8000;
        }
        if (_pad_D_003238D0.b1E >= 0xE9) {
            _pad_D_003238D0.h22 |= 0x2000;
        }
        _pad_D_003238D0.h24 = _pad_D_003238D0.h22 & (prev ^ _pad_D_003238D0.h22);
        for (i = 0; i < 16; i++) {
            u16 bit = 1 << i;

            if (bit == 0x800 || bit == 0x100) {
                continue;
            }
            if (_pad_D_003238D0.h24 & bit) {
                if (_pad_D_003238D0.rep[i] == 0) {
                    _pad_D_003238D0.h26 |= bit;
                }
            } else {
                _pad_D_003238D0.rep[i]++;
            }
            if ((_pad_D_003238D0.h22 & bit) == 0) {
                _pad_D_003238D0.rep[i] = 0;
            }
            if (_pad_D_003238D0.rep[i] == 14) {
                _pad_D_003238D0.h26 |= bit;
                _pad_D_003238D0.rep[i] = 9;
            }
        }
    }
}

void TOMenuClearControlPadBuff(void)
{
    func_002EF0D0(&D_003238D0, 0, 0x40);
    D_003238D0.b1E = 0x80;
    D_003238D0.b1F = 0x80;
    D_003238D0.b20 = 0x80;
    D_003238D0.b21 = 0x80;
}

u16 TOMenuGetControlPad(void)
{
    if (TkMenuGetDummyControlerFlag() == 1) {
        return g_TOMenuPadHold;
    }
    if (D_003238D0.h12 & 0xF000) {
        return D_003238D0.h12;
    }
    return D_003238D0.h22;
}

u16 TOMenuGetControlPadTrg(void)
{
    if (TkMenuGetDummyControlerFlag() == 1) {
        return g_TOMenuPadTrigger;
    }
    if (D_003238D0.h12 & 0xF000) {
        return D_003238D0.h14;
    }
    return D_003238D0.h24;
}

u16 TOMenuGetControlPadRep(void)
{
    if (TkMenuGetDummyControlerFlag() == 1) {
        return g_TOMenuPadRepeat;
    }
    if (D_003238D0.h12 & 0xF000) {
        return D_003238D0.h16;
    }
    return D_003238D0.h26;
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
    char buf[0x230]; /* DEBT(PADDING): unused local keeps the original frame size */

    TOMkpSetEnvScreenScissor();
}

void TOGetMainMenuDataP(void)
{
    if (D_003238D0.h14 & 0x40) {
        g_TOMenuOpenParam = 0;
        SndPlayClick(4);
    }
    if (D_003238D0.h14 & 1) {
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

void TOMenuAtelStart(void)
{
    AtelCommonSetUp(6, (u8 *)0x1D34B00, (ScrBlobQ *)0x1D36B00, (AtelTextEntry *)0x1D3EB00, 0, 0);
    g_TOMenuAtelActiveFlag = 1;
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
    if (D_00692C00.n >= 4) {
        return 0;
    }
    D_00692C00.h[D_00692C00.n] = b;
    D_00692C00.w[D_00692C00.n] = a;
    D_00692C00.n++;
    return 1;
}

int TOMenuQueuePushB(int a, int b)
{
    if (D_00692C20.n >= 4) {
        return 0;
    }
    D_00692C20.h[D_00692C20.n] = b;
    D_00692C20.w[D_00692C20.n] = a;
    D_00692C20.n++;
    return 1;
}
