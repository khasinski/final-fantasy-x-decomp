/* tu_342 0x2d7c20-0x2d81e8: low; ~Snd (config/tu_map.tsv) */
#define SndSetWaveData _hdr_SndSetWaveData
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#undef SndSetWaveData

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

    r = func_002D5EA8(a);
    if (a == 0) {
        D_0078BA1C |= r;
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
    func_002D5EA8(1);
}

void SndSepTransNonblock(void *a, int b)
{
    SqsSeSeparateDataSend(a, b, 1);
    D_0078BB70.pend |= 1;
    D_0078BA1C |= D_0078BB70.pend;
}

void SndSepTransSepOnly(void *a, int b)
{
    SqsSeSeparateDataSend(a, b, 0);
    D_0078BB70.pend |= 1;
    D_0078BA1C |= D_0078BB70.pend;
}

void SndStandbySepWave(void)
{
    D_0078BA1C = 1;
    func_00251DC8();
}

void SndStandbyBattleWaveBlock(SqsBankHdr *bank, int size)
{
    D_0078BA1C = 1;
    D_0078BA18 = 1;
    if (size <= 0x2FFFF)
    {
        if ((D_0078BA10 | D_0078BA0C) != 0)
        {
            do
            {
                TkSndUpdateMain();
                CALL_TkSyncV_INT(0);
            } while ((D_0078BA10 | D_0078BA0C) != 0);
        }
        SqsBattleWaveDataSend(bank, size);
        SndSqsIopFrame();
        SndSyncWaveTrans(1);
    }
}

void SndStandbyBattleWave(SqsBankHdr *bank, int size)
{
    u32 pending;

    D_0078BA18 = D_0078BA1C = 1;
    if (size <= 0x2FFFF)
    {
        if ((D_0078BA10 | D_0078BA0C) != 0)
        {
            do
            {
                TkSndUpdateMain();
                CALL_TkSyncV_INT(0);
            } while ((D_0078BA10 | D_0078BA0C) != 0);
        }
        SqsBattleWaveDataSend(bank, size);
        SndSqsIopFrame();
        pending = D_0078BB70.pend | 1;
        D_0078BB70.pend = pending;
        D_0078BA1C |= pending;
    }
}

void SndSortCommonWave(void *p)
{
    if (p == 0) {
        p = D_00565F28;
    }
    func_00251D10((int)p); /* DEBT(CAST): the RPC argument slots of SqsIopCommandAppend are plain ints */
}

void SndSetWaveData(s16 *arg0)
{
    int i;
    s16 *p;

    if (arg0 == 0) {
        arg0 = (s16 *)D_00565F28;
    }
    D_0078BA1C = 1;
    p = arg0;
    for (i = 0; i < 16; i++, p++) {
        if (*p != -1) {
            func_00251D58(i, *p);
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

/* DEBT(ORDER): independent event-word clears retain the original schedule. */
void SndInitWork(void)
{
    SndInitFootSepWork();
    D_0078BA1C = 0;
    D_0078BA08 = 0;
    D_0078BA14 = 0;
    SndInitNowPlayMusic();
    SndClearMusicClearQue();
    SndSpuMemorySortSwitch(0);
    D_0078BB70.cur = 0;
    D_0078BB80.cur = 0;
    D_0078BB90.cur = 0;
    D_0078BB70.pend = 0;
    D_0078BB80.pend = 0;
    D_0078BB90.pend = 0;
    D_0078BB80.w8 = 0;
    D_0078BB90.w8 = 0;
}

void SndMusicStandby(SqsMusicHeader *music, int size)
{
    D_0078BBA8 = SqsMusicDataSend(music);
}

int SndGetBattleMusicDataSize(void)
{
    return D_0078BBA8;
}

void SndMusicRead(u32 id)
{
    u32 pending;

    if (id < 0x100U)
    {
        SndCancelMusicClear(id);
        if ((D_0078BA10 | D_0078BA0C) != 0)
        {
            do
            {
                TkSndUpdateMain();
                CALL_TkSyncV_INT(0);
            } while ((D_0078BA10 | D_0078BA0C) != 0);
        }
        SqsMusicDataRead(id);
        pending = D_0078BB70.pend | 1;
        D_0078BB70.pend = pending;
        D_0078BA1C |= pending;
    }
}
