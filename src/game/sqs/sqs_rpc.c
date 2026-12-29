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

/* Packet IDs sent to IOPSOUND. The original Japanese driver numbers the
 * contiguous group starting at SoundMuteSet two slots earlier. The sort
 * switch moves by one. Direct SIF RPC numbers are independent. */
enum {
    SQS_CMD_ALL_VOICE_TERMINATE,
    SQS_CMD_SET_CD_SPINDLE_CTRL,
    SQS_CMD_SET_SPDIF_COPY_PROHIBIT,
    SQS_CMD_SET_PLAY_MODE,
#ifdef FFX_TARGET_JP
    SQS_CMD_SPU_MEMORY_SORT_SWITCH = 4,
    SQS_CMD_SOUND_MUTE_SET = 7,
#else
    SQS_CMD_SET_CYCLE_MODE,
    SQS_CMD_SPU_MEMORY_SORT_SWITCH,
    SQS_CMD_SET_SE_ALL_TRACK_ALLOC,
    SQS_CMD_SET_REVERB_ENABLE,
    SQS_CMD_SET_MUSIC_KEY_SCALE_SWITCH,
    SQS_CMD_SOUND_MUTE_SET,
#endif
    SQS_CMD_SET_REVERB,
    SQS_CMD_SET_REVERB_DEPTH,
    SQS_CMD_SET_REVERB_PLAY_SWITCH,
    SQS_CMD_WAVE_FREE,
    SQS_CMD_WAVE_SLOT_FREE_ALL,
    SQS_CMD_WAVE_SLOT_LOAD,
    SQS_CMD_WAVE_QUEUE_LOAD,
    SQS_CMD_BATTLE_WAVE_DATA_SEND,
    SQS_CMD_MUSIC_STOP,
    SQS_CMD_MUSIC_CLEAR,
    SQS_CMD_MUSIC_DATA_SEND,
    SQS_CMD_MUSIC_DATA_READ,
    SQS_CMD_MUSIC_START,
    SQS_CMD_MUSIC_PHRASE_PLAY,
    SQS_CMD_MUSIC_PLAY_FAST,
    SQS_CMD_MUSIC_CROSS_PLAY,
    SQS_CMD_MUSIC_REPLAY_POINT_CLEAR,
    SQS_CMD_MUSIC_REPLAY_POINT_SET,
    SQS_CMD_MUSIC_VOLUME_DIRECT,
    SQS_CMD_MUSIC_VOLUME_TRANSLATE,
    SQS_CMD_MUSIC_TEMPO_DIRECT,
    SQS_CMD_MUSIC_TEMPO_TRANSLATE,
    SQS_CMD_MUSIC_PITCH_DIRECT,
    SQS_CMD_MUSIC_PITCH_TRANSLATE,
    SQS_CMD_MUSIC_MUTE_SET,
    SQS_CMD_MUSIC_MULTI_PLAY,
    SQS_CMD_MUSIC_VOLUME_FADE_OUT,
    SQS_CMD_SE_STOP,
    SQS_CMD_SE_BLOCK_DATA_SEND,
    SQS_CMD_SE_SEPARATE_DATA_SEND,
    SQS_CMD_SE_BLOCK_WAVE_LOAD,
    SQS_CMD_SE_PLAY,
    SQS_CMD_SE_TIME_PLAY,
    SQS_CMD_SE_VOLUME_DIRECT,
    SQS_CMD_SE_VOLUME_TRANSLATE,
    SQS_CMD_SE_PAN_DIRECT,
    SQS_CMD_SE_PAN_TRANSLATE,
    SQS_CMD_SE_PITCH_DIRECT,
    SQS_CMD_SE_PITCH_TRANSLATE,
    SQS_CMD_SE_VOLUME_FADE_OUT,
    SQS_CMD_VOICE_STOP,
    SQS_CMD_STRAIGHT_STREAMING_STOP,
    SQS_CMD_VOICE_STANDBY,
    SQS_CMD_VOICE_START,
    SQS_CMD_BATTLE_STREAMING_START,
    SQS_CMD_SHOUT_STREAMING_START,
    SQS_CMD_STRAIGHT_STREAMING_START,
    SQS_CMD_STRAIGHT_STREAMING_DIGITAL_MODE_SET,
    SQS_CMD_VOICE_VOLUME_DIRECT,
    SQS_CMD_VOICE_VOLUME_TRANSLATE,
    SQS_CMD_VOICE_PAN_DIRECT,
    SQS_CMD_VOICE_PAN_TRANSLATE,
    SQS_CMD_STRAIGHT_STREAMING_VOLUME_DIRECT,
    SQS_CMD_STRAIGHT_STREAMING_VOLUME_TRANSLATE,
#ifndef FFX_TARGET_JP
    SQS_CMD_SET_STRAIGHT_STREAM_AREA_SIZE = 0x40
#endif
};

/* Numbers of the SIF RPC calls. */
enum {
    SQS_RPC_COMMANDS = 0,               /* the queue of SqsIopCommandAppend */
    SQS_RPC_SET_PROJECT_BASE = 2,
    SQS_RPC_BUILD_DATE,
    SQS_RPC_WAVE_INFO,
    SQS_RPC_MUSIC_INFO,
    SQS_RPC_WAVE_INFO_HDD,
    SQS_RPC_MUSIC_INFO_HDD,
    SQS_RPC_MUSIC_STATUS,
    SQS_RPC_SE_SEPARATE_CLEAR,
    SQS_RPC_SE_SEPARATE_MASK_CLEAR,
    SQS_RPC_SE_BLOCK_DATA_READ,
    SQS_RPC_SE_SEPARATE_PLAYING,
    SQS_RPC_SE_BLOCK_PLAYING,
    SQS_RPC_SE_STATUS,
    SQS_RPC_DIGITAL_FRAME_PACK = 0x11,
    SQS_RPC_NOP = 0x13,                 /* the handler of the sound driver is empty */
    SQS_RPC_INFO_REQUEST = 0x15,
    SQS_RPC_SPU_MEMORY_MAP,
    SQS_RPC_IOP_MEMORY_MAP,
    SQS_RPC_SPU_CAPTURE,
    SQS_RPC_WAVE_SPU_ADDRESS,
    SQS_RPC_SPU_VOICE_KEY_ON,
    SQS_RPC_SPU_VOICE_SET_PARAM,
    SQS_RPC_SPU_VOICE_KEY_OFF_ALL,
    SQS_RPC_SPU_VOICE_DRY_WET,
    SQS_RPC_SOUND_LOAD,
    SQS_RPC_SE_TRACK_COUNTS,
    SQS_RPC_SE_TRACK_COUNTS_CLEAR,
    SQS_RPC_SE_TRACK_TIME,
    SQS_RPC_SPU_VOICE0_VOLUME,
    SQS_RPC_PRINT_SE_SEPARATE_INFO = 0x23,
    SQS_RPC_PRINT_WAVE_INFO,
    SQS_RPC_PRINT_MUSIC_INFO,
    SQS_RPC_PRINT_SE_PLAY_INFO
};

/* Busy waiting between two tries of a SIF call. */
#define SQS_DELAY(i) for ((i) = 0x10000; (i) != -1; (i)--) {}

/* The driver takes volumes and pans from 0 to 0x7F. */
#define SQS_7BIT(value) ((value) & 0x7F)

int SqsIopCommandSend(void);

int Sqs_CallRpc(int cmd, int nowait)
{
    int i;

    while (sceSifCheckStatRpc(g_SqsIopRpcClient) != 0) {
        SQS_DELAY(i);
    }
    while (sceSifCallRpc(g_SqsIopRpcClient, cmd, nowait == 0, g_SqsRpcSendBuf, 0x40, g_SqsRpcRecvBuf, 0x400, 0, 0) < 0) {
        SQS_DELAY(i);
    }
    NO_RESULT;
}

void Sqs_CallRpc2(int cmd, int nowait, SifRpcEndFunc endfunc, volatile void *efarg) /* volatile: SIF RPC async callback arg */
{
    int i;

    while (sceSifCheckStatRpc(&g_SqsIopRpcClient2) != 0) {
        SQS_DELAY(i);
    }
    while (sceSifCallRpc(&g_SqsIopRpcClient2, cmd, nowait == 0, g_SqsStandbyRpcSendBuf, 0x40, g_SqsStandbyRpcRecvBuf, 0x40, endfunc, efarg) < 0) {
        SQS_DELAY(i);
    }
}

extern char g_SqsRequestOverMsg[];
/* Adds a command to the queue and sends the queue first if it is full. The first argument is a file name for
 * SQS_CMD_VOICE_STANDBY, which takes four packets, and a list of 16 wave numbers for SQS_CMD_WAVE_SLOT_FREE_ALL, which takes
 * two. */
void SqsIopCommandAppend(int cmd, sptr a, int b, int c, int d, int e, int f, int g)
{
    int i;
    u16 *src;
    u16 *dst;

    switch (cmd) {
    case SQS_CMD_VOICE_STANDBY:
        if ((int *)(g_SqsCmdPacketCursor + 4) > &g_SqsIopWaveInfoBuf) {
            if (g_SqsDebugFlags & 1) {
                printf(g_SqsRequestOverMsg);
            }
            SqsIopCommandSend();
        }
        g_SqsCmdPacketCursor->id = cmd;
        g_SqsCmdPacketCursor->args[0] = b;
        g_SqsCmdPacketCursor->args[1] = c;
        strcpy((char *)&g_SqsCmdPacketCursor->args[2], (const char *)a);
        g_SqsCmdPacketCursor += 4;
        break;
    case SQS_CMD_WAVE_SLOT_FREE_ALL:
        if ((int *)(g_SqsCmdPacketCursor + 2) > &g_SqsIopWaveInfoBuf) {
            if (g_SqsDebugFlags & 1) {
                printf(g_SqsRequestOverMsg);
            }
            SqsIopCommandSend();
        }
        g_SqsCmdPacketCursor->id = cmd;
        src = (u16 *)a;
        dst = (u16 *)(g_SqsCmdPacketCursor + 1);
        for (i = 15; i >= 0; i--) {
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
        g_SqsCmdPacketCursor->id = cmd;
        g_SqsCmdPacketCursor->args[0] = a;
        g_SqsCmdPacketCursor->args[1] = b;
        g_SqsCmdPacketCursor->args[2] = c;
        g_SqsCmdPacketCursor->args[3] = d;
        g_SqsCmdPacketCursor->args[4] = e;
        g_SqsCmdPacketCursor->args[5] = f;
        g_SqsCmdPacketCursor->args[6] = g;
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
        SQS_DELAY(i);
    }
    size = (((sptr)g_SqsCmdPacketCursor - (sptr)g_SqsCmdPacketBase) >> 5) << 5;
    while (sceSifCallRpc(g_SqsIopRpcClient, SQS_RPC_COMMANDS, 1, g_SqsIopCmdSendBuf, size, g_SqsIopCmdReply, 0x40, 0, 0) < 0) {
        SQS_DELAY(i);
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
    int id;

    FlushCache(0);
    g_SqsSifDmaTransfers[0].eeAddress = (u32)(uptr)source;
    g_SqsSifDmaTransfers[0].iopAddress = iopAddress;
    g_SqsSifDmaTransfers[0].size = size;
    g_SqsSifDmaTransfers[0].attributes.word = SIF_DMA_NORMAL;
    do {
        id = sceSifSetDma(g_SqsSifDmaTransfers, 1);
    } while (id == 0);
    g_SqsSifDmaId = id;
    return id;
}

int SqsSifDmaState(int unused, int wait)
{
    int i;
    int status;

    FlushCache(0);
    i = 1;
    do {
        if (i != 0) { /* no delay before the first poll */
            i = 0;
        } else {
            SQS_DELAY(i);
        }
        status = sceSifDmaStat(g_SqsSifDmaId);
    } while (wait != 0 && status >= 0);
    return status;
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
int SqsDataSendingCompleted(int wait)
{
    int sending = SqsSifDmaState(1, wait);

    if (sending < 0) {
        sending = 0;
    } else {
        sending = 1;
    }
    return sending;
}

void (*SqsSetStandbyEndFunc(void (*func)(int), int arg))(int)
{
    void (*old)(int) = g_SqsStandbyEndFunc;

    g_SqsStandbyEndFunc = func;
    g_SqsStandbyEndFuncArg = arg;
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
                SQS_DELAY(i);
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
    SqsIopCommandAppend(SQS_CMD_ALL_VOICE_TERMINATE, 0, 0, 0, 0, 0, 0, 0);
}

void SqsSetCdSpindleCtrl(int on)
{
    SqsIopCommandAppend(SQS_CMD_SET_CD_SPINDLE_CTRL, on & 1, 0, 0, 0, 0, 0, 0);
}

void SqsSetSpdifCopyProhibit(int on)
{
    SqsIopCommandAppend(SQS_CMD_SET_SPDIF_COPY_PROHIBIT, on, 0, 0, 0, 0, 0, 0);
}

void SqsSetPlayMode(int requested)
{
    int mode = (requested > 2) ? 0 : requested;

    g_SqsPlayMode = mode;
    SqsIopCommandAppend(SQS_CMD_SET_PLAY_MODE, mode, 0, 0, 0, 0, 0, 0);
}

void SqsSpuMemorySortSwitch(int on)
{
    SqsIopCommandAppend(SQS_CMD_SPU_MEMORY_SORT_SWITCH, on, 0, 0, 0, 0, 0, 0);
}

#ifdef FFX_TARGET_JP
/* No EE callers remain to identify these two one-argument commands. */
void SqsCommand05(int a)
{
    SqsIopCommandAppend(5, a, 0, 0, 0, 0, 0, 0);
}

void SqsCommand06(int a)
{
    SqsIopCommandAppend(6, a, 0, 0, 0, 0, 0, 0);
}
#else
void SqsSetSeAllTrackAlloc(int on)
{
    SqsIopCommandAppend(SQS_CMD_SET_SE_ALL_TRACK_ALLOC, on, 0, 0, 0, 0, 0, 0);
}

void SqsSetReverbEnable(int on)
{
    SqsIopCommandAppend(SQS_CMD_SET_REVERB_ENABLE, on, 0, 0, 0, 0, 0, 0);
}

void SqsSetMusicKeyScaleSwitch(int on)
{
    SqsIopCommandAppend(SQS_CMD_SET_MUSIC_KEY_SCALE_SWITCH, on, 0, 0, 0, 0, 0, 0);
}
#endif

void SqsSoundMuteSet(int a, int b)
{
    SqsIopCommandAppend(SQS_CMD_SOUND_MUTE_SET, a, b, 0, 0, 0, 0, 0);
}

void SqsSetReverb(int core, int mode, int depth, int delay, int feedback)
{
    SqsReportStandby();
    if (depth > 0) {
        depth++;
        depth <<= 8;
        depth--;
    } else {
        depth = depth << 8;
    }
    SqsIopCommandAppend(SQS_CMD_SET_REVERB, core, mode, depth & 0xFFFF, SQS_7BIT(delay), SQS_7BIT(feedback), 0, 0);
    SqsIopCommandSend();
}

void SqsSetReverbDepth(int core, int depth)
{
    if (depth > 0) {
        /* in one expression gcc folds this to (depth << 8) | 0xFF */
        depth++;
        depth <<= 8;
        depth--;
    } else {
        depth <<= 8;
    }
    SqsIopCommandAppend(SQS_CMD_SET_REVERB_DEPTH, core, (u16)depth, 0, 0, 0, 0, 0);
}

void SqsSetReverbPlaySwitch(int on)
{
    SqsIopCommandAppend(SQS_CMD_SET_REVERB_PLAY_SWITCH, on, 0, 0, 0, 0, 0, 0);
}

int SqsWaveFree(int wave)
{
    SqsIopCommandAppend(SQS_CMD_WAVE_FREE, wave, 0, 0, 0, 0, 0, 0);
    return *g_SqsRpcRecvBuf;
}

int SqsWaveSlotFreeAll(void *list)
{
    SqsIopCommandAppend(SQS_CMD_WAVE_SLOT_FREE_ALL, (sptr)list, 0, 0, 0, 0, 0, 0);
    return *g_SqsRpcRecvBuf;
}

int SqsWaveSlotLoad(int slot, int wave)
{
    SqsReportStandby();
    SqsIopCommandAppend(SQS_CMD_WAVE_SLOT_LOAD, slot, wave, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
    SqsReportStandbyStatus(1);
    return *g_SqsRpcRecvBuf;
}

void SqsWaveQueueLoad(void)
{
    SqsReportStandby();
    SqsIopCommandAppend(SQS_CMD_WAVE_QUEUE_LOAD, 0, 0, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
}

extern char g_SqsWaveSendSizeErrFmt[];
extern char g_SqsAnsiRedUnderlineStr[];
extern char g_SqsAnsiResetStr[];
extern int g_SqsIopWaveBufAddr;

#define SQS_WAVE_BUFFER_BYTES 0x31000

void SqsBattleWaveDataSend(SqsBankHdr *bank, int unusedSize)
{
    int words;
    int flags;
    int dataBytes;
    int headBytes;
    int size;

    SqsReportStandby();
    words = (bank->wordCount + 3) & 0xFFFFFFFC;
    flags = g_SqsBattleWaveSendFlags;
    dataBytes = bank->dataBytes + (bank->recordCount << 5);
    headBytes = words * 4 + 0x20;
    size = dataBytes + headBytes;
    g_SqsBattleWaveSendFlags = flags | 1;
    if (size > SQS_WAVE_BUFFER_BYTES) {
        printf(g_SqsWaveSendSizeErrFmt, g_SqsSoundTagStr, g_SqsAnsiRedUnderlineStr, size, g_SqsAnsiResetStr);
        size = SQS_WAVE_BUFFER_BYTES;
    }
    SqsSifDmaStart(1, bank, g_SqsIopWaveBufAddr, size);
    SqsIopCommandAppend(SQS_CMD_BATTLE_WAVE_DATA_SEND, 0, 0, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
}

/* JP passes the actual transfer size, later drivers use fixed buffers. */
#ifdef FFX_TARGET_JP
#define SQS_INFO_SIZE(size, fixed) (size)
#define SQS_STREAM_SIZE 0xC800
#else
#define SQS_INFO_SIZE(size, fixed) (fixed)
#define SQS_STREAM_SIZE g_SqsStraightStreamAreaSize
#endif

void SqsInitWaveInfo(void *src, int size, int sector)
{
    if (g_SqsIopInitArg == 0) {
        if (src != 0) {
            SqsSifDmaStart(1, src, g_SqsIopWaveInfoBuf, SQS_INFO_SIZE(size, 0x5000));
            SqsSifDmaState(1, 1);
        }
        *g_SqsRpcSendBuf = sector;
        Sqs_CallRpc(SQS_RPC_WAVE_INFO, 0);
    }
}

void SqsInitMusicInfo(void *src, int size, int sector) {
    if (g_SqsIopInitArg == 0) {
        if (src != 0) {
            SqsSifDmaStart(1, src, g_SqsMusicInfoDst, SQS_INFO_SIZE(size, 0x800));
            SqsSifDmaState(1, 1);
        }
        g_SqsRpcSendBuf[0] = sector;
        Sqs_CallRpc(SQS_RPC_MUSIC_INFO, 0);
    }
}

void SqsInitWaveInfoHdd(const char *path)
{
    strcpy((char *)g_SqsRpcSendBuf, path);
    Sqs_CallRpc(SQS_RPC_WAVE_INFO_HDD, 0);
}

void SqsInitMusicInfoHdd(const char *path)
{
    strcpy((char *)g_SqsRpcSendBuf, path);
    Sqs_CallRpc(SQS_RPC_MUSIC_INFO_HDD, 0);
}

void iMusicClear(int music)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_CLEAR, music, 0, 0, 0, 0, 0, 0);
}

#define MUSIC_MAGIC 0x204D4742 /* "BGM " */
#define SQS_MUSIC_BUFFER_BYTES 0x10000

int SqsMusicDataSend(SqsMusicHeader *music)
{
    u32 magic = music->magic;
    int size = music->size;

    if (magic != MUSIC_MAGIC) {
        if (g_SqsDebugFlags & 1) {
            /* A bug of the original: it reads the four characters at the address magic (lbu 0(magic) in retail), not magic itself. */
            u8 *head = (u8 *)(uptr)magic;
            printf(g_SqsMusicHeadErrFmt, head[0], head[1], head[2], head[3]);
        }
        size = -1;
    } else if (size > 0 && size <= SQS_MUSIC_BUFFER_BYTES) {
        SqsReportStandby();
        SqsSifDmaStart(1, music, g_SqsIopMusicBufAddr, size);
        SqsIopCommandAppend(SQS_CMD_MUSIC_DATA_SEND, 0, 0, 0, 0, 0, 0, 0);
        SqsIopCommandSend();
    } else if (g_SqsDebugFlags & 1) {
        printf(g_SqsMusicSizeErrFmt, size);
    }
    return size;
}

void SqsMusicDataRead(int music)
{
    SqsReportStandby();
    SqsIopCommandAppend(SQS_CMD_MUSIC_DATA_READ, music, 0, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
}

void iMusicStop(int music)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_STOP, music, 0, 0, 0, 0, 0, 0);
}

void iMusicStart(int music)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_START, music, 0, 0, 0, 0, 0, 0);
    g_SqsMusicStartFlag = 1;
}

void iMusicPhrasePlay(int music, int phrase)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_PHRASE_PLAY, music, phrase, 0, 0, 0, 0, 0);
    g_SqsMusicStartFlag = 1;
}

void iMusicPlayFast(int music)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_PLAY_FAST, music, 0, 0, 0, 0, 0, 0);
    g_SqsMusicStartFlag = 1;
}

void iMusicCrossPlay(int music, int frames)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_CROSS_PLAY, music, frames, 0, 0, 0, 0, 0);
    g_SqsMusicStartFlag = 1;
}

void iMusicMultiPlay(int music)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_MULTI_PLAY, music, 0, 0, 0, 0, 0, 0);
}

void iMusicMuteSet(int a, int b)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_MUTE_SET, a, b, 0, 0, 0, 0, 0);
}

void iMusicVolumeDirect(int music, int volume)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_VOLUME_DIRECT, music, SQS_7BIT(volume), 0, 0, 0, 0, 0);
}

void iMusicVolumeTranslate(int music, int frames, int volume)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_VOLUME_TRANSLATE, music, frames, SQS_7BIT(volume), 0, 0, 0, 0);
}

void iMusicVolumeFadeOut(int music, int frames)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_VOLUME_FADE_OUT, music, frames, 0, 0, 0, 0, 0);
}

void iMusicTempoDirect(u8 tempo)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_TEMPO_DIRECT, tempo, 0, 0, 0, 0, 0, 0);
}

void iMusicTempoTranslate(int frames, u8 tempo)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_TEMPO_TRANSLATE, frames, tempo, 0, 0, 0, 0, 0);
}

void iMusicPitchDirect(int pitch, int fraction)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_PITCH_DIRECT, ((pitch << 8) | fraction) & 0xFFFF, 0, 0, 0, 0, 0, 0);
}

void iMusicPitchTranslate(int frames, int pitch, int fraction)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_PITCH_TRANSLATE, frames, ((pitch << 8) | fraction) & 0xFFFF, 0, 0, 0, 0, 0);
}

void iMusicReplayPointSet(void)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_REPLAY_POINT_SET, 0, 0, 0, 0, 0, 0, 0);
}

void iMusicReplayPointClear(int music)
{
    SqsIopCommandAppend(SQS_CMD_MUSIC_REPLAY_POINT_CLEAR, music > 0xFF ? -1 : music, 0, 0, 0, 0, 0, 0);
}

int iMusicPlayStatus(int shift)
{
    if (shift != 0) {
        g_SqsStatusHistory.oldest = g_SqsStatusHistory.older;
        g_SqsStatusHistory.older = g_SqsStatusHistory.previous;
        g_SqsStatusHistory.previous = g_SqsStatusHistory.current;
        Sqs_CallRpc(SQS_RPC_MUSIC_STATUS, 1);
        g_SqsStatusHistory.current = *g_SqsRpcRecvBuf;
    }
    return g_SqsStatusHistory.oldest | g_SqsStatusHistory.older | g_SqsStatusHistory.previous | g_SqsStatusHistory.current;
}

void SqsSeSeparateClear(int index)
{
    *g_SqsRpcSendBuf = index;
    Sqs_CallRpc(SQS_RPC_SE_SEPARATE_CLEAR, 0);
}

void SqsSeSeparateMaskClear(int keep0, int keep1, int keep2, int keep3, int keep4, int keep5, int keep6, int keep7)
{
    g_SqsRpcSendBuf[0] = keep0;
    g_SqsRpcSendBuf[1] = keep1;
    g_SqsRpcSendBuf[2] = keep2;
    g_SqsRpcSendBuf[3] = keep3;
    g_SqsRpcSendBuf[4] = keep4;
    g_SqsRpcSendBuf[5] = keep5;
    g_SqsRpcSendBuf[6] = keep6;
    g_SqsRpcSendBuf[7] = keep7;
    Sqs_CallRpc(SQS_RPC_SE_SEPARATE_MASK_CLEAR, 0);
}

void SqsSeBlockDataSend(SqsSeBlockHeader *data)
{
    if (data->size > 0 && data->size <= SQS_MUSIC_BUFFER_BYTES) {
        SqsReportStandby();
        SqsSifDmaStart(1, data, g_SqsIopMusicBufAddr, data->size);
        SqsIopCommandAppend(SQS_CMD_SE_BLOCK_DATA_SEND, 0, 0, 0, 0, 0, 0, 0);
        SqsIopCommandSend();
    } else if (g_SqsDebugFlags & 1) {
        printf(g_SqsSeBlockSendSizeErrFmt, g_SqsSoundTagStr, data->size);
    }
}

int SqsSeBlockDataRead(int block)
{
    *g_SqsRpcSendBuf = block;
    Sqs_CallRpc(SQS_RPC_SE_BLOCK_DATA_READ, 1);
    return *g_SqsRpcRecvBuf;
}

extern char g_SqsSeSepSendSizeErrFmt[];

void SqsSeSeparateDataSend(void *data, int size, int loadWaves)
{
    if (size > 0 && size <= SQS_MUSIC_BUFFER_BYTES) {
        SqsReportStandby();
        SqsSifDmaStart(1, data, g_SqsIopMusicBufAddr, size);
        SqsIopCommandAppend(SQS_CMD_SE_SEPARATE_DATA_SEND, size, loadWaves, 0, 0, 0, 0, 0);
        SqsIopCommandSend();
    } else if (g_SqsDebugFlags & 1) {
        printf(g_SqsSeSepSendSizeErrFmt, g_SqsSoundTagStr, size);
    }
}

void SqsSeBlockWaveLoad(int block, int wait)
{
    if (wait == 1) {
        SqsReportStandby();
    }
    SqsIopCommandAppend(SQS_CMD_SE_BLOCK_WAVE_LOAD, block, wait, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
    if (wait == 1) {
        SqsReportStandbyStatus(1);
    }
}

/* In the driver bit 31 of an effect number marks a separately loaded effect. The commands set it if their argument
 * separate is 1. The two queries below work the other way round than their names say: the first looks for the number
 * as it is, thus for a common effect, and the second sets bit 31 before it looks. SndIsSepPlay calls them that way. */
int SqsSeSeparatePlaying(int index)
{
    *g_SqsRpcSendBuf = index;
    Sqs_CallRpc(SQS_RPC_SE_SEPARATE_PLAYING, 1);
    return *g_SqsRpcRecvBuf;
}

int SqsSeBlockPlaying(u32 index)
{
    int playing = 0;

    if ((index | 0x80000000) != 0xFFFFFFFF) {
        *g_SqsRpcSendBuf = index;
        Sqs_CallRpc(SQS_RPC_SE_BLOCK_PLAYING, 1);
        playing = *g_SqsRpcRecvBuf;
    }
    return playing;
}

int SqsSePlay(s32 separate, s32 index, s32 pan, s32 volume)
{
    g_SqsSeTimePlayCounter++;
    if (g_SqsSeTimePlayCounter == 0) {
        g_SqsSeTimePlayCounter = 1;
    }
    SqsIopCommandAppend(SQS_CMD_SE_PLAY, separate, g_SqsSeTimePlayCounter, index, SQS_7BIT(pan), SQS_7BIT(volume), 0, 0);
    g_SqsStatusHistoryReply6.current |= 1;
    return g_SqsSeTimePlayCounter;
}

int SqsSeTimePlay(int separate, int index, int pan, int volume, int time) {
    g_SqsSeTimePlayCounter++;
    if (g_SqsSeTimePlayCounter == 0) {
        g_SqsSeTimePlayCounter = 1;
    }
    SqsIopCommandAppend(SQS_CMD_SE_TIME_PLAY, separate, g_SqsSeTimePlayCounter, index, SQS_7BIT(pan), SQS_7BIT(volume), time, 0);
    g_SqsStatusHistoryReply6.current |= 1;
    return g_SqsSeTimePlayCounter;
}

void SqsSeStop(int separate, int index)
{
    SqsIopCommandAppend(SQS_CMD_SE_STOP, separate, index, 0, 0, 0, 0, 0);
}

void SqsSeVolumeDirect(int separate, int index, int volume)
{
    SqsIopCommandAppend(SQS_CMD_SE_VOLUME_DIRECT, separate, index, SQS_7BIT(volume), 0, 0, 0, 0);
}

void SqsSeVolumeTranslate(int separate, int index, int frames, int volume)
{
    SqsIopCommandAppend(SQS_CMD_SE_VOLUME_TRANSLATE, separate, index, frames, SQS_7BIT(volume), 0, 0, 0);
}

void SqsSeVolumeFadeOut(int separate, int index, int frames)
{
    SqsIopCommandAppend(SQS_CMD_SE_VOLUME_FADE_OUT, separate, index, frames, 0, 0, 0, 0);
}

void SqsSePanDirect(int separate, int index, int pan)
{
    SqsIopCommandAppend(SQS_CMD_SE_PAN_DIRECT, separate, index, SQS_7BIT(pan), 0, 0, 0, 0);
}

void SqsSePanTranslate(int separate, int index, int frames, int pan)
{
    SqsIopCommandAppend(SQS_CMD_SE_PAN_TRANSLATE, separate, index, frames, SQS_7BIT(pan), 0, 0, 0);
}

void SqsSePitchDirect(int separate, int index, int pitch, int fraction)
{
    SqsIopCommandAppend(SQS_CMD_SE_PITCH_DIRECT, separate, index, ((pitch << 8) | fraction) & 0xFFFF, 0, 0, 0, 0);
}

void SqsSePitchTranslate(int separate, int index, int frames, int pitch, int fraction)
{
    pitch <<= 8;
    pitch |= fraction;
    SqsIopCommandAppend(SQS_CMD_SE_PITCH_TRANSLATE, separate, index, frames, pitch & 0xFFFF, 0, 0, 0);
}

int SqsSePlayStatus(int shift)
{
    if (shift != 0) {
        g_SqsStatusHistoryReply6.oldest = g_SqsStatusHistoryReply6.older;
        g_SqsStatusHistoryReply6.older = g_SqsStatusHistoryReply6.previous;
        g_SqsStatusHistoryReply6.previous = g_SqsStatusHistoryReply6.current;
        Sqs_CallRpc(SQS_RPC_SE_STATUS, 1);
        g_SqsStatusHistoryReply6.current = *g_SqsRpcRecvBuf;
    }
    return g_SqsStatusHistoryReply6.oldest | g_SqsStatusHistoryReply6.older | g_SqsStatusHistoryReply6.previous | g_SqsStatusHistoryReply6.current;
}

void iVoiceStop(void)
{
    SqsIopCommandAppend(SQS_CMD_VOICE_STOP, 0, 0, 0, 0, 0, 0, 0);
}

int iVoicePlayStatus(int unused)
{
    return g_SqsVoicePlayFlag;
}

void iVoiceStandby(const char *name, int sector, int hddSector)
{
    SqsReportStandby();
    SqsIopCommandAppend(SQS_CMD_VOICE_STANDBY, (sptr)name, sector, hddSector, 0, 0, 0, 0);
    SqsIopCommandSend();
}

void iVoiceStart(int pan, int volume)
{
    SqsIopCommandAppend(SQS_CMD_VOICE_START, SQS_7BIT(pan), SQS_7BIT(volume), 0, 0, 0, 0, 0);
    g_SqsVoiceStartFlag = 1;
    g_SqsVoicePlayFlag = 1;
}

void iVoiceVolumeDirect(int volume)
{
    SqsIopCommandAppend(SQS_CMD_VOICE_VOLUME_DIRECT, SQS_7BIT(volume), 0, 0, 0, 0, 0, 0);
}

void iVoiceVolumeTranslate(int frames, int volume)
{
    SqsIopCommandAppend(SQS_CMD_VOICE_VOLUME_TRANSLATE, frames, SQS_7BIT(volume), 0, 0, 0, 0, 0);
}

void iVoicePanDirect(int pan)
{
    SqsIopCommandAppend(SQS_CMD_VOICE_PAN_DIRECT, SQS_7BIT(pan), 0, 0, 0, 0, 0, 0);
}

void iVoicePanTranslate(int frames, int pan)
{
    SqsIopCommandAppend(SQS_CMD_VOICE_PAN_TRANSLATE, frames, SQS_7BIT(pan), 0, 0, 0, 0, 0);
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
    s16 *blockEnd;
    s32 *state;
    SqsAdpcmCoeff *coeff;
    int header;
    int shift;
    int i;
    int sample;
    int value;

    do {
        state = g_SqsAdpcmStateLeft;
        blockEnd = dst + 0x100;
        do {
            header = *src++;
            shift = header & 0xF;
            header >>= 4;
            coeff = &g_SqsAdpcmCoeffTable[header];
            i = 8;
            do {
                value = ((*src << 28) >> 16) >> shift;
                sample = value + ((state[0] * coeff->c0 + state[1] * coeff->c1) >> 6);
                state[1] = state[0];
                state[0] = sample;
                *dst++ = sample;
                sample = (((*src & 0xF0) << 24) >> 16) >> shift;
                value = state[0];
                sample += (value * coeff->c0 + state[1] * coeff->c1) >> 6;
                src++;
                state[1] = state[0];
                state[0] = sample;
                *dst++ = sample;
            } while (--i != 0);
        } while (dst < blockEnd);
        state = g_SqsAdpcmStateRight;
        blockEnd = dst + 0x100;
        do {
            header = *src++;
            shift = header & 0xF;
            header >>= 4;
            coeff = &g_SqsAdpcmCoeffTable[header];
            i = 8;
            do {
                value = ((*src << 28) >> 16) >> shift;
                sample = value + ((state[0] * coeff->c0 + state[1] * coeff->c1) >> 6);
                state[1] = state[0];
                state[0] = sample;
                *dst++ = sample;
                sample = (((*src & 0xF0) << 24) >> 16) >> shift;
                value = state[0];
                sample += (value * coeff->c0 + state[1] * coeff->c1) >> 6;
                src++;
                state[1] = state[0];
                state[0] = sample;
                *dst++ = sample;
            } while (--i != 0);
        } while (dst < blockEnd);
    } while (dst < start + 0x3200);
}

void SqsStraightStreamingDigitalFramePack(int append, int block) {
    g_SqsRpcSendBuf[0] = append;
    g_SqsRpcSendBuf[1] = block;
    Sqs_CallRpc(SQS_RPC_DIGITAL_FRAME_PACK, 0);
}

void SqsRpc13Nop(int a, int b) {
    g_SqsRpcSendBuf[0] = a;
    g_SqsRpcSendBuf[1] = b;
    Sqs_CallRpc(SQS_RPC_NOP, 0);
}

void SqsStraightStreamingStop(void)
{
    SqsIopCommandAppend(SQS_CMD_STRAIGHT_STREAMING_STOP, 0, 0, 0, 0, 0, 0, 0);
    g_SqsStraightHalfReadyMask = 3;
    g_SqsStraightStreamActive = 0;
}

#ifndef FFX_TARGET_JP
void SqsStraightStreamingStopKeepPos(void)
{
    SqsIopCommandAppend(SQS_CMD_STRAIGHT_STREAMING_STOP, 1, 0, 0, 0, 0, 0, 0);
}
#endif

int SqsStraightStreamingNextHalf(void)
{
    int half;

    g_SqsStraightPlaybackIndex = g_SqsIopStatus[4];
    if (g_SqsDebugFlags & 2) {
        printf(g_SqsStraightPlaybackIndexFmt, g_SqsSoundTagStr, g_SqsStraightPlaybackIndex);
    }
    g_SqsStraightStreamStatus.playbackIndex = g_SqsStraightPlaybackIndex;
    if (g_SqsStraightStreamActive != 0) {
        half = g_SqsStraightPlaybackIndex & 1;
        if (!((g_SqsStraightHalfReadyMask >> half) & 1)) {
            g_SqsStraightHalfReadyMask |= 1 << half;
        }
    }
    return g_SqsIopStatus[4];
}

int SqsStraightStreamingDigitalModeSet(int mode)
{
    SqsIopCommandSend();
    SqsReportStandby();
    SqsIopCommandAppend(SQS_CMD_STRAIGHT_STREAMING_DIGITAL_MODE_SET, mode, 0, 0, 0, 0, 0, 0);
    SqsIopCommandSend();
    return 0;
}

extern int g_SqsStraightLastPlaybackIndex;

int SqsStraightStreamingDataEnableStatus(void)
{
    int ready;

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
    ready = g_SqsStraightHalfReadyMask;
    if (g_SqsStraightStreamActive != 0) {
        ready &= ~(1 << (g_SqsStraightPlaybackIndex & 1));
    }
    return ready;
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

void SqsStraightStreamingDataSend(sptr pcm, sptr ac3, sptr adpcm, int blockIndex)
{
    int dst = g_SqsIopWaveBufAddr;
    int ac3Dst = g_SqsIopMusicBufAddr + 0x8000;
    int half = 0;
    int append = 0;
    int count;
    SifDmaTransfer *transfer;
    int playMode = g_SqsPlayMode;

    if (playMode != 0) {
        ac3 = 0;
    }
    if (g_SqsStraightStreamActive == 0 && g_SqsStraightHalfReadyMask == 3) {
        append = 0;
        g_SqsStraightWriteCount = 0;
        /* the decoder states of both channels: the right one follows the left one in memory */
        g_SqsAdpcmStateLeft[2] = g_SqsAdpcmStateLeft[3] = 0;
        g_SqsAdpcmStateLeft[0] = g_SqsAdpcmStateLeft[1] = 0;
        g_SqsStraightStreamSendFlags = 0;
        g_SqsStraightPlaybackIndex = 0;
        if (pcm != 0) {
            g_SqsStraightStreamSendFlags = 1;
        }
        if (playMode == 0 && ac3 != 0) {
            g_SqsStraightStreamSendFlags |= 2;
        }
        if (adpcm != 0) {
            g_SqsStraightStreamSendFlags |= 1;
        }
        g_SqsStraightIopPlaybackIndex = 0;
    } else {
        append = 1;
        half = (g_SqsStraightPlaybackIndex & 1) ^ 1;
        dst += half * (SQS_STREAM_SIZE / 2);
    }
    g_SqsStraightHalfReadyMask &= ~(1 << half);
    FlushCache(0);
    if (adpcm != 0) {
        s16 *out = g_SqsStraightStreamBuf;
        SqsAdpcmArrange((u8 *)adpcm, out);
        pcm = (sptr)out;
        if (append == 0) {
            *(int *)adpcm = pcm;
        }
    }
    if (pcm != 0 && g_SqsPlayMode == 2) {
        s16 *block = (s16 *)pcm;
        s16 *end;
        count = SQS_STREAM_SIZE / 2;
        end = (s16 *)(pcm + count);

        do {
            s16 *p = block;
            s16 *next = p + 0x200;
            s16 *blk_end = p + 0x100;

            do {
                p[0] = p[0x100] = (u32)(p[0] + p[0x100]) >> 1;
                p++;
            } while (p < blk_end);
            block = next;
        } while (block < end);
    }
    count = 0;
    transfer = g_SqsSifDmaTransfers;
    if (ac3 != 0) {
        g_SqsSifDmaTransfers[0].eeAddress = ac3;
        transfer->iopAddress = ac3Dst;
        count = 1;
        if (SQS_STREAM_SIZE % 0x3000 != 0) {
            transfer->size = (blockIndex % 6 == 0) ? 0x2300 : 0x1C00;
        } else {
            transfer->size = (SQS_STREAM_SIZE / 0x3000) * 0x700;
        }
        transfer->attributes.word = SIF_DMA_NORMAL;
        transfer++;
    }
    if (pcm != 0) {
        transfer->eeAddress = pcm;
        transfer->iopAddress = dst;
        count++;
        transfer->size = SQS_STREAM_SIZE / 2;
        transfer->attributes.word = SIF_DMA_NORMAL;
    } else if (adpcm != 0) {
        transfer->eeAddress = adpcm;
        transfer->iopAddress = g_SqsIopMusicBufAddr;
        count++;
        transfer->size = 0x5000;
        transfer->attributes.word = SIF_DMA_NORMAL;
    }
    if (count != 0) {
        int r;
        do {
            r = sceSifSetDma(g_SqsSifDmaTransfers, count);
        } while (r == 0);
        g_SqsSifDmaId = r;
    }
    SqsSifDmaState(0, 1);
    if (ac3 != 0) {
        SqsStraightStreamingDigitalFramePack(append, blockIndex);
    }
    if (pcm != 0) {
        if (g_SqsDebugFlags & 2) {
            printf(g_SqsStraightDataSendFmt, g_SqsSoundTagStr, half, g_SqsStraightWriteCount, g_SqsStraightPlaybackIndex, *(int *)pcm);
        }
        g_SqsStraightStreamStatus.writeHalf = half;
        g_SqsStraightStreamStatus.blockIndex = blockIndex;
        g_SqsStraightStreamStatus.playbackAtWrite = g_SqsStraightPlaybackIndex;
        g_SqsStraightStreamStatus.firstWord = *(int *)pcm;
    }
    g_SqsStraightWriteCount++;
}

void SqsStraightStreamingStart(void)
{
    SqsIopCommandAppend(SQS_CMD_STRAIGHT_STREAMING_START, g_SqsStraightStreamSendFlags, 0, 0, 0, 0, 0, 0);
    g_SqsStraightIopPlaybackIndex = 0;
    g_SqsStraightStreamActive = 1;
    g_SqsStraightStreamStatus.missedHalf = 0;
}

void SqsStraightStreamingVolumeDirect(int volume)
{
    SqsIopCommandAppend(SQS_CMD_STRAIGHT_STREAMING_VOLUME_DIRECT, SQS_7BIT(volume), 0, 0, 0, 0, 0, 0);
}

void SqsStraightStreamingVolumeTranslate(int frames, int volume)
{
    SqsIopCommandAppend(SQS_CMD_STRAIGHT_STREAMING_VOLUME_TRANSLATE, frames, SQS_7BIT(volume), 0, 0, 0, 0, 0);
}


void SqsBattleStreamingDataSend(sptr first, sptr second)
{
    SifDmaTransfer *transfer;
    int count;
    int id;

    if (first != 0 || second != 0) {
        if (g_SqsBattleWaveSendFlags & 1) {
            g_SqsBattleWaveSendBlockedFlags |= 1;
            return;
        }
        FlushCache(0);
        count = 0;
        transfer = g_SqsSifDmaTransfers;
        if (first != 0) {
            g_SqsSifDmaTransfers[0].eeAddress = first;
            transfer->iopAddress = g_SqsIopWaveBufAddr;
            count = 1;
            transfer->size = ((int *)first)[3] << 11;
            transfer->attributes.word = SIF_DMA_NORMAL;
        }
        if (second != 0) {
            if (count != 0) {
                transfer++;
            }
            transfer->eeAddress = second;
            transfer->iopAddress = g_SqsIopWaveBufAddr + 0x10000;
            count++;
            transfer->size = ((int *)second)[3] << 11;
            transfer->attributes.word = SIF_DMA_NORMAL;
        }
        do {
            id = sceSifSetDma(g_SqsSifDmaTransfers, count);
        } while (id == 0);
        g_SqsSifDmaId = id;
    }
}

void SqsBattleStreamingStart(int half, int pan, int volume)
{
    SqsIopCommandAppend(SQS_CMD_BATTLE_STREAMING_START, half & 1, SQS_7BIT(pan), SQS_7BIT(volume), 0, 0, 0, 0);
    g_SqsVoiceStartFlag = 1;
    g_SqsVoicePlayFlag = 1;
}

#define SQS_SHOUT_PART_BYTES 0x80000 /* longer data than one DMA transfer can send goes in two parts */

void SqsShoutStreamingDataSend(sptr data, int size) {
    SifDmaTransfer *transfer;
    s32 count;
    s32 id;

    if (data != 0) {
        FlushCache(0);
        transfer = g_SqsSifDmaTransfers;
        if (size > 0xA0000) {
            g_SqsSifDmaTransfers[0].eeAddress = data;
            g_SqsSifDmaTransfers[0].size = SQS_SHOUT_PART_BYTES;
            g_SqsSifDmaTransfers[0].iopAddress = g_SqsIopShoutBufAddr;
            g_SqsSifDmaTransfers[0].attributes.word = SIF_DMA_NORMAL;
            transfer++;
            count = 2;
            transfer->eeAddress = data + SQS_SHOUT_PART_BYTES;
            transfer->iopAddress = g_SqsIopShoutBufAddr + SQS_SHOUT_PART_BYTES;
            transfer->size = size - SQS_SHOUT_PART_BYTES;
        } else {
            g_SqsSifDmaTransfers[0].eeAddress = data;
            count = 1;
            g_SqsSifDmaTransfers[0].size = size;
            g_SqsSifDmaTransfers[0].iopAddress = g_SqsIopShoutBufAddr;
        }
        transfer->attributes.word = SIF_DMA_NORMAL;
        do {
            id = sceSifSetDma(g_SqsSifDmaTransfers, count);
        } while (id == 0);
        g_SqsSifDmaId = id;
    }
}

void SqsShoutStreamingStart(int shout, int unusedB, int unusedC)
{
    SqsIopCommandAppend(SQS_CMD_SHOUT_STREAMING_START, shout, 0x40, 0x7F, 0, 0, 0, 0);
    g_SqsShoutStartFlag = 1;
    g_SqsShoutPlayState = 1;
}

int SqsShoutStreamingPlayState(int unused)
{
    return g_SqsShoutPlayState;
}

int SqsSetProjectBase(const char *path)
{
    strcpy((char *)g_SqsRpcSendBuf, path);
    Sqs_CallRpc(SQS_RPC_SET_PROJECT_BASE, 1);
    return *g_SqsRpcRecvBuf;
}

int *SqsGetIopBuildDate(void)
{
    Sqs_CallRpc(SQS_RPC_BUILD_DATE, 1);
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
        SQS_DELAY(i);
    }
    while (sceSifCallRpc(g_SqsIopRpcClient, SQS_RPC_SPU_CAPTURE, 0, g_SqsRpcSendBuf, 0, out, 0x840, 0, 0) < 0) {
        SQS_DELAY(i);
    }
    return *out;
}

int SqsWaveGetSpuAddr(int wave)
{
    *g_SqsRpcSendBuf = wave;
    Sqs_CallRpc(SQS_RPC_WAVE_SPU_ADDRESS, 1);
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
    Sqs_CallRpc(SQS_RPC_SPU_VOICE_KEY_ON, 1);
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
    Sqs_CallRpc(SQS_RPC_SPU_VOICE_SET_PARAM, 1);
    return *g_SqsRpcRecvBuf;
}

int SqsSpuVoiceKeyOffAll(void)
{
    Sqs_CallRpc(SQS_RPC_SPU_VOICE_KEY_OFF_ALL, 1);
    return *g_SqsRpcRecvBuf;
}

int SqsSpuVoiceSetDryWet(int a, int b)
{
    g_SqsRpcSendBuf[0] = a;
    g_SqsRpcSendBuf[1] = b;
    Sqs_CallRpc(SQS_RPC_SPU_VOICE_DRY_WET, 1);
    return *g_SqsRpcRecvBuf;
}

int *SqsGetSeTrackCmdCounts(int a)
{
    *g_SqsRpcSendBuf = a;
    Sqs_CallRpc(SQS_RPC_SE_TRACK_COUNTS, 1);
    return g_SqsRpcRecvBuf;
}

int SqsClearSeTrackCmdCounts(void)
{
    Sqs_CallRpc(SQS_RPC_SE_TRACK_COUNTS_CLEAR, 1);
    return *g_SqsRpcRecvBuf;
}

int SqsSeTrackElapsedTime(void)
{
    Sqs_CallRpc(SQS_RPC_SE_TRACK_TIME, 1);
    return *g_SqsRpcRecvBuf;
}

/* The sound driver reads both volume registers of voice 0, drops them and returns 0. */
int SqsSpuReadVoice0Volume(int unused)
{
    *g_SqsRpcSendBuf = unused;
    Sqs_CallRpc(SQS_RPC_SPU_VOICE0_VOLUME, 1);
    return *g_SqsRpcRecvBuf;
}

int SqsReportIopSoundLoad(void)
{
    int result = 0;
    long used;
    int *counts;

    Sqs_CallRpc(SQS_RPC_SOUND_LOAD, 1);
    counts = g_SqsRpcRecvBuf;
    if (counts[0] != 0) {
        used = counts[1];
        used *= 100;
        result = used / counts[0];
        used -= result * counts[0];
        result *= 1000;
        result |= (int)(used * 1000 / counts[0]);
    }
    return result;
}

int SqsIopSoundInfoRequest(int kind)
{
    if (SqsSifDmaState(1, 0) < 0) {
        *g_SqsRpcSendBuf = kind;
        Sqs_CallRpc(SQS_RPC_INFO_REQUEST, 0);
    }
    return *g_SqsRpcRecvBuf;
}

int *SqsGetSpuMemoryMap(void)
{
    Sqs_CallRpc(SQS_RPC_SPU_MEMORY_MAP, 1);
    return g_SqsRpcRecvBuf;
}

int *SqsGetIopMemoryMap(void)
{
    Sqs_CallRpc(SQS_RPC_IOP_MEMORY_MAP, 1);
    return g_SqsRpcRecvBuf;
}

void SqsPrintSeSeparateInfo(void)
{
    Sqs_CallRpc(SQS_RPC_PRINT_SE_SEPARATE_INFO, 0);
}

void SqsPrintWaveInfo(void)
{
    Sqs_CallRpc(SQS_RPC_PRINT_WAVE_INFO, 0);
}

void SqsPrintMusicInfo(void)
{
    Sqs_CallRpc(SQS_RPC_PRINT_MUSIC_INFO, 0);
}

void SqsPrintSePlayInfo(void)
{
    Sqs_CallRpc(SQS_RPC_PRINT_SE_PLAY_INFO, 0);
}

#ifndef FFX_TARGET_JP
void SqsSetCycleMode(int mode)
{
    SqsIopCommandAppend(SQS_CMD_SET_CYCLE_MODE, mode, 0, 0, 0, 0, 0, 0);
}

void SqsSetStraightStreamAreaSize(int size)
{
    g_SqsStraightStreamAreaSize = size;
    SqsIopCommandAppend(SQS_CMD_SET_STRAIGHT_STREAM_AREA_SIZE, size, 0, 0, 0, 0, 0, 0);
}
#endif

int SqsInitIop(int pcFlag)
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
    g_SqsIopInitArg = pcFlag;
    g_SqsRpcSendBuf[0] = pcFlag;
    g_SqsStandbyEndFunc = 0;
    g_SqsRpcSendBuf[1] = (u32)(uptr)g_SqsIopStatus;
    Sqs_CallRpc(1, 1);
    g_SqsIopMusicBufAddr = g_SqsRpcRecvBuf[0];
    g_SqsIopWaveInfoBuf = g_SqsRpcRecvBuf[1];
    g_SqsMusicInfoDst = g_SqsRpcRecvBuf[2];
    g_SqsIopWaveBufAddr = g_SqsRpcRecvBuf[3];
    g_SqsIopShoutBufAddr = g_SqsRpcRecvBuf[4];
#ifndef FFX_TARGET_JP
    g_SqsStraightStreamAreaSize = 0xC800;
#endif
    g_SqsDebugFlags = 1;
    p = &g_SqsIopStatus[15];
    for (i = 16; i != 0; i--) {
        *p-- = 0;
    }
    return g_SqsIopMusicBufAddr;
}

#ifndef FFX_PARTIAL_EE
/* The two SIF RPC clients use separate send and reply buffers. The command
 * batch starts empty, with the write cursor at its first packet. */
extern int g_SqsRpcSendArea[], g_SqsRpcRecvArea[], g_SqsStandbyRpcSendArea[], g_SqsStandbyRpcRecvArea[];
int *g_SqsRpcSendBuf PAL_DATA("sqs_send") = g_SqsRpcSendArea;
int *g_SqsStandbyRpcSendBuf PAL_DATA("sqs_standby_send") = g_SqsStandbyRpcSendArea;
int *g_SqsRpcRecvBuf PAL_DATA("sqs_receive") = g_SqsRpcRecvArea;
int *g_SqsStandbyRpcRecvBuf PAL_DATA("sqs_standby_receive") = g_SqsStandbyRpcRecvArea;
SqsCmdPkt *g_SqsCmdPacketBase PAL_DATA("sqs_cmd_base") = (SqsCmdPkt *)g_SqsIopCmdSendBuf;
SqsCmdPkt *g_SqsCmdPacketCursor PAL_DATA("sqs_cmd_cursor") = (SqsCmdPkt *)g_SqsIopCmdSendBuf;

/* The high nibble of an ADPCM block selects the predictor. SqsAdpcmArrange
 * multiplies the last two samples by these coefficients and shifts by six. */
SqsAdpcmCoeff g_SqsAdpcmCoeffTable[5] PAL_DATA("sqs_adpcm") = {
    {   0,   0 },
    {  60,   0 },
    { 115, -52 },
    {  98, -55 },
    { 122, -60 }
};
#endif

#ifndef FFX_PARTIAL_EE
/* The sender increments slot 0 and the RPC completion callback updates slot 1. */
volatile int g_SqsStandbyCounts[2] PAL_DATA("sqs_standby_counts") = { 0 };
#endif
