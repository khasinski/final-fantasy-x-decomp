/* tu_075 0x141ff0-0x143910: low; ~Atel (config/tu_map.tsv) */
/* Signals between script actors: a request is queued at the receiving actor by its level, and a signal above the
 * actor's current level starts the entry point it names; a waiting sender gets a reply at the start or at the end.
 * The second part gives access to the position and rotation of the event actors, and updates the water flag and the
 * random encounters, fed with the distance the player walked. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_movie.h"
#include "ffx/atel_actor_table.h"

enum { SIGNAL_QUEUED = 1, SIGNAL_RUNNING = 2 };
enum { FLUSH_ALL, KEEP_RUNNING, KEEP_FRESH };
/* The word tests preserve the EE shifts and masks on AtelSignal.meta. */
enum {
    SIGNAL_LEVEL_SHIFT = 16,
    SIGNAL_STATE_SHIFT = 20,
    SIGNAL_STATE_MASK = 7,
    SIGNAL_FRESH = 1 << 23
};

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceFreeSignalActor[];
extern const char g_AtelTraceFreeSignalList[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

void AtelChangeBinaryHeader(Actor *a, ActorBind *s) {
    EvGameState *ctrl = AtelGetCtrlWork(s->controller);
    ScrBlobQ **scripts = ctrl->scripts;
    ScrBlobQ *header;
    int flags;

    if (scripts) {
        header = scripts[s->bin];
        if (ctrl->scriptFlags) {
            flags = ctrl->scriptFlags[s->bin];
        } else {
            flags = 0;
        }
        AtelBindActorHeader(a->id, header, flags, s->index);
    }
}

void AtelStartSignal(Actor *a, AtelSignal *n) {
    ActorBind *s;
    int slot;
    int entry;

    if (n) {
        slot = n->meta.half.flags & ATEL_SIGNAL_LEVEL_MASK;
        entry = n->entry;
        s = AtelGetSlotBind(a, slot);
        a->slotIdx = slot;
        a->signalEntry = entry;
        AtelGetSlotBind(a, slot)->callDepth = 0;
        s->bin = n->bin;
        s->index = n->index;
        s->controller = n->controller;
        AtelInitLevelMove(a, s, slot);
        AtelChangeBinaryHeader(a, s);
        AtelSetBindPCOffset(a, s, AtelGetEntryPoint(a, entry));
    }
}

int AtelDecodeCommand(int id, int mode) {
    return Script_Run(AtelGetBasicWork(id), mode, 1);
}

void AtelLinkSigWorkPrev(AtelSignalLink *p, AtelSignalLink *n) {
    AtelSignalLink *prev = p->prev;

    if (prev) {
        prev->next = n;
    }
    p->prev = n;
    n->prev = prev;
    n->next = p;
}

static inline void AtelInsertSignalAfter(AtelSignalLink *prev, AtelSignalLink *node)
{
    AtelSignalLink *next = prev->next;

    if (next != 0) {
        next->prev = node;
    }
    prev->next = node;
    node->prev = prev;
    node->next = next;
}

void AtelLinkSigWorkButtom(AtelSignalLink *tail, AtelSignalLink *node)
{
    while (tail->next != 0) {
        tail = tail->next;
    }
    AtelInsertSignalAfter(tail, node);
}

void AtelUnlinkSignal(AtelSignalLink *n) {
    AtelSignalLink *prev = n->prev;
    AtelSignalLink *next = n->next;

    if (prev) {
        prev->next = next;
    }
    if (next) {
        next->prev = prev;
    }
}

void AtelReleaseSignalNode(Actor *a, void *p) {
    AtelSignalLink *n = p;

    if (n) {
#ifdef FFX_TARGET_SEP28
        if (a->freeSignals.next == 0) {
            ATEL_TRACE(g_AtelTraceFreeSignalActor, a->id);
            ATEL_TRACE(g_AtelTraceFreeSignalList, a->freeSignals.next);
        }
#endif
        AtelUnlinkSignal(n);
        AtelInsertSignalAfter(a->freeSignals.next, n);
    }
}

void AtelDeleteSignal(int id, AtelSignalLink *n) {
    AtelReleaseSignalNode(AtelGetBasicWork(id), n);
}

/* Dispatch higher levels first. Equal levels keep arrival order, replies go last. */
int AtelRegistSignalMain(AtelSignalRequest *r, int unused)
{
    int receiver = r->receiver;
    int sender = r->sender;
    int kind = r->kind;
    int entry = r->entry;
    int level = r->level;
    Actor *a;
    AtelSignal *n;
    int controller;
    int bin;
    int index;
    int type;

    (void)unused;
    if (receiver == ATEL_NO_ACTOR) {
        return 0;
    }
    a = AtelGetBasicWork(receiver);
    type = a->hdr->type;
    if (type < ATEL_ACTOR_INVALID) {
        if (type >= ATEL_ACTOR_COMPACT_LINE) {
            if (level >= ATEL_COMPACT_SLOTS) {
                level = ATEL_COMPACT_SLOTS - 1;
            }
        }
    }
    n = (AtelSignal *)a->freeSignals.next;
    if (n == 0) {
        AtelReportError(a, ATEL_ERROR_NO_SIGNALS);
        return 0;
    }
    AtelUnlinkSignal((AtelSignalLink *)n);
    if (g_AtelCurCtrlWork->scripts != 0) {
        AtelScriptSignal *script = (AtelScriptSignal *)r;

        controller = script->controller;
        bin = script->bin;
        index = script->index;
    } else {
        ActorBind *s = AtelGetSlotBind(a, 0);

        controller = s->controller;
        bin = s->bin;
        index = s->index;
    }
    n->meta.bits.level = level;
    n->meta.bits.receiver = receiver;
    n->meta.bits.kind = kind;
    n->entry = entry;
    n->controller = controller;
    n->bin = bin;
    n->index = index;
    n->sender = sender;
    n->meta.bits.state = SIGNAL_QUEUED;
    n->meta.bits.fresh = 1;
    if (kind == ATEL_SIGNAL_REPLY) {
        AtelLinkSigWorkButtom((AtelSignalLink *)&a->signals, (AtelSignalLink *)n);
    } else {
        int queuedLevel = (n->meta.raw >> SIGNAL_LEVEL_SHIFT) & ATEL_SIGNAL_LEVEL_MASK;
        AtelSignal *cur = a->signals.first;

        if (cur == 0) {
            AtelSignal *head = (AtelSignal *)&a->signals.first;

            head->next = n;
            n->prev = head;
            n->next = 0;
        } else {
            for (; cur != 0; ) {
                AtelSignal *next = cur->next;

                if (cur->meta.bits.kind == ATEL_SIGNAL_REPLY) {
                    AtelLinkSigWorkPrev((AtelSignalLink *)cur, (AtelSignalLink *)n);
                    break;
                }
                if (cur->meta.bits.level < queuedLevel) {
                    AtelLinkSigWorkPrev((AtelSignalLink *)cur, (AtelSignalLink *)n);
                    break;
                }
                if (next == 0) {
                    cur->next = n;
                    n->prev = cur;
                    n->next = 0;
                    break;
                }
                cur = next;
            }
        }
    }
    if (g_AtelCurCtrlWork->controllerId == ATEL_EVENT_CTRL && sender != ATEL_NO_ACTOR) {
        Actor *src = AtelGetBasicWork(sender);

        if (src->flags34.w & ATEL_PROPAGATE_CYCLE) {
            a->flags34.b.queuedCycles = 1;
        }
    }
    return 1;
}

int AtelRegistSignal2(AtelSignalRequest *r) {
    if (r->receiver == ATEL_NO_ACTOR) {
        return 0;
    }
    return AtelRegistSignalMain(r, -1);
}

int AtelRegistSignal(int sender, int receiver, int kind, int level, int entry) {
    AtelSignalRequest r;

    r.sender = sender;
    r.receiver = receiver;
    r.kind = kind;
    r.level = level;
    r.entry = entry;
    return AtelRegistSignal2(&r);
}

int AtelRegistSignal2WithoutSameLevel(AtelSignalRequest *r) {
    AtelSignal *n;

    if (r->receiver == ATEL_NO_ACTOR) {
        return 0;
    }
    for (n = AtelGetBasicWork(r->receiver)->signals.first; n != 0; n = n->next) {
        if (n->meta.bytes.kind != ATEL_SIGNAL_REPLY && (n->meta.half.flags & ATEL_SIGNAL_LEVEL_MASK) == r->level) {
            return 0;
        }
    }
    return AtelRegistSignalMain(r, -1);
}

int AtelRegistSignalWithoutSameLevel(int sender, int receiver, int kind, int level, int entry) {
    AtelSignalRequest r;

    r.sender = sender;
    r.receiver = receiver;
    r.kind = kind;
    r.level = level;
    r.entry = entry;
    return AtelRegistSignal2WithoutSameLevel(&r);
}

int AtelRegistSignal2WithoutSameTag(AtelSignalRequest *r) {
    AtelSignal *n;

    if (r->receiver == ATEL_NO_ACTOR) {
        return 0;
    }
    for (n = AtelGetBasicWork(r->receiver)->signals.first; n != 0; n = n->next) {
        if (n->meta.bytes.kind != ATEL_SIGNAL_REPLY && n->entry == r->entry) {
            return 0;
        }
    }
    return AtelRegistSignalMain(r, -1);
}

int AtelRegistSignalWithoutSameTag(int sender, int receiver, int kind, int level, int entry) {
    AtelSignalRequest r;

    r.sender = sender;
    r.receiver = receiver;
    r.kind = kind;
    r.level = level;
    r.entry = entry;
    return AtelRegistSignal2WithoutSameTag(&r);
}

void AtelReplyToReqSw(Actor *a, AtelSignal *n) {
    if (n && n->meta.bytes.kind == ATEL_SIGNAL_WAIT_START) {
        AtelRegistSignal(a->id, n->sender, ATEL_SIGNAL_REPLY, n->meta.half.flags & ATEL_SIGNAL_LEVEL_MASK, n->entry);
    }
}

void AtelReplyToReqEw(Actor *a, AtelSignal *n) {
    if (n && n->meta.bytes.kind == ATEL_SIGNAL_WAIT_END) {
        AtelRegistSignal(a->id, n->sender, ATEL_SIGNAL_REPLY, n->meta.half.flags & ATEL_SIGNAL_LEVEL_MASK, n->entry);
    }
}

int AtelGetRequestLevel(int id) {
    return AtelGetBasicWork(id)->slotIdx;
}

int AtelIsSignalQueued(int id, int entry) {
    AtelSignal *n = AtelGetBasicWork(id)->signals.first;
    AtelSignal *next;
    int r = 0;

    while (n != 0) {
        next = n->next;
        if (n->meta.bytes.kind != ATEL_SIGNAL_REPLY && n->entry == entry) {
            r = 1;
            break;
        }
        n = next;
    }
    return r;
}

int Atel_HasSignalFromLevel(int id, int minLevel) {
    AtelSignal *n = AtelGetBasicWork(id)->signals.first;
    AtelSignal *next;
    int r = 0;

    while (n != 0) {
        next = n->next;
        if (n->meta.bytes.kind != ATEL_SIGNAL_REPLY && (n->meta.half.flags & ATEL_SIGNAL_LEVEL_MASK) >= minLevel) {
            r = 1;
            break;
        }
        n = next;
    }
    return r;
}

void AtelDecodeSignal(int id, int level)
{
    Actor *a = AtelGetBasicWork(id);
    AtelSignal *head;
    AtelSignal *pick;

    if (!(a->flags34.w & ATEL_ACTOR_ENABLED)) {
        return;
    }
    if (!(a->flags34.w & ATEL_ACTOR_BATTLE_RESUMED)) {
        if (!(a->flags34.w & ATEL_ACTOR_RUN_IN_BATTLE)) {
            if (MsBattleCheck_thunk() != 0) {
                return;
            }
        }
    }
    if (!(a->flags34.w & ATEL_ACTOR_ACCEPTS_SIGNALS)) {
        return;
    }
    pick = 0;
    {
        int cur = a->slotIdx;
        if (level < 0) {
            level = cur;
        }
    }
    if (level >= ATEL_DECODE_ANY_LEVEL) {
        level = -1;
    }
    head = a->signals.first;
    if (head != 0 && head->meta.bytes.kind != ATEL_SIGNAL_REPLY &&
        (head->meta.half.flags & ATEL_SIGNAL_LEVEL_MASK) > level) {
        pick = head;
    }
    if (pick != 0) {
        if ((pick->meta.raw & (SIGNAL_STATE_MASK << SIGNAL_STATE_SHIFT)) == (SIGNAL_QUEUED << SIGNAL_STATE_SHIFT)) {
            AtelStartSignal(a, pick);
            AtelReplyToReqSw(a, pick);
            pick->meta.bits.state = SIGNAL_RUNNING;
        } else {
            a->slotIdx = pick->meta.bits.level;
            AtelChangeBinaryHeader(a, AtelGetSlotBind(a, a->slotIdx));
        }
        a->activeSignal = pick;
    }
    head = a->signals.first;
    while (head != 0) {
        AtelSignal *next = head->next;
        head->meta.bits.fresh = 0;
        head = next;
    }
}

/* A dropped request may already have a sender waiting for a reply. */
void AtelFlushSignalsFromLevel(Actor *a, int keepThroughLevel, int policy) {
    AtelSignal *n;
    AtelSignal *next;
    int state;

    keepThroughLevel++;
    for (n = a->signals.first; n != 0; n = next) {
        next = n->next;
        if (n->meta.bits.level < keepThroughLevel) {
            continue;
        }
        state = (n->meta.raw >> SIGNAL_STATE_SHIFT) & SIGNAL_STATE_MASK;
        if (policy == KEEP_FRESH && (n->meta.raw & SIGNAL_FRESH)) {
            continue;
        }
        switch (state) {
        case SIGNAL_QUEUED:
            AtelReplyToReqSw(a, n);
            /* fallthrough */
        case SIGNAL_RUNNING:
            if (policy != KEEP_RUNNING) {
                AtelReplyToReqEw(a, n);
            }
            break;
        }
        if (policy == KEEP_RUNNING && state == SIGNAL_RUNNING) {
            continue;
        }
        AtelReleaseSignalNode(a, n);
        if (a->activeSignal == n) {
            a->activeSignal = 0;
        }
    }
}

void AtelSkipReqLevel(int id, int keepThroughLevel) {
    AtelFlushSignalsFromLevel(AtelGetBasicWork(id), keepThroughLevel, FLUSH_ALL);
}

void AtelSkipReqLevel2(int id, int keepThroughLevel) {
    AtelFlushSignalsFromLevel(AtelGetBasicWork(id), keepThroughLevel, KEEP_RUNNING);
}

int AtelGetActorType(int id) {
    if (id < 0 || id >= AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork)) {
        return ATEL_ACTOR_INVALID;
    }
    return AtelGetBasicWork(id)->hdr->type;
}

void AtelInitLevelMove(Actor *a, ActorBind *slot, int level) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorMovement *movement;
    ActorRotation *rotation;

    if (a->hdr->type == ATEL_ACTOR_CHARACTER) {
        movement = &a->movements[level];
        rotation = &a->rotations[level];
        slot->movement = movement;
        slot->rotation = rotation;
        movement->progress = 0.0f;
        movement->durationOrStep = 0.0f;
        movement->targetActor = 0;
        rotation->targetActor = 0;
        movement->flags = 0;
        rotation->flags = 0;
        movement->start.x = st->x;
        movement->start.y = st->y;
        movement->start.z = st->z;
        movement->spline = 0;
        movement->target.x = st->x;
        movement->target.y = st->y;
        movement->target.z = st->z;
        movement->acceleration = 0.0f;
        movement->startSpeedY = 0.0f;
        movement->yaw = 0.0f;
        movement->turnAngle = 0.0f;
        rotation->target.yaw = 0.0f;
        rotation->target.pitch = 0.0f;
        rotation->target.roll = 0.0f;
        rotation->delta.yaw = 0.0f;
        rotation->delta.pitch = 0.0f;
        rotation->delta.roll = 0.0f;
    }
}

void AtelInitLevelMoveParams(Actor *a, ActorBind *slot, s32 level) {
    const float halfTurn = 3.1415927f;
    const float turnStep = halfTurn / 64;
    ActorMovement *movement;
    ActorRotation *rotation;

    movement = &a->movements[level];
    movement->speed = 0.0f;
    movement->yawStep = halfTurn;
    movement->pitchStep = halfTurn;
    rotation = &a->rotations[level];
    rotation->speed = turnStep;
    rotation->alternateSpeed = turnStep;
    rotation->pitchStep = turnStep;
    movement->frameLimit = 90;
    movement->elapsedFrames = 0;
    rotation->rollStep = turnStep;
    rotation->frameLimit = 90;
    rotation->elapsedFrames = 0;
    slot->movement = movement;
    movement->arrivalRadius = 1.0f;
    slot->rotation = rotation;
}

void AtelResetLevel(Actor *a, int n)
{
    ActorBind *slot;

    AtelGetSlotBind(a, n)->callDepth = 0;
    slot = AtelGetSlotBind(a, n);
    AtelChangeBinaryHeader(a, slot);
    AtelSetBindPCOffset(a, slot, AtelGetEntryPoint(a, 0));
    slot->waitKind = ATEL_WAIT_NONE;
    if (a->hdr->type == ATEL_ACTOR_CHARACTER) {
        AtelInitLevelMove(a, slot, n);
    }
    slot->floatReg = 0.0f;
}

/* End the active call, then resume the next signal or restart at entry 1. */
void AtelExecReturn(s32 id, s32 keepThroughLevel, s32 restart)
{
    Actor *actor;
    ActorBind *binding;

    actor = AtelGetBasicWork(id);
    AtelReplyToReqEw(actor, actor->activeSignal);
    AtelReleaseSignalNode(actor, actor->activeSignal);
    actor->activeSignal = 0;
    if (keepThroughLevel >= 0) {
        AtelFlushSignalsFromLevel(actor, keepThroughLevel, KEEP_FRESH);
    }
    AtelDecodeSignal(id, ATEL_DECODE_ANY_LEVEL);
    if (restart != 0) {
        binding = AtelGetSlotBind(actor, actor->slotIdx);
        AtelResetLevel(actor, actor->slotIdx);
        AtelChangeBinaryHeader(actor, binding);
        AtelSetBindPCOffset(actor, binding, AtelGetEntryPoint(actor, 1));
    }
    actor->flags34.w |= ATEL_ACTOR_INIT_DONE;
}

void AtelExecReturn2(int id, int keepThroughLevel, int restart) {
    if (AtelGetBasicWork(id)->slotIdx != 0) {
        AtelExecReturn(id, keepThroughLevel, restart);
    }
}

/* Forced return also discards requests queued since the last decode. */
void AtelExecReturnForce(s32 id, s32 keepThroughLevel, s32 restart)
{
    Actor *actor;
    ActorBind *binding;

    actor = AtelGetBasicWork(id);
    AtelReplyToReqEw(actor, actor->activeSignal);
    AtelReleaseSignalNode(actor, actor->activeSignal);
    actor->activeSignal = 0;
    if (keepThroughLevel >= 0) {
        AtelFlushSignalsFromLevel(actor, keepThroughLevel, FLUSH_ALL);
    }
    AtelDecodeSignal(id, ATEL_DECODE_ANY_LEVEL);
    if (restart != 0) {
        binding = AtelGetSlotBind(actor, actor->slotIdx);
        AtelResetLevel(actor, actor->slotIdx);
        AtelChangeBinaryHeader(actor, binding);
        AtelSetBindPCOffset(actor, binding, AtelGetEntryPoint(actor, 1));
    }
    actor->flags34.w |= ATEL_ACTOR_INIT_DONE;
}

/* This wrapper calls the ordinary return even though its name suggests Force. */
void AtelExecReturnForce2(int id, int keepThroughLevel, int restart) {
    if (AtelGetBasicWork(id)->slotIdx != 0) {
        AtelExecReturn(id, keepThroughLevel, restart);
    }
}

void Atel_GetEventActorPos(int id, float *px, float *py, float *pz) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    ActorState *st;

    if (id < 0 || id >= AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork)) {
        id = g_AtelCurActorIndex;
    }
    st = AtelGetPosWorkAdrs(AtelGetBasicWork(id));
    if (px) {
        *px = st->x;
    }
    if (py) {
        *py = st->y;
    }
    if (pz) {
        *pz = st->z;
    }
    AtelSetCurrentCtrl(old);
}

void Atel_GetEventActorRot(int id, float *pitch, float *yaw, float *roll) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    ActorState *st;

    if (id < 0 || id >= AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork)) {
        id = g_AtelCurActorIndex;
    }
    st = AtelGetPosWorkAdrs(AtelGetBasicWork(id));
    if (pitch) {
        *pitch = st->pose.rotation.pitch;
    }
    if (roll) {
        *roll = st->pose.rotation.roll;
    }
    if (yaw) {
        *yaw = st->pose.rotation.yaw;
    }
    AtelSetCurrentCtrl(old);
}

void AtelSetBattleStatus(int enabled) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);

    g_AtelCurCtrlWork->eventFlags.b.encounters = (enabled != 0);
    AtelSetCurrentCtrl(old);
}

int AtelGetBattleStatus(void) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    int enabled = g_AtelCurCtrlWork->eventFlags.b.encounters;

    AtelSetCurrentCtrl(old);
    return enabled;
}

void AtelSetBattleStatusSys(int enabled) {
    TkGetSaveEventAddress()->control10.b.encounters = (enabled != 0);
}

int AtelGetBattleStatusSys(void) {
    return TkGetSaveEventAddress()->control10.b.encounters;
}

void AtelSetBattleStatusDummyEnc(int enabled) {
    TkGetSaveEventAddress()->control10.b.dummyEncounters = (enabled != 0);
}

int AtelGetBattleStatusDummyEnc(void) {
    return TkGetSaveEventAddress()->control10.b.dummyEncounters;
}

int AtelGetMapWaterFlag(void) {
    SaveData *r = TkGetSaveEventAddress();
    int v;

    if (MsBattleCheck_thunk() != 0) {
        return 0;
    }
    v = yiGetMapFlags();
    if (v >= 0) {
        r->mapHasWater = v & 1;
    }
    return r->mapHasWater;
}

void AtelSetInWater(int v);

void AtelUpdateWaterStatus(void) {
    float pos[4];
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);

    if (AtelGetMapWaterFlag() == 0) {
        if (g_AtelCurCtrlWork->flags.w & ATEL_CTRL_CAMERA_WATER) {
            MsCameraGetPosNow(1, pos);
            if (g_AtelCurCtrlWork->cameraWaterLevel <= pos[1]) {
                AtelSetInWater(1);
            } else {
                AtelSetInWater(0);
            }
        } else {
            AtelSetInWater(0);
        }
    } else {
        AtelSetInWater(1);
    }
    AtelSetCurrentCtrl(old);
}

extern void MsWalkAbilityProcess(float);
extern int MsBattleEncountExe(int, int, float);

/* Walking abilities use all eligible movement. Encounter distance also
 * requires the event and save switches and excludes pause frames. */
void AtelUpdateBattleStatus(void)
{
    const u32 required = ATEL_CTRL_INIT_DONE | ATEL_CTRL_UC;
    const u32 blocked = ATEL_CTRL_UC_BLOCKED | ATEL_CTRL_SKIP_WALK | ATEL_CTRL_DEBUG_NO_ENCOUNTER;
    int encounter = 0;
    int walk = 0;
    SysVt *cd = GetCD();
    float encounterDistance = 0.0f;

    AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    if (AtelGetCtrlWorkStatus(ATEL_EVENT_CTRL) != 0) {
        SaveData *rec = TkGetSaveEventAddress();
        float dist;
        if (((u32)g_AtelCurCtrlWork->eventFlags.w >> ATEL_JUMP_PENDING_SHIFT) & 1) {
            MsBattleExeClear();
        }
        dist = TkMtSquareRoot(TkMtSquareAdd(
            g_AtelCurCtrlWork->motion.previous[0] - g_AtelCurCtrlWork->motion.current[0],
            g_AtelCurCtrlWork->motion.previous[1] - g_AtelCurCtrlWork->motion.current[1],
            g_AtelCurCtrlWork->motion.previous[2] - g_AtelCurCtrlWork->motion.current[2]));
        if (g_AtelCurCtrlWork->controlledActorId != ATEL_NO_ACTOR &&
            (g_AtelCurCtrlWork->flags.w & (blocked | required)) == required && g_AtelCurCtrlWork->activeFrames >= 7) {
            u32 flags = g_AtelCurCtrlWork->eventFlags.w;
            if ((flags & ATEL_ENCOUNTERS) && (rec->control10.flags & (SAVE_ENCOUNTERS | SAVE_DUMMY_ENCOUNTERS))) {
                if (!((flags >> ATEL_PAUSE_REQUEST_SHIFT) & 1)) {
                    encounterDistance = dist;
                    encounter = 1;
                }
            }
            walk = 1;
        }
        if (walk != 0 && MsBattleCheck_thunk() == 0 && !(g_AtelCurCtrlWork->flags.w & ATEL_CTRL_BATTLE_MASK)) {
            MsWalkAbilityProcess(dist);
        }
        if (MsBattleCheck_thunk() == 0 && !(g_AtelCurCtrlWork->flags.w & ATEL_CTRL_BATTLE_MASK) &&
            SndIsReadStatus_thunk() == 0 && cd->sync(1) == 0 && encounter != 0) {
            int mapId = Atel_GetBattleMapId(AtelGetNowEventJumpMapNo());
            int group = AtelGetBattleSceneGroup();
            MsBattleEncountExe(mapId, group, encounterDistance);
        }
    }
    g_AtelCurCtrlWork->flags.w &= ~ATEL_CTRL_SKIP_WALK;
    g_AtelCurCtrlWork->flags.w &= ~ATEL_CTRL_BIT9;
}

void AtelSetEventActorPos(int id, float x, float y, float z) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    ActorState *st;

    if (id < 0 || id >= AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork)) {
        id = g_AtelCurActorIndex;
    }
    st = AtelGetPosWorkAdrs(AtelGetBasicWork(id));
    st->x = x;
    st->y = y;
    st->z = z;
    AtelSetCurrentCtrl(old);
}

void AtelSetEventActorRot(int id, float pitch, float yaw, float roll) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    ActorState *st;

    if (id < 0 || id >= AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork)) {
        id = g_AtelCurActorIndex;
    }
    st = AtelGetPosWorkAdrs(AtelGetBasicWork(id));
    st->pose.rotation.pitch = pitch;
    st->pose.rotation.yaw = yaw;
    st->pose.rotation.roll = roll;
    AtelSetCurrentCtrl(old);
}

void AtelGetEventActorPosRot(int id, int rotation, float *x, float *y, float *z) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    ActorState *st;

    if (id < 0 || id >= AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork)) {
        id = g_AtelCurActorIndex;
    }
    st = AtelGetPosWorkAdrs(AtelGetBasicWork(id));
    if (rotation) {
        if (x) {
            *x = st->pose.rotation.pitch;
        }
        if (y) {
            *y = st->pose.rotation.yaw;
        }
        if (z) {
            *z = st->pose.rotation.roll;
        }
    } else {
        if (x) {
            *x = st->x;
        }
        if (y) {
            *y = st->y;
        }
        if (z) {
            *z = st->z;
        }
    }
    AtelSetCurrentCtrl(old);
}

void AtelSetEventActorPosRot(int id, int rotation, float x, float y, float z) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    ActorState *st;

    if (id < 0 || id >= AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork)) {
        id = g_AtelCurActorIndex;
    }
    st = AtelGetPosWorkAdrs(AtelGetBasicWork(id));
    if (rotation) {
        st->pose.rotation.pitch = x;
        st->pose.rotation.yaw = y;
        st->pose.rotation.roll = z;
    } else {
        st->x = x;
        st->y = y;
        st->z = z;
    }
    AtelSetCurrentCtrl(old);
}
