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

u8 *TkGetFFXCofingAdrs(void)
{
    return g_TkFFXConfig;
}

void TkMsImportantSet(int a)
{
    MsImportantSet(a);
    if ((u32)(a - 0xA004) < 0x1A) {
        TOSetAlbhedFlg(a - 0xA004);
    }
}

void TkMsImportantClear(int i)
{
    MsImportantReset(i);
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
    return TkGetSaveEventAddress()->x2B;
}

void TkSetEventNewGame(int v)
{
    TkGetSaveEventAddress()->x2B = v;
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
    s32 n = (size + 0x7FF) / 0x800 * 0x800;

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

void TkSetStartMapIndex(s32 a, s32 b)
{
    g_TkStartMapId = a;
    g_TkStartMapEventIndex = b;
}

void TkSetLocalStartMapIndex(s32 a, s32 b)
{
    g_TkLocalStartMapId = a;
    g_TkLocalStartMapEventIndex = b;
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

void TkParseStartMapText(u8 *s)
{
    char name[0x200];
    char tok[0x1000];
    char *p = tok;
    int active = 1;
    int val1 = -1;
    int val2 = 0;
    int col = 0;

    name[0] = '\0';
    TK_TRACE(g_TkMsgParseStartMap);
    if (Sg_GetUserName() == 0) {
        return;
    }
    TK_TRACE(g_TkMsgUserName, Sg_GetUserName());
    while (1) {
        u8 c = *s++;

        if (c == '\t' || c == ' ' || c == '\r' || c == '\n' || c == 0x1A || c == '\0') {
            if (p != tok) {
                *p = '\0';
                switch (col) {
                case 0:
                    strcpy(name, tok);
                    break;
                case 1:
                    val1 = atoi(tok);
                    break;
                case 2:
                    val2 = atoi(tok);
                    break;
                }
                col++;
            }
            p = tok;
            tok[0] = '\0';
            if (c == '\r' || c == '\n' || c == 0x1A || c == '\0') {
                if (active) {
                    if (strcmp(name, Sg_GetUserName()) == 0) {
                        if (val1 >= 0) {
                            TkSetLocalStartMapIndex(val1, val2);
                        }
                    }
                }
                active = 1;
                val2 = 0;
                val1 = -1;
                col = 0;
                p = tok;
                if (c == 0x1A) {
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

void TkSetEventJumpMapNo(int a, int b)
{
    SaveData *r = TkGetSaveEventAddress();

    r->location.previousMap = r->location.map;
    r->location.previousMapParam = r->location.mapParam;
    if (r->restoreEvent) {
        TkRestoreEventJumpPrev(r);
    }
    r->location.mapParam = b;
    r->location.map = a;
    r->restoreEvent = 0;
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

void TkSetEventJump(int a, int b)
{
    SaveData *r = TkGetSaveEventAddress();
    int old_a = a;

    if (old_a < 0) {
        b = r->resume.entry;
        a = r->resume.eventId;
        r->resume.entry = 0;
    }
    r->location.previousEntry = r->location.entry;
    r->location.previousEventId = r->location.eventId;
    r->location.eventId = a;
    r->location.entry = b;
    if (old_a < 0) {
        TkRestoreEventJumpMapIndex(r);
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

void TkSetupScene(int v)
{
    MsCameraInit();
    TOAllCloseMessageWindow();
    TOInitSceneMessageWindow();
    TK_TRACE(g_TkMsgInitScene, v);
    TkRemoveScene();
    TK_TRACE(g_TkMsgSetupEvent);
    AtelEventSetUp(v);
    g_TkEventJumpRequest = 0;
    g_TkSceneActive = 1;
    g_TkEventJumpDelay = 0;
    g_TkEncountCounterEventStart = MsGetSaveBattleCount();
}

void func_00124E70(void)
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
    func_00124E70();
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
    DmaChannel *p;

    TkVU1SyncPath();
    FlushCache(0);
    SYNC();
    SYNC_P();
    p = sceDmaGetChan(1);
    p->chcr.word |= 0x40;
    sceDmaSend(p, chain);
}

void TkSendVU1ChainIfRequested(void)
{
    void *r;

    func_0014E7F8();
    r = func_2065BA8(0, 0, 0);
    if (TkGetVU1ChainRequest()) {
        TkVU1SendChain(r);
        TkGsSyncPath(0, 0);
    }
    TkSetVU1ChainRequest(0);
}

void TkDrawNoTrans(void)
{
    AtelDrawNoTrans();
    TkSndUpdate2();
}

int TkGsSyncPath(int a, u16 b)
{
    return sceGsSyncPath(a, b);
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

void func_00125068(void)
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

void *TkCdReadWithMalloc(int a, int b)
{
    SysVt *api = GetCD();
    u8 *buffer;

    api->selectGroup(a);
    buffer = TkMalloc(api->fileSize(b));
    buffer[0] = 0;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    FlushCache(0);
    api->readFile(b, buffer, 0, 0);
    api->sync(0);
    return buffer;
}

void *TkCdReadWithMallocWithMessage(int a, int b)
{
    SysVt *api = GetCD();
    u8 *buffer;
    int size;

    api->selectGroup(a);
    size = api->fileSize(b);
    AtelPs2DebugString(g_TkCdReadMsgEventMalloc);
    buffer = TkMalloc(size);
    AtelPs2DebugString(g_TkCdReadMsgEventMallocDone);
    buffer[0] = 0;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    FlushCache(0);
    AtelPs2DebugString(g_TkCdReadMsgEventRead);
    api->readFile(b, buffer, 0, 0);
    AtelPs2DebugString(g_TkCdReadMsgEventReadSync);
    api->sync(0);
    FlushCache(0);
    return buffer;
}

void TkCdRead(s32 a, s32 b, void *buffer)
{
    SysVt *api;

    api = GetCD();
    api->selectGroup(a);
    api->fileSize(b);
    FlushCache(0);
    api->readFile(b, buffer, 0, 0);
    api->sync(0);
    FlushCache(0);
}

void TkCdReadNB(int group, int file, void *dest)
{
    SysVt *vt;

    TK_TRACE(g_TkMsgReadNB, group, file, dest);
    vt = GetCD();

    vt->selectGroup(group);
    FlushCache(0);
    vt->readFile(file, dest, 0, 0);
}

int TkCdReadSync(int v)
{
    return GetCD()->sync(v);
}

void *TkCdReadWithMalloc2(int a, int b, int minimum)
{
    SysVt *api = GetCD();
    int size;
    u8 *buffer;

    api->selectGroup(a);
    size = api->fileSize(b);
    buffer = TkMalloc(size >= minimum ? size : minimum);
    buffer[0] = 0;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    FlushCache(0);
    api->readFile(b, buffer, 0, 0);
    api->sync(0);
    FlushCache(0);
    return buffer;
}

s32 TkCdSize(int a, int b)
{
    SysVt *vt = GetCD();

    vt->selectGroup(a);
    return vt->fileSize(b);
}

#ifdef FFX_TARGET_SEP28
extern char g_TkMsgMapLoaded[];
#endif

void TkLoadMapInfo(void)
{
    g_TkMapInfo = TkCdReadWithMalloc(0x18, 4);
#ifdef FFX_TARGET_SEP28
    printf(g_TkMsgMapLoaded);
#endif
}

#ifdef FFX_MSG_EARLY
extern char g_TkInitEmpty[];
extern char g_TkMsgFontLoaded[];
void MsDebugInfoRead(void);

void func_001254E0(void)
{
    void *font = TkCdReadWithMalloc(0x18, 1);

#ifdef FFX_TARGET_SEP28
    printf(g_TkMsgFontLoaded);
#endif
    TOFTCTransfer(font);
    TkFree(font);
}

void TkInitMessage(int cont, const char *tag, char *fmt)
{
#ifdef FFX_TARGET_SEP28
    if (((s8 *)TkGetFFXCofingAdrs())[0xC] != 0) {
        yiAssert(cont, (char *)tag, fmt);
    }
#endif
}

#define TK_INIT_MSG(msg) TkInitMessage(1, msg, g_TkInitEmpty)
#else
void func_001254E0(void) {
}

void TkConfig_SetByteC(s32 v)
{
    TkGetFFXCofingAdrs()[0xC] = v;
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
    g_SndStreamDVDPosTable = TkCdReadWithMalloc2(0x19, 0, 0x8000);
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
    save->control10.flags = (save->control10.flags | 0x2000000) & ~0x4000000;
}

typedef struct {
    const u8 *a[3];
} DiscInfo125638;

extern DiscInfo125638 g_TkDemoDiscInfo;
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
        DiscInfo125638 info = g_TkDemoDiscInfo;

        if (g_FFXPcFlag == 0) {
            printf(g_TkDiscInfoDebugFmt0, info.a[0]);
            printf(g_TkDiscInfoDebugFmt1, info.a[1]);
            printf(g_TkDiscInfoDebugFmt2, info.a[2]);
            file_offset_get(info.a);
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
    size = TkCdSize(0x18, 5);
    buffer = TkCdReadWithMalloc(0x18, 5);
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
    s32 r;

    TK_INIT_MSG(g_TkMsgBattleMusic1);
    TK_TRACE(g_TkMsgReadBattle);
    r = TkCdSize(0x26, 0x10);
#ifdef FFX_TARGET_SEP28
    printf(g_TkMsgBattleMusicSize, r);
    if (r > 0x7FFF) {
        printf(g_TkMsgBattleMusicTooLarge);
    }
#endif
    TK_INIT_MSG(g_TkMsgBattleMusic2);
    TkCdRead(0x26, 0x10, TkGetBattleMusicBuffer());
    g_TkSqsMusicHeaderSize = r;
    TK_TRACE(g_TkMsgReadBattleDone);
}

void TkInitScene_LoadShoutStream(void)
{
    SqsSeBlockHeader *buffer;

    TK_INIT_MSG(g_TkMsgSndSaveInit);
    TkCdSize(0x18, 0);
    buffer = TkCdReadWithMalloc(0x18, 0);
    TK_INIT_MSG(g_TkMsgSndBlock);
    SqsSeBlockDataSend(buffer);
    TK_INIT_MSG(g_TkMsgSndBlock1);
    SndDataSendSync(1);
    SqsReportStandbyStatus(1);
    TK_INIT_MSG(g_TkMsgSendSyncDone);
    TkFree(buffer);
}

void TkInitScene_SndSaveStandby(void)
{
    int i;

    TK_INIT_MSG(g_TkMsgSndSaveStb);
    TK_TRACE(g_TkMsgInitSoundSave);
    for (i = 0; i < 0x62; i++) {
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

static inline void tkLoadOptionalBuffer(int id, int load, void **buf, int *size)
{
    if (load) {
        *buf = TkCdReadWithMalloc(id, 1);
        *size = TkCdSize(id, 1);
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
    int addr;

    if (g_FFXPcFlag == 0) {
        TK_INIT_MSG(g_TkMsgInitWaveInfoReadFile);
        tkLoadOptionalBuffer(0x2C, load, &buf, &size);
        TK_INIT_MSG(g_TkMsgInitWaveRegistWave);
        cd = GetCD();
        cd->selectGroup(0x2C);
        addr = cd->fileSector(0);
        TK_TRACE(g_TkMsgWaveSector, addr);
        TK_INIT_MSG(g_TkMsgInitWaveTransToIop);
        SqsInitWaveInfo(buf, size, addr);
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
    int addr;

    if (g_FFXPcFlag == 0) {
        TK_INIT_MSG(g_TkMsgMusicInfoReadFile);
        tkLoadOptionalBuffer(0x2D, load, &buf, &size);
        cd = GetCD();
        cd->selectGroup(0x2D);
        addr = cd->fileSector(0);
        TK_TRACE(g_TkMsgMusicSector, addr);
        TK_INIT_MSG(g_TkMsgMusicInfoTransToIop);
        SqsInitMusicInfo(buf, size, addr);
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
    char *s = g_TkHddModeEmptyString;
    TK_TRACE(g_TkMsgInitWaveHdd);

    if (g_HddMode) {
        s = get_hdd_name(0x2C);
    }
    TK_TRACE(g_TkMsgWaveFilename, s);
    SqsInitWaveInfoHdd(s);
    TK_TRACE(g_TkMsgInitWaveHddDone);
    s = g_TkHddModeEmptyString;
    TK_TRACE(g_TkMsgInitMusicHdd);
    if (g_HddMode) {
        s = get_hdd_name(0x2D);
    }
    TK_TRACE(g_TkMsgMusicFilename, s);
    SqsInitMusicInfoHdd(s);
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
    SaveData *s;
    int i;

    TK_TRACE(g_TkMsgInitSave);
    s = TkGetSaveEventAddress();

    s->location.eventId = 0;
    s->location.entry = 0;
    s->location.map = 0xFFFF;
    s->location.previousEventId = 0;
    s->location.previousMap = 0xFFFF;
    s->location.previousEntry = 0;
    s->location.area = 0;
    s->control10.b.hi = 0;
    s->control10.b.b25 = 1;
    s->control10.b.b26 = 0;
    s->w14 = 0;
    s->scriptFlags[0] = 0;
    s->scriptFlags[1] = 0;
    s->xD2 = 0;
    s->xD3 = 0;
    s->areaOverride = 0;
    s->hasAreaOverride = 0;
    s->waterBattleEffect = 0;
    for (i = 0; i < 0x38; i++) {
        s->words10C[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        s->loveParams[i] = 0;
    }
    for (i = 0; i < 20; i++) {
        s->loveEventBits[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        s->orderAC[i] = i;
    }
    s->restoreEvent = 0;
    s->resume.entry = 0;
    s->resume.eventId = 0;
    s->itemMap.x = 0;
    s->itemMap.y = 0;
    s->partyBackup.valid = 0;
    s->partyBackup.members[0] = 0xFF;
    s->partyBackup.members[1] = 0xFF;
    s->partyBackup.members[2] = 0xFF;
    s->lastBattleResult = BTL_RESULT_VICTORY;
    s->partyBackup.joinedMask = 0;
    s->effectMode = 0;
    s->x29 = 0;
    s->x2B = 0;
    s->battleEnd = 0;
    s->dispatchAllBattleEndSignals = 0;
    s->sphereMonitor = 0;
    s->textEC[0] = 0;
    AtelInitSaveWork();
    TkRefreshSoundMode();
#ifndef FFX_MSG_LEGACY
    if (TkGetAsiaMode() != 0) {
        MsSetSaveConfigEnglish(1);
    }
#endif
}

u16 Math_ExpEaseLookup(s32 i)
{
    return g_MathExpEaseTable[i / 64];
}

int Math_ExpEaseLookupReverse(int a)
{
    return g_MathExpEaseTable[(0x1000 - a) / 64];
}

void Math_InitExpEaseTable(void)
{
    u16 *p = g_MathExpEaseTable;
    int v;
    int i;

    p += 64;
    v = 0x1000;
    *p = v;
    for (i = 0; i < 64; i++) {
        p--;
        *p = v;
        v = (v * 9) / 10;
    }
    p--;
    *p = 0;
}

void TkLoadVibrate(void)
{
    TK_TRACE(g_TkMsgLoadVibrate);
    TkCdRead(0x18, 8, &g_TkCommonVibrate);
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
    u8 *cfg;
    void *cd;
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
        u8 *c = TkGetFFXCofingAdrs();
        u8 hdd = g_HddMode;

        c[0xF] = 1;
        c[0xE] = hdd;
        c[0x10] = 1;
        for (i = 0; i < 8; i++) {
            c[0x11 + i] = 0;
        }
        c[0x11] |= 2;
        c[0x13] |= 0x20;
        c[0x17] |= 2;
        c[0x14] |= 0xA;
    }
#ifdef FFX_TARGET_SEP28
    if (!TkGetTGS()) {
        printf(g_TkMsgReadConfig);
        TkReadConfig(g_TkConfigName, TkGetFFXCofingAdrs(), 0x40);
        printf(g_TkMsgReadConfigDone);
    }
#endif
    {
        u8 *c = TkGetFFXCofingAdrs();
#ifdef FFX_TARGET_SEP28
        s8 *conf = (s8 *)c;

        printf_init_over(conf[8]);
        printf(g_TkMsgConfigRule);
        printf(g_TkMsgConfigPrint, conf[8]);
        printf(g_TkMsgConfigCd, conf[10]);
        printf(g_TkMsgConfigMovie, conf[15]);
        printf(g_TkMsgConfigDvd, conf[11]);
        printf(g_TkMsgConfigMenu, conf[9]);
        printf(g_TkMsgConfigAssert, conf[12]);
        printf(g_TkMsgConfigMute, conf[13]);
        printf(g_TkMsgConfigBoot, conf[14]);
        printf(g_TkMsgConfigThread, conf[16]);
        printf(g_TkMsgConfigRule);
#endif
        SndClearMusicMute((s8)c[0xD]);
        g_HddMode = c[0xE];
    }
    TkInitStartMap();
    read_thread_init();
#ifndef FFX_TARGET_SEP28
    if (g_FFXPcFlag == 0) {
        printf_cut();
    }
#endif
    cd = GetCD();
    cfg = TkGetFFXCofingAdrs();
    (*(void (**)(int))((u8 *)cd + 0x7C))((s8)cfg[0xA]);
    (*(void (**)(int))((u8 *)cd + 0x84))((s8)cfg[0xF]);
    TK_INIT_MSG(g_TkMsgMapInfo);
    TkLoadMapInfo();
    TK_INIT_MSG(g_TkMsgToInit);
    TK_TRACE(g_TkMsgToStart);
    TOInit();
    TK_TRACE(g_TkMsgToDone);
    func_001254E0();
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
