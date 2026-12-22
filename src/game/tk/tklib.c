/* tu_043 0x124440-0x126108: medium; tklib (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/atel_expansion.h"

int func_00124FE8(int a, u16 b);

void TkStoreLang(void)
{
    g_TkSavedLang = FFXGetLang();
}

u8 TkGetSavedLang(void)
{
    return g_TkSavedLang;
}

void func_00124478(u8 v)
{
    g_TkHddErrReported = v;
}

u8 func_00124488(void)
{
    return g_TkHddErrReported;
}

AtelRumbleBank *TkGetCommonVibrate(void)
{
    return &g_TkCommonVibrate;
}

void func_001244A8(u8 v)
{
    D_00567EB2 = v;
}

void func_001244B8(void)
{
    FFXGetAsiaMode();
}

u8 TkGetTGS(void)
{
    return D_00567EB2;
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

int func_00124530(void)
{
    u8 old = g_TkFirstCallFlag;
    g_TkFirstCallFlag = 0;
    return old;
}

u8 func_00124540(void)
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
    r->location.previousEventId = r->snapshot.previousEventId;
    r->location.previousEntry = r->snapshot.previousEntry.byte;
}

void TkRestoreEventJumpPrev(SaveData *r)
{
    r->location.previousMap = r->snapshot.previousMap;
    r->location.previousMapParam = r->snapshot.previousMapParam;
}

SqsMusicHeader *func_001245D8(void)
{
    return &g_TkSqsMusicHeader;
}

s32 func_001245E8(void)
{
    return g_TkSqsMusicHeaderSize;
}

void func_001245F8(u8 v)
{
    D_00580E66 = v;
}

u8 func_00124608(void)
{
    return D_00580E66;
}

void func_00124618(u8 v)
{
    g_TkOutputEncount = v;
}

u8 func_00124628(void)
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

int TkSetEventNewGame(int v)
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
    return user_malloc(n, 4, 0, -1);
}

void TkMemLock(int unused)
{
    Sg_MemCheck(0, g_TkMemCheckFileName, 0x173);
    Sg_MemCheck(1, g_TkMemCheckFileName, 0x174);
}

void TkMemUnlock(int unused)
{
    Sg_MemCheck(0, g_TkMemCheckFileName, 0x17E);
    Sg_MemCheck(1, g_TkMemCheckFileName, 0x17F);
}

void TkFree(void *buffer)
{
    user_free(buffer, 4);
    Sg_MemCheck(0, g_TkMemCheckFileName, 0x18E);
    Sg_MemCheck(1, g_TkMemCheckFileName, 0x18F);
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
    D_00580E48 = v;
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

s32 func_001248B8(void)
{
    return g_TkLocalStartMapEventIndex;
}

void TkParseStartMapText(u8 *s)
{
    char name[0x200];
    char tok[0x1000];
    char *p = tok;
    int col = 0;
    int val1 = -1;
    int val2 = 0;
    int active = 1;

    name[0] = '\0';
    if (Sg_GetUserName() == 0) {
        return;
    }
    while (1) {
        u8 c = *s++;

        if (c == '\t' || c == ' ' || c == '\r' || c == '\n' || c == 0x1A || c == '\0') {
            if (p != tok) {
                *p = '\0';
                switch (col) {
                case 0:
                    func_002F072C(name, tok);
                    break;
                case 1:
                    val1 = func_002ED098(tok);
                    break;
                case 2:
                    val2 = func_002ED098(tok);
                    break;
                }
                col++;
            }
            p = tok;
            tok[0] = '\0';
            if (c == '\r' || c == '\n' || c == 0x1A || c == '\0') {
                if (active) {
                    if (func_002F05E8(name, (const void *)Sg_GetUserName()) == 0) {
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

        func_002EF0D0(buffer, 0, capacity);
        func_20585B8(handle, buffer, size);
        func_2058698(handle);
        TkParseStartMapText(buffer);
        TkFree(buffer);
    }
}

s32 func_00124B50(void)
{
    return D_00580E40;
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

int func_00124C88(void)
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

void func_00124D40(void)
{
    D_00580E48 = 0;
    TkSetEventJump(-1, 0);
    g_TkSceneActive = 0;
}

void func_00124D70(s32 prio)
{
    ChangeThreadPriority(GetThreadId(), prio);
}

void TkRemoveScene(void)
{
    if (g_TkSceneActive != 0) {
        TOInitSceneMessageWindow();
        AtelEventRemove();
        g_TkSceneActive = 0;
    }
}

void *Math_RoundUp(void *buffer, u32 alignment)
{
    u32 addr = (u32)buffer;

    return (void *)((addr + alignment - 1) / alignment * alignment);
}

void TkSetupScene(int v)
{
    MsCameraInit();
    TOAllCloseMessageWindow();
    TOInitSceneMessageWindow();
    TkRemoveScene();
    AtelEventSetUp(v);
    g_TkEventJumpRequest = 0;
    g_TkSceneActive = 1;
    D_00580E48 = 0;
    g_TkEncountCounterEventStart = MsGetSaveBattleCount();
}

void func_00124E70(void)
{
    func_0014E6F8();
    D_00580E40 = 1;
}

s32 func_00124E98(void)
{
    return 0;
}

void TkCtrl(void)
{
    if (g_TkEventJumpRequest) {
        if (D_00580E48 <= 0) {
            TkSetupScene(TkGetSaveEventAddress()->location.eventId);
        } else {
            D_00580E48--;
        }
    }
    Atel_EventFrame();
    D_00580E40 = 0;
    func_00124E70();
    func_0013ABD0(1);
    TkSndUpdate2();
}

void TkVU1SyncPath(void)
{
    func_00124FE8(0, 0);
}

void TkVU1SendChain(int a)
{
    DmaChannel *p;

    TkVU1SyncPath();
    FlushCache(0);
    SYNC();
    SYNC_P();
    p = sceDmaGetChan(1);
    p->chcr.word |= 0x40;
    sceDmaSend(p, (void *)a);
}

void TkSendVU1ChainIfRequested(void)
{
    int r;

    func_0014E7F8();
    r = func_2065BA8(0, 0, 0);
    if (func_00124608()) {
        TkVU1SendChain(r);
        func_00124FE8(0, 0);
    }
    func_001245F8(0);
}

void TkDrawNoTrans(void)
{
    AtelDrawNoTrans();
    TkSndUpdate2();
}

int func_00124FE8(int a, u16 b)
{
    return func_002DA610(a, b);
}

void TkDrawDebug(void) {
}

void AtelDrawSemiTrans_thunk(void)
{
    AtelDrawSemiTrans();
}

void func_00125018(void) {
}

void func_00125020(void) {
}

void func_00125028(void)
{
    func_002D41D8();
    Pad_InitWorks();
    func_00124D40();
    D_00580E40 = 1;
}

void func_00125060(void)
{
    Pad_InitWorks();
}

void func_00125068(void)
{
    func_00125060();
    func_00125028();
}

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
    func_00124D70(0);
    func_0020A818();
}

void *TkCdReadWithMalloc(int a, int b)
{
    SysVt *api = GetCD();
    u8 *buffer;

    api->f10(a);
    buffer = TkMalloc(api->f14(b));
    buffer[0] = 0;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    FlushCache(0);
    api->readFile(b, buffer, 0, 0);
    api->f8(0);
    return buffer;
}

void *TkCdReadWithMallocWithMessage(int a, int b)
{
    SysVt *api = GetCD();
    u8 *buffer;
    int size;

    api->f10(a);
    size = api->f14(b);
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
    api->f8(0);
    FlushCache(0);
    return buffer;
}

void TkCdRead(s32 a, s32 b, void *buffer)
{
    SysVt *api;

    api = GetCD();
    api->f10(a);
    api->f14(b);
    FlushCache(0);
    api->readFile(b, buffer, 0, 0);
    api->f8(0);
    FlushCache(0);
}

void TkCdReadNB(int group, int file, void *dest)
{
    SysVt *vt = GetCD();

    vt->f10(group);
    FlushCache(0);
    vt->readFile(file, dest, 0, 0);
}

int TkCdReadSync(int v)
{
    return GetCD()->f8(v);
}

void *TkCdReadWithMalloc2(int a, int b, int minimum)
{
    SysVt *api = GetCD();
    int size;
    u8 *buffer;

    api->f10(a);
    size = api->f14(b);
    buffer = TkMalloc(size >= minimum ? size : minimum);
    buffer[0] = 0;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    FlushCache(0);
    api->readFile(b, buffer, 0, 0);
    api->f8(0);
    FlushCache(0);
    return buffer;
}

s32 TkCdSize(int a, int b)
{
    SysVt *vt = GetCD();

    vt->f10(a);
    return vt->f14(b);
}

void func_001254B8(void)
{
    D_0030893C = TkCdReadWithMalloc(0x18, 4);
}

void func_001254E0(void) {
}

void TkConfig_SetByteC(s32 v)
{
    TkGetFFXCofingAdrs()[0xC] = v;
}

void func_00125510(void)
{
    D_00580E6C = 0;
}

void func_00125520(void)
{
    D_00580E70++;
    if (D_00580E6C < 0x14C) {
        D_00580E6C += 0x14;
    } else {
        D_00580E6C = 0;
    }
}

void func_00125558(const char *msg) {
}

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

    func_00125510();
    D_00580E70 = 0;
    func_002D4210();
    TkInitControlerWork();
    TkInitSyncV();
    g_TkDebugMenuStatus = 1;
    g_TkOutputEncount = 0;
    g_SndStreamDVDPosTable = 0;
    func_00124478(0);
    TkSetEventNewGame(0);
    func_001245F8(0);
    save = TkGetSaveEventAddress();
    save->control10.flags = (save->control10.flags | 0x2000000) & ~0x4000000;
}

typedef struct {
    int a[3];
} DiscInfo125638;

extern DiscInfo125638 g_TkDemoDiscInfo;
extern const char g_TkDiscInfoDebugFmt0[];
extern const char g_TkDiscInfoDebugFmt1[];
extern const char g_TkDiscInfoDebugFmt2[];
void file_offset_get(int *src);
void func_00164A80(int a);
void sa_cd_callback_init(int a);

void TkInitStartMap(void)
{
    if (TkGetTGS() != 0) {
        DiscInfo125638 info = g_TkDemoDiscInfo;

        if (g_FFXPcFlag == 0) {
            func_002EF240(g_TkDiscInfoDebugFmt0, info.a[0]);
            func_002EF240(g_TkDiscInfoDebugFmt1, info.a[1]);
            func_002EF240(g_TkDiscInfoDebugFmt2, info.a[2]);
            file_offset_get(info.a);
        }
    }
    func_00164A80(0);
    sa_cd_callback_init(0);
    TkSetStartMapIndex(0x17, 0);
    TkSetLocalStartMapIndex(0x17, 0);
    D_0030893C = 0;
}

void TkInitScene_SendShoutStream(void)
{
    int size;
    void *buffer;

    func_00125558(g_TkMsgShout1);
    size = TkCdSize(0x18, 5);
    buffer = TkCdReadWithMalloc(0x18, 5);
    func_00125558(g_TkMsgShout2);
    SndStandbyShoutStream(buffer, size);
    func_00125558(g_TkMsgShout3);
    SndDataSendSync(1);
    if (buffer != 0)
    {
        TkFree(buffer);
    }
    func_00125558(g_TkMsgShout4);
}

void TkInitScene_LoadBattleMusicHeader(void)
{
    s32 r;

    func_00125558(g_TkMsgBattleMusic1);
    r = TkCdSize(0x26, 0x10);
    func_00125558(g_TkMsgBattleMusic2);
    TkCdRead(0x26, 0x10, func_001245D8());
    g_TkSqsMusicHeaderSize = r;
}

void TkInitScene_LoadShoutStream(void)
{
    SqsSeBlockHeader *buffer;

    func_00125558(g_TkMsgSndSaveInit);
    TkCdSize(0x18, 0);
    buffer = TkCdReadWithMalloc(0x18, 0);
    func_00125558(g_TkMsgSndBlock);
    SqsSeBlockDataSend(buffer);
    func_00125558(g_TkMsgSndBlock1);
    SndDataSendSync(1);
    SqsReportStandbyStatus(1);
    func_00125558(g_TkMsgSendSyncDone);
    TkFree(buffer);
}

void TkInitScene_SndSaveStandby(void)
{
    int i;

    func_00125558(g_TkMsgSndSaveStb);
    for (i = 0; i < 0x62; i++) {
        SqsSeBlockWaveLoad(i, 1);
        SqsReportStandbyStatus(1);
    }
    func_00125558(g_TkMsgSndSaveStbDone);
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
        func_00125558(g_TkMsgInitWaveInfoReadFile);
        tkLoadOptionalBuffer(0x2C, load, &buf, &size);
        func_00125558(g_TkMsgInitWaveRegistWave);
        cd = GetCD();
        cd->f10(0x2C);
        addr = cd->f04(0);
        func_00125558(g_TkMsgInitWaveTransToIop);
        SqsInitWaveInfo(buf, size, addr);
        func_00125558(g_TkMsgInitWaveTransDone);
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
        func_00125558(g_TkMsgMusicInfoReadFile);
        tkLoadOptionalBuffer(0x2D, load, &buf, &size);
        cd = GetCD();
        cd->f10(0x2D);
        addr = cd->f04(0);
        func_00125558(g_TkMsgMusicInfoTransToIop);
        SqsInitMusicInfo(buf, size, addr);
        func_00125558(g_TkMsgMusicInfoTransDone);
        if (buf != 0) {
            TkFree(buf);
        }
    }
}

void TkInitSoundData(void)
{
    func_00125558(g_TkMsgSndInit);
    SndInitWork();
    func_00125558(g_TkMsgWaveInfo);
    TkSqsLoadWaveInfo(1);
    func_00125558(g_TkMsgWaveWithSet);
    SndSortCommonWaveWithSet(0);
    func_00125558(g_TkMsgSoundSave);
    TkInitScene_LoadShoutStream();
    func_00125558(g_TkMsgSoundSave2);
    TkInitScene_SndSaveStandby();
    func_00125558(g_TkMsgMusicInfo);
    TkSqsLoadInfo(1);
    func_00125558(g_TkMsgShout);
    TkInitScene_SendShoutStream();
    func_00125558(g_TkMsgBattle);
    TkInitScene_LoadBattleMusicHeader();
}

void TkRefreshHDDMode(void)
{
    char *s = g_TkHddModeEmptyString;

    if (D_005661F4) {
        s = get_hdd_name(0x2C);
    }
    SqsInitWaveInfoHdd(s);
    s = g_TkHddModeEmptyString;
    if (D_005661F4) {
        s = get_hdd_name(0x2D);
    }
    SqsInitMusicInfoHdd(s);
}

void func_00125BA8(void)
{
    TkSqsLoadWaveInfo(0);
}

void func_00125BB0(void)
{
    func_00125BA8();
}

void AtelInitSaveWork(void);
int func_00138220(void);

void TkInitSaveWork(void)
{
    SaveData *s = TkGetSaveEventAddress();
    int i;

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
    s->xD0 = 2;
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
    if (func_00138220() != 0) {
        MsSetSaveConfigEnglish(1);
    }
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
    TkCdRead(0x18, 8, &g_TkCommonVibrate);
}

void func_00125E38(void)
{
    TkLoadVibrate();
}

extern char g_TkMsgMapInfo[], g_TkMsgToInit[], g_TkMsgAtelInit[], g_TkMsgEvJmp[], g_SndProjectBasePathUs[];
extern char g_TkMsgInitSound[], g_TkMsgInitVoice[], g_TkMsgHdd[], g_TkMsgVibrate[], g_TkMsgAbMap[], g_TkMsgMenuIcon[], g_TkMsgTkInitDone[];
void func_20645E0(void);
void TkInitDeci2(void);
void TkInitThreads(void);
void TkInitMc(void);
s32 read_thread_init(void);
void printf_cut(void);
void TOInit(void);
void AtelInitTotal(void);
void eiAbmLoad(void);

void TkInit(void)
{
    u8 *cfg;
    void *cd;
    int i;
    int lang;

    func_00124D70(0x20);
    TkInitWork();
    if (TkIsDebug() != 0) {
        func_20645E0();
        TkInitDeci2();
    }
    TkInitThreads();
    func_00125028();
    TkOpenControler(0, 0);
    TkOpenControler(1, 0);
    TkInitMc();
    TkSyncV(2);
    func_002EF0D0(TkGetFFXCofingAdrs(), 0, 0x40);
    {
        u8 *c = TkGetFFXCofingAdrs();
        u8 hdd = D_005661F4;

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
    {
        u8 *c = TkGetFFXCofingAdrs();
        ((void (*)(int))SndClearMusicMute)((s8)c[0xD]);
        D_005661F4 = c[0xE];
    }
    TkInitStartMap();
    read_thread_init();
    if (g_FFXPcFlag == 0) {
        printf_cut();
    }
    cd = GetCD();
    cfg = TkGetFFXCofingAdrs();
    (*(void (**)(int))((u8 *)cd + 0x7C))((s8)cfg[0xA]);
    (*(void (**)(int))((u8 *)cd + 0x84))((s8)cfg[0xF]);
    func_00125558(g_TkMsgMapInfo);
    func_001254B8();
    func_00125558(g_TkMsgToInit);
    TOInit();
    func_001254E0();
    func_00125558(g_TkMsgAtelInit);
    AtelInitTotal();
    func_00125558(g_TkMsgEvJmp);
    Math_InitExpEaseTable();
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
    func_00125558(g_TkMsgInitSound);
    TkInitSoundData();
    func_00125558(g_TkMsgInitVoice);
    TkLoadStreamDVDPosTable();
    func_00125558(g_TkMsgHdd);
    TkRefreshHDDMode();
    func_00125558(g_TkMsgVibrate);
    func_00125E38();
    func_00125558(g_TkMsgAbMap);
    eiAbmLoad();
    func_00125558(g_TkMsgMenuIcon);
    func_00242050();
    TkStoreLang();
    func_00125558(g_TkMsgTkInitDone);
}
