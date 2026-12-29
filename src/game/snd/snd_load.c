/* tu_342 0x2d7c20-0x2d81e8: low; ~Snd (config/tu_map.tsv) */
/* Sends sound data to the sound driver and waits for it: separate sound effects, battle wave banks, the common wave
 * banks and music. Battle waves, and music requested by number, first wait until no voice or shout stream is playing.
 * Event scripts, the battle and the effect loader in op_main.c use these functions. The file also resets the whole
 * sound state at game start. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"

#include "ffx/snd_trace.h"

#ifdef FFX_TARGET_SEP28
extern char g_SndStandbyWaveMsg[], g_SndBlockAlignMsg[], g_SndWaveAlignMsg[];
extern char g_SndWaveRegMsg[], g_SndWaveTooLargeFmt[], g_SndBlockRegFmt[], g_SndWaveRegFmt[];
extern char g_SndBlockWaitMsg[], g_SndWaveWaitMsg[], g_SndDataStartMsg[], g_SndDataDoneMsg[], g_SndDataSyncMsg[];
extern char g_SndSortExecMsg[], g_SndSortDoneMsg[], g_SndWaveStartFmt[], g_SndWaveDoneFmt[];
extern char g_SndSortCommonMsg[], g_SndSetWaveMsg[], g_SndSortSetDoneMsg[];
extern char g_SndClearFootMsg[], g_SndClearStatusMsg[], g_SndMusicStandbyFmt[], g_SndMusicAlignMsg[];
extern char g_SndBattleMusicSizeFmt[], g_SndMusicNoFmt[], g_SndMusicReadClearFmt[], g_SndMusicClearDoneMsg[];
extern char g_SndMusicWaitMsg[], g_SndMusicExecMsg[], g_SndMusicDataReadFmt[], g_SndMusicReadDoneMsg[];
#endif

void SndSepClearAll(void)
{
    SqsSeSeparateClear(-1);
}

void func_002D7C28(int unused) {
}

void SndSepClear(int handle)
{
    int id;

    if (handle != -1) {
        id = SndSep_HandleIndex(handle);
        if (SndSep_IsValidHandle(handle) == 0) {
            return;
        }
    } else {
        id = -1;
    }
    SqsSeSeparateClear(id);
}

void SndSepClearMask(int keep0, int keep1, int keep2, int keep3, int keep4, int keep5, int keep6, int keep7)
{
    SqsSeSeparateMaskClear(keep0, keep1, keep2, keep3, keep4, keep5, keep6, keep7);
}

int SndSyncTrans(int a)
{
    int r;

    r = SndSyncStandby(a);
    if (a == 0) {
        g_SndStandbyBusy |= r;
    }
    return r;
}

int SndSyncWaveTrans(int a)
{
    return SndSyncTrans(a);
}

void SndSepTrans(void *a, int b)
{
    SqsSeSeparateDataSend(a, b, 1);
    SndSyncStandby(1);
}

void SndSepTransNonblock(void *a, int b)
{
    SqsSeSeparateDataSend(a, b, 1);
    g_SndStandbyState.pend |= 1;
    g_SndStandbyBusy |= g_SndStandbyState.pend;
}

void SndSepTransSepOnly(void *a, int b)
{
    SqsSeSeparateDataSend(a, b, 0);
    g_SndStandbyState.pend |= 1;
    g_SndStandbyBusy |= g_SndStandbyState.pend;
}

void SndStandbySepWave(void)
{
    g_SndStandbyBusy = 1;
    SND_TRACE(g_SndStandbyWaveMsg);
    SqsWaveQueueLoad();
}

void SndStandbyBattleWaveBlock(SqsBankHdr *bank, int size)
{
    g_SndStandbyBusy = 1;
    g_SndDataSendingFlag = 1;
#ifdef FFX_TARGET_SEP28
    if ((uptr)bank & 15) {
        printf(g_SndBlockAlignMsg);
    }
    if (size > 0x2FFFF) {
        printf(g_SndWaveRegMsg);
        printf(g_SndWaveTooLargeFmt, size, 0x30000);
        return;
    }
#else
    if (size <= 0x2FFFF)
#endif
    {
#ifdef FFX_TARGET_SEP28
        int warned = 0;
        printf(g_SndBlockRegFmt, bank, size);
#endif
        while ((g_SndVagStreamBusy | g_SndShoutStreamBusy) != 0) {
#ifdef FFX_TARGET_SEP28
            if (!warned) {
                warned = 1;
                printf(g_SndBlockWaitMsg);
            }
#endif
            TkSndUpdateMain();
            TkSyncV(0);
        }
        SND_TRACE(g_SndDataStartMsg);
        SqsBattleWaveDataSend(bank, size);
        SndSqsIopFrame();
        SND_TRACE(g_SndDataDoneMsg);
        SndSyncWaveTrans(1);
        SND_TRACE(g_SndDataSyncMsg);
    }
}

void SndStandbyBattleWave(SqsBankHdr *bank, int size)
{
    u32 pending;

#ifdef FFX_TARGET_SEP28
    g_SndStandbyBusy = 1;
    g_SndDataSendingFlag = 1;
#else
    g_SndDataSendingFlag = g_SndStandbyBusy = 1;
#endif
#ifdef FFX_TARGET_SEP28
    if ((uptr)bank & 15) {
        printf(g_SndWaveAlignMsg);
    }
    if (size > 0x2FFFF) {
        printf(g_SndWaveRegMsg);
        printf(g_SndWaveTooLargeFmt, size, 0x30000);
        return;
    }
#else
    if (size <= 0x2FFFF)
#endif
    {
#ifdef FFX_TARGET_SEP28
        int warned = 0;
        printf(g_SndWaveRegFmt, bank, size);
#endif
        while ((g_SndVagStreamBusy | g_SndShoutStreamBusy) != 0) {
#ifdef FFX_TARGET_SEP28
            if (!warned) {
                warned = 1;
                printf(g_SndWaveWaitMsg);
            }
#endif
            TkSndUpdateMain();
            TkSyncV(0);
        }
        SND_TRACE(g_SndDataStartMsg);
        SqsBattleWaveDataSend(bank, size);
        SndSqsIopFrame();
        pending = g_SndStandbyState.pend | 1;
        g_SndStandbyState.pend = pending;
        g_SndStandbyBusy |= pending;
        SND_TRACE(g_SndDataDoneMsg);
    }
}

void SndSortCommonWave(void *p)
{
    if (p == 0) {
        p = g_SndDefaultCommonWaveList;
    }
    SND_TRACE(g_SndSortExecMsg);
    SqsWaveSlotFreeAll(p);
    SND_TRACE(g_SndSortDoneMsg);
}

void SndSetWaveData(void *waves)
{
    int i;
    s16 *wave;

    if (waves == 0) {
        waves = g_SndDefaultCommonWaveList;
    }
    g_SndStandbyBusy = 1;
    wave = waves;
    for (i = 0; i < 16; i++, wave++) {
        if (*wave != -1) {
            SND_TRACE(g_SndWaveStartFmt, i);
            SqsWaveSlotLoad(i, *wave);
            SND_TRACE(g_SndWaveDoneFmt, i);
        }
    }
}

void SndSortCommonWaveWithSet(void *p)
{
    SND_TRACE(g_SndSortCommonMsg);
    SndSortCommonWave(p);
    SND_TRACE(g_SndSetWaveMsg);
    SndSetWaveData(p);
    SND_TRACE(g_SndSortSetDoneMsg);
}

int SndGetSepNumber(SepHeader *sep)
{
    return sep->id;
}

int SndGetSepSize(SepHeader *sep)
{
    return sep->size;
}

int SndGetWaveSize(SqsBankHdr *bank)
{
    int size = bank->dataBytes;

    size += bank->wordCount * 4;
    size += bank->recordCount * 32;
    return size + 0x20;
}

void SndInitWork(void)
{
    SND_TRACE(g_SndClearFootMsg);
    SndInitFootSepWork();
    SND_TRACE(g_SndClearStatusMsg);
    g_SndStandbyBusy = 0;
    g_SndStreamBusyFlags = 0;
    g_SndStandbyVoiceFlag = 0;
    SndInitNowPlayMusic();
    SndClearMusicClearQue();
    SndSpuMemorySortSwitch(0);
    g_SndStandbyState.cur = 0;
    g_SndShoutStreamState.cur = 0;
    g_SndVagStreamState.cur = 0;
    g_SndStandbyState.pend = 0;
    g_SndShoutStreamState.pend = 0;
    g_SndVagStreamState.pend = 0;
    g_SndShoutStreamState.w8 = 0;
    g_SndVagStreamState.w8 = 0;
}

void SndMusicStandby(SqsMusicHeader *music, int size)
{
#ifdef FFX_TARGET_SEP28
    printf(g_SndMusicStandbyFmt, music, size);
    if ((uptr)music & 15) {
        printf(g_SndMusicAlignMsg);
    }
#endif
    g_SndBattleMusicDataSize = SqsMusicDataSend(music);
    SND_TRACE(g_SndBattleMusicSizeFmt, g_SndBattleMusicDataSize, g_SndBattleMusicDataSize);
}

int SndGetBattleMusicDataSize(void)
{
    return g_SndBattleMusicDataSize;
}

void SndMusicRead(u32 id)
{
    u32 pending;

    if (id < 0x100U)
    {
#ifdef FFX_TARGET_SEP28
        int warned = 0;
        printf(g_SndMusicNoFmt, id);
        printf(g_SndMusicReadClearFmt, id);
#endif
        SndCancelMusicClear(id);
        SND_TRACE(g_SndMusicClearDoneMsg);
        if ((g_SndVagStreamBusy | g_SndShoutStreamBusy) != 0)
        {
            do
            {
#ifdef FFX_TARGET_SEP28
                if (!warned) {
                    warned = 1;
                    printf(g_SndMusicWaitMsg);
                }
#endif
                TkSndUpdateMain();
                TkSyncV(0);
                SND_TRACE(g_SndMusicExecMsg);
            } while ((g_SndVagStreamBusy | g_SndShoutStreamBusy) != 0);
        }
        SND_TRACE(g_SndMusicDataReadFmt, id);
        SqsMusicDataRead(id);
        SND_TRACE(g_SndMusicReadDoneMsg);
#ifdef FFX_TARGET_SEP28
        /* DEBT(ORDER): keep the address of the completion message in s7. */
        EE_ONLY(__asm__ volatile("");)
#endif
        pending = g_SndStandbyState.pend | 1;
        g_SndStandbyState.pend = pending;
        g_SndStandbyBusy |= pending;
    }
}

#ifndef FFX_PARTIAL_EE
/* With no caller list SndSetWaveData visits 16 slots and skips -1. */
s16 g_SndDefaultCommonWaveList[16] PAL_DATA("snd_common_waves") = {
    0, 1, 2005, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1
};
#endif
