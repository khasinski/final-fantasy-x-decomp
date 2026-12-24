/* tu_344 0x2d8780-0x2d89c8: low; ~Sqs (config/tu_map.tsv) */
/* Two unrelated parts. The first asks the sound driver on the IOP for its status and errors; the error state is shown
 * in the battle debug display, and an I/O error there makes the sound update turn off hard disk mode. The second part
 * sends text to the development host over DECI2 and works only in debug mode. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/sif_rpc.h"

void SndSpuMemorySortSwitch(int a)
{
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
