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
    D_00580E68 = FFXGetLang();
}

u8 TkGetSavedLang(void)
{
    return D_00580E68;
}

void func_00124478(u8 v)
{
    D_00580E67 = v;
}

u8 func_00124488(void)
{
    return D_00580E67;
}

AtelRumbleBank *TkGetCommonVibrate(void)
{
    return &D_00588EC0;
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
    return D_00588E80;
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
    u8 old = D_00308935;
    D_00308935 = 0;
    return old;
}

u8 func_00124540(void)
{
    return D_00308935;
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
    return &D_00580E80;
}

s32 func_001245E8(void)
{
    return D_0058CEC0;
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
    D_00580E65 = v;
}

u8 func_00124628(void)
{
    return D_00580E65;
}

s32 TkGetEncountCounterEventStart(void)
{
    return D_00580E60;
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
    D_00580E64 = (v != 0);
}

u8 TkGetDebugMenuStatus(void)
{
    return D_00580E64;
}

void *TkMalloc(s32 size)
{
    s32 n = (size + 0x7FF) / 0x800 * 0x800;

    Sg_MemSetAlign(0x40);
    return user_malloc(n, 4, 0, -1);
}

void TkMemLock(int unused)
{
    Sg_MemCheck(0, D_0056A080, 0x173);
    Sg_MemCheck(1, D_0056A080, 0x174);
}

void TkMemUnlock(int unused)
{
    Sg_MemCheck(0, D_0056A080, 0x17E);
    Sg_MemCheck(1, D_0056A080, 0x17F);
}

void TkFree(void *buffer)
{
    user_free(buffer, 4);
    Sg_MemCheck(0, D_0056A080, 0x18E);
    Sg_MemCheck(1, D_0056A080, 0x18F);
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
    D_00580E50 = a;
    D_00580E54 = b;
}

void TkSetLocalStartMapIndex(s32 a, s32 b)
{
    D_00580E58 = a;
    D_00580E5C = b;
}

s32 TkGetStartMapEventId(void)
{
    return D_00580E50;
}

s32 TkGetStartMapEventIndex(void)
{
    return D_00580E54;
}

s32 TkGetLocalStartMapEventId(void)
{
    return D_00580E58;
}

s32 func_001248B8(void)
{
    return D_00580E5C;
}

void func_001248C8(u8 *s)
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

void func_00124A98(void)
{
    int handle = func_2058460(D_00308918);

    if (handle >= 0) {
        int size = func_2058630(handle);
        int capacity = size + 4;
        u8 *buffer = TkMalloc(capacity);

        func_002EF0D0(buffer, 0, capacity);
        func_20585B8(handle, buffer, size);
        func_2058698(handle);
        func_001248C8(buffer);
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
    D_00580E44 = 1;
}

void func_00124D40(void)
{
    D_00580E48 = 0;
    TkSetEventJump(-1, 0);
    D_00580E4C = 0;
}

void func_00124D70(s32 prio)
{
    ChangeThreadPriority(GetThreadId(), prio);
}

void TkRemoveScene(void)
{
    if (D_00580E4C != 0) {
        TOInitSceneMessageWindow();
        AtelEventRemove();
        D_00580E4C = 0;
    }
}

void *Math_RoundUp(void *buffer, u32 alignment)
{
    u32 addr = (u32)buffer;

    return (void *)((addr + alignment - 1) / alignment * alignment);
}

void func_00124E00(int v)
{
    MsCameraInit();
    TOAllCloseMessageWindow();
    TOInitSceneMessageWindow();
    TkRemoveScene();
    AtelEventSetUp(v);
    D_00580E44 = 0;
    D_00580E4C = 1;
    D_00580E48 = 0;
    D_00580E60 = MsGetSaveBattleCount();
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
    if (D_00580E44) {
        if (D_00580E48 <= 0) {
            func_00124E00(TkGetSaveEventAddress()->location.eventId);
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

void func_00124F18(int a)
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

void func_00124F68(void)
{
    int r;

    func_0014E7F8();
    r = func_2065BA8(0, 0, 0);
    if (func_00124608()) {
        func_00124F18(r);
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
    AtelPs2DebugString(D_0056A088);
    buffer = TkMalloc(size);
    AtelPs2DebugString(D_0056A098);
    buffer[0] = 0;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    FlushCache(0);
    AtelPs2DebugString(D_0056A0B0);
    api->readFile(b, buffer, 0, 0);
    AtelPs2DebugString(D_0056A0C0);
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

void func_00125560(void)
{
    if (D_00308938 != 0) {
        TkFree(D_00308938);
    }
    D_00308938 = TkCdReadWithMalloc2(0x19, 0, 0x8000);
}

void TkInitWork(void)
{
    SaveData *save;

    func_00125510();
    D_00580E70 = 0;
    func_002D4210();
    TkInitControlerWork();
    TkInitSyncV();
    D_00580E64 = 1;
    D_00580E65 = 0;
    D_00308938 = 0;
    func_00124478(0);
    TkSetEventNewGame(0);
    func_001245F8(0);
    save = TkGetSaveEventAddress();
    save->control10.flags = (save->control10.flags | 0x2000000) & ~0x4000000;
}

typedef struct {
    int a[3];
} DiscInfo125638;

extern DiscInfo125638 D_0056A118;
extern const char D_0056A128[];
extern const char D_0056A138[];
extern const char D_0056A148[];
void file_offset_get(int *src);
void func_00164A80(int a);
void sa_cd_callback_init(int a);

void TkInitStartMap(void)
{
    if (TkGetTGS() != 0) {
        DiscInfo125638 info = D_0056A118;

        if (D_00576479 == 0) {
            func_002EF240(D_0056A128, info.a[0]);
            func_002EF240(D_0056A138, info.a[1]);
            func_002EF240(D_0056A148, info.a[2]);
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

    func_00125558(D_0056A158);
    size = TkCdSize(0x18, 5);
    buffer = TkCdReadWithMalloc(0x18, 5);
    func_00125558(D_0056A160);
    SndStandbyShoutStream(buffer, size);
    func_00125558(D_0056A168);
    SndDataSendSync(1);
    if (buffer != 0)
    {
        TkFree(buffer);
    }
    func_00125558(D_0056A170);
}

void func_00125788(void)
{
    s32 r;

    func_00125558(D_0056A178);
    r = TkCdSize(0x26, 0x10);
    func_00125558(D_0056A188);
    TkCdRead(0x26, 0x10, func_001245D8());
    D_0058CEC0 = r;
}

void TkInitScene_LoadShoutStream(void)
{
    SqsSeBlockHeader *buffer;

    func_00125558(D_0056A198);
    TkCdSize(0x18, 0);
    buffer = TkCdReadWithMalloc(0x18, 0);
    func_00125558(D_0056A1A8);
    SqsSeBlockDataSend(buffer);
    func_00125558(D_0056A1B8);
    SndDataSendSync(1);
    SqsReportStandbyStatus(1);
    func_00125558(D_0056A1C8);
    TkFree(buffer);
}

void func_00125878(void)
{
    int i;

    func_00125558(D_0056A1D8);
    for (i = 0; i < 0x62; i++) {
        func_00252768(i, 1);
        SqsReportStandbyStatus(1);
    }
    func_00125558(D_0056A1E8);
}

extern const char D_0056A200[];
extern const char D_0056A220[];
extern const char D_0056A238[];
extern const char D_0056A250[];
extern const char D_0056A268[];
extern const char D_0056A280[];
extern const char D_0056A298[];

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

    if (D_00576479 == 0) {
        func_00125558(D_0056A200);
        tkLoadOptionalBuffer(0x2C, load, &buf, &size);
        func_00125558(D_0056A220);
        cd = GetCD();
        cd->f10(0x2C);
        addr = cd->f04(0);
        func_00125558(D_0056A238);
        SqsInitWaveInfo(buf, size, addr);
        func_00125558(D_0056A250);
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

    if (D_00576479 == 0) {
        func_00125558(D_0056A268);
        tkLoadOptionalBuffer(0x2D, load, &buf, &size);
        cd = GetCD();
        cd->f10(0x2D);
        addr = cd->f04(0);
        func_00125558(D_0056A280);
        SqsInitMusicInfo(buf, size, addr);
        func_00125558(D_0056A298);
        if (buf != 0) {
            TkFree(buf);
        }
    }
}

void TkInitSoundData(void)
{
    func_00125558(D_0056A2B0);
    SndInitWork();
    func_00125558(D_0056A2C0);
    TkSqsLoadWaveInfo(1);
    func_00125558(D_0056A2D0);
    SndSortCommonWaveWithSet(0);
    func_00125558(D_0056A2E0);
    TkInitScene_LoadShoutStream();
    func_00125558(D_0056A2F0);
    func_00125878();
    func_00125558(D_0056A300);
    TkSqsLoadInfo(1);
    func_00125558(D_0056A310);
    TkInitScene_SendShoutStream();
    func_00125558(D_0056A318);
    func_00125788();
}

void TkRefreshHDDMode(void)
{
    char *s = D_0056A320;

    if (D_005661F4) {
        s = get_hdd_name(0x2C);
    }
    SqsInitWaveInfoHdd(s);
    s = D_0056A320;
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

u16 Math_SinLookup(s32 i)
{
    return D_00308940[i / 64];
}

int Math_CosLookup(int a)
{
    return D_00308940[(0x1000 - a) / 64];
}

void func_00125DC8(void)
{
    u16 *p = D_00308940;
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
    TkCdRead(0x18, 8, &D_00588EC0);
}

void func_00125E38(void)
{
    TkLoadVibrate();
}

extern char D_0056A328[], D_0056A338[], D_0056A340[], D_0056A350[], D_0056A358[];
extern char D_0056A370[], D_0056A380[], D_0056A390[], D_0056A398[], D_0056A3A0[], D_0056A3A8[], D_0056A3B8[];
void func_20645E0(void);
void TkInitDeci2(void);
void TkInitThreads(void);
void TkInitMc(void);
s32 read_thread_init(void);
void printf_cut(void);
void TOInit(void);
void AtelInitTotal(void);
void eiAbmLoad(void);

void func_00125E40(void)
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
        ((void (*)(int))SndSetMusicMute)((s8)c[0xD]);
        D_005661F4 = c[0xE];
    }
    TkInitStartMap();
    read_thread_init();
    if (D_00576479 == 0) {
        printf_cut();
    }
    cd = GetCD();
    cfg = TkGetFFXCofingAdrs();
    (*(void (**)(int))((u8 *)cd + 0x7C))((s8)cfg[0xA]);
    (*(void (**)(int))((u8 *)cd + 0x84))((s8)cfg[0xF]);
    func_00125558(D_0056A328);
    func_001254B8();
    func_00125558(D_0056A338);
    TOInit();
    func_001254E0();
    func_00125558(D_0056A340);
    AtelInitTotal();
    func_00125558(D_0056A350);
    func_00125DC8();
    lang = FFXGetLang();
    if (lang < 7) {
        if (lang > 0) {
            SsSetProjectBase(D_0056A358);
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
    func_00125558(D_0056A370);
    TkInitSoundData();
    func_00125558(D_0056A380);
    func_00125560();
    func_00125558(D_0056A390);
    TkRefreshHDDMode();
    func_00125558(D_0056A398);
    func_00125E38();
    func_00125558(D_0056A3A0);
    eiAbmLoad();
    func_00125558(D_0056A3A8);
    func_00242050();
    TkStoreLang();
    func_00125558(D_0056A3B8);
}
