/* tu_342 0x2d7c20-0x2d81e8: low; ~Snd (config/tu_map.tsv) */
/* Sends sound data to the sound driver and waits for it: separate sound effects, battle wave banks, the common wave
 * banks and music. Battle waves, and music requested by number, first wait until no voice or shout stream is playing.
 * Event scripts, the battle and the effect loader in op_2931B0.c use these functions. The file also resets the whole
 * sound state at game start. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"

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

void SndSepClearMask(int a, int b, int c, int d, int e, int f, int g, int h)
{
    SqsSeSeparateMaskClear(a, b, c, d, e, f, g, h);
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
    SqsWaveQueueLoad();
}

void SndStandbyBattleWaveBlock(SqsBankHdr *bank, int size)
{
    g_SndStandbyBusy = 1;
    g_SndDataSendingFlag = 1;
    if (size <= 0x2FFFF)
    {
        if ((g_SndVagStreamBusy | g_SndShoutStreamBusy) != 0)
        {
            do
            {
                TkSndUpdateMain();
                TkSyncV(0);
            } while ((g_SndVagStreamBusy | g_SndShoutStreamBusy) != 0);
        }
        SqsBattleWaveDataSend(bank, size);
        SndSqsIopFrame();
        SndSyncWaveTrans(1);
    }
}

void SndStandbyBattleWave(SqsBankHdr *bank, int size)
{
    u32 pending;

    g_SndDataSendingFlag = g_SndStandbyBusy = 1;
    if (size <= 0x2FFFF)
    {
        if ((g_SndVagStreamBusy | g_SndShoutStreamBusy) != 0)
        {
            do
            {
                TkSndUpdateMain();
                TkSyncV(0);
            } while ((g_SndVagStreamBusy | g_SndShoutStreamBusy) != 0);
        }
        SqsBattleWaveDataSend(bank, size);
        SndSqsIopFrame();
        pending = g_SndStandbyState.pend | 1;
        g_SndStandbyState.pend = pending;
        g_SndStandbyBusy |= pending;
    }
}

void SndSortCommonWave(void *p)
{
    if (p == 0) {
        p = g_SndDefaultCommonWaveList;
    }
    SqsWaveSlotFreeAll(p);
}

void SndSetWaveData(void *arg0)
{
    int i;
    s16 *p;

    if (arg0 == 0) {
        arg0 = (s16 *)g_SndDefaultCommonWaveList;
    }
    g_SndStandbyBusy = 1;
    p = arg0;
    for (i = 0; i < 16; i++, p++) {
        if (*p != -1) {
            SqsWaveSlotLoad(i, *p);
        }
    }
}

void SndSortCommonWaveWithSet(void *p)
{
    SndSortCommonWave(p);
    SndSetWaveData(p);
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
    SndInitFootSepWork();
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
    g_SndBattleMusicDataSize = SqsMusicDataSend(music);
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
        SndCancelMusicClear(id);
        if ((g_SndVagStreamBusy | g_SndShoutStreamBusy) != 0)
        {
            do
            {
                TkSndUpdateMain();
                TkSyncV(0);
            } while ((g_SndVagStreamBusy | g_SndShoutStreamBusy) != 0);
        }
        SqsMusicDataRead(id);
        pending = g_SndStandbyState.pend | 1;
        g_SndStandbyState.pend = pending;
        g_SndStandbyBusy |= pending;
    }
}
