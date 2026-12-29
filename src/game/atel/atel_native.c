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

enum {
    CONFIG_HDD_MODE = 0xE, HDD_INSTALLED = 1, HDD_FORMAT_ERROR_3 = 3,
    DOLBY_OPTION_MASK = 1 << 7
};

void TkRefreshHDD(void)
{
    /* A literal in the test drops a saved register and shrinks the frame. */
#ifdef FFX_TARGET_SEP28
    /* The preview keeps the expected status in s1 across the configuration calls. */
    register int installed EE_ONLY(__asm__("$17")) = HDD_INSTALLED;
#else
    int installed = HDD_INSTALLED;
#endif
    SaveMenu *menu = MsGetSaveMenu();
    u8 *cfg = TkGetFFXCofingAdrs();
    s32 enabled = (menu->options.flags >> SAVE_OPTION_HDD) & 1;

    if (hdd_install_error_get() == HDD_FORMAT_ERROR_3 || get_hdd_inst_info() != installed) {
        enabled = 0;
        ATEL_TRACE(g_AtelTraceNoHDD);
    }
    cfg[CONFIG_HDD_MODE] = enabled;
    g_HddMode = enabled;
    TkRefreshHDDMode();
}

void AtelSetDolby(int enabled)
{
    u32 *flags = &MsGetSaveMenu()->options.mask;

    if (enabled) {
        *flags |= DOLBY_OPTION_MASK;
    } else {
        *flags &= ~DOLBY_OPTION_MASK;
    }
    TkRefreshSoundMode();
}

void TkSndUpdate(void);
void SndSqsAllVoiceTerminate(void);

/* Drain sound commands every sixteen effects and every eight music IDs. */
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
    SndMusicStop(ATEL_MUSIC_NONE);
    SndMusicClear(ATEL_MUSIC_NONE);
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
    SndMusicStop(ATEL_MUSIC_NONE);
    SndMusicClear(ATEL_MUSIC_NONE);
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

int AtelGetCommandSize(u8 opcode)
{
    if (AtelCommandHasOperand(opcode)) {
        return 3;
    }
    return 1;
}

enum { SYSTEM_NO_LEVEL = 0xff, SYSTEM_NO_ENTRY = 0xffff, SYSTEM_DEFAULT_ENTRY = -1 };

u8 AtelGetSystemEventLevel(int type, int event)
{
    u8 level = SYSTEM_NO_LEVEL;

    switch (type) {
    case ATEL_ACTOR_CHARACTER:
        level = g_AtelSystemEventLevelsType1[event];
        break;
    case ATEL_ACTOR_LINE:
    case ATEL_ACTOR_BOX:
        level = g_AtelSystemEventLevelsType2[event];
        break;
    case ATEL_ACTOR_COMPACT_LINE:
    case ATEL_ACTOR_COMPACT_BOX:
        level = g_AtelSystemEventLevelsType5[event];
        break;
    case ATEL_ACTOR_NO_POSITION:
    default:
        break;
    }
    return level;
}

AtelSystemEntries *AtelGetSystemEntriesByType(int type)
{
    switch (type) {
    case ATEL_ACTOR_LINE:
    case ATEL_ACTOR_BOX:
        return &g_AtelSystemEntriesType2;
    case ATEL_ACTOR_COMPACT_LINE:
        return &g_AtelSystemEntriesType5;
    case ATEL_ACTOR_COMPACT_BOX:
        return &g_AtelSystemEntriesType6;
    case ATEL_ACTOR_CHARACTER:
    case ATEL_ACTOR_NO_POSITION:
    default:
        return &g_AtelSystemEntriesDefault;
    }
}

u16 AtelGetSystemEventEntry(int type, int event, AtelSystemEntries *entries)
{
    u16 entry = SYSTEM_NO_ENTRY;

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

    saved = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    actor = AtelGetBasicWork(receiver);
    type = AtelGetActorType(receiver);
    level = AtelGetSystemEventLevel(type, event);
    if (entry < 0) {
        entry = AtelGetSystemEventEntry(type, event, actor->systemEntries);
    }
    if (level != SYSTEM_NO_LEVEL && entry != SYSTEM_NO_ENTRY && ((actor->systemEventMask >> event) & 1)) {
        switch (mode) {
        case ATEL_REQUIRE_FREE_LEVEL:
            result = AtelRegistSignalWithoutSameLevel(sender, receiver, ATEL_SIGNAL_REQUEST, level, entry);
            break;
        case ATEL_REQUIRE_FREE_ENTRY:
            result = AtelRegistSignalWithoutSameTag(sender, receiver, ATEL_SIGNAL_REQUEST, level, entry);
            break;
        case ATEL_QUEUE_SIGNAL:
            result = AtelRegistSignal(sender, receiver, ATEL_SIGNAL_REQUEST, level, entry);
            break;
        }
    }
    AtelSetCurrentCtrl(saved);
    return result;
}

int AtelEventSystemRequestFreeLevel(int sender, int receiver, int event)
{
    return AtelEventSystemRequestDirectMain(sender, receiver, event, ATEL_REQUIRE_FREE_LEVEL, SYSTEM_DEFAULT_ENTRY);
}

int AtelEventSystemRequestFreeEntry(int sender, int receiver, int event)
{
    return AtelEventSystemRequestDirectMain(sender, receiver, event, ATEL_REQUIRE_FREE_ENTRY, SYSTEM_DEFAULT_ENTRY);
}

int AtelEventSystemRequestQueue(int sender, int receiver, int event)
{
    return AtelEventSystemRequestDirectMain(sender, receiver, event, ATEL_QUEUE_SIGNAL, SYSTEM_DEFAULT_ENTRY);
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

    saved = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    receiver = AtelGetIDFromCharHandle(chr);
    if (receiver >= 0) {
        result = AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, receiver, event);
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

AtelOperation *AtelGetOperation(u32 opcode)
{
    return g_AtelNativeTables[opcode >> ATEL_NATIVE_TABLE_SHIFT] + (opcode & ATEL_NATIVE_INDEX_MASK);
}

void AtelSetNativeTable(int tableId, AtelOperation *operations)
{
    if (operations) {
        g_AtelNativeTables[tableId] = operations;
    } else {
        g_AtelNativeTables[tableId] = g_AtelOperationsEmpty;
    }
}

/* Every completed native leaves one result. A missing result handler supplies integer zero. */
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

    if ((opcode >> ATEL_NATIVE_TABLE_SHIFT) == ATEL_NATIVE_CAMERA) {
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

enum { EVENT_DEBUG_BYTES = 0x100000, OTHER_DEBUG_BYTES = 0x20000 };
void func_20594F8(char *source, int size, int scriptFlags, void *buffer, int capacity);
void AtelSetUpCtrlWork(int id);
void AtelInitSourceCodeDebugWork(int i, AtelDbgWork *dbg);
void AtelInitActor(void);
void AtelExecCtrlEvent(EvGameState *w);
int AtelRequestMapCamera(ScrBlobQ *bin);
void AtelSetBattleSceneGroup(int i);
extern char g_AtelStrSetupChar[];
extern char g_AtelStrSetupCharDone[];

/* Only actor namespaces get execution state. The remaining namespaces still need their headers. */
void AtelCommonSetUp(int ctrl_id, u8 *actorWork, ScrBlobQ *bin, AtelTextEntry *messages, int scriptFlags, AtelDbgWork *dbg)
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

            if (ctrl_id == ATEL_EVENT_CTRL) {
                func_20594F8(source, size, scriptFlags, buffer, EVENT_DEBUG_BYTES);
            } else {
                func_20594F8(source, size, scriptFlags, buffer, OTHER_DEBUG_BYTES);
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
    info.scriptFlags = scriptFlags;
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

/* Reserve space for extra characters after excluding line and background actors. */
void AtelCharSetUp(ScrBlobQ *bin)
{
    enum { EXTRA_CHARACTERS = 8, MIN_CHARACTERS = 36 };
    EvGameState *ctrl = AtelGetCtrlWork(ATEL_EVENT_CTRL);
    int capacity = ctrl->actorCount;

    capacity -= ctrl->lineCount + ctrl->eventLineCount + ctrl->backgroundCount;
    capacity += AtelGetBinHdrExpandAddChr(bin);
    capacity += EXTRA_CHARACTERS;
    if (capacity < MIN_CHARACTERS) {
        capacity = MIN_CHARACTERS;
    }
    AtelPs2DebugString(g_AtelStrSetupChar2);
    ATEL_TRACE(g_AtelTraceCharTotal, capacity);
    Sg_EventjumpInit(capacity);
    ATEL_TRACE(g_AtelTraceCharRegistered);
}

#ifdef FFX_TARGET_JP
void AtelActorSetUp(u8 *actorWork, ScrBlobQ *script, AtelTextEntry *messages, int scriptFlags, AtelDbgWork *dbg, int actorWorkSize)
#else
void AtelActorSetUp2(u8 *actorWork, ScrBlobQ *script, AtelTextEntry *messages, AtelTextEntry *secondary,
                    int scriptFlags, AtelDbgWork *dbg, int actorWorkSize)
#endif
{
    ScrBlobQ *bin = script;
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

            func_20594F8(source, size, scriptFlags, buffer, EVENT_DEBUG_BYTES);
        }
    }
    ctrl = AtelRequireCtrlWork(ATEL_EVENT_CTRL, bin, actorWork, actorWorkSize);
    ctrl->onEvent = AtelExecCtrlEvent;
    ctrl->messages = messages;
#ifndef FFX_TARGET_JP
    ctrl->alternateMessages = alternate;
#endif
    ctrl->onInit = 0;
    AtelSetUpCtrlWork(ATEL_EVENT_CTRL);
    AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    info.initialize = 1;
    info.controller = ATEL_EVENT_CTRL;
    info.bin = 0;
    info.blob = bin;
    info.scriptFlags = scriptFlags;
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
void AtelActorSetUp(u8 *actorWork, ScrBlobQ *bin, AtelTextEntry *messages, int scriptFlags, AtelDbgWork *dbg, int actorWorkSize)
{
    AtelActorSetUp2(actorWork, bin, messages, messages, scriptFlags, dbg, actorWorkSize);
}
#endif

void AtelCharDispose(void)
{
    ATEL_TRACE(g_AtelTraceEventDispose);
    Sg_EventjumpDispose();
    ATEL_TRACE(g_AtelTraceEventDisposed);
}

void AtelCtrlRemove(int controllerId)
{
    AtelClearCtrlWorkActive(controllerId);
}

char *AtelGetActorLocalVarAdrs(Actor *actor, u32 off)
{
    return actor->localVars + off;
}

void AtelSetMyWorkAdrs(int idx, char *work_ptr);
int AtelGetMyWorkSize(int idx);
int MsAtelChrInit(int ctrl_id);

/* Number the active actors across all binaries before appending the non-actor namespaces. */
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
    s32 binFlags;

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
        binFlags = scriptFlags ? scriptFlags[i] : 0;
        total_actors = AtelGetActorNumber(bin);
        total_ns = AtelGetNamespaceNumber(bin);
        info.scriptFlags = binFlags;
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
        binFlags = scriptFlags ? scriptFlags[i] : 0;
        total_actors = AtelGetActorNumber(bin);
        total_ns = AtelGetNamespaceNumber(bin);
        info.scriptFlags = binFlags;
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
    AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
}

void AtelActorRemove(void)
{
    int i = 0;
    EvGameState *old;
    EvGameState *ctrl;
    int n;

    ATEL_TRACE(g_AtelTraceActorRemove);
    old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    AtelSetUpCtrlWork(ATEL_EVENT_CTRL);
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
                a->flags38.raw &= ~ATEL_BIND_EFFECT;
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
