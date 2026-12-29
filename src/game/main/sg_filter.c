/* tu_025 0x117d78-0x1194e0: low; ~Sg (config/tu_map.tsv) */
/* Full-screen effects and frame setup of the main loop (sg_main.c). Sg_DrawFilter draws the active effects: flash,
 * fade to or from black or white, a color blended over the picture or subtracted from it, blur with the last picture,
 * and a blur behind a chosen depth. The Acc functions keep a copy of the picture in a second buffer and blend it in.
 * The rest sets the GS frame, scissor and clear at the start of each frame and for each screen. */
#define g_SgAccClearMode _hdr_g_SgAccClearMode
#define g_SgAccClearR _hdr_g_SgAccClearR
#define g_SgAccClearG _hdr_g_SgAccClearG
#define g_SgAccClearB _hdr_g_SgAccClearB
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/chr_gs_packet.h"
#undef g_SgAccClearMode
#undef g_SgAccClearR
#undef g_SgAccClearG
#undef g_SgAccClearB

typedef struct {
    u64 tbp0 : 14; u64 tbw : 6; u64 psm : 6; u64 tw : 4; u64 th : 4; u64 tcc : 1; u64 tfx : 2;
    u64 cbp : 14; u64 cpsm : 4; u64 csm : 1; u64 csa : 5; u64 cld : 3;
} GsTex0;

typedef u32 u128 __attribute__((mode(TI)));

typedef union {
    u128 q;
    struct {
        union {
            GsTex0 tex0;
            u64 raw;
        } u;
        s64 addr;
    } s;
} GsTex0Pkt;

GsAdEntry *Sg_GsGet(void);
void Sg_GsInc(void);
void Sg_GsTexHokan(int a);
void Sg_GsALPHA(int a, int b, int c, int d, int e);
void Sg_GsUV(int x, int y);
void Sg_GsUV2(int x, int y);
void Sg_GsTEXFLUSH(void);
void Sg_GsXYZF2V(int x, int y, int z);
void Sg_GsTEST(int a, int b, int c, int d, int e, int f, int g, int h);
void Sg_DrawFilterDispQuad(int a);
void yiGetBackColor(int *v);
extern s32 g_SgDebugFillY;
extern s8 g_SgDrawTargetPrev;
extern s8 g_SgAccClearMode;
extern s8 g_SgAccClearR;
extern s8 g_SgAccClearG;
extern s8 g_SgAccClearB;

void Sg_Flash(int frames, int red, int green, int blue)
{
    g_SgFlashCmd.kind = 6;
    g_SgFilterActiveMask |= 4;
    g_SgFlashCmd.counter = frames;
    g_SgFlashCmd.value.duration = frames;
    g_SgFlashCmd.r = red;
    g_SgFlashCmd.g = green;
    g_SgFlashCmd.b = blue;
}

void Sg_Fade_Common(int frames, int fadeIn, int white)
{
    FxSlot *s = &g_SgFxSlots[4];

    g_SgFilterActiveMask |= 0x10;
    if (fadeIn) {
        s->kind = white ? 4 : 2;
    } else {
        s->kind = white ? 5 : 3;
    }
    s->counter = frames;
    s->value.duration = frames;
    s->b = 0xFF;
    s->g = 0xFF;
    s->r = 0xFF;
}

void Sg_FadeOutW(int v)
{
    Sg_Fade_Common(v, 0, 1);
}

void Sg_FadeOut(int v)
{
    Sg_Fade_Common(v, 0, 0);
}

void Sg_FadeInW(int v)
{
    Sg_Fade_Common(v, 1, 1);
}

void Sg_FadeIn(int v)
{
    Sg_Fade_Common(v, 1, 0);
}

s16 Sg_GetBlur(void)
{
    return g_SgBlurAmount;
}

void Sg_Blur(int alpha)
{
    g_SgBlurCmd.kind = 1;
    g_SgFilterActiveMask |= 2;
    if (alpha) {
        g_SgBlurCmd.value.alpha = alpha;
        g_SgBlurCmd.counter = 1;
    } else {
        g_SgBlurCmd.counter = 0;
        g_SgBlurCmd.value.alpha = 0;
    }
}

s16 Sg_AccGetAlpha(void)
{
    return g_SgAccAlpha;
}

void Sg_AccSetAlpha(int alpha, int frames)
{
    FxSlot *s = g_SgFxSlots;

    s->kind = 0;
    g_SgFilterActiveMask |= 1;
    s->counter = frames;
    if (frames != 0) {
        s->target = alpha;
        s->step = (s->value.alpha - s->target >= 0 ? s->value.alpha - s->target : s->target - s->value.alpha) / frames;
        if (s->step == 0) {
            s->step = 1;
        }
    } else {
        s->value.alpha = alpha;
    }
    if (s->value.alpha != 0) {
        if (s->counter == 0) {
            s->counter = 1;
        }
    }
}

void Sg_FilterAdd(int red, int green, int blue, int alpha)
{
    FxSlot *s = (FxSlot *)&g_SgFilterCmd;

    s->kind = 7;
    g_SgFilterActiveMask |= 8;
    if (alpha != 0) {
        s->counter = 1;
        s->g = green;
        s->b = blue;
        s->value.alpha = alpha;
        s->r = red;
    } else {
        s->counter = 0;
    }
}

void Sg_FilterSub(int red, int green, int blue, int alpha)
{
    Sg_FilterAdd(red, green, blue, alpha);
    g_SgFilterCmd = 8;
}

void Sg_FlashReset(void)
{
    g_SgFlashCounter = 0;
}

int Sg_FilterReset(void)
{
    g_SgFilterCounter = 0;
    NO_RESULT;
}

void Sg_FadeReset(void)
{
    g_SgFadeCounter = 0;
}

s16 Sg_FadeGetCounter(void)
{
    return g_SgFadeCounter;
}

void Sg_DrawFilterFill(FxSlot *s, int v)
{
    Sg_GsRGBAQ(s->r, s->g, s->b, v);
    Sg_GsPRIM(0x46);
    Sg_GsXYZF2(0, 0);
    Sg_GsXYZF2(g_SgScreenWidth, g_SgScreenHeight);
}

s32 Sg_EnFocus(s32 v)
{
    s32 old = g_SgFocusEnable;

    g_SgFocusEnable = v & 1;
    return old;
}

s32 Sg_GetFocusEnable(void)
{
    return g_SgFocusEnable & 0x1;
}

s32 Sg_GetFocus(s32 i)
{
    return g_SgFocusTable[i];
}

int Sg_SetFocus(s32 i, s32 v)
{
    g_SgFocusTable[i] = v;
    if (v != 0) {
        g_SgFocusMask |= 1 << v;
        Sg_EnFocus(1);
    } else {
        g_SgFocusMask &= ~1;
    }
    NO_RESULT;
}

void Sg_ToggleEnableFocus(void)
{
    g_SgFocusEnable = (g_SgFocusEnable + 1) & 1;
    if (g_SgFocusEnable) {
        Sg_SetFocus(0, Sg_GetFocus(0));
        Sg_SetFocus(1, Sg_GetFocus(1));
    }
}

void Sg_FocusReset(void)
{
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    Sg_EnFocus(0);
}

void Sg_InitFilter(void)
{
    CALL_bzero_INT(g_SgFxSlots, sizeof(g_SgFxSlots));
    g_SgFilterActiveMask = 0;
    g_SgFocusMask = 0;
    Sg_FocusReset();
}

void Sg_DrawFilterDispQuad(int alpha)
{
    GsTex0Pkt *p = (GsTex0Pkt *)Sg_GsGet();

    p->q = 0;
    p->s.u.tex0.tbp0 = (u32)g_SgVramAddrDisp >> 6;
    p->s.u.tex0.tbw = 8;
    p->s.u.tex0.psm = SCE_GS_PSMCT24;
    p->s.u.tex0.tw = 9;
    p->s.u.tex0.th = 9;
    p->s.u.tex0.tcc = 0;
    p->s.u.tex0.tfx = 1;
    p->s.addr = 6;
    Sg_GsInc();
    Sg_GsTexHokan(0);
    Sg_GsALPHA(0, 1, 2, 1, alpha);
    Sg_GsPRIM(0x156);
    Sg_GsUV(0, 0);
    Sg_GsXYZF2(0, 0);
    Sg_GsUV2(0x200, 0x1A0);
    Sg_GsXYZF2(0x200, 0x1A0);
}

void Sg_DrawFilterQuad(int z)
{
    GsTex0Pkt *p;

    Sg_GsTEXFLUSH();
    p = (GsTex0Pkt *)Sg_GsGet();
    p->s.u.tex0.tbp0 = (u32)g_SgVramAddrDraw >> 6;
    p->s.u.tex0.tbw = 8;
    p->s.u.tex0.psm = SCE_GS_PSMCT24;
    p->s.u.tex0.tw = 9;
    p->s.u.tex0.th = 9;
    p->s.u.tex0.tcc = 0;
    p->s.u.tex0.tfx = 1;
    p->s.addr = 6;
    Sg_GsInc();
    Sg_GsTexHokan(1);
    Sg_GsALPHA(0, 1, 2, 1, 0x40);
    Sg_GsRGBAQ(0xFF, 0, 0, 0);
    Sg_GsPRIM(0x156);
    Sg_GsUV(2, 2);
    Sg_GsXYZF2V(0, 0, z);
    Sg_GsUV2(0x200, 0x1A0);
    Sg_GsXYZF2V(0x1FE, 0x19E, z);
}

void Sg_DrawFilter(void)
{
    s32 i;

    if (g_SgFilterActiveMask == 0 && g_SgFocusMask == 0) {
        return;
    }
    Sg_GsSetPacket(g_SgDrawEnvPacket);
    Sg_GsStart();
    if (g_SgFocusEnable != 0 && g_SgFocusMask != 0) {
        Sg_GsTEST(1, 1, 0, 0, 0, 0, 1, 2);
        if (g_SgFocusTable[0] != 0) {
            Sg_DrawFilterQuad(g_SgFocusTable[0]);
        }
        if (g_SgFocusTable[1] != 0) {
            Sg_DrawFilterQuad(g_SgFocusTable[1]);
        }
    }
    Sg_GsTEST(1, 1, 0, 0, 0, 0, 1, 1);
    for (i = 0; i < 5; i++) {
        FxSlot *s = &g_SgFxSlots[i];
        s32 v;

        if (s->counter == 0) {
            g_SgFilterActiveMask &= ~(1 << i);
            continue;
        }
        switch (s->kind) {
        case 6:
            v = (s->counter * 127) / s->value.duration;
            Sg_GsALPHA(0, 1, 2, 1, v);
            Sg_DrawFilterFill(s, v);
            s->counter--;
            break;
        case 4:
            v = (s->counter * 255) / s->value.duration;
            Sg_GsALPHA(0, 1, 2, 1, v);
            Sg_DrawFilterFill(s, v);
            s->counter--;
            break;
        case 5:
            s->counter--;
            if (s->counter == 0) {
                s->counter = 1;
                v = 0xFF;
            } else {
                v = 0xFF - (s->counter * 255) / s->value.duration;
            }
            Sg_GsALPHA(0, 1, 2, 1, v);
            Sg_DrawFilterFill(s, v);
            break;
        case 2:
            s->counter--;
            v = 0x7F - (s->counter * 127) / s->value.duration;
            Sg_GsALPHA(1, 2, 2, 2, v);
            Sg_DrawFilterFill(s, v);
            break;
        case 3:
            s->counter--;
            if (s->counter == 0) {
                s->counter = 1;
                v = 0;
            } else {
                v = (s->counter * 127) / s->value.duration;
            }
            Sg_GsALPHA(1, 2, 2, 2, v);
            Sg_DrawFilterFill(s, v);
            break;
        case 1:
            if (g_SgScreenWidth == 0x200) {
                Sg_DrawFilterDispQuad(s->value.alpha);
            }
            break;
        case 0:
            s->counter--;
            if (s->target != s->value.alpha) {
                if (s->value.alpha < s->target) {
                    s->value.alpha += s->step;
                    if (s->target < s->value.alpha) {
                        s->value.alpha = s->target;
                    }
                } else {
                    s->value.alpha -= s->step;
                    if (s->value.alpha < s->target) {
                        s->value.alpha = s->target;
                    }
                }
            }
            if (s->value.alpha != 0 && s->counter == 0) {
                s->counter = 1;
            }
            if (g_SgAccCurrentRequest == 0 && g_SgScreenWidth == 0x200) {
                Sg_AccDrawAlphaQuad(s->value.alpha);
            }
            break;
        case 7:
            Sg_GsALPHA(0, 1, 2, 1, s->value.alpha);
            Sg_DrawFilterFill(s, 0);
            break;
        case 8:
            Sg_GsALPHA(1, 0, 2, 2, s->value.alpha);
            Sg_DrawFilterFill(s, 0);
            break;
        }
    }
    Sg_GsEnd();
}

void Sg_DebugFill(s32 a)
{
    s32 temp_2;

    Sg_GsSetPacket(0);
    Sg_GsStart();
    Sg_GsFRAME(0, 0);
    Sg_GsSCISSOR(0, 0x200, 0, 0x340);
    Sg_GsTEST(1, 1, 0, 0, 0, 0, 1, 1);
    Sg_GsPRIM(6);
    if (a == -1) {
        Sg_GsRGBAQ(0, 0, 0, 0);
        Sg_GsXYZF2(0, 0);
        Sg_GsXYZF2(0x200, 0x340);
    } else {
        Sg_GsRGBAQ((a & 2) ? 0xFF : 0, (a & 4) ? 0xFF : 0, (a & 1) ? 0xFF : 0, 0);
        Sg_GsXYZF2(0, g_SgDebugFillY);
        Sg_GsXYZF2(0x200, g_SgDebugFillY + 4);
        if (a & 0xF0) {
            a >>= 4;
            Sg_GsRGBAQ((a & 2) ? 0xFF : 0, (a & 4) ? 0xFF : 0, (a & 1) ? 0xFF : 0, 0);
            Sg_GsXYZF2(0, g_SgDebugFillY);
            Sg_GsXYZF2(0x100, g_SgDebugFillY + 4);
        }
    }
    temp_2 = g_SgDebugFillY + 6;
    g_SgDebugFillY = temp_2;
    if (temp_2 >= 0xDD) {
        g_SgDebugFillY = 0;
    }
    Sg_GsEnd();
}

void Sg_AccRequestCurrent(int unused)
{
    g_SgAccCurrentRequest = 0x1;
}

void Sg_AccSetDrawMap(int v)
{
    g_SgAccDrawMapEnable = v;
}

void Sg_AccSetDrawChr(int v)
{
    g_SgAccDrawChrEnable = v;
}

void Sg_AccEnableBG(int v)
{
    g_SgAccBgEnable = v;
}

void Sg_AccDrawAlphaQuad(int a)
{
    GsTex0Pkt *p;

    Sg_GsTEXFLUSH();
    p = (GsTex0Pkt *)Sg_GsGet();
    p->s.u.tex0.tbp0 = 0x1A00;
    p->s.u.tex0.tbw = 8;
    p->s.u.tex0.psm = SCE_GS_PSMCT16S;
    p->s.u.tex0.tw = 9;
    p->s.u.tex0.th = 9;
    p->s.u.tex0.tcc = 0;
    p->s.u.tex0.tfx = 1;
    p->s.addr = 6;
    Sg_GsInc();
    Sg_GsTexHokan(0);
    Sg_GsALPHA(0, 1, 2, 1, a);
    Sg_GsPRIM(0x156);
    Sg_GsUV(0, 0);
    Sg_GsXYZF2(0, 0);
    Sg_GsUV2(0x200, 0x1A0);
    Sg_GsXYZF2(0x200, 0x1A0);
}

int sg_AccSetCurrent(void)
{
    if (g_SgAccCurrentRequest != 0) {
        GsTex0Pkt *p;

        Sg_GsSetPacket(g_SgDrawEnvPacket);
        Sg_GsStart();
        Sg_GsFRAME_16(0xD0, 0);
        Sg_GsTEXFLUSH();
        p = (GsTex0Pkt *)Sg_GsGet();
        p->s.u.raw = 0;
        p->s.u.tex0.tbp0 = (u32)g_SgVramAddrDraw >> 6;
        p->s.u.tex0.tbw = 8;
        p->s.u.tex0.psm = SCE_GS_PSMCT24;
        p->s.u.tex0.tw = 9;
        p->s.u.tex0.th = 9;
        p->s.u.tex0.tcc = 0;
        p->s.u.tex0.tfx = 1;
        p->s.addr = 6;
        Sg_GsInc();
        Sg_GsTexHokan(0);
        Sg_GsPRIM(0x116);
        Sg_GsUV(0, 0);
        Sg_GsXYZF2(0, 0);
        Sg_GsUV2(0x200, 0x1A0);
        Sg_GsXYZF2(0x200, 0x1A0);
        Sg_GsFRAME((u32)g_SgVramAddrDraw >> 11, 0);
        g_SgAccCurrentRequest = 0;
        Sg_GsEnd();
    }
    NO_RESULT;
}

void Sg_DrawSetFrame(void)
{
    switch (g_SgDrawTarget) {
    case 0:
        Sg_GsFRAME((s32)((u32)g_SgVramAddrDraw >> 0xB), 0);
        Sg_GsFRAME2((s32)((u32)g_SgVramAddrDraw >> 0xB), 0);
        break;
    case 1:
        Sg_GsFRAME_16(0xD0, 0);
        Sg_GsFRAME2_16(0xD0, 0);
        break;
    case 2:
        Sg_GsFRAME_16(((s32)g_SgDrawTargetAddr / 2048), 0);
        Sg_GsFRAME2_16(((s32)g_SgDrawTargetAddr / 2048), 0);
        break;
    }
}


void Sg_AccSetFrameChr(void)
{
    GsDmaPkt *buffer;

    buffer = Sg_GetSpadPtr();
    if (g_SgAccDrawChrEnable != 0)
    {
        Sg_GsSetPacket(buffer);
        Sg_GsStartVIF();
        if (g_SgAccDrawChrEnable != 0)
        {
            Sg_GsFRAME_16(0xD0, 0);
            Sg_GsFRAME2_16(0xD0, 0);
        }
        else
        {
            Sg_DrawSetFrame();
        }
        SendSpadToMFIFO(Sg_GsEnd2());
    }
}

void Sg_AccDrawBG(void)
{
    Sg_GsSetPacket(Sg_GetSpadPtr());
    Sg_GsStartVIF();
    if (g_SgAccBgEnable) {
        Sg_GsFRAME_16(0xD0, 0);
        Sg_GsFRAME2_16(0xD0, 0);
    } else {
        Sg_DrawSetFrame();
    }
    SendSpadToMFIFO(Sg_GsEnd2());
}

int Sg_AccSetFrameMap(void)
{
    GsDmaPkt *buffer;

    buffer = Sg_GetSpadPtr();
    if (g_SgAccDrawMapEnable != 0)
    {
        Sg_GsSetPacket(buffer);
        Sg_GsStartVIF();
        Sg_GsTEST(0, 0, 0, 0, 0, 0, 1, 1);
        Sg_GsZBUF(1);
        Sg_AccDrawAlphaQuad(0x80);
        Sg_GsZBUF(0);
        SendSpadToMFIFO(Sg_GsEnd2());
    }
    NO_RESULT;
}

void Sg_AccSetClear(int a, int b, int c, int d)
{
    g_SgAccClearMode = a;
    g_SgAccClearR = b;
    g_SgAccClearG = c;
    g_SgAccClearB = d;
}

void Sg_AccInit(void)
{
    Sg_AccSetAlpha(0, 0);
    Sg_AccSetDrawMap(0);
    Sg_AccRequestCurrent(0);
    Sg_AccSetDrawChr(0);
    Sg_AccEnableBG(0);
    Sg_AccSetClear(0, 0, 0, 0);
}

s32 Sg_DrawGetBase(void)
{
    return g_SgVramAddrDraw;
}

s32 Sg_VramGetAddrZ(void)
{
    return 0x84000;
}

s32 Sg_VramGetAddrDisp(void)
{
    return g_SgVramAddrDisp;
}

s32 Sg_VramGetAddrDraw(void)
{
    return g_SgVramAddrDraw;
}

void Sg_DrawSetClearIgnore(s8 v)
{
    g_SgClearIgnoreCount = v;
}

void Sg_DrawSetClearIgnoreZ(s8 v)
{
    g_SgClearIgnoreZFlag = v;
}

void Sg_DrawSetEnvironmentInit(void)
{
    s32 col[4];

    g_SgVramAddrDraw = (g_SgFrameCount & 1) ? 0 : 0x34000;
    g_SgVramAddrDisp = (g_SgFrameCount & 1) ? 0x34000 : 0;
    if (g_SgClearIgnoreZFlag != 0) {
        g_SgDrawTargetPrev = -1;
        g_SgClearIgnoreZFlag = 0;
    } else {
        g_SgDrawTargetPrev = 0;
    }
    yiGetBackColor(col);
    Sg_GsSetPacket(g_SgDrawEnvPacket);
    Sg_GsStart();
    Sg_GsDIMX();
    Sg_GsDTHE(0);
    Sg_GsFRAME((s32)((u32)g_SgVramAddrDraw >> 0xB), 0);
    Sg_GsXYOFFSET(0, 0);
    Sg_GsSCISSOR(0, g_SgScreenWidth, 0, g_SgScreenHeight);
    Sg_GsZBUF(0);
    Sg_GsFRAME2((s32)((u32)g_SgVramAddrDraw >> 0xB), 0);
    Sg_GsXYOFFSET2(0, 0);
    Sg_GsSCISSOR2(0, g_SgScreenWidth, 0, g_SgScreenHeight);
    Sg_GsZBUF2(0);
    if (g_SgClearIgnoreCount == 0) {
        Sg_GsTEST2(0, 0, 0, 0, 0, 0, 1, 1);
        Sg_GsPRIM(0x206);
        Sg_GsRGBAQ(col[0], col[1], col[2], 0);
        Sg_GsXYZF2(0, 0);
        Sg_GsXYZF2(g_SgScreenWidth, g_SgScreenHeight);
        if (g_SgAccClearMode != 0) {
            if (g_SgAccClearMode == 2) {
                Sg_GsRGBAQ(g_SgAccClearR, g_SgAccClearG, g_SgAccClearB, 0);
            }
            Sg_GsFRAME2_16(0xD0, 0);
            Sg_GsXYZF2(0, 0);
            Sg_GsXYZF2(g_SgScreenWidth, g_SgScreenHeight);
        }
    } else {
        g_SgClearIgnoreCount = g_SgClearIgnoreCount - 1;
    }
    Sg_GsEnd();
    Sg_GsSync();
    sceGsSyncPath(0, 0);
}

s32 Sg_DrawSetEnvironmentInitMovie(void)
{
    s32 pad[4];

    g_SgVramAddrDraw = (g_SgFrameCount & 1) ? 0 : (g_SgScreenWidth * g_SgScreenHeight);
    Sg_GsSetPacket(g_SgDrawEnvPacket);
    Sg_GsStart();
    Sg_GsFRAME((u32)g_SgVramAddrDraw >> 0xB, 0);
    Sg_GsXYOFFSET(0, 0);
    Sg_GsSCISSOR(0, g_SgScreenWidth, 0, g_SgScreenHeight);
    Sg_GsZBUF(1);
    Sg_GsFRAME2((u32)g_SgVramAddrDraw >> 0xB, 0);
    Sg_GsXYOFFSET2(0, 0);
    Sg_GsSCISSOR2(0, g_SgScreenWidth, 0, g_SgScreenHeight);
    Sg_GsZBUF2(1);
    Sg_GsEnd();
    Sg_GsSync();
    return sceGsSyncPath(0, 0);
}

void Sg_DrawSetEnvironment(int screen)
{
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp1C;
    s32 pad[4];
    GsDmaPkt *temp_16;
    s8 temp_16_2;

    temp_16 = Sg_GetSpadPtr();
    g_SgDrawTarget = MsGetScreenData(&sp10, &sp14, &sp18, &sp1C, &g_SgDrawTargetAddr);
    sp18 += 1;
    sp1C += 1;
    Sg_GsSetPacket(temp_16);
    Sg_GsStartVIF();
    temp_16_2 = g_SgDrawTarget;
    Sg_DrawSetFrame();
    if (temp_16_2 != g_SgDrawTargetPrev) {
        Sg_GsXYOFFSET2(0, 0);
        Sg_GsSCISSOR2(0, 0x200, 0, 0x1A1);
        Sg_GsTEST2(1, 0, 0, 2, 0, 0, 1, 1);
        Sg_GsPRIM(0x206);
        Sg_GsXYZF2(sp10, sp14);
        Sg_GsXYZF2(sp10 + sp18, sp14 + sp1C);
    }
    g_SgDrawTargetPrev = temp_16_2;
    Sg_GsXYOFFSET2(sp10, sp14);
    Sg_GsSCISSOR2(sp10, sp10 + sp18, sp14, sp14 + sp1C);
    Sg_GsXYOFFSET(sp10, sp14);
    Sg_GsSCISSOR(sp10, sp10 + sp18, sp14, sp14 + sp1C);
    SendSpadToMFIFO(Sg_GsEnd2());
}
