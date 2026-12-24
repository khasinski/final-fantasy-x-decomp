/* tu_276 0x251178-0x254028: medium; ~Sqs (config/tu_map.tsv) */
/* EE side of the sound driver: sends commands to the IOP module IOPSOUND.IRX over two SIF RPC channels. Most calls
 * only append a packet; the queue is sent in one RPC, and the answer updates the play status of music and sound
 * effects. Groups: music, sound effects, voice, wave memory and reverb; streaming for movies, battle effects and
 * shouts, with an ADPCM decoder; SPU and memory reports. The game reaches most of it through snd/. */
#include "common.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"

int SqsIopCommandSend(void);

int Sqs_CallRpc(int cmd, int nowait)
{
    int i;

    while (sceSifCheckStatRpc(g_SqsIopRpcClient) != 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
    while (sceSifCallRpc(g_SqsIopRpcClient, cmd, nowait == 0, g_SqsRpcSendBuf, 0x40, g_SqsRpcRecvBuf, 0x400, 0, 0) < 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
    NO_RESULT;
}

void Sqs_CallRpc2(int cmd, int nowait, SifRpcEndFunc endfunc, volatile void *efarg) /* volatile: SIF RPC async callback arg */
{
    int i;

    while (sceSifCheckStatRpc(&g_SqsIopRpcClient2) != 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
    while (sceSifCallRpc(&g_SqsIopRpcClient2, cmd, nowait == 0, g_SqsStandbyRpcSendBuf, 0x40, g_SqsStandbyRpcRecvBuf, 0x40, endfunc, efarg) < 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
}

extern char g_SqsRequestOverMsg[];
void SqsIopCommandAppend(int cmd, sptr a, int b, int c, int d, int e, int f, int g)
{
    int i;
    u16 *src;
    u16 *dst;

    switch (cmd) {
    case 0x34:
        if ((int *)(g_SqsCmdPacketCursor + 4) > &g_SqsIopWaveInfoBuf) {
            if (g_SqsDebugFlags & 1) {
                printf(g_SqsRequestOverMsg);
            }
            SqsIopCommandSend();
        }
        g_SqsCmdPacketCursor->w0 = cmd;
        g_SqsCmdPacketCursor->w4 = b;
        g_SqsCmdPacketCursor->w8 = c;
        strcpy((char *)&g_SqsCmdPacketCursor->wC, (const char *)a);
        g_SqsCmdPacketCursor += 4;
        break;
    case 0xE:
        if ((int *)(g_SqsCmdPacketCursor + 2) > &g_SqsIopWaveInfoBuf) {
            if (g_SqsDebugFlags & 1) {
                printf(g_SqsRequestOverMsg);
            }
            SqsIopCommandSend();
        }
        g_SqsCmdPacketCursor->w0 = cmd;
        src = (u16 *)a;
        dst = (u16 *)(g_SqsCmdPacketCursor + 1);
        for (i = 0xF; i >= 0; i--) {
            *dst++ = *src++;
        }
        g_SqsCmdPacketCursor += 2;
        break;
    default:
        if ((int *)(g_SqsCmdPacketCursor + 1) > &g_SqsIopWaveInfoBuf) {
            if (g_SqsDebugFlags & 1) {
                printf(g_SqsRequestOverMsg);
            }
            SqsIopCommandSend();
        }
        g_SqsCmdPacketCursor->w0 = cmd;
        g_SqsCmdPacketCursor->w4 = a;
        g_SqsCmdPacketCursor->w8 = b;
        g_SqsCmdPacketCursor->wC = c;
        g_SqsCmdPacketCursor->w10 = d;
        g_SqsCmdPacketCursor->w14 = e;
        g_SqsCmdPacketCursor->w18 = f;
        g_SqsCmdPacketCursor->w1C = g;
        g_SqsCmdPacketCursor++;
        break;
    }
}

/* DEBT(NAME): the order in SqsIopCommandSend depends on this name; the global should be called g_SqsStatusHistoryReply6. */
extern SqsStatusHistory g_SqsStatusHistoryReply6 __asm__("g_SqsReply6History");
extern SqsStatusHistory g_SqsStatusHistoryReply12;
extern SqsStatusHistory g_SqsStatusHistoryReply13;
extern u32 g_SqsIopCmdReply[];
extern u8 g_SqsIopCmdSendBuf[];
extern s32 g_SqsIopShoutBufAddr;

int SqsIopCommandSend(void)
{
    int i;
    int size;

    while (sceSifCheckStatRpc(g_SqsIopRpcClient) != 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
    size = (((sptr)g_SqsCmdPacketCursor - (sptr)g_SqsCmdPacketBase) >> 5) << 5;
    while (sceSifCallRpc(g_SqsIopRpcClient, 0, 1, g_SqsIopCmdSendBuf, size, g_SqsIopCmdReply, 0x40, 0, 0) < 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
    g_SqsCmdPacketCursor = g_SqsCmdPacketBase;
    g_SqsStatusHistory.oldest = g_SqsStatusHistory.older;
    g_SqsStatusHistory.older = g_SqsStatusHistory.previous;
    g_SqsStatusHistory.previous = g_SqsStatusHistory.current;
    g_SqsStatusHistoryReply6.oldest = g_SqsStatusHistoryReply6.older;
    g_SqsStatusHistoryReply6.older = g_SqsStatusHistoryReply6.previous;
    g_SqsStatusHistoryReply6.previous = g_SqsStatusHistoryReply6.current;
    g_SqsStatusHistoryReply12.oldest = g_SqsStatusHistoryReply12.older;
    g_SqsStatusHistoryReply12.older = g_SqsStatusHistoryReply12.previous;
    g_SqsStatusHistoryReply12.previous = g_SqsStatusHistoryReply12.current;
    g_SqsStatusHistoryReply13.oldest = g_SqsStatusHistoryReply13.older;
    g_SqsStatusHistoryReply13.older = g_SqsStatusHistoryReply13.previous;
    g_SqsStatusHistoryReply13.previous = g_SqsStatusHistoryReply13.current;
    g_SqsStatusHistory.current = g_SqsIopCmdReply[4];
    g_SqsStatusHistoryReply6.current = g_SqsIopCmdReply[6];
    g_SqsStatusHistoryReply12.current = g_SqsIopCmdReply[12];
    g_SqsStatusHistoryReply13.current = g_SqsIopCmdReply[13];
    return g_SqsStandbyCounts[1];
}

int SqsSifDmaStart(int unused, const void *source, int iopAddress, int size)
{
    int r;

    FlushCache(0);
    g_SqsSifDmaTransfers[0].eeAddress = (u32)(uptr)source;
    g_SqsSifDmaTransfers[0].iopAddress = iopAddress;
    g_SqsSifDmaTransfers[0].size = size;
    g_SqsSifDmaTransfers[0].attributes.word = SIF_DMA_NORMAL;
    do {
        r = sceSifSetDma(g_SqsSifDmaTransfers, 1);
    } while (r == 0);
    g_SqsSifDmaId = r;
    return r;
}

int SqsSifDmaState(int a, int wait)
{
    int i;
    int r;

    FlushCache(0);
    i = 1;
    do {
        if (i != 0) { /* no delay before the first poll */
            i = 0;
        } else {
            for (i = 0x10000; i != -1; i--) {
            }
        }
        r = sceSifDmaStat(g_SqsSifDmaId);
    } while (wait != 0 && r >= 0);
    return r;
}

void SqsReportStandbyEndFunc(volatile void *unused) /* volatile: SIF RPC async completion callback */
{
    g_SqsStandbyCounts[1] = *g_SqsStandbyRpcRecvBuf;
    if (g_SqsStandbyEndFunc != 0) {
        g_SqsStandbyEndFunc(g_SqsStandbyEndFuncArg);
    }
    g_SqsBattleWaveSendFlags &= ~1;
}

/* Returns 1 while the data is still being sent and 0 when the transfer is complete, the opposite of the name. */
int SqsDataSendingCompleted(int a)
{
    int r = SqsSifDmaState(1, a);

    if (r < 0) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

void (*SqsSetStandbyEndFunc(void (*a0)(int), int a1))(int)
{
    void (*old)(int) = g_SqsStandbyEndFunc;

    g_SqsStandbyEndFunc = a0;
    g_SqsStandbyEndFuncArg = a1;
    return old;
}

int SqsReportStandbyStatus(int wait)
{
    int i;

    if (wait != 0 && g_SqsStandbyCounts[0] != g_SqsStandbyCounts[1]) {
        if (g_SqsCmdPacketCursor > g_SqsCmdPacketBase) {
            SqsIopCommandSend();
        }
        if (g_SqsStandbyEndFunc == 0) {
            while (g_SqsStandbyCounts[0] != g_SqsStandbyCounts[1]) {
                for (i = 0x10000; i != -1; i--) {
                }
            }
        }
    }
    return g_SqsStandbyCounts[0] - g_SqsStandbyCounts[1];
}

void SqsReportStandby(void)
{
    SqsReportStandbyStatus(1);
    g_SqsStandbyCounts[0]++;
    g_SqsStandbyRpcSendBuf[0] = 1;
    g_SqsStandbyRpcSendBuf[1] = g_SqsStandbyCounts[0];
    Sqs_CallRpc2(0, 0, SqsReportStandbyEndFunc, 0);
}

int SqsIopSoundSystemStatus(void)
{
    return g_SqsIopStatus[0];
}

int SqsIopSoundErrorStatus(void)
{
    return g_SqsIopStatus[1];
}

int SqsReportIopSoundStatus(int i)
{
    return g_SqsIopStatus[i];
}

int SqsGetBattleWaveSendFlags(void)
{
    return g_SqsBattleWaveSendFlags;
}

int SqsGetBattleWaveSendBlockedFlags(void)
{
    return g_SqsBattleWaveSendBlockedFlags;
}

void SqsAllVoiceTerminate(void)
{
    SqsIopCommandAppend(0x0, 0, 0, 0, 0, 0, 0, 0);
}

void SqsSetCdSpindleCtrl(int a)
{
    SqsIopCommandAppend(0x1, a & 1, 0, 0, 0, 0, 0, 0);
}

void SqsSetSpdifCopyProhibit(int a)
{
    SqsIopCommandAppend(0x2, a, 0, 0, 0, 0, 0, 0);
}

void SqsSetPlayMode(int a)
{
    int v = (a > 2) ? 0 : a;

    g_SqsPlayMode = v;
    SqsIopCommandAppend(3, v, 0, 0, 0, 0, 0, 0);
}

void SqsSpuMemorySortSwitch(int a)
{
    SqsIopCommandAppend(0x5, a, 0, 0, 0, 0, 0, 0);
}

void SqsSetSeAllTrackAlloc(int a)
{
    SqsIopCommandAppend(0x6, a, 0, 0, 0, 0, 0, 0);
}

void SqsSetReverbEnable(int a)
{
    SqsIopCommandAppend(0x7, a, 0, 0, 0, 0, 0, 0);
}

void SqsSetMusicKeyScaleSwitch(int a)
{
    SqsIopCommandAppend(0x8, a, 0, 0, 0, 0, 0, 0);
}

void SqsSoundMuteSet(int a, int b)
{
    SqsIopCommandAppend(0x9, a, b, 0, 0, 0, 0, 0);
}

void SqsSetReverb(int a, int b, int c, int d, int e)
{
    SqsReportStandby();
    if (c > 0) {
        c++;
        c <<= 8;
        c--;
    } else {
        c = c << 8;
    }
    SqsIopCommandAppend(10, a, b, c & 0xFFFF, d & 0x7F, e & 0x7F, 0, 0);
    SqsIopCommandSend();
}

void SqsSetReverbDepth(int a, int b)
{
    if (b > 0) {
        /* in one expression gcc folds this to (b << 8) | 0xFF */
        b++;
        b <<= 8;
        b--;
    } else {
        b <<= 8;
    }
    SqsIopCommandAppend(0xB, a, (u16)b, 0, 0, 0, 0, 0);
}

void SqsSetReverbPlaySwitch(int a)
{
    SqsIopCommandAppend(0xC, a, 0, 0, 0, 0, 0, 0);
}

int SqsWaveFree(int a)
{
    SqsIopCommandAppend(0xD, a, 0, 0, 0, 0, 0, 0);
    return *g_SqsRpcRecvBuf;
}

int SqsWaveSlotFreeAll(void *list)
{
    SqsIopCommandAppend(0xE, (sptr)list, 0, 0, 0, 0, 0, 0);
    return *g_SqsRpcRecvBuf;
}

int SqsWaveSlotLoad(int a, int b)
{
    SqsReportStandby();
    SqsIopCommandAppend(0xF, a, b, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
    SqsReportStandbyStatus(1);
    return *g_SqsRpcRecvBuf;
}

void SqsWaveQueueLoad(void)
{
    SqsReportStandby();
    SqsIopCommandAppend(0x10, 0, 0, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
}

extern char g_SqsWaveSendSizeErrFmt[];
extern char g_SqsAnsiRedUnderlineStr[];
extern char g_SqsAnsiResetStr[];
extern int g_SqsIopWaveBufAddr;

void SqsBattleWaveDataSend(SqsBankHdr *p, int unusedSize)
{
    int w8;
    int bf;
    int w4;
    int v0;
    int size;

    SqsReportStandby();
    w8 = (p->wordCount + 3) & 0xFFFFFFFC;
    bf = g_SqsBattleWaveSendFlags;
    w4 = p->dataBytes + (p->recordCount << 5);
    v0 = w8 * 4 + 0x20;
    size = w4 + v0;
    g_SqsBattleWaveSendFlags = bf | 1;
    if (size > 0x31000) {
        printf(g_SqsWaveSendSizeErrFmt, g_SqsSoundTagStr, g_SqsAnsiRedUnderlineStr, size, g_SqsAnsiResetStr);
        size = 0x31000;
    }
    SqsSifDmaStart(1, p, g_SqsIopWaveBufAddr, size);
    SqsIopCommandAppend(0x11, 0, 0, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
}

void SqsInitWaveInfo(void *src, int unused, int v)
{
    if (g_SqsIopInitArg == 0) {
        if (src != 0) {
            SqsSifDmaStart(1, src, g_SqsIopWaveInfoBuf, 0x5000);
            SqsSifDmaState(1, 1);
        }
        *g_SqsRpcSendBuf = v;
        Sqs_CallRpc(4, 0);
    }
}

void SqsInitMusicInfo(void *a, int b, int c) {
    if (g_SqsIopInitArg == 0) {
        if (a != 0) {
            SqsSifDmaStart(1, a, g_SqsMusicInfoDst, 0x800);
            SqsSifDmaState(1, 1);
        }
        g_SqsRpcSendBuf[0] = c;
        Sqs_CallRpc(5, 0);
    }
}

void SqsInitWaveInfoHdd(const char *a)
{
    strcpy((char *)g_SqsRpcSendBuf, a);
    Sqs_CallRpc(6, 0);
}

void SqsInitMusicInfoHdd(const char *a)
{
    strcpy((char *)g_SqsRpcSendBuf, a);
    Sqs_CallRpc(7, 0);
}

void iMusicClear(int a)
{
    SqsIopCommandAppend(0x13, a, 0, 0, 0, 0, 0, 0);
}

int SqsMusicDataSend(SqsMusicHeader *m)
{
    u32 magic = m->magic;
    int size = m->size;

    if (magic != 0x204D4742) {
        if (g_SqsDebugFlags & 1) {
            /* A bug of the original: it reads the four characters at the address magic (lbu 0(magic) in retail), not magic itself. */
            u8 *head = (u8 *)(uptr)magic;
            printf(g_SqsMusicHeadErrFmt, head[0], head[1], head[2], head[3]);
        }
        size = -1;
    } else if (size > 0 && size <= 0x10000) {
        SqsReportStandby();
        SqsSifDmaStart(1, m, g_SqsIopMusicBufAddr, size);
        SqsIopCommandAppend(0x14, 0, 0, 0, 0, 0, 0, 0);
        SqsIopCommandSend();
    } else if (g_SqsDebugFlags & 1) {
        printf(g_SqsMusicSizeErrFmt, size);
    }
    return size;
}

void SqsMusicDataRead(int a)
{
    SqsReportStandby();
    SqsIopCommandAppend(0x15, a, 0, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
}

void iMusicStop(int a)
{
    SqsIopCommandAppend(0x12, a, 0, 0, 0, 0, 0, 0);
}

void iMusicStart(int a)
{
    SqsIopCommandAppend(0x16, a, 0, 0, 0, 0, 0, 0);
    g_SqsMusicStartFlag = 1;
}

void iMusicPhrasePlay(int a, int b)
{
    SqsIopCommandAppend(0x17, a, b, 0, 0, 0, 0, 0);
    g_SqsMusicStartFlag = 1;
}

void iMusicPlayFast(int a)
{
    SqsIopCommandAppend(0x18, a, 0, 0, 0, 0, 0, 0);
    g_SqsMusicStartFlag = 1;
}

void iMusicCrossPlay(int a, int b)
{
    SqsIopCommandAppend(0x19, a, b, 0, 0, 0, 0, 0);
    g_SqsMusicStartFlag = 1;
}

void iMusicMultiPlay(int a)
{
    SqsIopCommandAppend(0x23, a, 0, 0, 0, 0, 0, 0);
}

void iMusicMuteSet(int a, int b)
{
    SqsIopCommandAppend(0x22, a, b, 0, 0, 0, 0, 0);
}

void iMusicVolumeDirect(int a, int b)
{
    SqsIopCommandAppend(0x1C, a, b & 0x7F, 0, 0, 0, 0, 0);
}

void iMusicVolumeTranslate(int a, int b, int c)
{
    SqsIopCommandAppend(0x1D, a, b, c & 0x7F, 0, 0, 0, 0);
}

void iMusicVolumeFadeOut(int a, int b)
{
    SqsIopCommandAppend(0x24, a, b, 0, 0, 0, 0, 0);
}

void iMusicTempoDirect(u8 a)
{
    SqsIopCommandAppend(0x1E, a, 0, 0, 0, 0, 0, 0);
}

void iMusicTempoTranslate(int a, u8 b)
{
    SqsIopCommandAppend(0x1F, a, b, 0, 0, 0, 0, 0);
}

void iMusicPitchDirect(int a, int b)
{
    SqsIopCommandAppend(0x20, ((a << 8) | b) & 0xFFFF, 0, 0, 0, 0, 0, 0);
}

void iMusicPitchTranslate(int a, int b, int c)
{
    SqsIopCommandAppend(0x21, a, ((b << 8) | c) & 0xFFFF, 0, 0, 0, 0, 0);
}

void iMusicReplayPointSet(void)
{
    SqsIopCommandAppend(0x1B, 0, 0, 0, 0, 0, 0, 0);
}

void iMusicReplayPointClear(int a)
{
    SqsIopCommandAppend(0x1A, a > 0xFF ? -1 : a, 0, 0, 0, 0, 0, 0);
}

int iMusicPlayStatus(int shift)
{
    if (shift != 0) {
        g_SqsStatusHistory.oldest = g_SqsStatusHistory.older;
        g_SqsStatusHistory.older = g_SqsStatusHistory.previous;
        g_SqsStatusHistory.previous = g_SqsStatusHistory.current;
        Sqs_CallRpc(8, 1);
        g_SqsStatusHistory.current = *g_SqsRpcRecvBuf;
    }
    return g_SqsStatusHistory.oldest | g_SqsStatusHistory.older | g_SqsStatusHistory.previous | g_SqsStatusHistory.current;
}

void SqsSeSeparateClear(int a0)
{
    *g_SqsRpcSendBuf = a0;
    Sqs_CallRpc(9, 0);
}

void SqsSeSeparateMaskClear(int a, int b, int c, int d, int e, int f, int g, int h)
{
    g_SqsRpcSendBuf[0] = a;
    g_SqsRpcSendBuf[1] = b;
    g_SqsRpcSendBuf[2] = c;
    g_SqsRpcSendBuf[3] = d;
    g_SqsRpcSendBuf[4] = e;
    g_SqsRpcSendBuf[5] = f;
    g_SqsRpcSendBuf[6] = g;
    g_SqsRpcSendBuf[7] = h;
    Sqs_CallRpc(0xA, 0);
}

void SqsSeBlockDataSend(SqsSeBlockHeader *data)
{
    if (data->size > 0 && data->size <= 0x10000) {
        SqsReportStandby();
        SqsSifDmaStart(1, data, g_SqsIopMusicBufAddr, data->size);
        SqsIopCommandAppend(0x26, 0, 0, 0, 0, 0, 0, 0);
        SqsIopCommandSend();
    } else if (g_SqsDebugFlags & 1) {
        printf(g_SqsSeBlockSendSizeErrFmt, g_SqsSoundTagStr, data->size);
    }
}

int SqsSeBlockDataRead(int a)
{
    *g_SqsRpcSendBuf = a;
    Sqs_CallRpc(0xB, 1);
    return *g_SqsRpcRecvBuf;
}

extern char g_SqsSeSepSendSizeErrFmt[];

void SqsSeSeparateDataSend(void *a, int b, int c)
{
    if (b > 0 && b <= 0x10000) {
        SqsReportStandby();
        SqsSifDmaStart(1, a, g_SqsIopMusicBufAddr, b);
        SqsIopCommandAppend(0x27, b, c, 0, 0, 0, 0, 0);
        SqsIopCommandSend();
    } else if (g_SqsDebugFlags & 1) {
        printf(g_SqsSeSepSendSizeErrFmt, g_SqsSoundTagStr, b);
    }
}

void SqsSeBlockWaveLoad(int a, int b)
{
    if (b == 1) {
        SqsReportStandby();
    }
    SqsIopCommandAppend(0x28, a, b, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
    if (b == 1) {
        SqsReportStandbyStatus(1);
    }
}

int SqsSeSeparatePlaying(int a)
{
    *g_SqsRpcSendBuf = a;
    Sqs_CallRpc(0xC, 1);
    return *g_SqsRpcRecvBuf;
}

int SqsSeBlockPlaying(u32 a)
{
    int r = 0;

    if ((a | 0x80000000) != 0xFFFFFFFF) {
        *g_SqsRpcSendBuf = a;
        Sqs_CallRpc(0xD, 1);
        r = *g_SqsRpcRecvBuf;
    }
    return r;
}

int SqsSePlay(s32 a, s32 b, s32 c, s32 d)
{
    g_SqsSeTimePlayCounter++;
    if (g_SqsSeTimePlayCounter == 0) {
        g_SqsSeTimePlayCounter = 1;
    }
    SqsIopCommandAppend(0x29, a, g_SqsSeTimePlayCounter, b, c & 0x7F, d & 0x7F, 0, 0);
    g_SqsStatusHistoryReply6.current |= 1;
    return g_SqsSeTimePlayCounter;
}

int SqsSeTimePlay(int a, int b, int c, int d, int e) {
    g_SqsSeTimePlayCounter++;
    if (g_SqsSeTimePlayCounter == 0) {
        g_SqsSeTimePlayCounter = 1;
    }
    SqsIopCommandAppend(0x2A, a, g_SqsSeTimePlayCounter, b, c & 0x7F, d & 0x7F, e, 0);
    g_SqsStatusHistoryReply6.current |= 1;
    return g_SqsSeTimePlayCounter;
}

void SqsSeStop(int a, int b)
{
    SqsIopCommandAppend(0x25, a, b, 0, 0, 0, 0, 0);
}

void SqsSeVolumeDirect(int a, int b, int c)
{
    SqsIopCommandAppend(0x2B, a, b, c & 0x7F, 0, 0, 0, 0);
}

void SqsSeVolumeTranslate(int a, int b, int c, int d)
{
    SqsIopCommandAppend(0x2C, a, b, c, d & 0x7F, 0, 0, 0);
}

void SqsSeVolumeFadeOut(int a, int b, int c)
{
    SqsIopCommandAppend(0x31, a, b, c, 0, 0, 0, 0);
}

void SqsSePanDirect(int a, int b, int c)
{
    SqsIopCommandAppend(0x2D, a, b, c & 0x7F, 0, 0, 0, 0);
}

void SqsSePanTranslate(int a, int b, int c, int d)
{
    SqsIopCommandAppend(0x2E, a, b, c, d & 0x7F, 0, 0, 0);
}

void SqsSePitchDirect(int a, int b, int c, int d)
{
    SqsIopCommandAppend(0x2F, a, b, ((c << 8) | d) & 0xFFFF, 0, 0, 0, 0);
}

void SqsSePitchTranslate(int a, int b, int c, int d, int e)
{
    d <<= 8;
    d |= e;
    SqsIopCommandAppend(0x30, a, b, c, d & 0xFFFF, 0, 0, 0);
}

int SqsSePlayStatus(int shift)
{
    if (shift != 0) {
        g_SqsStatusHistoryReply6.oldest = g_SqsStatusHistoryReply6.older;
        g_SqsStatusHistoryReply6.older = g_SqsStatusHistoryReply6.previous;
        g_SqsStatusHistoryReply6.previous = g_SqsStatusHistoryReply6.current;
        Sqs_CallRpc(0xE, 1);
        g_SqsStatusHistoryReply6.current = *g_SqsRpcRecvBuf;
    }
    return g_SqsStatusHistoryReply6.oldest | g_SqsStatusHistoryReply6.older | g_SqsStatusHistoryReply6.previous | g_SqsStatusHistoryReply6.current;
}

void iVoiceStop(void)
{
    SqsIopCommandAppend(0x32, 0, 0, 0, 0, 0, 0, 0);
}

int iVoicePlayStatus(int a)
{
    return g_SqsVoicePlayFlag;
}

void iVoiceStandby(const char *name, int b, int c)
{
    SqsReportStandby();
    SqsIopCommandAppend(0x34, (sptr)name, b, c, 0, 0, 0, 0);
    SqsIopCommandSend();
}

void iVoiceStart(int a, int b)
{
    SqsIopCommandAppend(0x35, a & 0x7F, b & 0x7F, 0, 0, 0, 0, 0);
    g_SqsVoiceStartFlag = 1;
    g_SqsVoicePlayFlag = 1;
}

void iVoiceVolumeDirect(int a)
{
    SqsIopCommandAppend(0x3A, a & 0x7F, 0, 0, 0, 0, 0, 0);
}

void iVoiceVolumeTranslate(int a, int b)
{
    SqsIopCommandAppend(0x3B, a, b & 0x7F, 0, 0, 0, 0, 0);
}

void iVoicePanDirect(int a)
{
    SqsIopCommandAppend(0x3C, a & 0x7F, 0, 0, 0, 0, 0, 0);
}

void iVoicePanTranslate(int a, int b)
{
    SqsIopCommandAppend(0x3D, a, b & 0x7F, 0, 0, 0, 0, 0);
}

typedef struct {
    s32 c0;
    s32 c1;
} SqsAdpcmCoeff;

extern SqsAdpcmCoeff g_SqsAdpcmCoeffTable[];
extern s32 g_SqsAdpcmStateLeft[];
extern s32 g_SqsAdpcmStateRight[];

void SqsAdpcmArrange(u8 *src, s16 *dst)
{
    s16 *start = dst;
    s16 *blk;
    s32 *st;
    SqsAdpcmCoeff *k;
    int c;
    int shift;
    int i;
    int v;
    int x;

    do {
        st = g_SqsAdpcmStateLeft;
        blk = dst + 0x100;
        do {
            c = *src++;
            shift = c & 0xF;
            c >>= 4;
            k = &g_SqsAdpcmCoeffTable[c];
            i = 8;
            do {
                x = ((*src << 28) >> 16) >> shift;
                v = x + ((st[0] * k->c0 + st[1] * k->c1) >> 6);
                st[1] = st[0];
                st[0] = v;
                *dst++ = v;
                v = (((*src & 0xF0) << 24) >> 16) >> shift;
                x = st[0];
                v += (x * k->c0 + st[1] * k->c1) >> 6;
                src++;
                st[1] = st[0];
                st[0] = v;
                *dst++ = v;
            } while (--i != 0);
        } while (dst < blk);
        st = g_SqsAdpcmStateRight;
        blk = dst + 0x100;
        do {
            c = *src++;
            shift = c & 0xF;
            c >>= 4;
            k = &g_SqsAdpcmCoeffTable[c];
            i = 8;
            do {
                x = ((*src << 28) >> 16) >> shift;
                v = x + ((st[0] * k->c0 + st[1] * k->c1) >> 6);
                st[1] = st[0];
                st[0] = v;
                *dst++ = v;
                v = (((*src & 0xF0) << 24) >> 16) >> shift;
                x = st[0];
                v += (x * k->c0 + st[1] * k->c1) >> 6;
                src++;
                st[1] = st[0];
                st[0] = v;
                *dst++ = v;
            } while (--i != 0);
        } while (dst < blk);
    } while (dst < start + 0x3200);
}

void SqsStraightStreamingDigitalFramePack(int a, int b) {
    g_SqsRpcSendBuf[0] = a;
    g_SqsRpcSendBuf[1] = b;
    Sqs_CallRpc(0x11, 0);
}

void func_00252F10(int a, int b) {
    g_SqsRpcSendBuf[0] = a;
    g_SqsRpcSendBuf[1] = b;
    Sqs_CallRpc(0x13, 0);
}

void SqsStraightStreamingStop(void)
{
    SqsIopCommandAppend(0x33, 0, 0, 0, 0, 0, 0, 0);
    g_SqsStraightHalfReadyMask = 3;
    g_SqsStraightStreamActive = 0;
}

void SqsStraightStreamingStopKeepPos(void)
{
    SqsIopCommandAppend(0x33, 1, 0, 0, 0, 0, 0, 0);
}

int SqsStraightStreamingNextHalf(void)
{
    int b;

    g_SqsStraightPlaybackIndex = g_SqsIopStatus[4];
    if (g_SqsDebugFlags & 2) {
        printf(g_SqsStraightPlaybackIndexFmt, g_SqsSoundTagStr, g_SqsStraightPlaybackIndex);
    }
    g_SqsStraightStreamStatus.playbackIndex = g_SqsStraightPlaybackIndex;
    if (g_SqsStraightStreamActive != 0) {
        b = g_SqsStraightPlaybackIndex & 1;
        if (!((g_SqsStraightHalfReadyMask >> b) & 1)) {
            g_SqsStraightHalfReadyMask |= 1 << b;
        }
    }
    return g_SqsIopStatus[4];
}

int SqsStraightStreamingDigitalModeSet(int a)
{
    SqsIopCommandSend();
    SqsReportStandby();
    SqsIopCommandAppend(0x39, a, 0, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
    return 0;
}

extern int g_SqsStraightLastPlaybackIndex;

int SqsStraightStreamingDataEnableStatus(void)
{
    int r;

    g_SqsStraightStreamStatus.missedHalf = 0;
    g_SqsStraightPlaybackIndex = g_SqsStraightIopPlaybackIndex;
    if (g_SqsDebugFlags & 2) {
        printf(g_SqsStraightPlaybackIndexFmt, g_SqsSoundTagStr, g_SqsStraightPlaybackIndex);
    }
    g_SqsStraightStreamStatus.playbackIndex = g_SqsStraightPlaybackIndex;
    if (g_SqsStraightStreamActive != 0) {
        if (g_SqsStraightLastPlaybackIndex != g_SqsStraightPlaybackIndex) {
            if ((g_SqsStraightHalfReadyMask >> (g_SqsStraightPlaybackIndex & 1)) & 1) {
                g_SqsStraightStreamStatus.missedHalf = 1;
            }
        }
        g_SqsStraightLastPlaybackIndex = g_SqsStraightPlaybackIndex;
        g_SqsStraightHalfReadyMask |= 1 << (g_SqsStraightPlaybackIndex & 1);
    }
    r = g_SqsStraightHalfReadyMask;
    if (g_SqsStraightStreamActive != 0) {
        r &= ~(1 << (g_SqsStraightPlaybackIndex & 1));
    }
    return r;
}

SqsStreamStatus *SqsStraightStreamingRecord(void)
{
    SqsStreamStatus *stream = &g_SqsStraightStreamStatus;

    stream->iopStatus = g_SqsStraightStreamIopStatus;
    return stream;
}

extern int g_SqsStraightWriteCount;
extern s16 g_SqsStraightStreamBuf[];
extern char g_SqsStraightDataSendFmt[];

void SqsStraightStreamingDataSend(sptr a0, sptr a1, sptr a2, int a3)
{
    int dst = g_SqsIopWaveBufAddr;
    int buf_addr = g_SqsIopMusicBufAddr + 0x8000;
    register int half __asm__("$22") = 0; /* DEBT(REG): preserve the write half in s6 across DMA submission; natural form 1 */
    register int mode __asm__("$23"); /* DEBT(REG): keep the stream mode in s7 until the IOP command; natural form 1 */
    int n;
    SifDmaTransfer *transfer;
    int d04 = g_SqsPlayMode;

    if (d04 != 0) {
        a1 = 0;
    }
    if (g_SqsStraightStreamActive == 0 && g_SqsStraightHalfReadyMask == 3) {
        int *p3180 = g_SqsAdpcmStateLeft;
        __asm__("" : "+r"(p3180)); /* DEBT(ORDER): keep the reset cursor separate from the direct global store; natural form 1 */
        p3180[1] = 0;
        g_SqsAdpcmStateLeft[0] = 0;
        g_SqsStraightWriteCount = 0;
        p3180[2] = 0;
        p3180[3] = 0;
        g_SqsStraightStreamSendFlags = 0;
        __asm__("" : "+r"(half)); /* DEBT(ORDER): copy the initial half to mode after resetting stream flags; natural form 1 */
        mode = half;
        g_SqsStraightPlaybackIndex = 0;
        if (a0 != 0) {
            g_SqsStraightStreamSendFlags = 1;
        }
        if (d04 == 0 && a1 != 0) {
            g_SqsStraightStreamSendFlags |= 2;
        }
        if (a2 != 0) {
            g_SqsStraightStreamSendFlags |= 1;
        }
        g_SqsStraightIopPlaybackIndex = 0;
    } else {
        register int c4 __asm__("$3"); /* DEBT(REG): test the playback index in v1 before toggling halves; natural form 1 */
        mode = 1;
        c4 = g_SqsStraightPlaybackIndex;
        half = (c4 & 1) ^ 1;
        dst += half * (g_SqsStraightStreamAreaSize / 2);
    }
    g_SqsStraightHalfReadyMask &= ~(1 << half);
    FlushCache(0);
    if (a2 != 0) {
        s16 *out = g_SqsStraightStreamBuf;
        SqsAdpcmArrange((u8 *)a2, out);
        a0 = (sptr)out;
        if (mode == 0) {
            *(int *)a2 = a0;
        }
    }
    if (a0 != 0 && g_SqsPlayMode == 2) {
        s16 *p = (s16 *)a0;
        s16 *end;
        n = g_SqsStraightStreamAreaSize / 2;
        end = (s16 *)(a0 + n);

        do {
            s16 *next = p + 0x200;
            s16 *blk_end = p + 0x100;

            do {
                p[0] = p[0x100] = (u32)(p[0] + p[0x100]) >> 1;
                p++;
            } while (p < blk_end);
            p = next;
        } while (p < end);
    }
    n = 0;
    transfer = g_SqsSifDmaTransfers;
    if (a1 != 0) {
        g_SqsSifDmaTransfers[0].eeAddress = a1;
        transfer->iopAddress = buf_addr;
        n = 1;
        if (g_SqsStraightStreamAreaSize % 0x3000 != 0) {
            transfer->size = (a3 % 6 == 0) ? 0x2300 : 0x1C00;
        } else {
            transfer->size = (g_SqsStraightStreamAreaSize / 0x3000) * 0x700;
        }
        transfer->attributes.word = SIF_DMA_NORMAL;
        transfer++;
    }
    if (a0 != 0) {
        transfer->eeAddress = a0;
        transfer->iopAddress = dst;
        n++;
        transfer->size = g_SqsStraightStreamAreaSize / 2;
        transfer->attributes.word = SIF_DMA_NORMAL;
    } else if (a2 != 0) {
        transfer->eeAddress = a2;
        transfer->iopAddress = g_SqsIopMusicBufAddr;
        n++;
        transfer->size = 0x5000;
        transfer->attributes.word = SIF_DMA_NORMAL;
    }
    if (n != 0) {
        int r;
        do {
            r = sceSifSetDma(g_SqsSifDmaTransfers, n);
        } while (r == 0);
        g_SqsSifDmaId = r;
    }
    SqsSifDmaState(0, 1);
    if (a1 != 0) {
        SqsStraightStreamingDigitalFramePack(mode, a3);
    }
    if (a0 != 0) {
        if (g_SqsDebugFlags & 2) {
            printf(g_SqsStraightDataSendFmt, g_SqsSoundTagStr, half, g_SqsStraightWriteCount, g_SqsStraightPlaybackIndex, *(int *)a0);
        }
        g_SqsStraightStreamStatus.writeHalf = half;
        g_SqsStraightStreamStatus.blockIndex = a3;
        g_SqsStraightStreamStatus.playbackAtWrite = g_SqsStraightPlaybackIndex;
        g_SqsStraightStreamStatus.firstWord = *(int *)a0;
    }
    g_SqsStraightWriteCount++;
}

void SqsStraightStreamingStart(void)
{
    SqsIopCommandAppend(0x38, g_SqsStraightStreamSendFlags, 0, 0, 0, 0, 0, 0);
    g_SqsStraightIopPlaybackIndex = 0;
    g_SqsStraightStreamActive = 1;
    g_SqsStraightStreamStatus.missedHalf = 0;
}

void SqsStraightStreamingVolumeDirect(int a)
{
    SqsIopCommandAppend(0x3E, a & 0x7F, 0, 0, 0, 0, 0, 0);
}

void SqsStraightStreamingVolumeTranslate(int a, int b)
{
    SqsIopCommandAppend(0x3F, a, b & 0x7F, 0, 0, 0, 0, 0);
}


void SqsBattleStreamingDataSend(sptr a, sptr b)
{
    SifDmaTransfer *p;
    int n;
    int r;

    if (a != 0 || b != 0) {
        if (g_SqsBattleWaveSendFlags & 1) {
            g_SqsBattleWaveSendBlockedFlags |= 1;
            return;
        }
        FlushCache(0);
        n = 0;
        p = g_SqsSifDmaTransfers;
        if (a != 0) {
            g_SqsSifDmaTransfers[0].eeAddress = a;
            p->iopAddress = g_SqsIopWaveBufAddr;
            n = 1;
            p->size = ((int *)a)[3] << 11;
            p->attributes.word = SIF_DMA_NORMAL;
        }
        if (b != 0) {
            if (n != 0) {
                p++;
            }
            p->eeAddress = b;
            p->iopAddress = g_SqsIopWaveBufAddr + 0x10000;
            n++;
            p->size = ((int *)b)[3] << 11;
            p->attributes.word = SIF_DMA_NORMAL;
        }
        do {
            r = sceSifSetDma(g_SqsSifDmaTransfers, n);
        } while (r == 0);
        g_SqsSifDmaId = r;
    }
}

void SqsBattleStreamingStart(int a, int b, int c)
{
    SqsIopCommandAppend(0x36, a & 1, b & 0x7F, c & 0x7F, 0, 0, 0, 0);
    g_SqsVoiceStartFlag = 1;
    g_SqsVoicePlayFlag = 1;
}

void SqsShoutStreamingDataSend(sptr a, int b) {
    SifDmaTransfer *p;
    s32 n;
    s32 r;

    if (a != 0) {
        FlushCache(0);
        p = g_SqsSifDmaTransfers;
        if (b > 0xA0000) {
            g_SqsSifDmaTransfers[0].eeAddress = a;
            g_SqsSifDmaTransfers[0].size = 0x80000;
            g_SqsSifDmaTransfers[0].iopAddress = g_SqsIopShoutBufAddr;
            g_SqsSifDmaTransfers[0].attributes.word = SIF_DMA_NORMAL;
            p++;
            n = 2;
            p->eeAddress = a + 0x80000;
            p->iopAddress = g_SqsIopShoutBufAddr + 0x80000;
            p->size = b - 0x80000;
        } else {
            g_SqsSifDmaTransfers[0].eeAddress = a;
            n = 1;
            g_SqsSifDmaTransfers[0].size = b;
            g_SqsSifDmaTransfers[0].iopAddress = g_SqsIopShoutBufAddr;
        }
        p->attributes.word = SIF_DMA_NORMAL;
        do {
            r = sceSifSetDma(g_SqsSifDmaTransfers, n);
        } while (r == 0);
        g_SqsSifDmaId = r;
    }
}

void SqsShoutStreamingStart(int a, int unusedB, int unusedC)
{
    SqsIopCommandAppend(0x37, a, 0x40, 0x7F, 0, 0, 0, 0);
    g_SqsShoutStartFlag = 1;
    g_SqsShoutPlayState = 1;
}

int SqsShoutStreamingPlayState(int a)
{
    return g_SqsShoutPlayState;
}

int SqsSetProjectBase(const char *a)
{
    strcpy((char *)g_SqsRpcSendBuf, a);
    Sqs_CallRpc(2, 1);
    return *g_SqsRpcRecvBuf;
}

int *SqsGetIopBuildDate(void)
{
    Sqs_CallRpc(3, 1);
    return g_SqsRpcRecvBuf;
}

void SqsGetBuildDate(char *buf) {
    sprintf(buf, g_SqsBuildDateFmt, g_SqsBuildDateStr);
}

void SqsSetDebugFlag(int bit, int set)
{
    if (set) {
        g_SqsDebugFlags |= 1 << bit;
    } else {
        g_SqsDebugFlags &= ~(1 << bit);
    }
}

int SqsSpuCaptureRead(int *out)
{
    int i;

    while (sceSifCheckStatRpc(g_SqsIopRpcClient) != 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
    while (sceSifCallRpc(g_SqsIopRpcClient, 0x18, 0, g_SqsRpcSendBuf, 0, out, 0x840, 0, 0) < 0) {
        for (i = 0x10000; i != -1; i--) {
        }
    }
    return *out;
}

int SqsWaveGetSpuAddr(int a)
{
    *g_SqsRpcSendBuf = a;
    Sqs_CallRpc(0x19, 1);
    return *g_SqsRpcRecvBuf;
}

int SqsSpuVoiceKeyOn(int a, int b, int c, int d, int e, int f, int g, int h, int i)
{
    g_SqsRpcSendBuf[0] = a;
    g_SqsRpcSendBuf[1] = b;
    g_SqsRpcSendBuf[2] = c;
    g_SqsRpcSendBuf[3] = d;
    g_SqsRpcSendBuf[4] = e;
    g_SqsRpcSendBuf[5] = f;
    g_SqsRpcSendBuf[6] = g;
    g_SqsRpcSendBuf[7] = h;
    g_SqsRpcSendBuf[8] = i;
    Sqs_CallRpc(0x1A, 1);
    return *g_SqsRpcRecvBuf;
}

int SqsSpuVoiceSetParam(int a, int b, int c, int d, int e, int f, int g, int h, int i)
{
    g_SqsRpcSendBuf[0] = a;
    g_SqsRpcSendBuf[1] = b;
    g_SqsRpcSendBuf[2] = c;
    g_SqsRpcSendBuf[3] = d;
    g_SqsRpcSendBuf[4] = e;
    g_SqsRpcSendBuf[5] = f;
    g_SqsRpcSendBuf[6] = g;
    g_SqsRpcSendBuf[7] = h;
    g_SqsRpcSendBuf[8] = i;
    Sqs_CallRpc(0x1B, 1);
    return *g_SqsRpcRecvBuf;
}

int SqsSpuVoiceKeyOffAll(void)
{
    Sqs_CallRpc(0x1C, 1);
    return *g_SqsRpcRecvBuf;
}

int SqsSpuVoiceSetDryWet(int a, int b)
{
    g_SqsRpcSendBuf[0] = a;
    g_SqsRpcSendBuf[1] = b;
    Sqs_CallRpc(0x1D, 1);
    return *g_SqsRpcRecvBuf;
}

int *SqsGetSeTrackCmdCounts(int a)
{
    *g_SqsRpcSendBuf = a;
    Sqs_CallRpc(0x1F, 1);
    return g_SqsRpcRecvBuf;
}

int SqsClearSeTrackCmdCounts(void)
{
    Sqs_CallRpc(0x20, 1);
    return *g_SqsRpcRecvBuf;
}

int SqsSeTrackElapsedTime(void)
{
    Sqs_CallRpc(0x21, 1);
    return *g_SqsRpcRecvBuf;
}

int func_00253C60(int a)
{
    *g_SqsRpcSendBuf = a;
    Sqs_CallRpc(0x22, 1);
    return *g_SqsRpcRecvBuf;
}

int SqsReportIopSoundLoad(void)
{
    int result = 0;
    long a;
    int *p;

    Sqs_CallRpc(30, 1);
    p = g_SqsRpcRecvBuf;
    if (p[0] != 0) {
        a = p[1];
        a *= 100;
        result = a / p[0];
        a -= result * p[0];
        result *= 1000;
        result |= (int)(a * 1000 / p[0]);
    }
    return result;
}

int SqsIopSoundInfoRequest(int a)
{
    if (SqsSifDmaState(1, 0) < 0) {
        *g_SqsRpcSendBuf = a;
        Sqs_CallRpc(0x15, 0);
    }
    return *g_SqsRpcRecvBuf;
}

int *SqsGetSpuMemoryMap(void)
{
    Sqs_CallRpc(0x16, 1);
    return g_SqsRpcRecvBuf;
}

int *SqsGetIopMemoryMap(void)
{
    Sqs_CallRpc(0x17, 1);
    return g_SqsRpcRecvBuf;
}

void SqsPrintSeSeparateInfo(void)
{
    Sqs_CallRpc(0x23, 0);
}

void SqsPrintWaveInfo(void)
{
    Sqs_CallRpc(0x24, 0);
}

void SqsPrintMusicInfo(void)
{
    Sqs_CallRpc(0x25, 0);
}

void SqsPrintSePlayInfo(void)
{
    Sqs_CallRpc(0x26, 0);
}

void SqsSetCycleMode(int a)
{
    SqsIopCommandAppend(0x4, a, 0, 0, 0, 0, 0, 0);
}

void SqsSetStraightStreamAreaSize(int a)
{
    g_SqsStraightStreamAreaSize = a;
    SqsIopCommandAppend(0x40, a, 0, 0, 0, 0, 0, 0);
}

int SqsInitIop(int a)
{
    int i;
    int *p;


    while (1) {
        if (sceSifBindRpc(&g_SqsIopRpcClient[0], 0x1000, 0) < 0) {
            return 0;
        }
        if (sceSifBindRpc(&g_SqsIopRpcClient[1], 0x1001, 0) < 0) {
            return 0;
        }
        if (g_SqsIopRpcClient[0].serve != 0 && g_SqsIopRpcClient[1].serve != 0) {
            break;
        }
        i = 0x10000;
        while (i--) {
        }
    }
    FlushCache(0);
    g_SqsBattleWaveSendFlags = g_SqsBattleWaveSendBlockedFlags = 0;
    g_SqsStraightStreamActive = 0;
    g_SqsStraightHalfReadyMask = 3;
    g_SqsIopInitArg = a;
    g_SqsRpcSendBuf[0] = a;
    g_SqsStandbyEndFunc = 0;
    g_SqsRpcSendBuf[1] = (u32)(uptr)g_SqsIopStatus;
    Sqs_CallRpc(1, 1);
    g_SqsIopMusicBufAddr = g_SqsRpcRecvBuf[0];
    g_SqsIopWaveInfoBuf = g_SqsRpcRecvBuf[1];
    g_SqsMusicInfoDst = g_SqsRpcRecvBuf[2];
    g_SqsIopWaveBufAddr = g_SqsRpcRecvBuf[3];
    g_SqsIopShoutBufAddr = g_SqsRpcRecvBuf[4];
    g_SqsStraightStreamAreaSize = 0xC800;
    g_SqsDebugFlags = 1;
    p = &g_SqsIopStatus[15];
    for (i = 16; i != 0; i--) {
        *p-- = 0;
    }
    return g_SqsIopMusicBufAddr;
}
