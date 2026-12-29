/* tu_344 0x2d8780-0x2d89c8: low; ~Sqs (config/tu_map.tsv) */
/* Two unrelated parts. The first asks the sound driver on the IOP for its status and errors; the error state is shown
 * in the battle debug display, and an I/O error there makes the sound update turn off hard disk mode. The second part
 * sends text to the development host over DECI2 and works only in debug mode. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/sif_rpc.h"

#ifdef FFX_TARGET_SEP28
extern char g_SndSortOffMsg[], g_SndSortOnMsg[];
#endif

void SndSpuMemorySortSwitch(int a)
{
#ifdef FFX_TARGET_SEP28
    if (a) {
        printf(g_SndSortOffMsg);
    } else {
        printf(g_SndSortOnMsg);
    }
#endif
    g_SndSpuMemorySortSwitch = a;
    SqsSpuMemorySortSwitch(a);
}

u8 SndGetSpuMemorySortSwitch(void)
{
    return g_SndSpuMemorySortSwitch;
}

int SndSqsIopSoundSystemStatus(void)
{
    return SqsIopSoundSystemStatus();
}

int SndSqsReportIopSoundStatus(int i)
{
    return g_SndIopSoundStatus[i];
}

int SndSqsIopSoundErrorStatus(void)
{
    int mask = SqsIopSoundErrorStatus();
    int i;
    int bit;

    for (i = 0; i < 16; i++) {
        bit = 1 << i;
        if ((mask & bit) && !(g_SndIopErrorMask & bit)) {
            g_SndIopSoundStatus[i] = SqsReportIopSoundStatus(i);
        }
    }
    g_SndIopErrorMask = mask;
    return mask;
}

void SndSoundMuteSet(int a, int b)
{
    SqsSoundMuteSet(a, b);
}

int SndGetBattleWaveSendFlags(void)
{
    return SqsGetBattleWaveSendFlags();
}

int SndGetBattleWaveSendBlockedFlags(void)
{
    return SqsGetBattleWaveSendBlockedFlags();
}

int SndIopEioErrorStatus(void)
{
    if (SqsGetBattleWaveSendBlockedFlags() < 0) {
        return 1;
    }
    return 0;
}

void SndSqsAllVoiceTerminate(void)
{
    SqsAllVoiceTerminate();
}

#ifdef FFX_TARGET_SEP28
extern void *g_TkDebugFontBuffer;
extern u8 g_TkDebugFontFile[];
extern void *user_mallocD(s32, s32, u8 *, s32);
#if defined(_R5900) || defined(__R5900__)
extern void TkFreeDebugFont(void *) __asm__("user_free");
#else
extern void user_free(void *, int);
#define TkFreeDebugFont(ptr) user_free(ptr, MEM_OWNER_KATA)
#endif
extern void TkDebugFontInit(void *, int, int, int, int);

void TkDisableDebugFont(void)
{
    /* The preview passes only the payload to user_free. */
    TkFreeDebugFont(g_TkDebugFontBuffer);
}

void TkEnableDebugFont(void)
{
    void **buf = &g_TkDebugFontBuffer;
    *buf = user_mallocD(0x80000, MEM_OWNER_KATA, g_TkDebugFontFile, 29);
    TkDebugFontInit(*buf, 0x80000, 0x68000, 0x700, 0x730);
}
#endif

int func_20645B0(void);
int func_2064500(TkDeci2Packet *packet, int len);

void TkSendDeci2String(char *s)
{
    int i;

    if (TkIsDebug()) {
        TkDeci2Packet *p;
        strcpy(g_TkDeci2Packet.text, s);
        p = &g_TkDeci2Packet;
        p->length = strlen(g_TkDeci2Packet.text);
        while (func_20645B0() != 0)
            ;
        for (i = 0; i < 0x80; i++) {
            if (func_2064500(&g_TkDeci2Packet, sizeof(g_TkDeci2Packet)) >= 0) {
                break;
            }
            while (func_20645B0() != 0)
                ;
        }
    }
}

void TkInitDeci2(void)
{
    if (TkIsDebug()) {
        func_2064278(&g_TkDeci2Packet, sizeof(g_TkDeci2Packet), 0xEFFA, 0x45, 0x48);
        g_TkDeci2Packet.b08 = 0;
        g_TkDeci2Packet.b09 = 0;
    }
}

#ifndef FFX_PARTIAL_EE
/* The DECI2 send and header initialization both take sizeof this packet. */
TkDeci2Packet g_TkDeci2Packet PAL_DATA("tk_deci_packet") = { 0 };
#endif
