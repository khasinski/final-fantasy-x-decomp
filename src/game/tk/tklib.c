/* tu_043 0x124440-0x126108: medium; tklib (config/tu_map.tsv) */
/* Game startup and event control of the Tk library. TkInit starts threads, pads, memory card, the event scripts and
 * the sound data. TkCtrl, called for every game step by Sg_MainLoop, runs the event frame and, on request, changes
 * the event; the present and previous event and map are kept in the save data. The file also reads files from the
 * disc by group and number, clears the event part of a new save, and keeps small global flags. */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/atel_expansion.h"
#include "ffx/source_lines.h"
#include "ffx/battle_ids.h"

#ifdef FFX_TARGET_SEP28
extern char g_TkPopStatus[], g_TkPopMapStatus[], g_TkMsgParseStartMap[];
extern char g_TkMsgUserName[], g_TkMsgStartMapOpenError[], g_TkMsgRemoveScene[];
extern char g_TkMsgOutputEncount[], g_TkMsgRemoveWindow[], g_TkMsgRemoveWindowDone[];
extern char g_TkMsgNoEvent[], g_TkMsgRemoveSceneDone[], g_TkMsgInitScene[];
extern char g_TkMsgSetupEvent[], g_TkMsgDisableFont[], g_TkMsgDisableFontDone[];
extern char g_TkMsgReadNB[], g_TkMsgInitCallback[], g_TkMsgInitCallbackDone[];
extern char g_TkMsgInitStartMap[], g_TkMsgReadShout[], g_TkMsgShoutFile[];
extern char g_TkMsgReadShoutDone[], g_TkMsgReadBattle[], g_TkMsgBattleMusicSize[];
extern char g_TkMsgBattleMusicTooLarge[], g_TkMsgReadBattleDone[], g_TkMsgInitSoundSave[];
extern char g_TkMsgInitSoundSaveDone[], g_TkMsgWaveSector[], g_TkMsgMusicSector[];
extern char g_TkMsgInitWaveHdd[], g_TkMsgWaveFilename[], g_TkMsgInitWaveHddDone[];
extern char g_TkMsgInitMusicHdd[], g_TkMsgMusicFilename[], g_TkMsgInitMusicHddDone[];
extern char g_TkMsgInitSave[], g_TkMsgLoadVibrate[], g_TkMsgInit[];
extern char g_TkMsgInitStart[], g_TkMsgInitWorkDone[], g_TkMsgDeci2Result[];
extern char g_TkMsgReadControllerDone[], g_TkMsgReadConfig[], g_TkConfigName[];
extern char g_TkMsgReadConfigDone[], g_TkMsgConfigRule[], g_TkMsgConfigPrint[];
extern char g_TkMsgConfigCd[], g_TkMsgConfigMovie[], g_TkMsgConfigDvd[];
extern char g_TkMsgConfigMenu[], g_TkMsgConfigAssert[], g_TkMsgConfigMute[];
extern char g_TkMsgConfigBoot[], g_TkMsgConfigThread[], g_TkMsgToStart[];
extern char g_TkMsgToDone[], g_TkMsgReadFont[], g_TkMsgEnableFont[];
extern char g_TkMsgEnableFontDone[], g_TkMsgAtelStart[], g_TkMsgAtelDone[];
void TkDebugOutputEncount(void);
void TkDebugUpdateSound(void);
void TkDebugSelectPage(int page);
void TkDebugDrawPage(int page);
void TkDebugEndDraw(void);
void *TkDebugGetChain(void);
void TkDisableDebugFont(void);
void TkEnableDebugFont(void);
int TkReadConfig(char *name, u8 *config, int size);
void printf_init_over(int on);
#define TK_TRACE(args...) printf(args)
#else
#define TK_TRACE(args...) ((void)0)
#endif

int TkGsSyncPath(int a, u16 b);

#ifndef FFX_TARGET_JP
void TkStoreLang(void)
{
    g_TkSavedLang = FFXGetLang();
}

u8 TkGetSavedLang(void)
{
    return g_TkSavedLang;
}
#endif

void TkSetHddErrorFlag(u8 v)
{
    g_TkHddErrReported = v;
}

u8 TkGetHddErrorFlag(void)
{
    return g_TkHddErrReported;
}

AtelRumbleBank *TkGetCommonVibrate(void)
{
    return &g_TkCommonVibrate;
}

void TkSetTGS(u8 v)
{
#ifndef FFX_TARGET_JP
    g_TkTGSFlag = v;
#endif
}

#ifndef FFX_MSG_LEGACY
void FFXGetAsiaMode_thunk(void)
{
    FFXGetAsiaMode();
}
#endif

u8 TkGetTGS(void)
{
#ifdef FFX_TARGET_JP
    return 0;
#else
    return g_TkTGSFlag;
#endif
}

FfxConfig *TkGetFFXCofingAdrs(void)
{
    return (FfxConfig *)g_TkFFXConfig;
}

void TkMsImportantSet(int item)
{
    MsImportantSet(item);
    if ((u32)(item - 0xA004) < 0x1A) {
        TOSetAlbhedFlg(item - 0xA004);
    }
}

void TkMsImportantClear(int item)
{
    MsImportantReset(item);
}

int TkTakeFirstCallFlag(void)
{
    u8 old = g_TkFirstCallFlag;
    g_TkFirstCallFlag = 0;
    return old;
}

u8 TkGetFirstCallFlag(void)
{
    return g_TkFirstCallFlag;
}

void TkBackupEventJump(SaveData *r)
{
    r->snapshot.eventId = r->location.eventId;
    r->snapshot.previousEventId = r->location.previousEventId;
    r->snapshot.map = r->location.map;
    r->snapshot.previousMap = r->location.previousMap;
    r->snapshot.mapParam = r->location.mapParam;
    r->snapshot.previousMapParam = r->location.previousMapParam;
    r->snapshot.entry = r->location.entry;
    r->snapshot.previousEntry.word = r->location.previousEntry;
}

void TkSetEvSaveStatus(SaveData *r)
{
    r->restoreEvent = 1;
}

void TkRestoreEventJumpMapIndex(SaveData *r)
{
    TK_TRACE(g_TkPopStatus);
    r->location.previousEventId = r->snapshot.previousEventId;
    r->location.previousEntry = r->snapshot.previousEntry.byte;
}

void TkRestoreEventJumpPrev(SaveData *r)
{
    TK_TRACE(g_TkPopMapStatus);
    r->location.previousMap = r->snapshot.previousMap;
    r->location.previousMapParam = r->snapshot.previousMapParam;
}

SqsMusicHeader *TkGetBattleMusicBuffer(void)
{
    return &g_TkSqsMusicHeader;
}

s32 TkGetBattleMusicSize(void)
{
    return g_TkSqsMusicHeaderSize;
}

void TkSetVU1ChainRequest(u8 v)
{
    g_TkVU1ChainRequest = v;
}

u8 TkGetVU1ChainRequest(void)
{
    return g_TkVU1ChainRequest;
}

void TkSetOutputEncount(int v)
{
    g_TkOutputEncount = v;
}

u8 TkGetOutputEncount(void)
{
    return g_TkOutputEncount;
}

s32 TkGetEncountCounterEventStart(void)
{
    return g_TkEncountCounterEventStart;
}

int TkGetEventNewGame(void)
{
    return TkGetSaveEventAddress()->newGame;
}

void TkSetEventNewGame(int v)
{
    TkGetSaveEventAddress()->newGame = v;
}

void TkSetDebugMenuStatus(s32 v)
{
    g_TkDebugMenuStatus = (v != 0);
}

u8 TkGetDebugMenuStatus(void)
{
    return g_TkDebugMenuStatus;
}

void *TkMalloc(s32 size)
{
    s32 n = (size + CD_SECTOR_BYTES - 1) / CD_SECTOR_BYTES * CD_SECTOR_BYTES;

    Sg_MemSetAlign(0x40);
    return user_malloc(n, MEM_OWNER_KATA, 0, -1);
}

void TkMemLock(void *unused)
{
    Sg_MemCheck(0, g_TkMemCheckFileName, 0x173 + TK_CHECK_LINE);
    Sg_MemCheck(1, g_TkMemCheckFileName, 0x174 + TK_CHECK_LINE);
}

void TkMemUnlock(void *unused)
{
    Sg_MemCheck(0, g_TkMemCheckFileName, 0x17E + TK_CHECK_LINE);
    Sg_MemCheck(1, g_TkMemCheckFileName, 0x17F + TK_CHECK_LINE);
}

void TkFree(void *buffer)
{
    user_free(buffer, MEM_OWNER_KATA);
    Sg_MemCheck(0, g_TkMemCheckFileName, 0x18E + TK_CHECK_LINE);
    Sg_MemCheck(1, g_TkMemCheckFileName, 0x18F + TK_CHECK_LINE);
}

void TkSetMapGroupDrawStatus(s32 bit, s32 on)
{
    u32 m = yiGetDrawMask();

    if (on != 0) {
        m |= 1 << bit;
    } else {
        m &= ~(1 << bit);
    }
    yiSetDrawMask(m);
}

SaveData *TkGetSaveEventAddress(void)
{
    return MsGetSaveEventAddress();
}

void TkSetFadeOut(s32 v)
{
    g_TkEventJumpDelay = v;
}

void TkSetStartMapIndex(s32 event, s32 entry)
{
    g_TkStartMapId = event;
    g_TkStartMapEventIndex = entry;
}

void TkSetLocalStartMapIndex(s32 event, s32 entry)
{
    g_TkLocalStartMapId = event;
    g_TkLocalStartMapEventIndex = entry;
}

s32 TkGetStartMapEventId(void)
{
    return g_TkStartMapId;
}

s32 TkGetStartMapEventIndex(void)
{
    return g_TkStartMapEventIndex;
}

s32 TkGetLocalStartMapEventId(void)
{
    return g_TkLocalStartMapId;
}

s32 TkGetLocalStartMapEventIndex(void)
{
    return g_TkLocalStartMapEventIndex;
}

#define TEXT_END_OF_FILE 0x1A

/* Each line of startmap.txt gives a user name, an event and an entry; '#' starts a comment. */
void TkParseStartMapText(u8 *text)
{
    char name[0x200];
    char token[0x1000];
    char *p = token;
    int active = 1;
    int event = -1;
    int entry = 0;
    int column = 0;

    name[0] = '\0';
    TK_TRACE(g_TkMsgParseStartMap);
    if (Sg_GetUserName() == 0) {
        return;
    }
    TK_TRACE(g_TkMsgUserName, Sg_GetUserName());
    while (1) {
        u8 c = *text++;

        if (c == '\t' || c == ' ' || c == '\r' || c == '\n' || c == TEXT_END_OF_FILE || c == '\0') {
            if (p != token) {
                *p = '\0';
                switch (column) {
                case 0:
                    strcpy(name, token);
                    break;
                case 1:
                    event = atoi(token);
                    break;
                case 2:
                    entry = atoi(token);
                    break;
                }
                column++;
            }
            p = token;
            token[0] = '\0';
            if (c == '\r' || c == '\n' || c == TEXT_END_OF_FILE || c == '\0') {
                if (active) {
                    if (strcmp(name, Sg_GetUserName()) == 0) {
                        if (event >= 0) {
                            TkSetLocalStartMapIndex(event, entry);
                        }
                    }
                }
                active = 1;
                entry = 0;
                event = -1;
                column = 0;
                p = token;
                if (c == TEXT_END_OF_FILE) {
                    break;
                }
                if (c == '\0') {
                    break;
                }
            }
        } else {
            if (c == '#') {
                active = 0;
            }
            if (active) {
                *p++ = c;
            }
        }
    }
}

void TkLoadStartMapFile(void)
{
    int handle = func_2058460(g_TkStartMapFilePath);

    if (handle >= 0) {
        int size = func_2058630(handle);
        int capacity = size + 4;
        u8 *buffer = TkMalloc(capacity);

        memset(buffer, 0, capacity);
        func_20585B8(handle, buffer, size);
        func_2058698(handle);
        TkParseStartMapText(buffer);
        TkFree(buffer);
#ifdef FFX_TARGET_SEP28
    } else {
        printf(g_TkMsgStartMapOpenError);
#endif
    }
}

s32 TkGetCtrlStepDone(void)
{
    return g_TkCtrlStepDone;
}

void TkSetEventJumpMapNo(int map, int mapParam)
{
    SaveData *save = TkGetSaveEventAddress();

    save->location.previousMap = save->location.map;
    save->location.previousMapParam = save->location.mapParam;
    if (save->restoreEvent) {
        TkRestoreEventJumpPrev(save);
    }
    save->location.mapParam = mapParam;
    save->location.map = map;
    save->restoreEvent = 0;
}

int TkGetLastEventJumpId(void)
{
    return TkGetSaveEventAddress()->location.previousEventId;
}

int TkGetLastEventJumpMapNo(void)
{
    return TkGetSaveEventAddress()->location.previousMap;
}

int TkGetLastEventJumpMapIdNo(void)
{
    return TkGetSaveEventAddress()->location.previousMapParam;
}

int TkGetLastEventJumpIndex(void)
{
    return TkGetSaveEventAddress()->location.previousEntry;
}

int TkGetNowEventJumpId(void)
{
    return TkGetSaveEventAddress()->location.eventId;
}

int TkGetNowEventJumpMapNo(void)
{
    return TkGetSaveEventAddress()->location.map;
}

int TkGetNowEventJumpMapIdNo(void)
{
    return TkGetSaveEventAddress()->location.mapParam;
}

int TkGetNowEventJumpIndex(void)
{
    return TkGetSaveEventAddress()->location.entry;
}

void TkSetEventJump(int event, int entry)
{
    SaveData *save = TkGetSaveEventAddress();
    int requested = event;

    if (requested < 0) {
        entry = save->resume.entry;
        event = save->resume.eventId;
        save->resume.entry = 0;
    }
    save->location.previousEntry = save->location.entry;
    save->location.previousEventId = save->location.eventId;
    save->location.eventId = event;
    save->location.entry = entry;
    if (requested < 0) {
        TkRestoreEventJumpMapIndex(save);
    }
    g_TkEventJumpRequest = 1;
}

void TkJumpToResumeEvent(void)
{
    g_TkEventJumpDelay = 0;
    TkSetEventJump(-1, 0);
    g_TkSceneActive = 0;
}

void TkChangeOwnPriority(s32 prio)
{
    ChangeThreadPriority(GetThreadId(), prio);
}

void TkRemoveScene(void)
{
    TK_TRACE(g_TkMsgRemoveScene);
    if (g_TkSceneActive != 0) {
#ifdef FFX_TARGET_SEP28
        if (TkIsDebug() && g_TkOutputEncount) {
            printf(g_TkMsgOutputEncount);
            TkDebugOutputEncount();
        }
#endif
        TK_TRACE(g_TkMsgRemoveWindow);
        TOInitSceneMessageWindow();
        TK_TRACE(g_TkMsgRemoveWindowDone);
        AtelEventRemove();
        g_TkSceneActive = 0;
    } else {
        TK_TRACE(g_TkMsgNoEvent);
    }
    TK_TRACE(g_TkMsgRemoveSceneDone);
}

void *Math_RoundUp(void *buffer, u32 alignment)
{
    uptr addr = (uptr)buffer;

    return (void *)((addr + alignment - 1) / alignment * alignment);
}

void TkSetupScene(int event)
{
    MsCameraInit();
    TOAllCloseMessageWindow();
    TOInitSceneMessageWindow();
    TK_TRACE(g_TkMsgInitScene, event);
    TkRemoveScene();
    TK_TRACE(g_TkMsgSetupEvent);
    AtelEventSetUp(event);
    g_TkEventJumpRequest = 0;
    g_TkSceneActive = 1;
    g_TkEventJumpDelay = 0;
    g_TkEncountCounterEventStart = MsGetSaveBattleCount();
}

void TkCtrlStep(void)
{
    func_0014E6F8();
    g_TkCtrlStepDone = 1;
}

s32 func_00124E98(void)
{
    return 0;
}

void TkCtrl(void)
{
    if (g_TkEventJumpRequest) {
        if (g_TkEventJumpDelay <= 0) {
            TkSetupScene(TkGetSaveEventAddress()->location.eventId);
        } else {
            g_TkEventJumpDelay--;
        }
    }
    Atel_EventFrame();
    g_TkCtrlStepDone = 0;
    TkCtrlStep();
    Atel_TkCtrlHookStub(1);
#ifdef FFX_TARGET_SEP28
    if (TkIsDebug() && TkGetSoundSyncVFlag2()) {
        TkDebugUpdateSound();
        TkClearSoundSyncVFlag2();
    }
#endif
    TkSndUpdate2();
}

void TkVU1SyncPath(void)
{
    TkGsSyncPath(0, 0);
}

void TkVU1SendChain(void *chain)
{
    DmaChannel *channel;

    TkVU1SyncPath();
    FlushCache(0);
    SYNC();
    SYNC_P();
    channel = sceDmaGetChan(1);
    channel->chcr.word |= 0x40; /* TTE: transfer the tags too */
    sceDmaSend(channel, chain);
}

void TkSendVU1ChainIfRequested(void)
{
    void *chain;

    func_0014E7F8();
    chain = func_2065BA8(0, 0, 0);
    if (TkGetVU1ChainRequest()) {
        TkVU1SendChain(chain);
        TkGsSyncPath(0, 0);
    }
    TkSetVU1ChainRequest(0);
}

void TkDrawNoTrans(void)
{
    AtelDrawNoTrans();
    TkSndUpdate2();
}

int TkGsSyncPath(int mode, u16 timeout)
{
    return sceGsSyncPath(mode, timeout);
}

void TkDrawDebug(void) {
#ifdef FFX_TARGET_SEP28
    if (TkIsDebug()) {
        if (TkGetSoundSyncVFlag2()) {
            TkDebugUpdateSound();
            TkClearSoundSyncVFlag2();
        }
        TkDebugSelectPage(0);
        TkDebugDrawPage(0);
        TkDebugSelectPage(1);
        TkDebugDrawPage(1);
        TkDebugEndDraw();
        if (TkGetVU1ChainRequest()) {
            TkVU1SendChain(TkDebugGetChain());
            TkGsSyncPath(0, 0);
        }
        TkSendVU1ChainIfRequested();
    }
#endif
}

void AtelDrawSemiTrans_thunk(void)
{
    AtelDrawSemiTrans();
}

void func_00125018(void) {
}

void func_00125020(void) {
}

void TkInitPadAndEventJump(void)
{
    TkInitPadStub();
    Pad_InitWorks();
    TkJumpToResumeEvent();
    g_TkCtrlStepDone = 1;
}

void Pad_InitWorks_thunk(void)
{
    Pad_InitWorks();
}

void TkInitPadWorksAndEventJump(void)
{
    Pad_InitWorks_thunk();
    TkInitPadAndEventJump();
}

#if defined(FFX_TARGET_EUDEMO) || defined(FFX_TARGET_EUBETA) || defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
#define TK_DEMO_DISC
void TkLaunchDemoDisc(int mode);
#endif

void TkRemove(void)
{
    AtelRemoveTotal();
    func_002D9188();
    Pad_PortClose(-1, 0);
    TkTermThreads();
    if (TkIsDebug()) {
        func_2064640();
    }
    scePadEnd();
#ifdef FFX_TARGET_SEP28
    if (TkIsDebug()) {
        printf(g_TkMsgDisableFont);
        TkDisableDebugFont();
        printf(g_TkMsgDisableFontDone);
    }
#endif
    TkChangeOwnPriority(0);
    TOTermNop();
#ifdef TK_DEMO_DISC
    TkLaunchDemoDisc(1);
#endif
}

void *TkCdReadWithMalloc(int group, int file)
{
    SysVt *cd = GetCD();
    u8 *buffer;

    cd->selectGroup(group);
    buffer = TkMalloc(cd->fileSize(file));
    buffer[0] = 0;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    FlushCache(0);
    cd->readFile(file, buffer, 0, 0);
    cd->sync(0);
    return buffer;
}

void *TkCdReadWithMallocWithMessage(int group, int file)
{
    SysVt *cd = GetCD();
    u8 *buffer;
    int size;

    cd->selectGroup(group);
    size = cd->fileSize(file);
    AtelPs2DebugString(g_TkCdReadMsgEventMalloc);
    buffer = TkMalloc(size);
    AtelPs2DebugString(g_TkCdReadMsgEventMallocDone);
    buffer[0] = 0;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    FlushCache(0);
    AtelPs2DebugString(g_TkCdReadMsgEventRead);
    cd->readFile(file, buffer, 0, 0);
    AtelPs2DebugString(g_TkCdReadMsgEventReadSync);
    cd->sync(0);
    FlushCache(0);
    return buffer;
}

void TkCdRead(s32 group, s32 file, void *buffer)
{
    SysVt *cd;

    cd = GetCD();
    cd->selectGroup(group);
    cd->fileSize(file);
    FlushCache(0);
    cd->readFile(file, buffer, 0, 0);
    cd->sync(0);
    FlushCache(0);
}

void TkCdReadNB(int group, int file, void *dest)
{
    SysVt *cd;

    TK_TRACE(g_TkMsgReadNB, group, file, dest);
    cd = GetCD();

    cd->selectGroup(group);
    FlushCache(0);
    cd->readFile(file, dest, 0, 0);
}

int TkCdReadSync(int mode)
{
    return GetCD()->sync(mode);
}

void *TkCdReadWithMalloc2(int group, int file, int minimum)
{
    SysVt *cd = GetCD();
    int size;
    u8 *buffer;

    cd->selectGroup(group);
    size = cd->fileSize(file);
    buffer = TkMalloc(size >= minimum ? size : minimum);
    buffer[0] = 0;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    FlushCache(0);
    cd->readFile(file, buffer, 0, 0);
    cd->sync(0);
    FlushCache(0);
    return buffer;
}

s32 TkCdSize(int group, int file)
{
    SysVt *cd = GetCD();

    cd->selectGroup(group);
    return cd->fileSize(file);
}

#ifdef FFX_TARGET_SEP28
extern char g_TkMsgMapLoaded[];
#endif

void TkLoadMapInfo(void)
{
    g_TkMapInfo = TkCdReadWithMalloc(FILE_GROUP_SYSTEM, SYSTEM_FILE_MAP_INFO);
#ifdef FFX_TARGET_SEP28
    printf(g_TkMsgMapLoaded);
#endif
}

#ifdef FFX_MSG_EARLY
extern char g_TkInitEmpty[];
extern char g_TkMsgFontLoaded[];
void MsDebugInfoRead(void);

void TkLoadFont(void)
{
    void *font = TkCdReadWithMalloc(FILE_GROUP_SYSTEM, SYSTEM_FILE_FONT);

#ifdef FFX_TARGET_SEP28
    printf(g_TkMsgFontLoaded);
#endif
    TOFTCTransfer(font);
    TkFree(font);
}

void TkInitMessage(int cont, const char *tag, char *fmt)
{
#ifdef FFX_TARGET_SEP28
    if (TkGetFFXCofingAdrs()->assertOn != 0) {
        yiAssert(cont, (char *)tag, fmt);
    }
#endif
}

#define TK_INIT_MSG(msg) TkInitMessage(1, msg, g_TkInitEmpty)
#else
void TkLoadFont(void) {
}

void TkConfig_SetByteC(s32 v)
{
    TkGetFFXCofingAdrs()->assertOn = v;
}

void TkResetCycleCounter(void)
{
    g_TkCycleCounter = 0;
}

void TkStepCycleCounter(void)
{
    g_TkCycleStepCount++;
    if (g_TkCycleCounter < 0x14C) {
        g_TkCycleCounter += 0x14;
    } else {
        g_TkCycleCounter = 0;
    }
}

void TkPrintMsgStub(const char *msg) {
}

#define TK_INIT_MSG(msg) TkPrintMsgStub(msg)
#endif

void TkLoadStreamDVDPosTable(void)
{
    if (g_SndStreamDVDPosTable != 0) {
        TkFree(g_SndStreamDVDPosTable);
    }
    g_SndStreamDVDPosTable = TkCdReadWithMalloc2(FILE_GROUP_STREAM_TABLE, 0, 0x8000);
}

void TkInitWork(void)
{
    SaveData *save;

#ifndef FFX_MSG_EARLY
    TkResetCycleCounter();
    g_TkCycleStepCount = 0;
#endif
    TkInitWorkStub();
    TkInitControlerWork();
    TkInitSyncV();
    g_TkDebugMenuStatus = 1;
    g_TkOutputEncount = 0;
    g_SndStreamDVDPosTable = 0;
    TkSetHddErrorFlag(0);
    TkSetEventNewGame(0);
    TkSetVU1ChainRequest(0);
    save = TkGetSaveEventAddress();
    save->control10.flags = (save->control10.flags | SAVE_ENCOUNTERS) & ~SAVE_DUMMY_ENCOUNTERS;
}

typedef struct {
    const u8 *lines[3];
} TkDiscInfo;

extern TkDiscInfo g_TkDemoDiscInfo;
extern const char g_TkDiscInfoDebugFmt0[];
extern const char g_TkDiscInfoDebugFmt1[];
extern const char g_TkDiscInfoDebugFmt2[];
void file_offset_get(const u8 **src);
void CdSetInitStandbyFlag(int a);
void sa_cd_callback_init(int a);

void TkInitStartMap(void)
{
#ifndef FFX_TARGET_JP
#ifdef FFX_TARGET_SEP28
    printf(g_TkMsgInitCallback, 0);
#elif defined(FFX_MSG_EARLY)
    MsDebugInfoRead();
#endif
    if (TkGetTGS() != 0) {
        TkDiscInfo info = g_TkDemoDiscInfo;

        if (g_FFXPcFlag == 0) {
            printf(g_TkDiscInfoDebugFmt0, info.lines[0]);
            printf(g_TkDiscInfoDebugFmt1, info.lines[1]);
            printf(g_TkDiscInfoDebugFmt2, info.lines[2]);
            file_offset_get(info.lines);
        }
    }
#ifndef FFX_MSG_EARLY
    CdSetInitStandbyFlag(0);
#endif
#endif
    sa_cd_callback_init(0);
    TK_TRACE(g_TkMsgInitCallbackDone);
    TkSetStartMapIndex(0x17, 0);
    TkSetLocalStartMapIndex(0x17, 0);
    g_TkMapInfo = 0;
#ifdef FFX_TARGET_SEP28
    if (TkIsDebug()) {
        printf(g_TkMsgInitStartMap);
        TkLoadStartMapFile();
    }
#endif
}

void TkInitScene_SendShoutStream(void)
{
    int size;
    void *buffer;

    TK_INIT_MSG(g_TkMsgShout1);
    TK_TRACE(g_TkMsgReadShout);
    size = TkCdSize(FILE_GROUP_SYSTEM, SYSTEM_FILE_SHOUT);
    buffer = TkCdReadWithMalloc(FILE_GROUP_SYSTEM, SYSTEM_FILE_SHOUT);
    TK_INIT_MSG(g_TkMsgShout2);
    TK_TRACE(g_TkMsgShoutFile, buffer, size);
    SndStandbyShoutStream(buffer, size);
    TK_INIT_MSG(g_TkMsgShout3);
    SndDataSendSync(1);
    if (buffer != 0)
    {
        TkFree(buffer);
    }
    TK_TRACE(g_TkMsgReadShoutDone);
    TK_INIT_MSG(g_TkMsgShout4);
}

void TkInitScene_LoadBattleMusicHeader(void)
{
    s32 size;

    TK_INIT_MSG(g_TkMsgBattleMusic1);
    TK_TRACE(g_TkMsgReadBattle);
    size = TkCdSize(FILE_GROUP_BATTLE_MUSIC, 0x10);
#ifdef FFX_TARGET_SEP28
    printf(g_TkMsgBattleMusicSize, size);
    if (size > 0x7FFF) {
        printf(g_TkMsgBattleMusicTooLarge);
    }
#endif
    TK_INIT_MSG(g_TkMsgBattleMusic2);
    TkCdRead(FILE_GROUP_BATTLE_MUSIC, 0x10, TkGetBattleMusicBuffer());
    g_TkSqsMusicHeaderSize = size;
    TK_TRACE(g_TkMsgReadBattleDone);
}

void TkInitScene_LoadShoutStream(void)
{
    SqsSeBlockHeader *buffer;

    TK_INIT_MSG(g_TkMsgSndSaveInit);
    TkCdSize(FILE_GROUP_SYSTEM, SYSTEM_FILE_SOUND_BLOCK);
    buffer = TkCdReadWithMalloc(FILE_GROUP_SYSTEM, SYSTEM_FILE_SOUND_BLOCK);
    TK_INIT_MSG(g_TkMsgSndBlock);
    SqsSeBlockDataSend(buffer);
    TK_INIT_MSG(g_TkMsgSndBlock1);
    SndDataSendSync(1);
    SqsReportStandbyStatus(1);
    TK_INIT_MSG(g_TkMsgSendSyncDone);
    TkFree(buffer);
}

#define SE_BLOCK_WAVE_COUNT 0x62

void TkInitScene_SndSaveStandby(void)
{
    int i;

    TK_INIT_MSG(g_TkMsgSndSaveStb);
    TK_TRACE(g_TkMsgInitSoundSave);
    for (i = 0; i < SE_BLOCK_WAVE_COUNT; i++) {
        SqsSeBlockWaveLoad(i, 1);
        SqsReportStandbyStatus(1);
    }
    TK_INIT_MSG(g_TkMsgSndSaveStbDone);
    TK_TRACE(g_TkMsgInitSoundSaveDone);
}

extern const char g_TkMsgInitWaveInfoReadFile[];
extern const char g_TkMsgInitWaveRegistWave[];
extern const char g_TkMsgInitWaveTransToIop[];
extern const char g_TkMsgInitWaveTransDone[];
extern const char g_TkMsgMusicInfoReadFile[];
extern const char g_TkMsgMusicInfoTransToIop[];
extern const char g_TkMsgMusicInfoTransDone[];

static inline void tkLoadOptionalBuffer(int group, int load, void **buf, int *size)
{
    if (load) {
        *buf = TkCdReadWithMalloc(group, 1);
        *size = TkCdSize(group, 1);
    } else {
        *buf = 0;
        *size = 0;
    }
}

void TkSqsLoadWaveInfo(int load)
{
    void *buf;
    int size;
    SysVt *cd;
    int sector;

    if (g_FFXPcFlag == 0) {
        TK_INIT_MSG(g_TkMsgInitWaveInfoReadFile);
        tkLoadOptionalBuffer(FILE_GROUP_WAVE, load, &buf, &size);
        TK_INIT_MSG(g_TkMsgInitWaveRegistWave);
        cd = GetCD();
        cd->selectGroup(FILE_GROUP_WAVE);
        sector = cd->fileSector(0);
        TK_TRACE(g_TkMsgWaveSector, sector);
        TK_INIT_MSG(g_TkMsgInitWaveTransToIop);
        SqsInitWaveInfo(buf, size, sector);
        TK_INIT_MSG(g_TkMsgInitWaveTransDone);
        if (buf != 0) {
            TkFree(buf);
        }
    }
}

void TkSqsLoadInfo(int load)
{
    void *buf;
    int size;
    SysVt *cd;
    int sector;

    if (g_FFXPcFlag == 0) {
        TK_INIT_MSG(g_TkMsgMusicInfoReadFile);
        tkLoadOptionalBuffer(FILE_GROUP_MUSIC, load, &buf, &size);
        cd = GetCD();
        cd->selectGroup(FILE_GROUP_MUSIC);
        sector = cd->fileSector(0);
        TK_TRACE(g_TkMsgMusicSector, sector);
        TK_INIT_MSG(g_TkMsgMusicInfoTransToIop);
        SqsInitMusicInfo(buf, size, sector);
        TK_INIT_MSG(g_TkMsgMusicInfoTransDone);
        if (buf != 0) {
            TkFree(buf);
        }
    }
}

void TkInitSoundData(void)
{
    TK_INIT_MSG(g_TkMsgSndInit);
    SndInitWork();
    TK_INIT_MSG(g_TkMsgWaveInfo);
    TkSqsLoadWaveInfo(1);
    TK_INIT_MSG(g_TkMsgWaveWithSet);
    SndSortCommonWaveWithSet(0);
    TK_INIT_MSG(g_TkMsgSoundSave);
    TkInitScene_LoadShoutStream();
    TK_INIT_MSG(g_TkMsgSoundSave2);
    TkInitScene_SndSaveStandby();
    TK_INIT_MSG(g_TkMsgMusicInfo);
    TkSqsLoadInfo(1);
    TK_INIT_MSG(g_TkMsgShout);
    TkInitScene_SendShoutStream();
    TK_INIT_MSG(g_TkMsgBattle);
    TkInitScene_LoadBattleMusicHeader();
}

void TkRefreshHDDMode(void)
{
    char *path = g_TkHddModeEmptyString;
    TK_TRACE(g_TkMsgInitWaveHdd);

    if (g_HddMode) {
        path = get_hdd_name(FILE_GROUP_WAVE);
    }
    TK_TRACE(g_TkMsgWaveFilename, path);
    SqsInitWaveInfoHdd(path);
    TK_TRACE(g_TkMsgInitWaveHddDone);
    path = g_TkHddModeEmptyString;
    TK_TRACE(g_TkMsgInitMusicHdd);
    if (g_HddMode) {
        path = get_hdd_name(FILE_GROUP_MUSIC);
    }
    TK_TRACE(g_TkMsgMusicFilename, path);
    SqsInitMusicInfoHdd(path);
    TK_TRACE(g_TkMsgInitMusicHddDone);
}

void TkSqsLoadWaveInfoNoRead(void)
{
    TkSqsLoadWaveInfo(0);
}

void TkSqsLoadWaveInfoNoRead_thunk(void)
{
    TkSqsLoadWaveInfoNoRead();
}

void AtelInitSaveWork(void);
int TkGetAsiaMode(void);

void TkInitSaveWork(void)
{
    SaveData *save;
    int i;

    TK_TRACE(g_TkMsgInitSave);
    save = TkGetSaveEventAddress();

    save->location.eventId = 0;
    save->location.entry = 0;
    save->location.map = 0xFFFF;
    save->location.previousEventId = 0;
    save->location.previousMap = 0xFFFF;
    save->location.previousEntry = 0;
    save->location.area = 0;
    save->control10.b.hi = 0;
    save->control10.b.encounters = 1;
    save->control10.b.dummyEncounters = 0;
    save->w14 = 0;
    save->scriptFlags[0] = 0;
    save->scriptFlags[1] = 0;
    save->hideShadows = 0;
    save->xD3 = 0;
    save->areaOverride = 0;
    save->hasAreaOverride = 0;
    save->waterBattleEffect = 0;
    for (i = 0; i < 0x38; i++) {
        save->words10C[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        save->loveParams[i] = 0;
    }
    for (i = 0; i < 20; i++) {
        save->loveEventBits[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        save->orderAC[i] = i;
    }
    save->restoreEvent = 0;
    save->resume.entry = 0;
    save->resume.eventId = 0;
    save->itemMap.x = 0;
    save->itemMap.y = 0;
    save->partyBackup.valid = 0;
    save->partyBackup.members[0] = 0xFF;
    save->partyBackup.members[1] = 0xFF;
    save->partyBackup.members[2] = 0xFF;
    save->lastBattleResult = BTL_RESULT_VICTORY;
    save->partyBackup.joinedMask = 0;
    save->effectMode = 0;
    save->mapHasWater = 0;
    save->newGame = 0;
    save->battleEnd = 0;
    save->dispatchAllBattleEndSignals = 0;
    save->sphereMonitor = 0;
    save->textEC[0] = 0;
    AtelInitSaveWork();
    TkRefreshSoundMode();
#ifndef FFX_MSG_LEGACY
    if (TkGetAsiaMode() != 0) {
        MsSetSaveConfigEnglish(1);
    }
#endif
}

/* An ease-out curve in steps of 1/64; 0x1000 is 1. */
#define EASE_ONE 0x1000

u16 Math_ExpEaseLookup(s32 t)
{
    return g_MathExpEaseTable[t / 64];
}

int Math_ExpEaseLookupReverse(int t)
{
    return g_MathExpEaseTable[(EASE_ONE - t) / 64];
}

void Math_InitExpEaseTable(void)
{
    u16 *entry = g_MathExpEaseTable;
    int value;
    int i;

    entry += 64;
    value = EASE_ONE;
    *entry = value;
    for (i = 0; i < 64; i++) {
        entry--;
        *entry = value;
        value = (value * 9) / 10;
    }
    entry--;
    *entry = 0;
}

void TkLoadVibrate(void)
{
    TK_TRACE(g_TkMsgLoadVibrate);
    TkCdRead(FILE_GROUP_SYSTEM, SYSTEM_FILE_VIBRATION, &g_TkCommonVibrate);
}

void TkLoadVibrate_thunk(void)
{
    TkLoadVibrate();
}

extern char g_TkMsgMapInfo[], g_TkMsgToInit[], g_TkMsgAtelInit[], g_TkMsgEvJmp[], g_SndProjectBasePathUs[];
extern char g_TkMsgInitSound[], g_TkMsgInitVoice[], g_TkMsgHdd[], g_TkMsgVibrate[], g_TkMsgAbMap[], g_TkMsgMenuIcon[], g_TkMsgTkInitDone[];
int func_20645E0(void);
void TkInitDeci2(void);
void TkInitThreads(void);
void TkInitMc(void);
void printf_cut(void);
void TOInit(void);
void AtelInitTotal(void);
void eiAbmLoad(void);

#ifdef TK_DEMO_DISC
extern char g_TkMsgMemset[], g_TkMsgMemsetDone[], g_TkVideoModeFmt[];
#endif

void TkInit(void)
{
    FfxConfig *config;
    SysVt *cd;
    int i;
    int lang;

    TkChangeOwnPriority(0x20);
    TK_TRACE(g_TkMsgInit);
    TK_TRACE(g_TkMsgInitStart);
    TkInitWork();
    TK_TRACE(g_TkMsgInitWorkDone);
    if (TkIsDebug() != 0) {
#ifdef FFX_TARGET_SEP28
        int result = func_20645E0();
        printf(g_TkMsgDeci2Result, result);
#else
        func_20645E0();
#endif
        TkInitDeci2();
    }
    TkInitThreads();
    TkInitPadAndEventJump();
    TkOpenControler(0, 0);
    TkOpenControler(1, 0);
    TK_TRACE(g_TkMsgReadControllerDone);
    TkInitMc();
#ifndef FFX_TARGET_JP
    TkSyncV(2);
#endif
#ifdef TK_DEMO_DISC
    printf(g_TkMsgMemset);
#endif
    memset(TkGetFFXCofingAdrs(), 0, 0x40);
#ifdef TK_DEMO_DISC
    printf(g_TkMsgMemsetDone);
#endif
    {
        FfxConfig *config = TkGetFFXCofingAdrs();
        u8 hdd = g_HddMode;

        config->movie = 1;
        config->boot = hdd;
        config->thread = 1;
        for (i = 0; i < 8; i++) {
            config->discOnlyGroups[i] = 0;
        }
        config->discOnlyGroups[DISC_ONLY_BYTE(1)] |= DISC_ONLY_BIT(1);
        config->discOnlyGroups[DISC_ONLY_BYTE(0x15)] |= DISC_ONLY_BIT(0x15);
        config->discOnlyGroups[DISC_ONLY_BYTE(0x31)] |= DISC_ONLY_BIT(0x31);
        config->discOnlyGroups[DISC_ONLY_BYTE(FILE_GROUP_STREAM_TABLE)] |=
            DISC_ONLY_BIT(FILE_GROUP_STREAM_TABLE) | DISC_ONLY_BIT(0x1B);
    }
#ifdef FFX_TARGET_SEP28
    if (!TkGetTGS()) {
        printf(g_TkMsgReadConfig);
        TkReadConfig(g_TkConfigName, TkGetFFXCofingAdrs(), 0x40);
        printf(g_TkMsgReadConfigDone);
    }
#endif
    {
        FfxConfig *config = TkGetFFXCofingAdrs();
#ifdef FFX_TARGET_SEP28
        printf_init_over(config->print);
        printf(g_TkMsgConfigRule);
        printf(g_TkMsgConfigPrint, config->print);
        printf(g_TkMsgConfigCd, config->cd);
        printf(g_TkMsgConfigMovie, config->movie);
        printf(g_TkMsgConfigDvd, config->dvd);
        printf(g_TkMsgConfigMenu, config->menu);
        printf(g_TkMsgConfigAssert, config->assertOn);
        printf(g_TkMsgConfigMute, config->mute);
        printf(g_TkMsgConfigBoot, config->boot);
        printf(g_TkMsgConfigThread, config->thread);
        printf(g_TkMsgConfigRule);
#endif
        SndClearMusicMute(config->mute);
        g_HddMode = config->boot;
    }
    TkInitStartMap();
    read_thread_init();
#ifndef FFX_TARGET_SEP28
    if (g_FFXPcFlag == 0) {
        printf_cut();
    }
#endif
    cd = GetCD();
    config = TkGetFFXCofingAdrs();
    cd->setSpindle(config->cd);
    cd->setStreamSpindle(config->movie);
    TK_INIT_MSG(g_TkMsgMapInfo);
    TkLoadMapInfo();
    TK_INIT_MSG(g_TkMsgToInit);
    TK_TRACE(g_TkMsgToStart);
    TOInit();
    TK_TRACE(g_TkMsgToDone);
    TkLoadFont();
#ifdef FFX_TARGET_SEP28
    printf(g_TkMsgReadFont);
    if (TkIsDebug()) {
        printf(g_TkMsgEnableFont);
        TkEnableDebugFont();
        printf(g_TkMsgEnableFontDone);
    }
#endif
    TK_INIT_MSG(g_TkMsgAtelInit);
    TK_TRACE(g_TkMsgAtelStart);
    AtelInitTotal();
    TK_TRACE(g_TkMsgAtelDone);
    TK_INIT_MSG(g_TkMsgEvJmp);
    Math_InitExpEaseTable();
#ifndef FFX_TARGET_JP
    lang = FFXGetLang();
    if (lang < 7) {
        if (lang > 0) {
            SsSetProjectBase(g_SndProjectBasePathUs);
        }
    }
    switch (FFXGetVideoMode()) {
    case 0:
        SndSetCycleMode(0);
        break;
    case 1:
        SndSetCycleMode(1);
        break;
    }
#endif
    TK_INIT_MSG(g_TkMsgInitSound);
    TkInitSoundData();
    TK_INIT_MSG(g_TkMsgInitVoice);
    TkLoadStreamDVDPosTable();
    TK_INIT_MSG(g_TkMsgHdd);
    TkRefreshHDDMode();
    TK_INIT_MSG(g_TkMsgVibrate);
    TkLoadVibrate_thunk();
    TK_INIT_MSG(g_TkMsgAbMap);
    eiAbmLoad();
    TK_INIT_MSG(g_TkMsgMenuIcon);
    TkInitMenuIconNop();
#ifndef FFX_TARGET_JP
    TkStoreLang();
#ifdef TK_DEMO_DISC
    printf(g_TkVideoModeFmt, FFXGetVideoMode());
#else
    TK_INIT_MSG(g_TkMsgTkInitDone);
#endif
#endif
}

#ifndef FFX_PARTIAL_EE
char g_TkStartMapFilePath[] PAL_DATA("tk_start_map") = "/ffx/proj/event/startmap.txt";
u8 g_TkFirstCallFlag PAL_DATA("tk_first_call") = 1;
#endif
