/* tu_085 0x14d940-0x14f3e0: low; ~Atel (config/tu_map.tsv) */
/* Life cycle of an event: loads the event file with its script, texts and sounds, then the music and the map, runs it
 * every frame, and removes it again when the scene changes. The frame function also steps sprites, sound and rumble
 * and checks for pause and soft reset. The file manages the movie that an event keeps in memory, and the event and
 * movie fields of the save data. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

void AtelRegistMusicNumber(s32 v)
{
    g_AtelMusicNumber = v;
}

s32 AtelGetMusicNumber(void)
{
    return g_AtelMusicNumber;
}

void AtelSetVagStreamVolume(int v)
{
    g_AtelVagStreamVolume = v;
}

void AtelSetVoicePan(int v)
{
    g_AtelVoicePan = v;
}

u8 AtelGetVagStreamVolume(void)
{
    return g_AtelVagStreamVolume;
}

u8 AtelGetVoicePan(void)
{
    return g_AtelVoicePan;
}

void AtelSetEventMode(int v)
{
    g_AtelEventMode = v;
}

int AtelGetEventMode(void)
{
    if (g_AtelEventMode == 0xFF) {
        return FFXGetDefaultEventMode();
    }
    return g_AtelEventMode;
}

void AtelEventSetUpHookStub(void) {
}

void yiReset_thunk(void)
{
    yiReset();
}

void AtelFreeActorBuffer(int i)
{
    void **p = &g_AtelActorBuffers[i];
    void *buffer = *p;

    if (buffer != 0) {
        FlushCache(0);
        TkFree(buffer);
        FlushCache(0);
        *p = 0;
    }
}

void *AtelAllocActorBuffer(int i, int v)
{
    void *buffer;

    AtelFreeActorBuffer(i);
    FlushCache(0);
    buffer = TkMalloc(v);
    FlushCache(0);
    g_AtelActorBuffers[i] = buffer;
    return buffer;
}

void AtelFreeBinHdrBuffer(int i)
{
    void **p = &g_AtelBinHdrBuffers[i];
    void *buffer = *p;

    if (buffer != 0) {
        FlushCache(0);
        TkFree(buffer);
        *p = 0;
        FlushCache(0);
    }
}

void AtelSetBinHdrBuffer(int i, void *event)
{
    AtelFreeBinHdrBuffer(i);
    g_AtelBinHdrBuffers[i] = event;
}

void AtelSetMovieState(s32 v)
{
    TkGetSaveEventAddress()->movie.state = v;
}

void AtelSetMovieId(s32 v)
{
    TkGetSaveEventAddress()->movie.id = v;
}

void AtelSetMovieFlags(s32 v)
{
    TkGetSaveEventAddress()->movie.flags = v;
}

s32 AtelGetMovieState(void)
{
    return TkGetSaveEventAddress()->movie.state;
}

s32 AtelGetSaveMovieId(void)
{
    return TkGetSaveEventAddress()->movie.id;
}

s32 AtelGetSaveMovieFlags(void)
{
    return TkGetSaveEventAddress()->movie.flags;
}

void AtelClearBattleEndFlags(void)
{
    SaveData *r = TkGetSaveEventAddress();

    r->battleEnd = 0;
    r->dispatchAllBattleEndSignals = 0;
}

void AtelSetDispatchBattleEndSignals(int v)
{
    TkGetSaveEventAddress()->dispatchAllBattleEndSignals = v;
}

u16 AtelGetBattleEndTagAlways(void)
{
    return TkGetSaveEventAddress()->dispatchAllBattleEndSignals;
}

void AtelSetBattleEnd(s32 v)
{
    TkGetSaveEventAddress()->battleEnd = v;
}

s32 AtelGetBattleEnd(void)
{
    return TkGetSaveEventAddress()->battleEnd;
}

void Atel_InitMovieState(void)
{
    AtelSetMovieState(ATEL_MOVIE_IDLE);
    g_AtelMovieHeader = 0;
    g_AtelMovieTaskBuffer.allocation = 0;
    g_AtelMovieBuffer.allocation = 0;
}

void AtelMovieReleaseBuffers(int all)
{
    MovieStopAndRelease();
    if (all) {
        if (g_AtelMovieBuffer.allocation) {
            TkFree(g_AtelMovieBuffer.allocation);
            g_AtelMovieBuffer.allocation = 0;
        }
        if (g_AtelMovieTaskBuffer.allocation) {
            TkFree(g_AtelMovieTaskBuffer.allocation);
            g_AtelMovieTaskBuffer.allocation = 0;
        }
        if (g_AtelMovieHeader) {
            TkFree(g_AtelMovieHeader);
            g_AtelMovieHeader = 0;
        }
    }
}

void AtelEvent_FreeMovie(void)
{
    switch (AtelGetMovieState()) {
    case ATEL_MOVIE_STOP_KEEP_BUFFERS:
        AtelMovieReleaseBuffers(0);
        break;
    case ATEL_MOVIE_IDLE:
    case ATEL_MOVIE_RELEASE:
    default:
        AtelMovieReleaseBuffers(1);
        AtelSetMovieState(ATEL_MOVIE_IDLE);
        break;
    case ATEL_MOVIE_LOAD:
    case ATEL_MOVIE_READY:
    case ATEL_MOVIE_CHANGE_FLAGS:
    case ATEL_MOVIE_PLAYING:
        break;
    }
}

int AtelMovieStartPlay(void)
{
    int r = 0;

    switch (AtelGetMovieState()) {
    case ATEL_MOVIE_READY:
    case ATEL_MOVIE_CHANGE_FLAGS:
    case ATEL_MOVIE_STOP_KEEP_BUFFERS:
        r = 1;
        MovieStartFromMemory(AtelGetSaveMovieFlags(), g_AtelMovieHeader, g_AtelMovieCdSize, g_AtelMovieBuffer.work, g_AtelMovieTaskBuffer.group);
        AtelSetMovieState(ATEL_MOVIE_PLAYING);
        break;
    }
    return r;
}

void AtelMoviePrepareBuffers(void)
{
    int a;
    int b;

    switch (AtelGetMovieState()) {
    case ATEL_MOVIE_CHANGE_FLAGS:
        AtelPs2DebugString(g_AtelStrMovieInitRdy2);
        AtelMovieReleaseBuffers(0);
        break;
    case ATEL_MOVIE_LOAD: {
        s32 *p0 = &g_AtelMovieCdSize;
        MovieHeader **p1 = &g_AtelMovieHeader;
        AtelPs2DebugString(g_AtelStrMovieInitWait);
        AtelMovieReleaseBuffers(1);
        MovieGetCdFileInfo(AtelGetSaveMovieId(), &a, &b);
        *p0 = TkCdSize(a, b);
        *p1 = TkCdReadWithMalloc(a, b);
        AtelPs2DebugString(g_AtelStrMovieInitSaTask);
        {
            int t = sa_task_buff_size_get(1);
            AtelPs2DebugString(g_AtelStrMovieInitMalloc1);
            g_AtelMovieTaskBuffer.allocation = TkMalloc(t);
        }
        AtelPs2DebugString(g_AtelStrMovieInitMalloc1Done);
        {
            int t = MovieCalcMemWorkSize(*p1);
            AtelPs2DebugString(g_AtelStrMovieInitMalloc2);
            g_AtelMovieBuffer.allocation = TkMalloc(t);
        }
        AtelPs2DebugString(g_AtelStrMovieInitMalloc2Done);
        AtelPs2DebugString(g_AtelStrMovieInitChange);
        AtelSetMovieState(ATEL_MOVIE_READY);
        break;
    }
    case ATEL_MOVIE_IDLE:
    case ATEL_MOVIE_READY:
    case ATEL_MOVIE_STOP_KEEP_BUFFERS:
    case ATEL_MOVIE_PLAYING:
    case ATEL_MOVIE_RELEASE:
    default:
        break;
    }
}

void AtelSetOnMemoryMovieFileWait(int a, int b)
{
    AtelSetMovieState(ATEL_MOVIE_LOAD);
    AtelSetMovieId(a);
    AtelSetMovieFlags(b);
}

void AtelMovieReload(void)
{
    switch (AtelGetMovieState()) {
    case ATEL_MOVIE_READY:
    case ATEL_MOVIE_CHANGE_FLAGS:
    case ATEL_MOVIE_STOP_KEEP_BUFFERS:
    case ATEL_MOVIE_PLAYING:
        AtelSetMovieState(ATEL_MOVIE_LOAD);
        break;
    }
}

void AtelMovieStopKeepBuffers(void)
{
    switch (AtelGetMovieState()) {
    case ATEL_MOVIE_READY:
    case ATEL_MOVIE_CHANGE_FLAGS:
    case ATEL_MOVIE_STOP_KEEP_BUFFERS:
    case ATEL_MOVIE_PLAYING:
        AtelSetMovieState(ATEL_MOVIE_STOP_KEEP_BUFFERS);
        break;
    }
}

void Atel_SetMovieTexture(int a, int b)
{
    switch (AtelGetMovieState()) {
    case ATEL_MOVIE_READY:
    case ATEL_MOVIE_CHANGE_FLAGS:
    case ATEL_MOVIE_STOP_KEEP_BUFFERS:
    case ATEL_MOVIE_PLAYING:
        if (a == AtelGetSaveMovieId()) {
            if (b != AtelGetSaveMovieFlags()) {
                AtelSetMovieState(ATEL_MOVIE_CHANGE_FLAGS);
                AtelSetMovieFlags(b);
            }
        } else {
            AtelSetOnMemoryMovieFileWait(a, b);
        }
        break;
    default:
        AtelSetOnMemoryMovieFileWait(a, b);
        break;
    }
}

void AtelReleaseMovie(void)
{
    AtelSetMovieState(ATEL_MOVIE_RELEASE);
    AtelSetMovieId(-1);
}

void func_0014E180(void) {
}

void func_0014E188(void) {
}

void func_0014E190(void) {
}

void func_0014E198(void) {
}

void func_0014E1A0(void) {
}

void Atel_EventFrameHookStub(void) {
}

void AtelClearPauseFlag(void)
{
    g_AtelPauseFlag = 0;
    g_AtelPauseDelay = 0;
}

void AtelSetPauseFlag(void)
{
    g_AtelPauseFlag = 1;
}

extern int AtelGetTotalActorNumber2(void);
extern int get_hdd_err(void);

void Atel_CheckPause(void)
{
    int pad1 = AtelGetControler();
    int pad2 = AtelGetPadHeld();
    EvGameState *save;
    EvGameState *gs;
    int ok;
    int hdd;

    pad1 &= 0xFFF;
    pad2 &= 0xFFF;
    save = AtelChangeCurrentCtrl(0);
    gs = AtelGetCurCtrlWork();

    gs->f210.w &= ~4;
    if (g_AtelPauseDelay != 0) {
        g_AtelPauseDelay--;
    }

    ok = 1;
    hdd = 0;
    if ((gs->flags.u & 1) == 0) {
        AtelClearPauseFlag();
        ok = 0;
        g_AtelPauseDelay = 12;
    }
    if (pad1 == 0x800 && pad2 == pad1 && g_AtelPauseDelay == 0) {
        AtelSetPauseFlag();
    }
    if ((gs->flags.u & 8) == 0) {
        AtelClearPauseFlag();
        ok = 0;
        g_AtelPauseDelay = 12;
    }
    if (MovieIsActive() != 0) {
        AtelClearPauseFlag();
        ok = 0;
        g_AtelPauseDelay = 12;
    }
    if (MsBattleCheck_thunk() != 0 || (gs->flags.u & 0x3000000) != 0) {
        AtelClearPauseFlag();
        ok = 0;
        g_AtelPauseDelay = 12;
    }
    if (Atel_EffectIdlePoll(0) == 0) {
        AtelClearPauseFlag();
        ok = 0;
        g_AtelPauseDelay = 12;
    }
    if ((gs->flags.u & 0x80000400U) != 0) {
        AtelClearPauseFlag();
        ok = 0;
        g_AtelPauseDelay = 12;
    }
    if (AtelGetTotalActorNumber2() == 0) {
        AtelClearPauseFlag();
        ok = 0;
    }
    {
        int r = AtelGetOverlayStatus();
        if (r < 4) {
            if (r > 0) {
                AtelClearPauseFlag();
                ok = 0;
                g_AtelPauseDelay = 12;
            }
        }
    }
    if ((((u32)gs->f210.w >> 4) & 1) == 0) {
        AtelClearPauseFlag();
        ok = 0;
        g_AtelPauseDelay = 12;
    }
    if ((((u32)gs->f210.w >> 3) & 1) == 0) {
        AtelClearPauseFlag();
        ok = 0;
    }
    if ((((u32)gs->f210.w >> 1) & 1) != 0) {
        AtelClearPauseFlag();
        ok = 0;
        g_AtelPauseDelay = 12;
    }
    if (ok != 0 && g_AtelPauseFlag == 0 && TkGetHddErrorFlag() == 0 && get_hdd_err() != 0) {
        hdd = 1;
        g_AtelPauseFlag = 1;
        TkSetHddErrorFlag(1);
    }
    if (TkGetTGS() != 0) {
        ok = 0;
    }
    if (ok != 0 && g_AtelPauseFlag != 0) {
        Sg_MenuSetReserve(hdd | 0x41000000U);
        gs->f210.w |= 4;
        AtelClearPauseFlag();
        g_AtelPauseDelay = 12;
    }
    AtelSetCurrentCtrl(save);
}

void AtelExecSoftWareReset(void)
{
    EvGameState *save;
    EvGameState *gs;
    int ok;

    save = AtelChangeCurrentCtrl(0);
    gs = AtelGetCurCtrlWork();
    ok = gs->flags.u & 1;
    if (MsBattleCheck_thunk() || (gs->flags.u & 0x3000000)) {
        ok = 0;
    }
    if (Atel_EffectIdlePoll(0) == 0) {
        ok = 0;
    }
    if (gs->flags.u & 0x80000000) {
        ok = 0;
    }
    if (((u32)gs->f210.w >> 1) & 1) {
        ok = 0;
    }
    if (MovieIsActive()) {
        ok = 0;
    }
    switch (AtelGetOverlayStatus()) {
    case 1:
    case 2:
    case 3:
        ok = 0;
        break;
    }
    if ((((u32)gs->f210.w >> 4) & 1) == 0) {
        ok = 0;
    }
    if (AtelGetNowEventJumpId() == 0x15C) {
        ok = 0;
    }
    if (AtelGetNowEventJumpId() == 0x15D) {
        ok = 0;
    }
    if (AtelGetNowEventJumpId() == 0x17) {
        ok = 0;
    }
    if ((((u32)gs->f210.w >> 6) & 1) == 0) {
        ok = 0;
    }
    if (TkSndIsStandbyVoice()) {
        ok = 0;
    }
    if (TkSndIsReadVoice()) {
        ok = 0;
    }
    AtelSetCurrentCtrl(save);
    if (ok && TkCheckSoftWareReset()) {
        AtelResetForSoftReset();
    }
}

void AtelExecVibrate(int a)
{
    int w[2];

    if (a & 1) {
        Vibrate_UpdateVolume();
    }
    TkGetVibrateVolume(&w[0], &w[1]);
    Pad_SetActuatorFF(0, 0, w[0] * 2);
    Pad_SetActuatorFE(0, 0, w[1] * 2);
}

void Atel_EventFrame(void)
{
    AtelApplyPendingPage();
    AtelExec();
    AtelUpdateBattleStatus();
    Atel_StepSprites();
    Atel_StepSprites();
    Atel_EventFrameHookStub();
    AtelExecVibrate(1);
    Atel_CheckPause();
    AtelExecSoftWareReset();
    if (TkGetSoundSyncVFlag3()) {
        AtelExecSound();
        AtelExecEventSound();
        TkClearSoundSyncVFlag3();
    }
}

void AtelExecMenuCtrl(void)
{
    AtelMenuExec();
    if (AtelCheckCallbackQue(0)) {
        AtelExecCallbackQue(0);
    }
}

void func_0014E6F8(void) {
}

void AtelDrawNoTrans(void)
{
    AtelUpdateWaterStatus();
    AtelExecDrawShape();
}

void AtelDrawSemiTrans(void)
{
    EvGameState *gs = AtelGetCtrlWork(0);
    u32 flags;
    int on;

    if (!(gs->flags.u & 1)) {
        return;
    }
    if (MsBattleCheck_thunk()) {
        return;
    }
    flags = gs->flags.u;
    on = 0;
    if (flags & 0x20000000) {
        on = 1;
    }
    if (flags & 0x10000000) {
        on = 0;
    }
    if (flags & 0x40000000) {
        on = 1;
    }
    if (!((MsGetSaveMenu()->options.flags >> 6) & 1)) {
        on = 0;
    }
    if (gs->flags.u & 0x8000000) {
        on = 1;
    }
    if (gs->activeFrames < 3) {
        on = 0;
    }
    Yn_GuideMapProcEx(on);
}

void func_0014E7F8(void)
{
    func_2063E68();
}

void AtelRemoveActorBuffer(void)
{
    int i;

    if (TkIsDebug()) {
        func_20591E8();
    }
    for (i = 0; i < 2; i++) {
        AtelFreeActorBuffer(i);
    }
}

extern char g_AtelSetupMsgInitWork[];
extern char g_AtelSetupMsgInitOnmemMovie[];
extern char g_AtelSetupMsgInitOnmemMovieDone[];
extern char g_AtelSetupMsgLoadEvent[];
extern char g_AtelSetupMsgLoadEventDone[];
extern char g_AtelSetupMsgNoEvent[];
extern char g_AtelSetupMsgInitBinHdr[];
extern char g_AtelSetupMsgInitBinHdrDone[];
extern char g_AtelSetupMsgInitBattle[];
extern char g_AtelSetupMsgInitBattleDone[];
extern char g_AtelSetupMsgInitActorBuf[];
extern char g_AtelSetupMsgInitActorBufDone[];
extern char g_AtelSetupMsgRegistFtc[];
extern char g_AtelSetupMsgRegistFtcDone[];
extern char g_AtelSetupMsgActorSetup[];
extern char g_AtelSetupMsgActorSetupDone[];
extern char g_AtelSetupMsgCdReadSync1[];
extern char g_AtelSetupMsgCdReadSync1Done[];
extern char g_AtelSetupMsgLoadMusic[];
extern char g_AtelSetupMsgLoadMusicDone[];
extern char g_AtelSetupMsgRegistSep[];
extern char g_AtelSetupMsgRegistSepDone[];
extern char g_AtelSetupMsgClearFoot[];
extern char g_AtelSetupMsgSetupFoot3D[];
extern char g_AtelSetupMsgLoadMap[];
extern char g_AtelSetupMsgLoadMapDone[];
extern char g_AtelSetupMsgSetupGuideMap[];
extern char g_AtelSetupMsgSetupGuideMapDone[];
extern char g_AtelSetupMsgRegistFoot[];
extern char g_AtelSetupMsgRegistFootDone[];
extern char g_AtelSetupMsgSetEventSnd[];
extern char g_AtelSetupMsgSetEventSndDone[];
extern char g_AtelSetupMsgKickBg[];
extern char g_AtelSetupMsgKickBgDone[];
extern char g_AtelSetupMsgKickIop[];
extern char g_AtelSetupMsgKickIopDone[];
extern char g_AtelSetupMsgPlayMusic[];
extern char g_AtelSetupMsgPlayMusicDone[];
extern char g_AtelSetupMsgKickIop2[];
extern char g_AtelSetupMsgKickIop2Done[];
extern char g_AtelSetupMsgRegistVolume[];
extern char g_AtelSetupMsgRegistVolumeDone[];
extern char g_AtelSetupMsgCdReadSync2[];
extern char g_AtelSetupMsgEventSetupTerminate[];

extern void AtelResetMsgWindowBanks(void);
extern int MsBattleExeClear(void);
extern void AtelClearLoveParamDisable(void);
extern void AtelClearEffectParam(void);
extern void func_2058750(void);
extern int AtelGetBinHdrExpandSpFlags(ScrBlobQ *);
extern int AtelGetMapIndex(ScrBlobQ *, int);
extern void MsBattleInitAtEvent(int);
extern int func_20590E8(int, int);
extern void func_2058FE8(int, int);
extern char *func_2058D28(int, int);
extern int func_2058D48(int, int);
extern void *func_2058D08(int, int);
extern void TkMemUnlock(void *);
extern void TkMemLock(void *);
extern int func_2058CF0(int);
extern void AtelActorSetUp2(u8 *actorWork, ScrBlobQ *b, AtelTextEntry *messages, AtelTextEntry *secondary, int e, AtelDbgWork *dbg, int g);
extern int TkCdReadSync(int);
extern void AtelEventLoadMusic(ScrBlobQ *script);
extern void AtelEventSetUpSep(ScrBlobQ *a, AtelSepHeader *b, int c);
extern void AtelEventSetUpFoot3d(ScrBlobQ *);
extern void AtelMapLoadNoCache(int);
extern void AtelMapLoad(int);
extern void AtelEventSetupGuideMap(void);
extern char *AtelGetBinHdrExpandSoundEvent(ScrBlobQ *p);
extern void AtelEventPlayMusic(ScrBlobQ *script);
extern void AtelAllClearEffectFlags2(void);

void AtelEventSetUp(int id)
{
    AtelDbgWork dbg;
    int hasDbg;
    int mapIdx;
    char *ev;
    AtelEventHeader *header;
    ScrBlobQ *s3;
    int s1;
    int bufSize;
    u8 *buf;
    AtelTextEntry *p8;
    AtelTextEntry *p14;

    AtelPs2DebugString(g_AtelSetupMsgInitWork);
    AtelResetMsgWindowBanks();
    AtelEventSetUpHookStub();
    AtelSetOverlayStatus(0);
    AtelClearPauseFlag();
    MsBattleExeClear();
    AtelSetShopRatio(100);
    AtelSetMCFPInWater(-1, -1, -1, -1);
    AtelRegistAlbhedDic(0, 0);
    AtelAllClearBindMask();
    AtelClearLoveParamDisable();
    AtelSetMenuExecStatus(0);
    AtelSetVibrateStreamExt(0);
    AtelSetEncountBattleEndStatus(0, 0, 0);
    AtelRegistBattleEndMovieFadeout(-1, 0, 0);
    AtelInitBattleEndStatus();
    AtelSetForceBattleMapId(-1);
    AtelSetWaterBattleEffect(0);
    AtelClearNotAuronPatchFlag();
    AtelClearEffectParam();
    AtelInitMotionRequest();
    AtelPs2DebugString(g_AtelSetupMsgInitOnmemMovie);
    AtelMoviePrepareBuffers();
    AtelPs2DebugString(g_AtelSetupMsgInitOnmemMovieDone);
    if (TkIsDebug()) {
        func_2058750();
    }
    AtelPs2DebugString(g_AtelSetupMsgLoadEvent);
    ev = TkCdReadWithMallocWithMessage(0xC, id * 0x12);
    AtelPs2DebugString(g_AtelSetupMsgLoadEventDone);
    if (ev[0] != 'E' || ev[1] != 'V') {
        AtelPs2DebugString(g_AtelSetupMsgNoEvent);
        while (1) {
        }
    }
    p8 = 0;
    p14 = 0;
    AtelPs2DebugString(g_AtelSetupMsgInitBinHdr);
    AtelSetBinHdrBuffer(0, ev);
    header = (AtelEventHeader *)ev;
    s3 = (ScrBlobQ *)(ev + header->scriptOffset);
    AtelPs2DebugString2((char *)s3 + s3->initOffset);
    s1 = AtelGetBinHdrExpandSpFlags(s3);
    mapIdx = AtelGetMapIndex(s3, 0);
    AtelPs2DebugString(g_AtelSetupMsgInitBinHdrDone);
    AtelPs2DebugString(g_AtelSetupMsgInitBattle);
    MsBattleInitAtEvent(mapIdx);
    AtelPs2DebugString(g_AtelSetupMsgInitBattleDone);
    AtelPs2DebugString(g_AtelSetupMsgInitActorBuf);
    bufSize = AtelGetActorBufferSize(s3);
    buf = AtelAllocActorBuffer(0, bufSize);
    AtelPs2DebugString(g_AtelSetupMsgInitActorBufDone);
    if (header->textOffset != 0) {
        p8 = (AtelTextEntry *)(ev + header->textOffset);
    }
    if (header->alternateTextOffset != 0) {
        p14 = (AtelTextEntry *)(ev + header->alternateTextOffset);
    }
    if (header->transferOffset != 0) {
        char *p10 = ev + header->transferOffset;
        AtelPs2DebugString(g_AtelSetupMsgRegistFtc);
        AtelRegistExpandFTCAdrs((sptr)p10);
        TOFTCTransfer(p10);
        AtelPs2DebugString(g_AtelSetupMsgRegistFtcDone);
    } else {
        AtelRegistExpandFTCAdrs(0);
    }
    if (TkIsDebug()) {
        int i;
        hasDbg = func_20590E8(0, id);
        if (hasDbg != 0) {
            func_2058FE8(0, id);
        }
        for (i = 0; i < 8; i++) {
            char *b = func_2058D28(0, i);
            int c = func_2058D48(0, i);
            void *a;
            if (c == 0) {
                break;
            }
            TkMemUnlock(func_2058D08(0, i));
            a = func_2058D08(0, i);
            dbg.entries[i].buffer = a;
            dbg.entries[i].source = b;
            dbg.entries[i].size = c;
        }
        dbg.count = i;
        if (hasDbg != 0) {
            AtelActorSetUp2(buf, s3, p8, p14, func_2058CF0(0), &dbg, bufSize);
            for (i = 0; i < dbg.count; i++) {
                TkMemLock(func_2058D08(0, i));
            }
        } else {
            AtelActorSetUp2(buf, s3, p8, p14, 0, 0, bufSize);
        }
    } else {
        AtelPs2DebugString(g_AtelSetupMsgActorSetup);
        AtelActorSetUp2(buf, s3, p8, p14, 0, 0, bufSize);
        AtelPs2DebugString(g_AtelSetupMsgActorSetupDone);
    }
    AtelPs2DebugString(g_AtelSetupMsgCdReadSync1);
    TkCdReadSync(0);
    AtelPs2DebugString(g_AtelSetupMsgCdReadSync1Done);
    AtelPs2DebugString(g_AtelSetupMsgLoadMusic);
    AtelEventLoadMusic(s3);
    AtelPs2DebugString(g_AtelSetupMsgLoadMusicDone);
    {
        int off = header->sepOffset;
        AtelSepHeader *pC = off ? (AtelSepHeader *)(ev + off) : 0;
        AtelPs2DebugString(g_AtelSetupMsgRegistSep);
        AtelEventSetUpSep(s3, pC, 1);
    }
    AtelPs2DebugString(g_AtelSetupMsgRegistSepDone);
    SndSepLock(0);
    AtelPs2DebugString(g_AtelSetupMsgClearFoot);
    SndEventClearPcToActorFoot();
    AtelPs2DebugString(g_AtelSetupMsgSetupFoot3D);
    AtelEventSetUpFoot3d(s3);
    AtelPs2DebugString(g_AtelSetupMsgLoadMap);
    if (s1 & 1) {
        AtelMapLoadNoCache(mapIdx);
    } else {
        AtelMapLoad(mapIdx);
    }
    AtelPs2DebugString(g_AtelSetupMsgLoadMapDone);
    AtelClearPreBgPage();
    if (mapIdx > 0) {
        AtelPs2DebugString(g_AtelSetupMsgSetupGuideMap);
        AtelEventSetupGuideMap();
        AtelPs2DebugString(g_AtelSetupMsgSetupGuideMapDone);
    }
    AtelPs2DebugString(g_AtelSetupMsgRegistFoot);
    AtelEventRegistFootInfo(s3);
    AtelPs2DebugString(g_AtelSetupMsgRegistFootDone);
    AtelPs2DebugString(g_AtelSetupMsgSetEventSnd);
    SndEventSetSoundEvent((void *)AtelGetBinHdrExpandSoundEvent(s3));
    AtelPs2DebugString(g_AtelSetupMsgSetEventSndDone);
    SndResetFootStatus();
    AtelPs2DebugString(g_AtelSetupMsgKickBg);
    AtelEventKickBGSep(s3, 1);
    AtelPs2DebugString(g_AtelSetupMsgKickBgDone);
    AtelPs2DebugString(g_AtelSetupMsgKickIop);
    TkSndUpdate();
    TkSyncV(0);
    AtelPs2DebugString(g_AtelSetupMsgKickIopDone);
    AtelPs2DebugString(g_AtelSetupMsgPlayMusic);
    AtelEventPlayMusic(s3);
    AtelPs2DebugString(g_AtelSetupMsgPlayMusicDone);
    AtelPs2DebugString(g_AtelSetupMsgKickIop2);
    TkSndUpdate();
    TkSyncV(0);
    AtelPs2DebugString(g_AtelSetupMsgKickIop2Done);
    AtelAllClearEffectFlag();
    AtelAllClearEffectFlags2();
    AtelPs2DebugString(g_AtelSetupMsgRegistVolume);
    AtelSetVagStreamVolume(0x7F);
    AtelSetVoicePan(0x3F);
    AtelPs2DebugString(g_AtelSetupMsgRegistVolumeDone);
    Yn_GuideMapSetDispProg(1);
    AtelPs2DebugString(g_AtelSetupMsgCdReadSync2);
    TkCdReadSync(0);
    AtelPs2DebugString(g_AtelSetupMsgEventSetupTerminate);
}

void AtelEventRemove(void) {
    if (AtelGetCtrlWorkStatus(0) != 0) {
        AtelClearShape();
        AtelClearPauseFlag();
        op_event_effect_free();
        SndSepLock(1);
        SndStopStream();
        TkSyncV(0);
        TkSndUpdate();
        TkSyncV(0);
        TkSndUpdate();
        MsBattleExeClear();
        AtelAllClearBindMask();
        AtelSetForceBattleMapId(-1);
        AtelRegistAlbhedDic(0, 0);
        AtelSetEncountBattleEndStatus(0, 0, 0);
        AtelInitBattleEndStatus();
        AtelSetMCFPInWater(-1, -1, -1, -1);
        Yn_GuideMapSetDispProg(0);
        TkStopVibrateAll();
        AtelSetVibrateStreamExt(0);
        AtelSetMenuExecStatus(0);
        SndMusicStop(0x8AU);
        SndMusicClear(0x8AU);
        AtelRegistExpandFTCAdrs(0);
        AtelClearForcePlaceId();
        AtelClearBattleEndFlags();
        MsEventEffectFree();
        AtelInitMotionRequest();
        SndEventClearPcToActorFoot();
        AtelActorRemove();
        MsBattleDisposeAtEvent();
        AtelClearSnd3dWorkAll();
        AtelSetSnd3dVolumeTotalRatio(0.0f);
        AtelSetSnd3dVolumeDiffRatio(0.0f);
        SndRemoveFootSepWork();
        SndClearFootStatus();
        AtelEventRemoveSep(1);
        AtelClearCtrlSepHeader(0);
        func_002D7C28(-2);
        AtelClearCtrlWorkActive(0);
    }
    AtelEventRemoveGuideMap();
    AtelFreeActorBuffer(0);
    AtelFreeBinHdrBuffer(0);
    TkSndSetStandbyVoice(0);
    AtelEvent_FreeMovie();
    yiReset_thunk();
    AtelCharDispose();
}

void AtelInitActorBuffer(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        g_AtelActorBuffers[i] = 0;
        g_AtelBinHdrBuffers[i] = 0;
        D_0030BDE0[i] = 0;
    }
    if (TkIsDebug()) {
        func_20592B0();
    }
}

void AtelClearMenuOtakaraFlag(void)
{
    g_AtelMenuOtakaraFlag = 0;
}

void AtelSetMenuOtakaraFlag(void)
{
    g_AtelMenuOtakaraFlag = 1;
}

s8 AtelCheckMenuOtakaraFlag(void)
{
    return g_AtelMenuOtakaraFlag;
}

int TkCdSizeKBCached(void)
{
    if (g_TkCdSizeKBCached < 0) {
        g_TkCdSizeKBCached = (TkCdSize(0x2A, 0) + 0x3FF) / 1024 + 0x1F;
    }
    return g_TkCdSizeKBCached;
}

char *AtelGetSummonNameforFinalBattleSelector(int id)
{
    char *s;

    if (id >= 15) {
        s = (char *)TkMn2GetCommandName(0x30FF);
    } else {
        s = MsGetSaveChrName(id);
        if (TkGetSaveConfigEnglish() == 0) {
            Atel_NameFromLang1((u8 *)s, (u8 *)g_AtelSummonNameBuf);
            s = g_AtelSummonNameBuf;
        }
    }
    return s;
}

int AtelCheckCaptMonster(int mode, int group, int minimum, int unused)
{
    int result = 0;
    int total = NkzGetMonsterListNum();
    int i;
    MonsterCaptureEntry (*table)[CAPTURE_GROUP_ENTRY_COUNT] = &g_AtelMonsterCaptureGroups;

    switch (mode) {
    case 2:
        for (i = 0; i < total; i++) {
            if (MsGetMonsterCapture(i) >= minimum) result++;
        }
        break;
    case 1:
        i = 0;
        if (total > 0) {
            u8 *field = (u8 *)table + offsetof(MonsterCaptureEntry, group1);
            for (; i < total; i++) {
                int value = *(u16 *)field;
                field += sizeof(MonsterCaptureEntry);
                if (value == group && MsGetMonsterCapture(i) >= minimum) result++;
            }
        }
        break;
    case 0:
        i = 0;
        if (total > 0) {
            u8 *field = (u8 *)table + offsetof(MonsterCaptureEntry, group0);
            for (; i < total; i++) {
                int value = *(u16 *)field;
                field += sizeof(MonsterCaptureEntry);
                if (value == group && MsGetMonsterCapture(i) >= minimum) result++;
            }
        }
        break;
    }
    return result;
}

int MsSetSaveCommandWithPrefix(int a, int b, int on)
{
    return MsSetSaveCommand(a, (b & 0xFFF) | 0x3000, on);
}

u16 AtelGetItemMapX(void)
{
    return TkGetSaveEventAddress()->itemMap.x;
}

u16 AtelGetItemMapY(void)
{
    return TkGetSaveEventAddress()->itemMap.y;
}
