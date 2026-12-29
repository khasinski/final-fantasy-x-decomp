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
#include "ffx/battle_ids.h"
#include "ffx/effect_overlay.h"
#include "ffx/inventory_ids.h"
#include "ffx/menu_screens.h"
#include "ffx/op_pad.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceFreeActorBuffer[];
extern const char g_AtelTraceAllocActorBuffer[];
extern const char g_AtelTraceFreeBinHdrBuffer[];
extern const char g_AtelTraceMovieFreeWork[];
extern const char g_AtelTraceMovieFreeTask[];
extern const char g_AtelTraceMovieFreeData[];
extern const char g_AtelTraceMovieStart[];
extern const char g_AtelTraceMovieFileInfo[];
extern const char g_AtelTraceMovieReady[];
extern const char g_AtelTraceMovieFileNo[];
extern const char g_AtelTraceMovieMode[];
extern const char g_AtelTraceMovieData[];
extern const char g_AtelTraceMovieWork[];
extern const char g_AtelTraceMovieTask[];
extern const char g_AtelTraceMovieSame[];
extern const char g_AtelTraceMovieChangeMode[];
extern const char g_AtelTracePause[];
extern const char g_AtelTraceNoEvent[];
extern const char g_AtelTraceAutoMusic[];
extern const char g_AtelTraceSpk[];
extern const char g_AtelTraceOpEffectFree[];
extern const char g_AtelTraceOpEffectFreed[];
extern const char g_AtelTraceRemoveEventEffect[];
extern const char g_AtelTraceDisposeBattle[];
extern const char g_AtelTraceRemoveSound3D[];
extern const char g_AtelTraceRemoveFoot[];
extern const char g_AtelTraceRemoveSound[];
extern const char g_AtelTraceRemoveSound2[];
extern const char g_AtelTraceRemoveWave[];
extern const char g_AtelTraceRemoveCtrl[];
extern const char g_AtelTraceRemoveGuideMap[];
extern const char g_AtelTraceRemoveActor[];
extern const char g_AtelTraceRemoveBinhdr[];
extern const char g_AtelTraceRemoveMap[];
extern const char g_AtelTraceRemoveChar[];
extern const char g_AtelTraceCapture[];
extern const char g_AtelTraceClearOtakara[];
extern const char g_AtelTraceSetOtakara[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

void AtelRegistMusicNumber(s32 musicId)
{
    g_AtelMusicNumber = musicId;
}

s32 AtelGetMusicNumber(void)
{
    return g_AtelMusicNumber;
}

void AtelSetVagStreamVolume(int volume)
{
    g_AtelVagStreamVolume = volume;
}

void AtelSetVoicePan(int pan)
{
    g_AtelVoicePan = pan;
}

u8 AtelGetVagStreamVolume(void)
{
    return g_AtelVagStreamVolume;
}

u8 AtelGetVoicePan(void)
{
    return g_AtelVoicePan;
}

void AtelSetEventMode(int mode)
{
    g_AtelEventMode = mode;
}

int AtelGetEventMode(void)
{
    if (g_AtelEventMode == ATEL_DEFAULT_MODE) {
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
        ATEL_TRACE(g_AtelTraceFreeActorBuffer, buffer);
        *p = 0;
    }
}

void *AtelAllocActorBuffer(int i, int bytes)
{
    void *buffer;

    AtelFreeActorBuffer(i);
    FlushCache(0);
    buffer = TkMalloc(bytes);
    FlushCache(0);
    g_AtelActorBuffers[i] = buffer;
    ATEL_TRACE(g_AtelTraceAllocActorBuffer, buffer, bytes);
    return buffer;
}

void AtelFreeBinHdrBuffer(int i)
{
    void **p = &g_AtelBinHdrBuffers[i];
    void *buffer = *p;

    if (buffer != 0) {
        FlushCache(0);
        ATEL_TRACE(g_AtelTraceFreeBinHdrBuffer);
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

void AtelSetMovieState(s32 state)
{
    TkGetSaveEventAddress()->movie.state = state;
}

void AtelSetMovieId(s32 movieId)
{
    TkGetSaveEventAddress()->movie.id = movieId;
}

void AtelSetMovieFlags(s32 flags)
{
    TkGetSaveEventAddress()->movie.flags = flags;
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

void AtelSetDispatchBattleEndSignals(int enabled)
{
    TkGetSaveEventAddress()->dispatchAllBattleEndSignals = enabled;
}

u16 AtelGetBattleEndTagAlways(void)
{
    return TkGetSaveEventAddress()->dispatchAllBattleEndSignals;
}

void AtelSetBattleEnd(s32 ended)
{
    TkGetSaveEventAddress()->battleEnd = ended;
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
            ATEL_TRACE(g_AtelTraceMovieFreeWork);
            TkFree(g_AtelMovieBuffer.allocation);
            g_AtelMovieBuffer.allocation = 0;
        }
        if (g_AtelMovieTaskBuffer.allocation) {
            ATEL_TRACE(g_AtelTraceMovieFreeTask);
            TkFree(g_AtelMovieTaskBuffer.allocation);
            g_AtelMovieTaskBuffer.allocation = 0;
        }
        if (g_AtelMovieHeader) {
            ATEL_TRACE(g_AtelTraceMovieFreeData);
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
        ATEL_TRACE(g_AtelTraceMovieStart);
        break;
    }
    return r;
}

/* Changing playback flags keeps the data and both work allocations. */
void AtelMoviePrepareBuffers(void)
{
    int group;
    int file;

    switch (AtelGetMovieState()) {
    case ATEL_MOVIE_CHANGE_FLAGS:
        AtelPs2DebugString(g_AtelStrMovieInitRdy2);
        AtelMovieReleaseBuffers(0);
        break;
    case ATEL_MOVIE_LOAD: {
        s32 *fileSize = &g_AtelMovieCdSize;
        MovieHeader **header = &g_AtelMovieHeader;
        AtelPs2DebugString(g_AtelStrMovieInitWait);
        AtelMovieReleaseBuffers(1);
        MovieGetCdFileInfo(AtelGetSaveMovieId(), &group, &file);
        ATEL_TRACE(g_AtelTraceMovieFileInfo, AtelGetSaveMovieId(), group, file);
        *fileSize = TkCdSize(group, file);
        *header = TkCdReadWithMalloc(group, file);
        AtelPs2DebugString(g_AtelStrMovieInitSaTask);
        {
            int bytes = sa_task_buff_size_get(1);
            AtelPs2DebugString(g_AtelStrMovieInitMalloc1);
            g_AtelMovieTaskBuffer.allocation = TkMalloc(bytes);
        }
        AtelPs2DebugString(g_AtelStrMovieInitMalloc1Done);
        {
            int bytes = MovieCalcMemWorkSize(*header);
            AtelPs2DebugString(g_AtelStrMovieInitMalloc2);
            g_AtelMovieBuffer.allocation = TkMalloc(bytes);
        }
        AtelPs2DebugString(g_AtelStrMovieInitMalloc2Done);
        ATEL_TRACE(g_AtelTraceMovieReady);
        ATEL_TRACE(g_AtelTraceMovieFileNo, AtelGetSaveMovieId());
        ATEL_TRACE(g_AtelTraceMovieMode, AtelGetSaveMovieFlags());
        ATEL_TRACE(g_AtelTraceMovieData, *header);
        ATEL_TRACE(g_AtelTraceMovieWork, g_AtelMovieBuffer.work);
        ATEL_TRACE(g_AtelTraceMovieTask, g_AtelMovieTaskBuffer.group);
        ATEL_TRACE(g_AtelTraceMovieReady);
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

void AtelSetOnMemoryMovieFileWait(int movieId, int flags)
{
    AtelSetMovieState(ATEL_MOVIE_LOAD);
    AtelSetMovieId(movieId);
    AtelSetMovieFlags(flags);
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

void Atel_SetMovieTexture(int movieId, int flags)
{
    switch (AtelGetMovieState()) {
    case ATEL_MOVIE_READY:
    case ATEL_MOVIE_CHANGE_FLAGS:
    case ATEL_MOVIE_STOP_KEEP_BUFFERS:
    case ATEL_MOVIE_PLAYING:
        if (movieId == AtelGetSaveMovieId()) {
            if (flags == AtelGetSaveMovieFlags()) {
                ATEL_TRACE(g_AtelTraceMovieSame);
            } else {
                ATEL_TRACE(g_AtelTraceMovieChangeMode);
                AtelSetMovieState(ATEL_MOVIE_CHANGE_FLAGS);
                AtelSetMovieFlags(flags);
            }
        } else {
            AtelSetOnMemoryMovieFileWait(movieId, flags);
        }
        break;
    default:
        AtelSetOnMemoryMovieFileWait(movieId, flags);
        break;
    }
}

void AtelReleaseMovie(void)
{
    AtelSetMovieState(ATEL_MOVIE_RELEASE);
    AtelSetMovieId(-1);
}

#ifdef FFX_TARGET_SEP28
/* The September build draws up to three pages of diagnostics from the
 * event frame hook. The later releases retain only the empty hooks. */
extern char g_AtelDebugSoundStatus[];
extern char g_AtelDebugSoundRead[];
extern char g_AtelDebugVoiceRead[];
extern char g_AtelDebugShoutRead[];
extern char g_AtelDebugVagRead[];
extern char g_AtelDebugVoiceStandby[];
extern char g_AtelDebugSoundReport[];
extern char g_AtelDebugTextureCount[];
extern char g_AtelDebugWaveFlags[];
extern char g_AtelDebugSlash[];
extern void chr_texanim_count(s32 *used, s32 *capacity);
extern void TODapsInteger(int value);
extern void TODapsString(char *text);
extern int AtelGetCallbackQueState(int i);
extern char *AtelGetCallbackQueName(int i);
extern int AtelCountCallbackQue(int i);

void AtelDebugSoundStatus(int x, int y, const char *label, u32 status)
{
    int high = status >> 24;
    int third = (status >> 16) & 0xFF;
    int second = (status >> 8) & 0xFF;
    int low = status & 0xFF;

    TODapsSetPos(x, y);
    TODapsPrintf(g_AtelDebugSoundStatus, label, high, third, second, low);
}

void AtelDebugSoundRead(EvGameState *gs)
{
    TODapsSetPos(336, 260);
    TODapsPrintf(g_AtelDebugSoundRead, SndIsReadStatus_thunk() != 0, SndGetDataSendingFlag() != 0, SndGetStandbyBusy() != 0);
    TODapsSetPos(336, 272);
    TODapsPrintf(g_AtelDebugVoiceRead, TkSndIsReadVoice() != 0);
    TODapsSetPos(336, 284);
    TODapsPrintf(g_AtelDebugShoutRead, TkSndIsReadShoutVoice() != 0);
    TODapsSetPos(336, 296);
    TODapsPrintf(g_AtelDebugVagRead, TkSndIsReadVagVoice() != 0);
    TODapsSetPos(336, 308);
    TODapsPrintf(g_AtelDebugVoiceStandby, TkSndIsStandbyVoice() != 0);
}

extern char g_AtelDebugScenario[];
extern char g_AtelDebugBattleMap[];
extern char g_AtelDebugDisabled[];
extern char g_AtelDebugSpace[];
extern char g_AtelDebugIn[];
extern char g_AtelDebugOut[];
extern char g_AtelDebugFileRead[];
extern char g_AtelDebugBindP3[];
extern char g_AtelDebugCtrl[];
extern char g_AtelDebugEffectNop[];
extern char g_AtelDebugEffectComplete[];
extern char g_AtelDebugEffectRead[];
extern char g_AtelDebugEffectReadComplete[];
extern char g_AtelDebugEffectExec[];
extern char g_AtelDebugEffectUnknown[];
extern char g_AtelDebugEffect[];
extern char g_AtelDebugOverlayNone[];
extern char g_AtelDebugOverlayEffect[];
extern char g_AtelDebugOverlayMovie[];
extern char g_AtelDebugOverlayMenu[];
extern char g_AtelDebugOverlayEffectDone[];
extern char g_AtelDebugOverlayMovieDone[];
extern char g_AtelDebugOverlayMenuDone[];
extern char g_AtelDebugOverlayError[];
extern char g_AtelDebugOverlay[];
extern char g_AtelDebugSif[];
extern char g_AtelDebugSummons[];
extern char g_AtelDebugOn[];
extern char g_AtelDebugOff[];
extern char g_AtelDebugBattle[];
extern char g_AtelDebugSector[];
extern char g_AtelDebugBattleSys[];
extern char g_AtelDebugBattleDummy[];
extern char g_AtelDebugSystem[];
extern char g_AtelDebugError[];
extern char *g_AtelPartyDebugFormats[BTL_MAIN_PARTY];
extern u32 AtelGetLoveParamDisable(void);
extern int Atel_CtrlRunning(int strict);
extern int AtelGetBattleStatusDummyEnc(void);
extern u32 AtelGetBindMaskStatus(void);
extern int SndSqsIopSoundErrorStatus(void);

void AtelDebugEventState(EvGameState *gs)
{
    SaveData *save = TkGetSaveEventAddress();
    SysVt *cd = GetCD();
    char *summons[16];
    char *battle;
    int mask;
    int y;
    char *effect, *overlay, *battleSys, *dummy;
    int i;
    u32 status;

    TODapsSetPos(336, 140);
    TODapsPrintf(g_AtelDebugScenario, AtelGetScenarioFlag());
    if (Get_g_AtelForceBattleMapId() > 0) {
        TODapsSetPos(336, 152);
        TODapsPrintf(g_AtelDebugBattleMap, Get_g_AtelForceBattleMapId());
    }

    mask = AtelGetLoveParamDisable();
    y = 164;
    for (i = 0; i < BTL_MAIN_PARTY; i++, y += 12) {
        char *disabled;
        char *joined;
        char *everJoined;
        TODapsSetPos(336, y);
        disabled = ((mask >> i) & 1) ? g_AtelDebugDisabled : g_AtelDebugSpace;
        joined = MsGetSavePlyJoin(i) ? g_AtelDebugIn : g_AtelDebugOut;
        everJoined = MsGetSavePlyJoined(i) ? g_AtelDebugIn : g_AtelDebugOut;
        TODapsPrintf(g_AtelPartyDebugFormats[i], disabled, joined, everJoined, save->loveParams[i]);
    }

    TODapsSetPos(336, 320);
    TODapsPrintf(g_AtelDebugFileRead, cd->sync(1) != 0);
    TODapsSetPos(336, 332);
    TODapsPrintf(g_AtelDebugBindP3, AtelGetBindMaskStatus() != 0);
    TODapsSetPos(336, 344);
    TODapsPrintf(g_AtelDebugCtrl, Atel_CtrlRunning(1));

    TODapsSetPos(336, 356);
    switch (MsEventEffectGetStat()) {
    case EFFECT_STATE_IDLE: effect = g_AtelDebugEffectNop; break;
    case EFFECT_STATE_RELEASE: effect = g_AtelDebugEffectComplete; break;
    case EFFECT_STATE_READING: effect = g_AtelDebugEffectRead; break;
    case EFFECT_STATE_WAIT_READY: effect = g_AtelDebugEffectReadComplete; break;
    case EFFECT_STATE_READY: effect = g_AtelDebugEffectExec; break;
    default: effect = g_AtelDebugEffectUnknown; break;
    }
    TODapsPrintf(g_AtelDebugEffect, effect);

    TODapsSetPos(336, 368);
    switch (AtelGetOverlayStatus()) {
    case ATEL_OVERLAY_NONE: overlay = g_AtelDebugOverlayNone; break;
    case ATEL_OVERLAY_EFFECT: overlay = g_AtelDebugOverlayEffect; break;
    case ATEL_OVERLAY_MOVIE: overlay = g_AtelDebugOverlayMovie; break;
    case ATEL_OVERLAY_MENU: overlay = g_AtelDebugOverlayMenu; break;
    case ATEL_OVERLAY_EFFECT_DONE: overlay = g_AtelDebugOverlayEffectDone; break;
    case ATEL_OVERLAY_MOVIE_DONE: overlay = g_AtelDebugOverlayMovieDone; break;
    case ATEL_OVERLAY_MENU_DONE: overlay = g_AtelDebugOverlayMenuDone; break;
    default: overlay = g_AtelDebugOverlayError; break;
    }
    TODapsPrintf(g_AtelDebugOverlay, overlay);

    TODapsSetPos(336, 380);
    TODapsPrintf(g_AtelDebugSif, TkGetIopModLoadedMask());
    TODapsSetPos(336, 392);
    for (i = BTL_VALEFOR; i <= BTL_MAGUS_LAST; i++) {
        if (MsGetSavePlyJoin(i)) {
            summons[i - BTL_VALEFOR] = g_AtelDebugIn;
        } else {
            summons[i - BTL_VALEFOR] = g_AtelDebugOut;
        }
    }
    TODapsPrintf(g_AtelDebugSummons, summons[0], summons[1], summons[2], summons[3], summons[4],
                 summons[5], summons[6], summons[7], summons[8], summons[9]);
    if (TkSndIsStandbyVoice()) {
        TODapsSetPos(336, 404);
        TODapsString(SndGetCurStreamFileName());
    }

    battle = AtelGetBattleStatus() ? g_AtelDebugOn : g_AtelDebugOff;
    TODapsSetPos(48, 356);
    TODapsPrintf(g_AtelDebugBattle, battle);
    TODapsSetPos(208, 356);
    TODapsPrintf(g_AtelDebugSector, SndGetStreamDVDSectorCount() << 11);
    battleSys = AtelGetBattleStatusSys() ? g_AtelDebugOn : g_AtelDebugOff;
    TODapsSetPos(48, 344);
    TODapsPrintf(g_AtelDebugBattleSys, battleSys);
    dummy = AtelGetBattleStatusDummyEnc() ? g_AtelDebugOn : g_AtelDebugOff;
    TODapsSetPos(208, 344);
    TODapsPrintf(g_AtelDebugBattleDummy, dummy);
    status = SndSqsIopSoundSystemStatus();
    AtelDebugSoundStatus(48, 320, g_AtelDebugSystem, status);
    status = SndSqsIopSoundErrorStatus();
    AtelDebugSoundStatus(48, 332, g_AtelDebugError, status);
}

extern char g_AtelDebugLangJP[];
extern char g_AtelDebugLangUS[];
extern char g_AtelDebugLangDE[];
extern char g_AtelDebugLangFR[];
extern char g_AtelDebugLangIT[];
extern char g_AtelDebugLangES[];
extern char g_AtelDebugLangUK[];
extern char g_AtelDebugLangError[];
extern char g_AtelDebugMovieWait[];
extern char g_AtelDebugMovieExec[];
extern char g_AtelDebugMovieReady[];
extern char g_AtelDebugMovieReady2[];
extern char g_AtelDebugMoviePause[];
extern char g_AtelDebugMovieRemove[];
extern char g_AtelDebugCoordinate[];
extern char g_AtelDebugHeap[];
extern char g_AtelDebugPacket[];
extern char g_AtelDebugFrame[];
extern char *Atel_GetBinHdrExpandName(ScrBlobQ *script);

void AtelDebugEventInfo(EvGameState *gs)
{
    char *name;
    char x[32], y[32], z[32], yaw[32];
    int heapSize, packetSize;

    TODapsSetPos(301, 8);
    switch (FFXGetLang()) {
    case ATEL_LANG_JP: TODapsString(g_AtelDebugLangJP); break;
    case ATEL_LANG_US: TODapsString(g_AtelDebugLangUS); break;
    case ATEL_LANG_DE: TODapsString(g_AtelDebugLangDE); break;
    case ATEL_LANG_FR: TODapsString(g_AtelDebugLangFR); break;
    case ATEL_LANG_IT: TODapsString(g_AtelDebugLangIT); break;
    case ATEL_LANG_ES: TODapsString(g_AtelDebugLangES); break;
    case ATEL_LANG_UK: TODapsString(g_AtelDebugLangUK); break;
    default: TODapsString(g_AtelDebugLangError); break;
    }
    /* Reuse the script pointer. A single expression reschedules the debug print. */
    name = (char *)gs->script;
    name += ((ScrBlobQ *)name)->initOffset;
    TODapsSetPos(336, 8);
    TODapsString(name);
    TODapsString(g_AtelDebugSlash);
    TODapsInteger(AtelGetNowEventJumpMapNo());
    name = Atel_GetBinHdrExpandName(gs->script);
    TODapsSetPos(336, 20);
    TODapsString(name);
    TODapsSetPos(336, 32);
    switch (AtelGetMovieState()) {
    case ATEL_MOVIE_IDLE: break;
    case ATEL_MOVIE_LOAD: TODapsString(g_AtelDebugMovieWait); break;
    case ATEL_MOVIE_PLAYING: TODapsString(g_AtelDebugMovieExec); break;
    case ATEL_MOVIE_READY: TODapsString(g_AtelDebugMovieReady); break;
    case ATEL_MOVIE_CHANGE_FLAGS: TODapsString(g_AtelDebugMovieReady2); break;
    case ATEL_MOVIE_STOP_KEEP_BUFFERS: TODapsString(g_AtelDebugMoviePause); break;
    case ATEL_MOVIE_RELEASE: TODapsString(g_AtelDebugMovieRemove); break;
    }
    if (gs->controlledActorId != ATEL_NO_ACTOR) {
        ActorState *pos = AtelGetPosWorkAdrs(AtelGetBasicWork(gs->controlledActorId));
        TODapsSetPos(336, 44);
        sprintf(x, g_AtelDebugCoordinate, gs->motion.current[0]);
        TODapsString(x);
        TODapsSetPos(336, 56);
        sprintf(y, g_AtelDebugCoordinate, gs->motion.current[1]);
        TODapsString(y);
        TODapsSetPos(336, 68);
        sprintf(z, g_AtelDebugCoordinate, gs->motion.current[2]);
        TODapsString(z);
        TODapsSetPos(336, 80);
        sprintf(yaw, g_AtelDebugCoordinate, pos->moveYaw);
        TODapsString(yaw);
        TODapsSetPos(336, 92);
        TODapsString(SndGetStreamFileNameTimed());

        heapSize = pppFpGetHeapSize();
        packetSize = pppFpGetPacketSize();
        if (!heapSize) heapSize = 1;
        if (!packetSize) packetSize = 1;
        TODapsSetPos(336, 104);
        TODapsString(g_AtelDebugHeap);
        TODapsSetPos(373, 104);
        TODapsInteger(pppFpGetHeapUsed() * 100 / heapSize);
        TODapsSetPos(428, 104);
        TODapsInteger(pppFpGetHeapMaxUseSize() * 100 / heapSize);
        TODapsSetPos(336, 116);
        TODapsString(g_AtelDebugPacket);
        TODapsSetPos(373, 116);
        TODapsInteger(pppFpGetPacketUsed() * 100 / packetSize);
        TODapsSetPos(428, 116);
        TODapsInteger(pppFpGetPacketPeak() * 100 / packetSize);
        TODapsSetPos(336, 128);
        TODapsPrintf(g_AtelDebugFrame, gs->activeFrames);
    }
}

void AtelDebugSoundReport(EvGameState *gs)
{
    int i;
    for (i = 0; i < 16; i++) {
        int status;
        TODapsSetPos(48, 116 + 12 * i);
        status = SndSqsReportIopSoundStatus(i);
        TODapsPrintf(g_AtelDebugSoundReport, i, status);
    }
}

void Atel_EventFrameHookStub(void)
{
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    EvGameState *gs = AtelGetCurCtrlWork();

    if (TODebugGetPadPrintFlag()) {
        int used, capacity;
        chr_texanim_count(&used, &capacity);
        TODapsSetPos(48, 308);
        TODapsPrintf(g_AtelDebugTextureCount, used, capacity);
        TODapsSetPos(191, 308);
        TODapsPrintf(g_AtelDebugWaveFlags, SndGetBattleWaveSendFlags(), SndGetBattleWaveSendBlockedFlags());
        switch (TODebugGetPadPrintFlag()) {
        case 2:
        case 3:
            AtelDebugSoundRead(gs);
            break;
        }
        if (AtelCheckCallbackQue(0)) {
            TODapsSetPos(48, 284);
            TODapsString(AtelGetCallbackQueName(0));
            TODapsString(g_AtelDebugSlash);
            TODapsInteger(AtelCountCallbackQue(0));
            TODapsString(g_AtelDebugSlash);
            TODapsInteger(AtelGetCallbackQueState(0));
        }
    }
    if (gs->script && !MsBattleCheck_thunk()) {
        switch (TODebugGetPadPrintFlag()) {
        case 3:
            AtelDebugSoundReport(gs);
            /* fallthrough */
        case 2:
            AtelDebugEventState(gs);
            /* fallthrough */
        case 1:
            AtelDebugEventInfo(gs);
            break;
        }
    }
    AtelSetCurrentCtrl(old);
}
#else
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
#endif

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

/* Ignore the D-pad when testing Start. An HDD error can request the
 * same menu with a message, even when the player did not press Start. */
void Atel_CheckPause(void)
{
    enum {
        PAUSE_BUTTONS = 0xffff ^ OP_PAD_DIRECTIONS, PAUSE_DELAY_FRAMES = 12,
        ATEL_PAUSE_MENU = ATEL_RESERVED_MENU | TK_MENU_MODE_PAUSE
    };
    int pressed = AtelGetControler();
    int held = AtelGetPadHeld();
    EvGameState *old;
    EvGameState *gs;
    int allowed;
    int hddError;

    pressed &= PAUSE_BUTTONS;
    held &= PAUSE_BUTTONS;
    old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    gs = AtelGetCurCtrlWork();

    gs->eventFlags.w &= ~ATEL_PAUSE_REQUEST;
    if (g_AtelPauseDelay != 0) {
        g_AtelPauseDelay--;
    }

    allowed = 1;
    hddError = 0;
    if ((gs->flags.u & ATEL_CTRL_ACTIVE) == 0) {
        AtelClearPauseFlag();
        allowed = 0;
        g_AtelPauseDelay = PAUSE_DELAY_FRAMES;
    }
    if (pressed == OP_PAD_START && held == pressed && g_AtelPauseDelay == 0) {
        AtelSetPauseFlag();
    }
    if ((gs->flags.u & ATEL_CTRL_INIT_DONE) == 0) {
        AtelClearPauseFlag();
        allowed = 0;
        g_AtelPauseDelay = PAUSE_DELAY_FRAMES;
    }
    if (MovieIsActive() != 0) {
        AtelClearPauseFlag();
        allowed = 0;
        g_AtelPauseDelay = PAUSE_DELAY_FRAMES;
    }
    if (MsBattleCheck_thunk() != 0 || (gs->flags.u & ATEL_CTRL_BATTLE_MASK) != 0) {
        AtelClearPauseFlag();
        allowed = 0;
        g_AtelPauseDelay = PAUSE_DELAY_FRAMES;
    }
    if (Atel_EffectIdlePoll(0) == 0) {
        AtelClearPauseFlag();
        allowed = 0;
        g_AtelPauseDelay = PAUSE_DELAY_FRAMES;
    }
    if ((gs->flags.u & (ATEL_CTRL_UC_RECOVERY | ATEL_CTRL_SELECTING)) != 0) {
        AtelClearPauseFlag();
        allowed = 0;
        g_AtelPauseDelay = PAUSE_DELAY_FRAMES;
    }
    if (AtelGetTotalActorNumber2() == 0) {
        AtelClearPauseFlag();
        allowed = 0;
    }
    {
        int overlay = AtelGetOverlayStatus();
        if (overlay < ATEL_OVERLAY_EFFECT_DONE) {
            if (overlay > ATEL_OVERLAY_NONE) {
                AtelClearPauseFlag();
                allowed = 0;
                g_AtelPauseDelay = PAUSE_DELAY_FRAMES;
            }
        }
    }
    if (!gs->eventFlags.b.inputReady) {
        AtelClearPauseFlag();
        allowed = 0;
        g_AtelPauseDelay = PAUSE_DELAY_FRAMES;
    }
    if (!gs->eventFlags.b.pauseEnabled) {
        AtelClearPauseFlag();
        allowed = 0;
    }
    if (gs->eventFlags.b.jumpPending) {
        AtelClearPauseFlag();
        allowed = 0;
        g_AtelPauseDelay = PAUSE_DELAY_FRAMES;
    }
    if (allowed != 0 && g_AtelPauseFlag == 0 && TkGetHddErrorFlag() == 0 && get_hdd_err() != 0) {
        hddError = 1;
        g_AtelPauseFlag = 1;
        TkSetHddErrorFlag(1);
    }
#ifndef FFX_TARGET_JP
    if (TkGetTGS() != 0) {
        allowed = 0;
    }
#endif
    if (allowed != 0 && g_AtelPauseFlag != 0) {
        ATEL_TRACE(g_AtelTracePause);
        Sg_MenuSetReserve(hddError | ATEL_PAUSE_MENU);
        gs->eventFlags.w |= ATEL_PAUSE_REQUEST;
        AtelClearPauseFlag();
        g_AtelPauseDelay = PAUSE_DELAY_FRAMES;
    }
    AtelSetCurrentCtrl(old);
}

void AtelExecSoftWareReset(void)
{
    EvGameState *old;
    EvGameState *gs;
    int allowed;

    old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    gs = AtelGetCurCtrlWork();
    allowed = gs->flags.u & ATEL_CTRL_ACTIVE;
    if (MsBattleCheck_thunk() || (gs->flags.u & ATEL_CTRL_BATTLE_MASK)) {
        allowed = 0;
    }
    if (Atel_EffectIdlePoll(0) == 0) {
        allowed = 0;
    }
    if (gs->flags.u & ATEL_CTRL_UC_RECOVERY) {
        allowed = 0;
    }
    if (gs->eventFlags.b.jumpPending) {
        allowed = 0;
    }
    if (MovieIsActive()) {
        allowed = 0;
    }
    switch (AtelGetOverlayStatus()) {
    case ATEL_OVERLAY_EFFECT:
    case ATEL_OVERLAY_MOVIE:
    case ATEL_OVERLAY_MENU:
        allowed = 0;
        break;
    }
    if (!gs->eventFlags.b.inputReady) {
        allowed = 0;
    }
    if (AtelGetNowEventJumpId() == 0x15C) {
        allowed = 0;
    }
    if (AtelGetNowEventJumpId() == 0x15D) {
        allowed = 0;
    }
    if (AtelGetNowEventJumpId() == ATEL_START_EVENT) {
        allowed = 0;
    }
    if (!gs->eventFlags.b.resetEnabled) {
        allowed = 0;
    }
    if (TkSndIsStandbyVoice()) {
        allowed = 0;
    }
    if (TkSndIsReadVoice()) {
        allowed = 0;
    }
    AtelSetCurrentCtrl(old);
    if (allowed && TkCheckSoftWareReset()) {
        AtelResetForSoftReset();
    }
}

void AtelExecVibrate(int update)
{
    int volume[2];

    if (update & 1) {
        Vibrate_UpdateVolume();
    }
    TkGetVibrateVolume(&volume[0], &volume[1]);
    Pad_SetActuatorFF(0, 0, volume[0] * 2);
    Pad_SetActuatorFE(0, 0, volume[1] * 2);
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

/* Forced display overrides the menu option, but the first three frames
 * of the event always suppress the guide map. */
void AtelDrawSemiTrans(void)
{
    EvGameState *gs = AtelGetCtrlWork(ATEL_EVENT_CTRL);
    u32 flags;
    int on;

    if (!(gs->flags.u & ATEL_CTRL_ACTIVE)) {
        return;
    }
    if (MsBattleCheck_thunk()) {
        return;
    }
    flags = gs->flags.u;
    on = 0;
    if (flags & ATEL_CTRL_BLITZ_MAP) {
        on = 1;
    }
    if (flags & ATEL_CTRL_HIDE_MAP) {
        on = 0;
    }
    if (flags & ATEL_CTRL_DRAW_MAP) {
        on = 1;
    }
    if (!((MsGetSaveMenu()->options.flags >> SAVE_OPTION_GUIDE_MAP) & 1)) {
        on = 0;
    }
    if (gs->flags.u & ATEL_CTRL_FORCE_MAP) {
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
extern int TkCdReadSync(int);
extern void AtelEventLoadMusic(ScrBlobQ *script);
extern void AtelEventSetUpSep(ScrBlobQ *script, AtelSepHeader *header, int keepHeader);
extern void AtelEventSetUpFoot3d(ScrBlobQ *);
extern void AtelMapLoadNoCache(int);
extern void AtelMapLoad(int);
extern void AtelEventSetupGuideMap(void);
extern char *AtelGetBinHdrExpandSoundEvent(ScrBlobQ *p);
extern void AtelEventPlayMusic(ScrBlobQ *script);
extern void AtelAllClearEffectFlags2(void);

/* Text, script and SEP offsets are relative to the EV file. The script
 * in turn owns the offsets for the map, music and background sounds. */
void AtelEventSetUp(int id)
{
    AtelDbgWork dbg;
    int hasDebugData;
    int mapIdx;
    char *eventData;
    AtelEventHeader *header;
    ScrBlobQ *script;
    int spFlags;
    int actorBytes;
    u8 *actorBuffer;
    AtelTextEntry *text;
#ifndef FFX_TARGET_JP
    AtelTextEntry *alternateText;
#endif

    AtelPs2DebugString(g_AtelSetupMsgInitWork);
    AtelResetMsgWindowBanks();
    AtelEventSetUpHookStub();
    AtelSetOverlayStatus(ATEL_OVERLAY_NONE);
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
    eventData = TkCdReadWithMallocWithMessage(ATEL_EVENT_FILE_GROUP, id * ATEL_FILES_PER_EVENT);
    AtelPs2DebugString(g_AtelSetupMsgLoadEventDone);
    if (eventData[0] != 'E' || eventData[1] != 'V') {
        ATEL_TRACE(g_AtelTraceNoEvent);
        AtelPs2DebugString(g_AtelSetupMsgNoEvent);
        while (1) {
        }
    }
    text = 0;
#ifndef FFX_TARGET_JP
    alternateText = 0;
#endif
    AtelPs2DebugString(g_AtelSetupMsgInitBinHdr);
    AtelSetBinHdrBuffer(ATEL_EVENT_CTRL, eventData);
    header = (AtelEventHeader *)eventData;
    script = (ScrBlobQ *)(eventData + header->scriptOffset);
    AtelPs2DebugString2((char *)script + script->initOffset);
    spFlags = AtelGetBinHdrExpandSpFlags(script);
    mapIdx = AtelGetMapIndex(script, 0);
    AtelPs2DebugString(g_AtelSetupMsgInitBinHdrDone);
    AtelPs2DebugString(g_AtelSetupMsgInitBattle);
    MsBattleInitAtEvent(mapIdx);
    AtelPs2DebugString(g_AtelSetupMsgInitBattleDone);
    AtelPs2DebugString(g_AtelSetupMsgInitActorBuf);
    actorBytes = AtelGetActorBufferSize(script);
    actorBuffer = AtelAllocActorBuffer(ATEL_EVENT_CTRL, actorBytes);
    AtelPs2DebugString(g_AtelSetupMsgInitActorBufDone);
    if (header->textOffset != 0) {
        text = (AtelTextEntry *)(eventData + header->textOffset);
    }
#ifndef FFX_TARGET_JP
    if (header->alternateTextOffset != 0) {
        alternateText = (AtelTextEntry *)(eventData + header->alternateTextOffset);
    }
#endif
    if (header->transferOffset != 0) {
        struct FtcHdr *transfer = (struct FtcHdr *)(eventData + header->transferOffset);
        AtelPs2DebugString(g_AtelSetupMsgRegistFtc);
        AtelRegistExpandFTCAdrs((sptr)transfer);
        TOFTCTransfer(transfer);
        AtelPs2DebugString(g_AtelSetupMsgRegistFtcDone);
    } else {
        AtelRegistExpandFTCAdrs(0);
    }
    if (TkIsDebug()) {
        int i;
        hasDebugData = func_20590E8(0, id);
        if (hasDebugData != 0) {
            func_2058FE8(0, id);
        }
        for (i = 0; i < (int)(sizeof(dbg.entries) / sizeof(dbg.entries[0])); i++) {
            char *source = func_2058D28(0, i);
            int size = func_2058D48(0, i);
            void *buffer;
            if (size == 0) {
                break;
            }
            TkMemUnlock(func_2058D08(0, i));
            buffer = func_2058D08(0, i);
            dbg.entries[i].buffer = buffer;
            dbg.entries[i].source = source;
            dbg.entries[i].size = size;
        }
        dbg.count = i;
        if (hasDebugData != 0) {
#ifdef FFX_TARGET_JP
            AtelActorSetUp(actorBuffer, script, text, func_2058CF0(0), &dbg, actorBytes);
#else
            AtelActorSetUp2(actorBuffer, script, text, alternateText, func_2058CF0(0), &dbg, actorBytes);
#endif
            for (i = 0; i < dbg.count; i++) {
                TkMemLock(func_2058D08(0, i));
            }
        } else {
#ifdef FFX_TARGET_JP
            AtelActorSetUp(actorBuffer, script, text, 0, 0, actorBytes);
#else
            AtelActorSetUp2(actorBuffer, script, text, alternateText, 0, 0, actorBytes);
#endif
        }
    } else {
        AtelPs2DebugString(g_AtelSetupMsgActorSetup);
#ifdef FFX_TARGET_JP
        AtelActorSetUp(actorBuffer, script, text, 0, 0, actorBytes);
#else
        AtelActorSetUp2(actorBuffer, script, text, alternateText, 0, 0, actorBytes);
#endif
        AtelPs2DebugString(g_AtelSetupMsgActorSetupDone);
    }
    AtelPs2DebugString(g_AtelSetupMsgCdReadSync1);
    TkCdReadSync(0);
    AtelPs2DebugString(g_AtelSetupMsgCdReadSync1Done);
    ATEL_TRACE(g_AtelTraceAutoMusic);
    AtelPs2DebugString(g_AtelSetupMsgLoadMusic);
    AtelEventLoadMusic(script);
    AtelPs2DebugString(g_AtelSetupMsgLoadMusicDone);
    ATEL_TRACE(g_AtelTraceSpk);
    {
        int off = header->sepOffset;
        AtelSepHeader *sepHeader = off ? (AtelSepHeader *)(eventData + off) : 0;
        AtelPs2DebugString(g_AtelSetupMsgRegistSep);
        AtelEventSetUpSep(script, sepHeader, 1);
    }
    AtelPs2DebugString(g_AtelSetupMsgRegistSepDone);
    SndSepLock(0);
    AtelPs2DebugString(g_AtelSetupMsgClearFoot);
    SndEventClearPcToActorFoot();
    AtelPs2DebugString(g_AtelSetupMsgSetupFoot3D);
    AtelEventSetUpFoot3d(script);
    AtelPs2DebugString(g_AtelSetupMsgLoadMap);
    if (spFlags & ATEL_MAP_NO_CACHE) {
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
    AtelEventRegistFootInfo(script);
    AtelPs2DebugString(g_AtelSetupMsgRegistFootDone);
    AtelPs2DebugString(g_AtelSetupMsgSetEventSnd);
    SndEventSetSoundEvent((u32 *)AtelGetBinHdrExpandSoundEvent(script));
    AtelPs2DebugString(g_AtelSetupMsgSetEventSndDone);
    SndResetFootStatus();
    AtelPs2DebugString(g_AtelSetupMsgKickBg);
    AtelEventKickBGSep(script, 1);
    AtelPs2DebugString(g_AtelSetupMsgKickBgDone);
    AtelPs2DebugString(g_AtelSetupMsgKickIop);
    TkSndUpdate();
    TkSyncV(0);
    AtelPs2DebugString(g_AtelSetupMsgKickIopDone);
    AtelPs2DebugString(g_AtelSetupMsgPlayMusic);
    AtelEventPlayMusic(script);
    AtelPs2DebugString(g_AtelSetupMsgPlayMusicDone);
    AtelPs2DebugString(g_AtelSetupMsgKickIop2);
    TkSndUpdate();
    TkSyncV(0);
    AtelPs2DebugString(g_AtelSetupMsgKickIop2Done);
    AtelAllClearEffectFlag();
    AtelAllClearEffectFlags2();
    AtelPs2DebugString(g_AtelSetupMsgRegistVolume);
    AtelSetVagStreamVolume(127);
    AtelSetVoicePan(63);
    AtelPs2DebugString(g_AtelSetupMsgRegistVolumeDone);
    Yn_GuideMapSetDispProg(1);
    AtelPs2DebugString(g_AtelSetupMsgCdReadSync2);
    TkCdReadSync(0);
    AtelPs2DebugString(g_AtelSetupMsgEventSetupTerminate);
}

void AtelEventRemove(void) {
    if (AtelGetCtrlWorkStatus(ATEL_EVENT_CTRL) != 0) {
        AtelClearShape();
        AtelClearPauseFlag();
        ATEL_TRACE(g_AtelTraceOpEffectFree);
        op_event_effect_free();
        ATEL_TRACE(g_AtelTraceOpEffectFreed);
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
        SndMusicStop(ATEL_MUSIC_FANFARE);
        SndMusicClear(ATEL_MUSIC_FANFARE);
        AtelRegistExpandFTCAdrs(0);
        AtelClearForcePlaceId();
        AtelClearBattleEndFlags();
        ATEL_TRACE(g_AtelTraceRemoveEventEffect);
        MsEventEffectFree();
        AtelInitMotionRequest();
        SndEventClearPcToActorFoot();
        AtelActorRemove();
        ATEL_TRACE(g_AtelTraceDisposeBattle);
        MsBattleDisposeAtEvent();
        ATEL_TRACE(g_AtelTraceRemoveSound3D);
        AtelClearSnd3dWorkAll();
        AtelSetSnd3dVolumeTotalRatio(0.0f);
        AtelSetSnd3dVolumeDiffRatio(0.0f);
        ATEL_TRACE(g_AtelTraceRemoveFoot);
        SndRemoveFootSepWork();
        SndClearFootStatus();
        ATEL_TRACE(g_AtelTraceRemoveSound);
        AtelEventRemoveSep(1);
        ATEL_TRACE(g_AtelTraceRemoveSound2);
        AtelClearCtrlSepHeader(ATEL_EVENT_CTRL);
        ATEL_TRACE(g_AtelTraceRemoveWave);
        func_002D7C28(-2);
        ATEL_TRACE(g_AtelTraceRemoveCtrl);
        AtelClearCtrlWorkActive(ATEL_EVENT_CTRL);
    }
    ATEL_TRACE(g_AtelTraceRemoveGuideMap);
    AtelEventRemoveGuideMap();
    ATEL_TRACE(g_AtelTraceRemoveActor);
    AtelFreeActorBuffer(ATEL_EVENT_CTRL);
    ATEL_TRACE(g_AtelTraceRemoveBinhdr);
    AtelFreeBinHdrBuffer(ATEL_EVENT_CTRL);
    TkSndSetStandbyVoice(0);
    AtelEvent_FreeMovie();
    ATEL_TRACE(g_AtelTraceRemoveMap);
    yiReset_thunk();
    ATEL_TRACE(g_AtelTraceRemoveChar);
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
    ATEL_TRACE(g_AtelTraceClearOtakara);
    g_AtelMenuOtakaraFlag = 0;
}

void AtelSetMenuOtakaraFlag(void)
{
    ATEL_TRACE(g_AtelTraceSetOtakara);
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

    if (id >= BTL_MAGUS_FIRST) {
        s = (char *)TkMn2GetCommandName(BTL_CMD_MAGUS_SISTERS);
    } else {
#ifdef FFX_MSG_EARLY
        s = (char *)TOGetSaveChrName(id);
#else
        s = MsGetSaveChrName(id);
        if (TkGetSaveConfigEnglish() == 0) {
            Atel_NameFromLang1((u8 *)s, (u8 *)g_AtelSummonNameBuf);
            s = g_AtelSummonNameBuf;
        }
#endif
    }
    return s;
}

int AtelCheckCaptMonster(int mode, int group, int minimum, int unused)
{
    int result = 0;
    int total = NkzGetMonsterListNum();
    int i;
#ifdef FFX_TARGET_SEP28
    MonsterCaptureEntry *entry = g_AtelMonsterCaptureGroups;
#else
    /* Walk from the selected column in byte strides. Indexing whole
     * rows shortens both loops and changes the branch delay slots. */
    MonsterCaptureEntry (*table)[CAPTURE_GROUP_ENTRY_COUNT] = &g_AtelMonsterCaptureGroups;
#endif

    switch (mode) {
    case CAPTURE_ALL:
        for (i = 0; i < total; i++) {
            if (MsGetMonsterCapture(i) >= minimum) result++;
        }
        break;
    case CAPTURE_GROUP1:
        i = 0;
        if (total > 0) {
#ifdef FFX_TARGET_SEP28
            for (; i < total; i++) {
                int id = entry->monsterId;
                int value = entry->group1;
                entry++;
                if (value == group) {
                    int count = MsGetMonsterCapture(i);
                    ATEL_TRACE(g_AtelTraceCapture, id, id, count);
                    if (count >= minimum) result++;
                }
            }
#else
            u8 *field = (u8 *)table + offsetof(MonsterCaptureEntry, group1);
            for (; i < total; i++) {
                int value = *(u16 *)field;
                field += sizeof(MonsterCaptureEntry);
                if (value == group && MsGetMonsterCapture(i) >= minimum) result++;
            }
#endif
        }
        break;
    case CAPTURE_GROUP0:
        i = 0;
        if (total > 0) {
#ifdef FFX_TARGET_SEP28
            for (; i < total; i++) {
                int id = entry->monsterId;
                int value = entry->group0;
                entry++;
                if (value == group) {
                    int count = MsGetMonsterCapture(i);
                    ATEL_TRACE(g_AtelTraceCapture, id, id, count);
                    if (count >= minimum) result++;
                }
            }
#else
            u8 *field = (u8 *)table + offsetof(MonsterCaptureEntry, group0);
            for (; i < total; i++) {
                int value = *(u16 *)field;
                field += sizeof(MonsterCaptureEntry);
                if (value == group && MsGetMonsterCapture(i) >= minimum) result++;
            }
#endif
        }
        break;
    }
    return result;
}

int MsSetSaveCommandWithPrefix(int character, int command, int on)
{
    return MsSetSaveCommand(character, (command & TABLE_ROW_MASK) | (TABLE_COMMAND << 12), on);
}

u16 AtelGetItemMapX(void)
{
    return TkGetSaveEventAddress()->itemMap.x;
}

u16 AtelGetItemMapY(void)
{
    return TkGetSaveEventAddress()->itemMap.y;
}

#ifndef FFX_PARTIAL_EE
/* The September debug display above indexes one format per party member. */
extern char g_AtelPartyTidusFmt[], g_AtelPartyYunaFmt[], g_AtelPartyAuronFmt[];
extern char g_AtelPartyKimahriFmt[], g_AtelPartyWakkaFmt[], g_AtelPartyLuluFmt[], g_AtelPartyRikkuFmt[];
char *g_AtelPartyNameFormats[BTL_MAIN_PARTY] PAL_DATA("atel_party") = {
    g_AtelPartyTidusFmt, g_AtelPartyYunaFmt, g_AtelPartyAuronFmt,
    g_AtelPartyKimahriFmt, g_AtelPartyWakkaFmt, g_AtelPartyLuluFmt, g_AtelPartyRikkuFmt
};
#endif

#ifndef FFX_PARTIAL_EE
/* AtelCheckCaptMonster uses the row index to read the capture count.
 * The two group columns are selected by modes 0 and 1, respectively. */
MonsterCaptureEntry g_AtelMonsterCaptureGroups[CAPTURE_GROUP_ENTRY_COUNT]
    PAL_DATA("capture_groups") = {
    {1, 1001, 3}, {2, 1001, 4}, {3, 1001, 5}, {4, 1001, 5},
    {5, 1001, 6}, {6, 1002, 7}, {7, 1002, 8}, {8, 1002, 9},
    {9, 1003, 2}, {10, 1003, 3}, {11, 1003, 4}, {12, 1003, 5},
    {13, 1003, 10}, {14, 1003, 6}, {15, 1003, 11}, {16, 1004, 2},
    {17, 1004, 7}, {18, 1004, 4}, {19, 1004, 5}, {20, 1004, 6},
    {21, 1004, 11}, {22, 1005, 12}, {23, 1005, 3}, {24, 1005, 7},
    {25, 1005, 8}, {26, 1005, 5}, {27, 1005, 9}, {28, 1006, 2},
    {29, 1006, 4}, {30, 1006, 10}, {31, 1007, 12}, {32, 1007, 4},
    {33, 1007, 5}, {34, 1007, 6}, {35, 1008, 3}, {36, 1008, 8},
    {37, 1008, 5}, {38, 1008, 11}, {39, 1000, 12}, {40, 1000, 11},
    {44, 1000, 7}, {45, 1000, 10}, {46, 1000, 10}, {47, 1000, 13},
    {50, 1000, 9}, {52, 1000, 11}, {54, 1000, 11}, {55, 1009, 3},
    {56, 1009, 9}, {57, 1009, 11}, {59, 1010, 3}, {60, 1010, 7},
    {61, 1010, 8}, {62, 1010, 10}, {63, 1010, 9}, {64, 1000, 6},
    {65, 1000, 13}, {66, 1000, 6}, {67, 1000, 11}, {70, 1000, 2},
    {73, 1000, 11}, {77, 1011, 12}, {78, 1011, 3}, {79, 1011, 7},
    {80, 1011, 8}, {81, 1011, 5}, {82, 1011, 9}, {83, 1011, 14},
    {84, 1012, 9}, {85, 1000, 11}, {86, 1000, 13}, {87, 1000, 5},
    {88, 1000, 6}, {89, 1000, 6}, {90, 1000, 14}, {95, 1000, 13},
    {181, 1013, 8}, {182, 1013, 13}, {184, 1013, 13}, {185, 1000, 4},
    {186, 1000, 6}, {187, 1000, 13}, {188, 1000, 14}, {189, 1000, 4},
    {190, 1000, 11}, {193, 1014, 3}, {194, 1014, 11}, {207, 1000, 8},
    {208, 1000, 10}, {209, 1000, 8}, {210, 1000, 13}, {214, 1015, 7},
    {215, 1015, 9}, {216, 1015, 13}, {217, 1000, 5}, {218, 1014, 14},
    {219, 1000, 14}, {220, 1000, 13}, {223, 1000, 9}, {224, 1000, 14},
    {239, 1005, 14}, {240, 1001, 14}, {242, 1008, 14}, {244, 1000, 14},
    {276, 1000, 100}, {277, 1000, 100}, {105, 1000, 100}, {279, 1000, 100},
    {280, 1000, 100}, {281, 1000, 100}, {282, 1000, 100}, {283, 1000, 100},
    {292, 1000, 101}, {293, 1000, 101}, {294, 1000, 101}, {295, 1000, 101},
    {296, 1000, 101}, {297, 1000, 101}, {298, 1000, 101}, {299, 1000, 101},
    {300, 1000, 102}, {301, 1000, 102}, {302, 1000, 101}, {303, 1000, 101},
    {304, 1000, 102}, {305, 1000, 102}, {306, 1000, 101}, {307, 1000, 102},
    {308, 1000, 102}, {309, 1000, 102}, {310, 1000, 101}, {311, 1000, 102},
    {312, 1000, 102}, {313, 1000, 101}, {314, 1000, 102}, {315, 1000, 102},
    {316, 1000, 101}, {317, 1000, 102}, {318, 1000, 102}
};
#endif

#ifndef FFX_PARTIAL_EE
/* TkCdSizeKBCached queries the disc only while the cache is negative. */
int g_TkCdSizeKBCached PAL_DATA("tk_cd_size_kb") = -1;
#endif

#ifndef FFX_PARTIAL_EE
/* Each event slot has an actor allocation and a script image. The
 * third pair is reset alongside them, its use is unknown. */
void *g_AtelActorBuffers[2] PAL_DATA("atel_actor_buffers") = { 0 };
void *g_AtelBinHdrBuffers[2] PAL_DATA("atel_header_buffers") = { 0 };
int D_0030BDE0[2] PAL_DATA("atel_slot_words") = { 0 };
#endif
