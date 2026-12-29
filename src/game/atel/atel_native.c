/* tu_081 0x14b260-0x14c3a8: low; ~Atel (config/tu_map.tsv) */
/* Setup of Atel script controllers and dispatch of native functions. It creates the controller and actor work for an
 * event map, a menu script or the battle scripts. The script interpreter calls every native through this file: the
 * top 4 bits of the opcode choose one of 16 tables, the rest the entry. It also sends system events, such as a
 * collision, to an actor as signals; a few sound and HDD option helpers stand at the start. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_motion_names.h"
#include "ffx/chr_atel_ext.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceNoHDD[];
extern const char g_AtelTraceCharTotal[];
extern const char g_AtelTraceCharRegistered[];
extern const char g_AtelTraceNowMap[];
extern const char g_AtelTraceNowEvent[];
extern const char g_AtelTraceEventDispose[];
extern const char g_AtelTraceEventDisposed[];
extern const char g_AtelTraceBattleSetup[];
extern const char g_AtelTraceBattleWork[];
extern const char g_AtelTraceActorRemove[];
extern const char g_AtelTraceActorDisposeElem[];
extern const char g_AtelTraceActorDispose[];
extern const char g_AtelTraceActorRemoved[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

int get_hdd_inst_info(void);
void TkRefreshHDDMode(void);

void TkRefreshHDD(void)
{
#ifdef FFX_TARGET_SEP28
    /* DEBT(REG): keep the expected install status in s1 across the configuration calls. */
    register int one EE_ONLY(__asm__("$17")) = 1;
#else
    int one = 1;
#endif
    SaveMenu *menu = MsGetSaveMenu();
    u8 *cfg = (u8 *)TkGetFFXCofingAdrs();
    s32 flag = (menu->options.flags >> 13) & 1;

    if (hdd_install_error_get() == 3 || get_hdd_inst_info() != one) {
        flag = 0;
        ATEL_TRACE(g_AtelTraceNoHDD);
    }
    cfg[0xE] = flag;
    g_HddMode = flag;
    TkRefreshHDDMode();
}

void AtelSetDolby(int v)
{
    u32 *flags = &MsGetSaveMenu()->options.mask;

    if (v) {
        *flags |= 0x80;
    } else {
        *flags &= ~0x80;
    }
    TkRefreshSoundMode();
}

void TkSndUpdate(void);
void SndSqsAllVoiceTerminate(void);

void AtelStopSoundAll(void)
{
    int i;

    for (i = 1; i < 0x78; i++) {
        SndSepStop(i | 0x80000000);
        if ((i & 0xF) == 0) {
            TkSyncV(0);
            TkSndUpdate();
        }
    }
    SndMusicStop(-1);
    SndMusicClear(-1);
    TkSyncV(0);
    TkSndUpdate();
    for (i = 0; i < 0x100; i++) {
        SndMusicStop(i);
        SndMusicClear(i);
        if ((i & 7) == 0) {
            TkSyncV(0);
            TkSndUpdate();
        }
    }
    TkSyncV(0);
    TkSndUpdate();
    SndMusicStop(-1);
    SndMusicClear(-1);
    TkSyncV(0);
    TkSndUpdate();
    SndSqsAllVoiceTerminate();
    TkSyncV(0);
    TkSndUpdate();
}

s32 AtelGetActorIntConstant(Actor *a, int i)
{
    return ((s32 *)((u8 *)a->blob + a->hdr->intConstantsOffset))[i];
}

float AtelGetActorFloatConstant(Actor *a, int i)
{
    return ((float *)((u8 *)a->blob + a->hdr->floatConstantsOffset))[i];
}

int AtelGetCommandSize(u8 a)
{
    if (AtelCommandHasOperand(a)) {
        return 3;
    }
    return 1;
}

u8 AtelGetSystemEventLevel(int type, int i)
{
    u8 r = 0xFF;

    switch (type) {
    case 1:
        r = g_AtelSystemEventLevelsType1[i];
        break;
    case 2:
    case 3:
        r = g_AtelSystemEventLevelsType2[i];
        break;
    case 5:
    case 6:
        r = g_AtelSystemEventLevelsType5[i];
        break;
    case 4:
    default:
        break;
    }
    return r;
}

AtelSystemEntries *AtelGetSystemEntriesByType(int type)
{
    switch (type) {
    case 2:
    case 3:
        return &g_AtelSystemEntriesType2;
    case 5:
        return &g_AtelSystemEntriesType5;
    case 6:
        return &g_AtelSystemEntriesType6;
    case 1:
    case 4:
    default:
        return &g_AtelSystemEntriesDefault;
    }
}

u16 AtelGetSystemEventEntry(int type, int event, AtelSystemEntries *entries)
{
    u16 entry = 0xFFFF;

    if (entries == 0) {
        entries = AtelGetSystemEntriesByType(type);
    }
    if (entries) {
        u16 *table = entries->entry;
        entry = table[event];
    }
    return entry;
}

int AtelEventSystemRequestDirectMain(int sender, int receiver, int event, int mode, int entry)
{
    EvGameState *saved;
    Actor *actor;
    int level;
    int type;
    int result = 0;

    saved = AtelChangeCurrentCtrl(0);
    actor = AtelGetBasicWork(receiver);
    type = AtelGetActorType(receiver);
    level = AtelGetSystemEventLevel(type, event);
    if (entry < 0) {
        entry = AtelGetSystemEventEntry(type, event, actor->systemEntries);
    }
    if (level != 0xFF && entry != 0xFFFF && ((actor->systemEventMask >> event) & 1)) {
        switch (mode) {
        case ATEL_REQUIRE_FREE_LEVEL:
            result = AtelRegistSignalWithoutSameLevel(sender, receiver, 0, level, entry);
            break;
        case ATEL_REQUIRE_FREE_ENTRY:
            result = AtelRegistSignalWithoutSameTag(sender, receiver, 0, level, entry);
            break;
        case ATEL_QUEUE_SIGNAL:
            result = AtelRegistSignal(sender, receiver, 0, level, entry);
            break;
        }
    }
    AtelSetCurrentCtrl(saved);
    return result;
}

int AtelEventSystemRequestFreeLevel(int sender, int receiver, int event)
{
    return AtelEventSystemRequestDirectMain(sender, receiver, event, ATEL_REQUIRE_FREE_LEVEL, -1);
}

int AtelEventSystemRequestFreeEntry(int sender, int receiver, int event)
{
    return AtelEventSystemRequestDirectMain(sender, receiver, event, ATEL_REQUIRE_FREE_ENTRY, -1);
}

int AtelEventSystemRequestQueue(int sender, int receiver, int event)
{
    return AtelEventSystemRequestDirectMain(sender, receiver, event, ATEL_QUEUE_SIGNAL, -1);
}

int AtelEventSystemRequestQueueEntry(int sender, int receiver, int event, int entry)
{
    return AtelEventSystemRequestDirectMain(sender, receiver, event, ATEL_QUEUE_SIGNAL, entry);
}

int AtelGetIDFromCharHandle(Chr *chr)
{
    int i = 0;
    EvGameState *ctrl = AtelGetCurCtrlWork();

    for (; i < ctrl->actorCount; i++) {
        Actor *a = AtelGetBasicWork(i);

        if (a->bindingType == ATEL_BIND_CHARACTER && a->character == chr) {
            return a->id;
        }
    }
    return -1;
}

int AtelEventSystemRequestByChar(Chr *chr, int event)
{
    EvGameState *saved;
    int receiver;
    int result = 0;

    saved = AtelChangeCurrentCtrl(0);
    receiver = AtelGetIDFromCharHandle(chr);
    if (receiver >= 0) {
        result = AtelEventSystemRequestFreeLevel(0xFFFF, receiver, event);
    }
    AtelSetCurrentCtrl(saved);
    return result;
}

void AtelOperationEmpty(void) {
}

int AtelOperationEmpty_Poll(void)
{
    return 0;
}

#ifndef FFX_PARTIAL_EE
#define EMPTY_OPERATION { (AtelInvoke)AtelOperationEmpty, (AtelPoll)AtelOperationEmpty_Poll, 0, 0 }
AtelOperation g_AtelOperationsEmpty[8] PAL_DATA("atel_empty") = {
    EMPTY_OPERATION, EMPTY_OPERATION, EMPTY_OPERATION, EMPTY_OPERATION,
    EMPTY_OPERATION, EMPTY_OPERATION, EMPTY_OPERATION, EMPTY_OPERATION
};
#undef EMPTY_OPERATION
#endif

AtelOperation *AtelGetOperation(u32 v)
{
    return g_AtelNativeTables[v >> 12] + (v & 0xFFF);
}

void AtelSetNativeTable(int i, AtelOperation *p)
{
    if (p) {
        g_AtelNativeTables[i] = p;
    } else {
        g_AtelNativeTables[i] = g_AtelOperationsEmpty;
    }
}

void AtelCallNativeWithResult(u32 opcode, Actor *a, AtelOpState *operand, ScriptCtx *ctx)
{
    AtelFloatResult floatResult;
    AtelIntResult intResult;
    sptr result;

    floatResult = AtelGetOperation(opcode)->floatResult;
    if (floatResult != 0) {
        AtelPushStackFloat(a, ctx, floatResult(a, operand, ctx));
        return;
    }
    intResult = AtelGetOperation(opcode)->intResult;
    if (intResult != 0) {
        result = intResult(a, operand, ctx);
    } else {
        result = 0;
    }
    AtelPushStackInteger(a, ctx, result);
}

int AtelPollNative(u32 id, Actor *a, AtelOpState *state)
{
    AtelOperation *o = AtelGetOperation(id);

    if (o->poll) {
        return o->poll(a, state);
    }
    return ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}

void AtelCallNative(u32 opcode, Actor *actor, AtelOpState *state, ScriptCtx *ctx)
{
    AtelInvoke invoke;
    int flags;

    if ((opcode >> 12) == 6) {
        flags = actor->flags34.w;
        if (!(flags & ATEL_CAMERA_ATTACHED)) {
            actor->flags34.w = flags | ATEL_CAMERA_OP_UNATTACHED;
        }
    }
    invoke = AtelGetOperation(opcode)->invoke;
    if (invoke != 0) {
        invoke(actor, state, ctx);
    }
}

void func_20594F8(char *source, int size, int c, void *buffer, int capacity);
void AtelSetUpCtrlWork(int id);
void AtelInitSourceCodeDebugWork(int i, AtelDbgWork *dbg);
void AtelInitActor(void);
void AtelExecCtrlEvent(EvGameState *w);
int AtelRequestMapCamera(ScrBlobQ *bin);
void AtelSetBattleSceneGroup(int i);
extern char g_AtelStrSetupChar[];
extern char g_AtelStrSetupCharDone[];

void AtelCommonSetUp(int ctrl_id, u8 *actorWork, ScrBlobQ *bin, AtelTextEntry *messages, int arg4, AtelDbgWork *dbg)
{
    int actor_num = AtelGetActorNumber(bin);
    int ns_num = AtelGetNamespaceNumber(bin);
    int i;
    EvGameState *ctrl;
    AtelBasicInitInfo info;

    if (dbg != 0) {
        for (i = 0; i < dbg->count; i++) {
            char *source = dbg->entries[i].source;
            void *buffer = dbg->entries[i].buffer;
            int size = dbg->entries[i].size;

            if (ctrl_id == 0) {
                func_20594F8(source, size, arg4, buffer, 0x100000);
            } else {
                func_20594F8(source, size, arg4, buffer, 0x20000);
            }
        }
    }
    ctrl = AtelRequireCtrlWork(ctrl_id, bin, actorWork, -1);
    ctrl->messages = messages;
    AtelSetUpCtrlWork(ctrl_id);
    AtelChangeCurrentCtrl(ctrl_id);
    info.initialize = 1;
    info.controller = ctrl_id;
    info.bin = 0;
    info.blob = bin;
    info.scriptFlags = arg4;
    for (i = 0; i < actor_num; i++) {
        ActorHdr *idx_work = AtelGetIndexWork(bin, i);

        info.id = i;
        info.index = i;
        info.hdr = idx_work;
        AtelInitBasicWork(&info, 1);
        AtelInitSourceCodeDebugWork(i, dbg);
    }
    info.initialize = 0;
    for (; i < ns_num; i++) {
        ActorHdr *idx_work = AtelGetIndexWork(bin, i);

        info.id = i;
        info.index = i;
        info.hdr = idx_work;
        AtelInitBasicWork(&info, 1);
        AtelInitSourceCodeDebugWork(i, dbg);
    }
    AtelInitActor();
}

void AtelCharSetUp(ScrBlobQ *p)
{
    EvGameState *res = AtelGetCtrlWork(0);
    int n = res->actorCount;

    n -= res->lineCount + res->eventLineCount + res->backgroundCount;
    n += AtelGetBinHdrExpandAddChr(p);
    n += 8;
    if (n < 0x24) {
        n = 0x24;
    }
    AtelPs2DebugString(g_AtelStrSetupChar2);
    ATEL_TRACE(g_AtelTraceCharTotal, n);
    Sg_EventjumpInit(n);
    ATEL_TRACE(g_AtelTraceCharRegistered);
}

#ifdef FFX_TARGET_JP
void AtelActorSetUp(u8 *actorWork, ScrBlobQ *b, AtelTextEntry *messages, int e, AtelDbgWork *dbg, int g)
#else
void AtelActorSetUp2(u8 *actorWork, ScrBlobQ *b, AtelTextEntry *messages, AtelTextEntry *secondary, int e, AtelDbgWork *dbg, int g)
#endif
{
    ScrBlobQ *bin = b;
#ifndef FFX_TARGET_JP
    AtelTextEntry *alternate = secondary ? secondary : messages;
#endif
    int actor_num = AtelGetActorNumber(bin);
    int ns_num = AtelGetNamespaceNumber(bin);
    int i;
    EvGameState *ctrl;
    AtelBasicInitInfo info;

    if (dbg != 0) {
        for (i = 0; i < dbg->count; i++) {
            char *source = dbg->entries[i].source;
            void *buffer = dbg->entries[i].buffer;
            int size = dbg->entries[i].size;

            func_20594F8(source, size, e, buffer, 0x100000);
        }
    }
    ctrl = AtelRequireCtrlWork(0, bin, actorWork, g);
    ctrl->onEvent = AtelExecCtrlEvent;
    ctrl->messages = messages;
#ifndef FFX_TARGET_JP
    ctrl->alternateMessages = alternate;
#endif
    ctrl->onInit = 0;
    AtelSetUpCtrlWork(0);
    AtelChangeCurrentCtrl(0);
    info.initialize = 1;
    info.controller = 0;
    info.bin = 0;
    info.blob = bin;
    info.scriptFlags = e;
    for (i = 0; i < actor_num; i++) {
        ActorHdr *idx_work = AtelGetIndexWork(bin, i);

        info.id = i;
        info.index = i;
        info.hdr = idx_work;
        AtelInitBasicWork(&info, 1);
        AtelInitSourceCodeDebugWork(i, dbg);
    }
    info.initialize = 0;
    for (; i < ns_num; i++) {
        ActorHdr *idx_work = AtelGetIndexWork(bin, i);

        info.id = i;
        info.index = i;
        info.hdr = idx_work;
        AtelInitBasicWork(&info, 1);
        AtelInitSourceCodeDebugWork(i, dbg);
    }
    AtelPs2DebugString(g_AtelStrSetupChar);
    AtelCharSetUp(bin);
    AtelPs2DebugString(g_AtelStrSetupCharDone);
    ATEL_TRACE(g_AtelTraceNowEvent, AtelGetNowEventJumpId());
    ATEL_TRACE(g_AtelTraceNowMap, AtelGetNowEventJumpMapNo());
    AtelRequestMapCamera(bin);
    AtelSetSaveDicIndex(0);
    AtelSetBattleSceneGroup(0);
    AtelInitActor();
}

#ifndef FFX_TARGET_JP
void AtelActorSetUp(u8 *actorWork, ScrBlobQ *b, AtelTextEntry *c, int d, AtelDbgWork *e, int f)
{
    AtelActorSetUp2(actorWork, b, c, c, d, e, f);
}
#endif

void AtelCharDispose(void)
{
    ATEL_TRACE(g_AtelTraceEventDispose);
    Sg_EventjumpDispose();
    ATEL_TRACE(g_AtelTraceEventDisposed);
}

void AtelCtrlRemove(int a)
{
    AtelClearCtrlWorkActive(a);
}

char *AtelGetActorLocalVarAdrs(Actor *actor, u32 off)
{
    return actor->localVars + off;
}

void AtelSetMyWorkAdrs(int idx, char *work_ptr);
int AtelGetMyWorkSize(int idx);
int MsAtelChrInit(int ctrl_id);

void AtelBattleSetUp(ScrBlobQ **bins, s32 *scriptFlags, int count, void *vars, void *localWork, void *actorWork, int ctrl_id, AtelCtrlHook onEvent)
{
    AtelBasicInitInfo info;
    EvGameState *ctrl;
    int actorId;
    char *localVars = localWork;
    int total_actors;
    int total_lines;
    int total_bgs;
    int total_elines;
    int total_ns;
    int i;
    int j;
    ScrBlobQ *bin;
    s32 sub;

    ATEL_TRACE(g_AtelTraceBattleSetup, ctrl_id);
    ctrl = AtelRequireCtrlWork(ctrl_id, 0, actorWork, -1);
    ctrl->messages = 0;
    ctrl->resolveLocal = AtelGetActorLocalVarAdrs;
    ATEL_TRACE(g_AtelTraceBattleWork, actorWork);
    total_actors = 0;
    total_lines = 0;
    total_elines = 0;
    total_bgs = 0;
    total_ns = 0;
    for (i = 0; i < count; i++) {
        bin = bins[i];

        total_actors += AtelGetActorNumber(bin);
        total_lines += AtelGetLineNumber(bin);
        total_elines += AtelGetELineNumber(bin);
        total_bgs += AtelGetBgNumber(bin);
        total_ns += AtelGetNamespaceNumber(bin);
    }
    ctrl->externalVars = vars;
    ctrl->actorCount = total_actors;
    ctrl->lineCount = total_lines;
    ctrl->backgroundCount = total_bgs;
    ctrl->eventLineCount = total_elines;
    ctrl->namespaceCount = total_ns;
    ctrl->onEvent = onEvent;
    ctrl->scripts = bins;
    ctrl->scriptFlags = scriptFlags;
    AtelSetUpCtrlWork(ctrl_id);
    AtelChangeCurrentCtrl(ctrl_id);

    actorId = 0;
    info.initialize = 1;
    info.controller = ctrl_id;
    for (i = 0; i < count; i++) {
        bin = bins[i];
        sub = scriptFlags ? scriptFlags[i] : 0;
        total_actors = AtelGetActorNumber(bin);
        total_ns = AtelGetNamespaceNumber(bin);
        info.scriptFlags = sub;
        info.bin = i;
        info.blob = bin;
        for (j = 0; j < total_actors; j++) {
            ActorHdr *idx_work = AtelGetIndexWork(bin, j);

            info.id = actorId;
            info.index = j;
            info.hdr = idx_work;
            AtelInitBasicWork(&info, 0);
            AtelSetMyWorkAdrs(actorId, localVars);
            localVars += AtelGetMyWorkSize(actorId);
            actorId++;
        }
    }

    info.initialize = 0;
    for (i = 0; i < count; i++) {
        bin = bins[i];
        sub = scriptFlags ? scriptFlags[i] : 0;
        total_actors = AtelGetActorNumber(bin);
        total_ns = AtelGetNamespaceNumber(bin);
        info.scriptFlags = sub;
        info.bin = i;
        info.blob = bin;
        for (j = total_actors; j < total_ns; j++) {
            ActorHdr *idx_work = AtelGetIndexWork(bin, j);

            info.id = actorId;
            info.index = j;
            info.hdr = idx_work;
            AtelInitBasicWork(&info, 0);
            actorId++;
        }
    }

    MsAtelChrInit(ctrl_id);
    AtelInitActor();
    AtelChangeCurrentCtrl(0);
}

void AtelSetUpCtrlWork(int a);

void AtelActorRemove(void)
{
    int i = 0;
    EvGameState *old;
    EvGameState *ctrl;
    int n;

    ATEL_TRACE(g_AtelTraceActorRemove);
    old = AtelChangeCurrentCtrl(0);
    AtelSetUpCtrlWork(0);
    ctrl = AtelGetCurCtrlWork();
    n = ctrl->actorCount;
    for (; i < n; i++) {
        Actor *a = AtelGetBasicWork(i);

        if (a->bindingType == ATEL_BIND_CHARACTER) {
            int j;

            for (j = 0; j < 2; j++) {
                Chr **p = &a->attachments.bindings.parts.characters[j];
                if (*p != 0) {
                    ATEL_TRACE(g_AtelTraceActorDisposeElem, a->id, *p);
                    TkCh_Dispose(*p);
                    *p = 0;
                }
            }
            if (a->character != 0) {
                ATEL_TRACE(g_AtelTraceActorDispose, a->id, a->character);
                TkCh_Dispose(a->character);
                a->character = 0;
                a->flags38.raw &= ~0x10;
            }
        }
    }
    AtelSetCurrentCtrl(old);
    ATEL_TRACE(g_AtelTraceActorRemoved);
}

#ifndef FFX_PARTIAL_EE
/* AtelGetSystemEventLevel and AtelGetSystemEntriesByType select the two
 * tables independently. An absent level or entry has all bits set. */
u8 g_AtelSystemEventLevelsType1[ATEL_SYSTEM_EVENT_COUNT] PAL_DATA("atel_levels_1") = {
    7, 7, 6, 5, 0xff, 0xff, 0xff, 0xff
};
u8 g_AtelSystemEventLevelsType2[ATEL_SYSTEM_EVENT_COUNT] PAL_DATA("atel_levels_2") = {
    7, 7, 0xff, 3, 5, 4, 2, 0xff
};
u8 g_AtelSystemEventLevelsType5[ATEL_SYSTEM_EVENT_COUNT] PAL_DATA("atel_levels_5") = {
    1, 1, 0xff, 1, 1, 1, 1, 0xff
};
AtelSystemEntries g_AtelSystemEntriesDefault PAL_DATA("atel_events_default") = {
    { 2, 3, 4, 5, 0xffff, 0xffff, 0xffff, 1 }
};
AtelSystemEntries g_AtelSystemEntriesType2 PAL_DATA("atel_events_2") = {
    { 2, 3, 0xffff, 5, 4, 6, 7, 1 }
};
AtelSystemEntries g_AtelSystemEntriesType5 PAL_DATA("atel_events_5") = {
    { 2, 2, 0xffff, 2, 2, 2, 2, 1 }
};
AtelSystemEntries g_AtelSystemEntriesType6 PAL_DATA("atel_events_6") = {
    { 2, 2, 0xffff, 2, 2, 2, 3, 1 }
};
#endif
