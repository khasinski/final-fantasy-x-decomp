/* tu_085 0x14d940-0x14f3e0: low; ~Atel (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

void AtelRegistMusicNumber(s32 v)
{
    D_0058F940 = v;
}

s32 AtelGetMusicNumber(void)
{
    return D_0058F940;
}

void func_0014D960(int v)
{
    D_0058F944 = v;
}

void func_0014D970(int v)
{
    D_0058F945 = v;
}

u8 func_0014D980(void)
{
    return D_0058F944;
}

u8 func_0014D990(void)
{
    return D_0058F945;
}

void func_0014D9A0(int v)
{
    D_0058F93C = v;
}

int func_0014D9B0(void)
{
    if (D_0058F93C == 0xFF) {
        return func_002D98A0();
    }
    return D_0058F93C;
}

void func_0014D9E8(void) {
}

void movie_stop_prog(void)
{
    yiReset();
}

void func_0014D9F8(int i)
{
    void **p = &D_0030BDD0[i];
    void *buffer = *p;

    if (buffer != 0) {
        FlushCache(0);
        TkFree(buffer);
        FlushCache(0);
        *p = 0;
    }
}

void *func_0014DA58(int i, int v)
{
    void *buffer;

    func_0014D9F8(i);
    FlushCache(0);
    buffer = TkMalloc(v);
    FlushCache(0);
    D_0030BDD0[i] = buffer;
    return buffer;
}

void func_0014DAC0(int i)
{
    void **p = &D_0030BDD8[i];
    void *buffer = *p;

    if (buffer != 0) {
        FlushCache(0);
        TkFree(buffer);
        *p = 0;
        FlushCache(0);
    }
}

void func_0014DB28(int i, void *event)
{
    func_0014DAC0(i);
    D_0030BDD8[i] = event;
}

void func_0014DB70(s32 v)
{
    func_00124828()->movie.state = v;
}

void func_0014DB98(s32 v)
{
    func_00124828()->movie.id = v;
}

void func_0014DBC0(s32 v)
{
    func_00124828()->movie.flags = v;
}

s32 func_0014DBE8(void)
{
    return func_00124828()->movie.state;
}

s32 func_0014DC08(void)
{
    return func_00124828()->movie.id;
}

s32 func_0014DC28(void)
{
    return func_00124828()->movie.flags;
}

void func_0014DC48(void)
{
    SaveData *r = func_00124828();

    r->battleEnd = 0;
    r->dispatchAllBattleEndSignals = 0;
}

void func_0014DC70(int v)
{
    func_00124828()->dispatchAllBattleEndSignals = v;
}

u16 func_0014DC98(void)
{
    return func_00124828()->dispatchAllBattleEndSignals;
}

void func_0014DCB8(s32 v)
{
    func_00124828()->battleEnd = v;
}

s32 func_0014DCE0(void)
{
    return func_00124828()->battleEnd;
}

void func_0014DD00(void)
{
    func_0014DB70(ATEL_MOVIE_IDLE);
    D_0058F924 = 0;
    D_0058F928.allocation = 0;
    D_0058F92C.allocation = 0;
}

void func_0014DD38(int all)
{
    func_00158D60();
    if (all) {
        if (D_0058F92C.allocation) {
            TkFree(D_0058F92C.allocation);
            D_0058F92C.allocation = 0;
        }
        if (D_0058F928.allocation) {
            TkFree(D_0058F928.allocation);
            D_0058F928.allocation = 0;
        }
        if (D_0058F924) {
            TkFree(D_0058F924);
            D_0058F924 = 0;
        }
    }
}

void func_0014DDB8(void)
{
    switch (func_0014DBE8()) {
    case ATEL_MOVIE_STOP_KEEP_BUFFERS:
        func_0014DD38(0);
        break;
    case ATEL_MOVIE_IDLE:
    case ATEL_MOVIE_RELEASE:
    default:
        func_0014DD38(1);
        func_0014DB70(ATEL_MOVIE_IDLE);
        break;
    case ATEL_MOVIE_LOAD:
    case ATEL_MOVIE_READY:
    case ATEL_MOVIE_CHANGE_FLAGS:
    case ATEL_MOVIE_PLAYING:
        break;
    }
}

int func_0014DE28(void)
{
    int r = 0;

    switch (func_0014DBE8()) {
    case ATEL_MOVIE_READY:
    case ATEL_MOVIE_CHANGE_FLAGS:
    case ATEL_MOVIE_STOP_KEEP_BUFFERS:
        r = 1;
        func_00159CE8(func_0014DC28(), D_0058F924, D_0058F920, D_0058F92C.work, D_0058F928.group);
        func_0014DB70(ATEL_MOVIE_PLAYING);
        break;
    }
    return r;
}

void func_0014DEA0(void)
{
    int a;
    int b;

    switch (func_0014DBE8()) {
    case ATEL_MOVIE_CHANGE_FLAGS:
        AtelPs2DebugString(D_0056B0D0);
        func_0014DD38(0);
        break;
    case ATEL_MOVIE_LOAD: {
        s32 *p0 = &D_0058F920;
        MovieHeader **p1 = &D_0058F924;
        AtelPs2DebugString(D_0056B0E8);
        func_0014DD38(1);
        func_00159E80(func_0014DC08(), &a, &b);
        *p0 = TkCdSize(a, b);
        *p1 = func_001250E8(a, b);
        AtelPs2DebugString(D_0056B100);
        {
            int t = sa_task_buff_size_get(1);
            AtelPs2DebugString(D_0056B118);
            D_0058F928.allocation = TkMalloc(t);
        }
        AtelPs2DebugString(D_0056B138);
        {
            int t = func_00159CD8(*p1);
            AtelPs2DebugString(D_0056B158);
            D_0058F92C.allocation = TkMalloc(t);
        }
        AtelPs2DebugString(D_0056B178);
        AtelPs2DebugString(D_0056B198);
        func_0014DB70(ATEL_MOVIE_READY);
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

void func_0014DFE8(int a, int b)
{
    func_0014DB70(ATEL_MOVIE_LOAD);
    func_0014DB98(a);
    func_0014DBC0(b);
}

void func_0014E028(void)
{
    switch (func_0014DBE8()) {
    case ATEL_MOVIE_READY:
    case ATEL_MOVIE_CHANGE_FLAGS:
    case ATEL_MOVIE_STOP_KEEP_BUFFERS:
    case ATEL_MOVIE_PLAYING:
        func_0014DB70(ATEL_MOVIE_LOAD);
        break;
    }
}

void func_0014E068(void)
{
    switch (func_0014DBE8()) {
    case ATEL_MOVIE_READY:
    case ATEL_MOVIE_CHANGE_FLAGS:
    case ATEL_MOVIE_STOP_KEEP_BUFFERS:
    case ATEL_MOVIE_PLAYING:
        func_0014DB70(ATEL_MOVIE_STOP_KEEP_BUFFERS);
        break;
    }
}

void func_0014E0A8(int a, int b)
{
    switch (func_0014DBE8()) {
    case ATEL_MOVIE_READY:
    case ATEL_MOVIE_CHANGE_FLAGS:
    case ATEL_MOVIE_STOP_KEEP_BUFFERS:
    case ATEL_MOVIE_PLAYING:
        if (a == func_0014DC08()) {
            if (b != func_0014DC28()) {
                func_0014DB70(ATEL_MOVIE_CHANGE_FLAGS);
                func_0014DBC0(b);
            }
        } else {
            func_0014DFE8(a, b);
        }
        break;
    default:
        func_0014DFE8(a, b);
        break;
    }
}

void func_0014E160(void)
{
    func_0014DB70(ATEL_MOVIE_RELEASE);
    func_0014DB98(-1);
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

void func_0014E1A8(void) {
}

void AtelClearPauseFlag(void)
{
    D_0058F948 = 0;
    D_0058F94C = 0;
}

void func_0014E1C8(void)
{
    D_0058F948 = 1;
}

extern int func_0015A550(void);
extern int AtelGetTotalActorNumber2(void);
extern int get_hdd_err(void);

void func_0014E1D8(void)
{
    int pad1 = func_0013AB18();
    int pad2 = func_0013AAD8();
    EvGameState *save;
    EvGameState *gs;
    int ok;
    int hdd;

    pad1 &= 0xFFF;
    pad2 &= 0xFFF;
    save = AtelChangeCurrentCtrl(0);
    gs = AtelGetCurCtrlWork();

    gs->f210.w &= ~4;
    if (D_0058F94C != 0) {
        D_0058F94C--;
    }

    ok = 1;
    hdd = 0;
    if ((gs->flags.u & 1) == 0) {
        AtelClearPauseFlag();
        ok = 0;
        D_0058F94C = 12;
    }
    if (pad1 == 0x800 && pad2 == pad1 && D_0058F94C == 0) {
        func_0014E1C8();
    }
    if ((gs->flags.u & 8) == 0) {
        AtelClearPauseFlag();
        ok = 0;
        D_0058F94C = 12;
    }
    if (func_0015A550() != 0) {
        AtelClearPauseFlag();
        ok = 0;
        D_0058F94C = 12;
    }
    if (MsBattleCheck() != 0 || (gs->flags.u & 0x3000000) != 0) {
        AtelClearPauseFlag();
        ok = 0;
        D_0058F94C = 12;
    }
    if (func_0014A500(0) == 0) {
        AtelClearPauseFlag();
        ok = 0;
        D_0058F94C = 12;
    }
    if ((gs->flags.u & 0x80000400U) != 0) {
        AtelClearPauseFlag();
        ok = 0;
        D_0058F94C = 12;
    }
    if (AtelGetTotalActorNumber2() == 0) {
        AtelClearPauseFlag();
        ok = 0;
    }
    {
        int r = func_0014AD18();
        if (r < 4) {
            if (r > 0) {
                AtelClearPauseFlag();
                ok = 0;
                D_0058F94C = 12;
            }
        }
    }
    if ((((u32)gs->f210.w >> 4) & 1) == 0) {
        AtelClearPauseFlag();
        ok = 0;
        D_0058F94C = 12;
    }
    if ((((u32)gs->f210.w >> 3) & 1) == 0) {
        AtelClearPauseFlag();
        ok = 0;
    }
    if ((((u32)gs->f210.w >> 1) & 1) != 0) {
        AtelClearPauseFlag();
        ok = 0;
        D_0058F94C = 12;
    }
    if (ok != 0 && D_0058F948 == 0 && func_00124488() == 0 && get_hdd_err() != 0) {
        hdd = 1;
        D_0058F948 = 1;
        func_00124478(1);
    }
    if (TkGetTGS() != 0) {
        ok = 0;
    }
    if (ok != 0 && D_0058F948 != 0) {
        ((int (*)(s32))SaveDataIsScreenClosed)(hdd | 0x41000000U);
        gs->f210.w |= 4;
        AtelClearPauseFlag();
        D_0058F94C = 12;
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
    if (MsBattleCheck() || (gs->flags.u & 0x3000000)) {
        ok = 0;
    }
    if (func_0014A500(0) == 0) {
        ok = 0;
    }
    if (gs->flags.u & 0x80000000) {
        ok = 0;
    }
    if (((u32)gs->f210.w >> 1) & 1) {
        ok = 0;
    }
    if (func_0015A550()) {
        ok = 0;
    }
    switch (func_0014AD18()) {
    case 1:
    case 2:
    case 3:
        ok = 0;
        break;
    }
    if ((((u32)gs->f210.w >> 4) & 1) == 0) {
        ok = 0;
    }
    if (func_0013A238() == 0x15C) {
        ok = 0;
    }
    if (func_0013A238() == 0x15D) {
        ok = 0;
    }
    if (func_0013A238() == 0x17) {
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
        func_00147FA8();
    }
}

void func_0014E5E0(int a)
{
    int w[2];

    if (a & 1) {
        func_0014D4F8();
    }
    func_0014D5D8(&w[0], &w[1]);
    func_002D2830(0, 0, w[0] * 2);
    func_002D2808(0, 0, w[1] * 2);
}

void func_0014E638(void)
{
    func_0014D8C8();
    func_00145858();
    AtelUpdateBattleStatus();
    func_0014C3A8();
    func_0014C3A8();
    func_0014E1A8();
    func_0014E5E0(1);
    func_0014E1D8();
    AtelExecSoftWareReset();
    if (func_002D3DF8()) {
        func_00136450();
        AtelExecEventSound();
        func_002D3DD8();
    }
}

void AtelExecMenuCtrl(void)
{
    func_00145868();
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
    if (MsBattleCheck()) {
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
    func_0019CD38(on);
}

void func_0014E7F8(void)
{
    func_2063E68();
}

void func_0014E800(void)
{
    int i;

    if (TkIsDebug()) {
        func_20591E8();
    }
    for (i = 0; i < 2; i++) {
        func_0014D9F8(i);
    }
}

extern char D_0056B278[];
extern char D_0056B288[];
extern char D_0056B2A0[];
extern char D_0056B2B8[];
extern char D_0056B2C8[];
extern char D_0056B2D8[];
extern char D_0056B2E8[];
extern char D_0056B2F8[];
extern char D_0056B310[];
extern char D_0056B320[];
extern char D_0056B338[];
extern char D_0056B348[];
extern char D_0056B360[];
extern char D_0056B370[];
extern char D_0056B380[];
extern char D_0056B390[];
extern char D_0056B3A8[];
extern char D_0056B3B8[];
extern char D_0056B3D0[];
extern char D_0056B3E0[];
extern char D_0056B3F0[];
extern char D_0056B400[];
extern char D_0056B410[];
extern char D_0056B420[];
extern char D_0056B430[];
extern char D_0056B440[];
extern char D_0056B450[];
extern char D_0056B460[];
extern char D_0056B478[];
extern char D_0056B488[];
extern char D_0056B4A0[];
extern char D_0056B4B0[];
extern char D_0056B4C8[];
extern char D_0056B4D0[];
extern char D_0056B4E0[];
extern char D_0056B4F0[];
extern char D_0056B500[];
extern char D_0056B510[];
extern char D_0056B520[];
extern char D_0056B530[];
extern char D_0056B540[];
extern char D_0056B550[];
extern char D_0056B568[];
extern char D_0056B578[];

extern void func_00144A90(void);
extern int MsBattleExeClear(void);
extern void func_00138588(void);
extern void func_0014ADC8(void);
extern void func_2058750(void);
extern int func_00138E60(ScrBlobQ *);
extern int AtelGetMapIndex(ScrBlobQ *, int);
extern void MsBattleInitAtEvent(int);
extern int TOFTCTransfer(char *);
extern int func_20590E8(int, int);
extern void func_2058FE8(int, int);
extern int func_2058D28(int, int);
extern int func_2058D48(int, int);
extern int func_2058D08(int, int);
extern void func_00124748(int);
extern void func_00124708(int);
extern int func_2058CF0(int);
extern void AtelActorSetUp2(u8 *actorWork, ScrBlobQ *b, AtelTextEntry *messages, AtelTextEntry *secondary, int e, AtelDbgWork *dbg, int g);
extern int TkCdReadSync(int);
extern void AtelEventLoadMusic(ScrBlobQ *script);
extern void AtelEventSetUpSep(ScrBlobQ *a, AtelSepHeader *b, int c);
extern void func_00139A08(ScrBlobQ *);
extern void AtelMapLoadNoCache(int);
extern void func_00139748(int);
extern void func_00139588(void);
extern char *func_00139048(ScrBlobQ *p);
extern void AtelEventPlayMusic(ScrBlobQ *script);
extern void func_00138A48(void);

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

    AtelPs2DebugString(D_0056B278);
    func_00144A90();
    func_0014D9E8();
    func_0014AD08(0);
    AtelClearPauseFlag();
    MsBattleExeClear();
    AtelSetShopRatio(100);
    func_0014B150(-1, -1, -1, -1);
    AtelRegistAlbhedDic(0, 0);
    func_00138700();
    func_00138588();
    func_00138C78(0);
    func_00144D48(0);
    AtelSetEncountBattleEndStatus(0, 0, 0);
    func_001387D0(-1, 0, 0);
    func_00145938();
    func_0014AF68(-1);
    func_0014AD58(0);
    func_0014ADA8();
    func_0014ADC8();
    func_0014AEA0();
    AtelPs2DebugString(D_0056B288);
    func_0014DEA0();
    AtelPs2DebugString(D_0056B2A0);
    if (TkIsDebug()) {
        func_2058750();
    }
    AtelPs2DebugString(D_0056B2B8);
    ev = TkCdReadWithMallocWithMessage(0xC, id * 0x12);
    AtelPs2DebugString(D_0056B2C8);
    if (ev[0] != 'E' || ev[1] != 'V') {
        AtelPs2DebugString(D_0056B2D8);
        while (1) {
        }
    }
    p8 = 0;
    p14 = 0;
    AtelPs2DebugString(D_0056B2E8);
    func_0014DB28(0, ev);
    header = (AtelEventHeader *)ev;
    s3 = (ScrBlobQ *)(ev + header->scriptOffset);
    func_0014D7B8((char *)s3 + s3->initOffset);
    s1 = func_00138E60(s3);
    mapIdx = AtelGetMapIndex(s3, 0);
    AtelPs2DebugString(D_0056B2F8);
    AtelPs2DebugString(D_0056B310);
    MsBattleInitAtEvent(mapIdx);
    AtelPs2DebugString(D_0056B320);
    AtelPs2DebugString(D_0056B338);
    bufSize = AtelGetActorBufferSize(s3);
    buf = func_0014DA58(0, bufSize);
    AtelPs2DebugString(D_0056B348);
    if (header->textOffset != 0) {
        p8 = (AtelTextEntry *)(ev + header->textOffset);
    }
    if (header->alternateTextOffset != 0) {
        p14 = (AtelTextEntry *)(ev + header->alternateTextOffset);
    }
    if (header->transferOffset != 0) {
        char *p10 = ev + header->transferOffset;
        AtelPs2DebugString(D_0056B360);
        func_0014D7D0((int)p10);
        TOFTCTransfer(p10);
        AtelPs2DebugString(D_0056B370);
    } else {
        func_0014D7D0(0);
    }
    if (TkIsDebug()) {
        int i;
        hasDbg = func_20590E8(0, id);
        if (hasDbg != 0) {
            func_2058FE8(0, id);
        }
        for (i = 0; i < 8; i++) {
            int b = func_2058D28(0, i);
            int c = func_2058D48(0, i);
            int a;
            if (c == 0) {
                break;
            }
            func_00124748(func_2058D08(0, i));
            a = func_2058D08(0, i);
            dbg.entries[i].buffer = (void *)a;
            dbg.entries[i].source = (char *)b;
            dbg.entries[i].size = c;
        }
        dbg.count = i;
        if (hasDbg != 0) {
            AtelActorSetUp2(buf, s3, p8, p14, func_2058CF0(0), &dbg, bufSize);
            for (i = 0; i < dbg.count; i++) {
                func_00124708(func_2058D08(0, i));
            }
        } else {
            AtelActorSetUp2(buf, s3, p8, p14, 0, 0, bufSize);
        }
    } else {
        AtelPs2DebugString(D_0056B380);
        AtelActorSetUp2(buf, s3, p8, p14, 0, 0, bufSize);
        AtelPs2DebugString(D_0056B390);
    }
    AtelPs2DebugString(D_0056B3A8);
    TkCdReadSync(0);
    AtelPs2DebugString(D_0056B3B8);
    AtelPs2DebugString(D_0056B3D0);
    AtelEventLoadMusic(s3);
    AtelPs2DebugString(D_0056B3E0);
    {
        int off = header->sepOffset;
        AtelSepHeader *pC = off ? (AtelSepHeader *)(ev + off) : 0;
        AtelPs2DebugString(D_0056B3F0);
        AtelEventSetUpSep(s3, pC, 1);
    }
    AtelPs2DebugString(D_0056B400);
    SndSepLock(0);
    AtelPs2DebugString(D_0056B410);
    SndEventClearPcToActorFoot();
    AtelPs2DebugString(D_0056B420);
    func_00139A08(s3);
    AtelPs2DebugString(D_0056B430);
    if (s1 & 1) {
        AtelMapLoadNoCache(mapIdx);
    } else {
        func_00139748(mapIdx);
    }
    AtelPs2DebugString(D_0056B440);
    func_0014D8A8();
    if (mapIdx > 0) {
        AtelPs2DebugString(D_0056B450);
        func_00139588();
        AtelPs2DebugString(D_0056B460);
    }
    AtelPs2DebugString(D_0056B478);
    AtelEventRegistFootInfo(s3);
    AtelPs2DebugString(D_0056B488);
    AtelPs2DebugString(D_0056B4A0);
    SndEventSetSoundEvent((void *)func_00139048(s3));
    AtelPs2DebugString(D_0056B4B0);
    func_002D6C08();
    AtelPs2DebugString(D_0056B4C8);
    AtelEventKickBGSep(s3, 1);
    AtelPs2DebugString(D_0056B4D0);
    AtelPs2DebugString(D_0056B4E0);
    func_002D6630();
    func_002D3FF0(0);
    AtelPs2DebugString(D_0056B4F0);
    AtelPs2DebugString(D_0056B500);
    AtelEventPlayMusic(s3);
    AtelPs2DebugString(D_0056B510);
    AtelPs2DebugString(D_0056B520);
    func_002D6630();
    func_002D3FF0(0);
    AtelPs2DebugString(D_0056B530);
    func_0014AA00();
    func_00138A48();
    AtelPs2DebugString(D_0056B540);
    func_0014D960(0x7F);
    func_0014D970(0x3F);
    AtelPs2DebugString(D_0056B550);
    func_0019CE30(1);
    AtelPs2DebugString(D_0056B568);
    TkCdReadSync(0);
    AtelPs2DebugString(D_0056B578);
}

void AtelEventRemove(void) {
    if (func_00145188(0) != 0) {
        func_0014CB20();
        AtelClearPauseFlag();
        op_event_effect_free();
        SndSepLock(1);
        SndStopStream();
        func_002D3FF0(0);
        func_002D6630();
        func_002D3FF0(0);
        func_002D6630();
        MsBattleExeClear();
        func_00138700();
        func_0014AF68(-1);
        AtelRegistAlbhedDic(0, 0);
        AtelSetEncountBattleEndStatus(0, 0, 0);
        func_00145938();
        func_0014B150(-1, -1, -1, -1);
        func_0019CE30(0);
        func_0014D4B0();
        func_00144D48(0);
        func_00138C78(0);
        SndMusicStop(0x8AU);
        SndMusicClear(0x8AU);
        func_0014D7D0(0);
        func_001487B0();
        func_0014DC48();
        MsEventEffectFree();
        func_0014AEA0();
        SndEventClearPcToActorFoot();
        AtelActorRemove();
        MsBattleDisposeAtEvent();
        AtelClearSnd3dWorkAll();
        func_00136430(0.0f);
        func_00136440(0.0f);
        SndRemoveFootSepWork();
        SndClearFootStatus();
        AtelEventRemoveSep(1);
        func_00139EA0(0);
        func_002D7C28(-2);
        func_00145148(0);
    }
    func_001394E0();
    func_0014D9F8(0);
    func_0014DAC0(0);
    func_002D67F8(0);
    func_0014DDB8();
    movie_stop_prog();
    func_0014BF60();
}

void func_0014F0D0(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        D_0030BDD0[i] = 0;
        D_0030BDD8[i] = 0;
        D_0030BDE0[i] = 0;
    }
    if (TkIsDebug()) {
        func_20592B0();
    }
}

void AtelClearMenuOtakaraFlag(void)
{
    D_0058F933 = 0;
}

void func_0014F148(void)
{
    D_0058F933 = 1;
}

s8 func_0014F158(void)
{
    return D_0058F933;
}

int func_0014F168(void)
{
    if (D_0030BDCC < 0) {
        D_0030BDCC = (TkCdSize(0x2A, 0) + 0x3FF) / 1024 + 0x1F;
    }
    return D_0030BDCC;
}

char *func_0014F1C0(int id)
{
    char *s;

    if (id >= 15) {
        s = (char *)TkMn2GetCommandName(0x30FF);
    } else {
        s = MsGetSaveChrName(id);
        if (func_00138240() == 0) {
            func_0014D718((u8 *)s, (u8 *)D_0058F950);
            s = D_0058F950;
        }
    }
    return s;
}

int func_0014F228(int mode, int group, int minimum, int unused)
{
    int result = 0;
    int total = func_00265F28();
    int i;
    MonsterCaptureEntry (*table)[CAPTURE_GROUP_ENTRY_COUNT] = &D_0036E230;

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

int func_0014F380(int a, int b, int on)
{
    return MsSetSaveCommand(a, (b & 0xFFF) | 0x3000, on);
}

u16 AtelGetItemMapX(void)
{
    return func_00124828()->itemMap.x;
}

u16 AtelGetItemMapY(void)
{
    return func_00124828()->itemMap.y;
}
