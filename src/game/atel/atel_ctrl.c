/* tu_077 0x143bd0-0x145938: low; ~Atel (config/tu_map.tsv) */
/* Sets up and runs the script controllers. It fills the controller and actor work with default values when an event,
 * battle or menu script starts, and runs the active controllers: 0 to 5 for event and battle from the event frame, 6
 * from the menu. It also tracks the message windows, and switches the player's control of the character on and off. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_movie.h"
#include "ffx/atel_actor_table.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_screens.h"

enum { ATEL_DEBUG_BUFFERS = 8, SYSTEM_EVENTS_ALL = (1 << ATEL_SYSTEM_EVENT_COUNT) - 1 };

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceRecoverUC[];
extern const char g_AtelTraceCtrlSeparator[];
extern const char g_AtelTraceCtrlExec[];
extern const char g_AtelTraceCtrlBasic[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

void AtelClearCtrlBreakPointers(int id) {
    EvGameState *old = AtelChangeCurrentCtrl(id);
    int i;

    for (i = 3; i >= 0; i--) {
        g_AtelCurCtrlWork->breakpoints[i].key = -1;
    }
    AtelSetCurrentCtrl(old);
}

int AtelGetMyWorkSize(int id) {
    return (AtelGetBasicWork(id)->hdr->localBytes + 15) / 16 * 16;
}

/* A separate battle work area takes precedence over the script's embedded local variables. */
void AtelClearActorLocalVars(Actor *a) {
    ActorHdr *hdr = a->hdr;
    char *p = 0;
    int n = 0;

    if (hdr->localsOffset != 0) {
        p = (char *)a->blob + hdr->localsOffset;
        n = hdr->localBytes;
    }
    if (a->localVars != 0) {
        n = hdr->localBytes;
        p = a->localVars;
    }
    if (p != 0 && n != 0 && n > 0) {
        do {
            *p++ = 0;
            n--;
        } while (n > 0);
    }
}

void AtelSetMyWorkAdrs(int id, char *vars) {
    Actor *a = AtelGetBasicWork(id);

    a->localVars = vars;
    AtelClearActorLocalVars(a);
}

void AtelInitInternalActorWork(int id) {
    Actor *a = AtelGetBasicWork(id);
    int i;

    for (i = ATEL_INT_REGS - 1; i >= 0; i--) {
        a->intRegs[i] = 0;
    }
    for (i = ATEL_FLOAT_REGS - 1; i >= 0; i--) {
        a->floatRegs[i] = 0.0f;
    }
}

int AtelGetEventMapCameraId(void) {
    EvGameState *old = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    int cameraActorId = g_AtelCurCtrlWork->script->cameraActorId;

    AtelSetCurrentCtrl(old);
    return cameraActorId;
}

int AtelRequestMapCamera(ScrBlobQ *script) {
    int cameraActorId = script->cameraActorId;
    int requested = 0;
    int entry;

    if (cameraActorId != ATEL_NO_ACTOR) {
        entry = AtelGetBinHdrCamInfo(script, -1)->entrance;
        if (entry != 0) {
            AtelRegistSignal(ATEL_NO_ACTOR, cameraActorId, ATEL_SIGNAL_REQUEST, 1, entry);
            requested = 1;
        }
    }
    return requested;
}

/* Extend the compact actor's free list with all nodes from the additional pool. */
void Atel_FreeLineSignals(Actor *a)
{
    int type = a->hdr->type;
    AtelExtraSignalPool *pool;
    AtelSignalNode *node;
    AtelSignalLink *head;
    AtelSignalLink *next;
    int remaining;

    if (type < ATEL_ACTOR_INVALID) {
        if (type >= ATEL_ACTOR_COMPACT_LINE) {
            pool = a->work.compact.extraPool;
            if (pool != 0) {
                node = pool->nodes;
                head = &a->freeSignals;
                remaining = ATEL_SIGNAL_NODES - 1;
                do {
                    next = a->freeSignals.next;
                    if (next != 0) {
                        next->prev = &node->link;
                    }
                    a->freeSignals.next = &node->link;
                    remaining--;
                    node->link.next = next;
                    node->link.prev = head;
                    node++;
                } while (remaining >= 0);
            }
        }
    }
}

void Atel_ResetLineTable(Actor *a)
{
    int type = a->hdr->type;
    AtelExtraSignalPool *pool;
    int index;

    if (type < ATEL_ACTOR_INVALID) {
        if (type >= ATEL_ACTOR_COMPACT_LINE) {
            pool = a->work.compact.extraPool;
            if (pool != 0) {
                for (index = 0; index < ATEL_CROSSING_TARGETS; index++) {
                    pool->targets[index].actorId = ATEL_CROSSING_UNUSED;
                    pool->targets[index].signalEntry = 0;
                    pool->targets[index].side = ATEL_CROSSING_UNSET;
                }
            }
        }
    }
}

/* A negative ID accepts the first matching signal entry, regardless of the crossing actor. */
int Script_LineActorSide(Actor *a, int id)
{
    int type = a->hdr->type;
    int res = -1;
    AtelExtraSignalPool *pool;
    AtelSignal *signal;
    int i;

    if (type < ATEL_ACTOR_INVALID) {
        if (type >= ATEL_ACTOR_COMPACT_LINE) {
            pool = a->work.compact.extraPool;
            signal = a->activeSignal;
            if (pool != 0 && signal != 0) {
                u16 signalEntry = signal->entry;
                if (id >= 0) {
                    for (i = 0; i < ATEL_CROSSING_TARGETS; i++) {
                        if (pool->targets[i].signalEntry == signalEntry && pool->targets[i].actorId == id) {
                            res = pool->targets[i].side;
                            break;
                        }
                    }
                } else {
                    for (i = 0; i < ATEL_CROSSING_TARGETS; i++) {
                        if (pool->targets[i].signalEntry == signalEntry) {
                            res = pool->targets[i].side;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (res == ATEL_CROSSING_UNSET) {
        res = -1;
    }
    return res;
}

int Script_SetCrossingTarget(Actor *a, int id, int signalEntry)
{
    int type = a->hdr->type;
    int idx = -1;
    AtelExtraSignalPool *pool;
    int i;

    /* Update the actor in place or take the last free slot. */
    if (type < ATEL_ACTOR_INVALID) {
        if (type >= ATEL_ACTOR_COMPACT_LINE) {
            pool = a->work.compact.extraPool;
            if (pool != 0) {
                for (i = 0; i < ATEL_CROSSING_TARGETS; i++) {
                    if (pool->targets[i].actorId == id) {
                        idx = i;
                    }
                }
                if (idx < 0) {
                    for (i = 0; i < ATEL_CROSSING_TARGETS; i++) {
                        if (pool->targets[i].actorId == ATEL_CROSSING_UNUSED || pool->targets[i].signalEntry == 0) {
                            idx = i;
                        }
                    }
                }
                if (idx >= 0) {
                    pool->targets[idx].actorId = id;
                    pool->targets[idx].signalEntry = signalEntry;
                    pool->targets[idx].side = ATEL_CROSSING_UNSET;
                }
            }
        }
    }
    if (idx >= 0) {
        idx = 1;
    } else {
        idx = 0;
    }
    return idx;
}

void Atel_SetLineTable(Actor *a, AtelExtraSignalPool *pool) {
    int type = a->hdr->type;

    if (type < ATEL_ACTOR_INVALID) {
        if (type >= ATEL_ACTOR_COMPACT_LINE) {
            a->work.compact.extraPool = pool;
        }
    }
    Atel_FreeLineSignals(a);
    Atel_ResetLineTable(a);
}

void Atel_InitFreeSignals(Actor *a)
{
    int type = a->hdr->type;
    AtelSignalLink *head;
    AtelSignalLink *next;
    AtelSignalNode *node;
    int remaining;

    if (type < ATEL_ACTOR_INVALID) {
        head = &a->freeSignals;
        if (type >= ATEL_ACTOR_COMPACT_LINE) {
            a->work.compact.extraPool = 0;
            node = a->work.compact.signalNodes;
            remaining = ATEL_COMPACT_SIGNAL_NODES - 1;
            do {
                next = a->freeSignals.next;
                if (next != 0) {
                    next->prev = &node->link;
                }
                a->freeSignals.next = &node->link;
                remaining--;
                node->link.next = next;
                node->link.prev = head;
                node++;
            } while (remaining >= 0);
            return;
        }
    } else {
        head = &a->freeSignals;
    }
    node = a->signalNodes;
    remaining = ATEL_SIGNAL_NODES - 1;
    do {
        next = a->freeSignals.next;
        if (next != 0) {
            next->prev = &node->link;
        }
        a->freeSignals.next = &node->link;
        remaining--;
        node->link.next = next;
        node->link.prev = head;
        node++;
    } while (remaining >= 0);
}

u8 *AtelGetBattleIdAdrs2(Actor *a) {
    return &a->battleCharacterId;
}

u8 *AtelGetBattleIdAdrs(int id) {
    return AtelGetBattleIdAdrs2(AtelGetBasicWork(id));
}

extern void AtelResetLevel(Actor *a, int i);

void AtelInitBasicWork(AtelBasicInitInfo *arg, int clearMyWork)
{
    int initialize = arg->initialize;
    int id = arg->id;
    int controller = arg->controller;
    int bin = arg->bin;
    int index = arg->index;
    ActorHdr *hdr = arg->hdr;
    void *blob = arg->blob;
    int scriptFlags = arg->scriptFlags;
    Actor *a = AtelGetBasicWork(id);
    int i;
    int j;
    int type;
    ActorState *pos;
    ActorBind *bind;
    AtelScriptSignal sig;

    a->blob = blob;
    a->scriptFlags = scriptFlags;
    a->hdr = hdr;
    a->id = id;
    for (i = ATEL_DEBUG_BUFFERS - 1; i >= 0; i--) {
        a->data.debugBuffers[i] = 0;
    }
    if (initialize == 0) {
        return;
    }
    a->config.origin.controller = controller;
    a->config.origin.bin = bin;
    a->localVars = 0;
    AtelClearStack(&a->stack);
    {
        ActorHdr *h = a->hdr;

        for (i = ATEL_INT_REGS - 1; i >= 0; i--) {
            a->intRegs[i] = 0;
        }
        for (i = ATEL_FLOAT_REGS - 1; i >= 0; i--) {
            a->floatRegs[i] = 0;
        }
        switch (h->type) {
        case ATEL_ACTOR_COMPACT_LINE:
        case ATEL_ACTOR_COMPACT_BOX:
            for (j = 0; j < ATEL_COMPACT_SLOTS; j++) {
                ActorBind *b = AtelGetSlotBind(a, j);
                b->controller = controller;
                b->bin = bin;
                b->index = index;
                AtelResetLevel(a, j);
            }
            break;
        default:
            for (j = 0; j < ATEL_ACTOR_SLOTS; j++) {
                bind = AtelGetSlotBind(a, j);
                bind->controller = controller;
                bind->bin = bin;
                bind->index = index;
                AtelResetLevel(a, j);
                if (a->hdr->type == ATEL_ACTOR_CHARACTER) {
                    AtelInitLevelMoveParams(a, bind, j);
                }
            }
            break;
        }
    }
    AtelSetActorSpeed(id, 1.0f);
    a->flags34.b.enabled = 1;
    a->flags34.b.battleResumed = 1;
    a->flags34.b.acceptsSignals = 1;
    a->flags34.b.initDone = 0;
    a->flags34.b.userControlled = 0;
    a->flags34.b.touching = 0;
    a->flags34.b.triggerEnabled = 0;
    a->flags34.b.insideBox = 0;
    a->flags34.b.b0 = 0;
    a->flags34.b.ucEnabled = 0;
    a->flags34.b.ucCtrlCharEnabled = 0;
    a->flags34.b.execState = ATEL_EXEC_RUNNING;
    a->flags34.b.triggerMode = 0;
    a->flags34.b.b15 = 0;
    a->flags34.b.triggerDirty = 0;
    a->flags34.b.crossingSide = ATEL_CROSSING_UNSET;
    a->flags34.b.cameraAttached = 0;
    a->flags34.b.cameraOpUnattached = 0;
    a->flags38.bits.forcePosition = 0;
    a->flags38.bits.b1 = 0;
    a->flags38.bits.keepBattlePos = 0;
    a->flags38.bits.keepBattleMotion = 0;
    a->flags38.bits.bindEffect = 0;
    a->flags38.bits.bindWalk = 1;
    a->flags38.bits.bindBreath = 0;
    a->flags38.bits.bindWater = 0;
    a->flags38.bits.keepBattlePosParty = 0;
    a->flags38.bits.removeElement0 = 0;
    a->flags38.bits.removeElement1 = 0;
    a->flags38.bits.keepResourceHidden = 0;
    a->flags38.bits.forceShow = 0;
    a->eventLinkFlags = 0;
    a->slotIdx = 0;
    a->signals.prev = 0;
    a->signals.first = 0;
    a->freeSignals.prev = 0;
    a->freeSignals.next = 0;
    a->activeSignal = 0;
    a->guideMapFlagsOverride = 0;
    if (g_AtelCurCtrlWork->controllerId < 2) {
        a->flags34.b.runInBattle = 0;
    } else {
        a->flags34.b.runInBattle = 1;
    }
    a->flags34.b.activeCycles = 0;
    a->flags34.b.queuedCycles = 0;
    a->flags34.b.minimapVisible = 1;
    a->flags34.b.propagateCycle = 0;
    a->flags34.b.savedMotionGroups = 0;
    a->flags34.b.runInBattleEnd = 0;
    a->config.bytes.soundId = ATEL_FOOT_DEFAULT;
    a->boundPcId = ATEL_PC_NONE;
    a->frameScale = 1.0f;
    a->systemEntries = 0;
    a->bindingType = ATEL_BIND_NONE;
    a->bindingId = 0;
    a->character = 0;
    a->frameAccumulator = 0;
    a->cameraHandle = 0;
    a->config.bytes.bAD = 0;
    type = a->hdr->type;
    pos = AtelGetPosWorkAdrs(a);
    switch (type) {
    case ATEL_ACTOR_NO_POSITION:
        a->flags34.b.triggerEnabled = 1;
        break;
    case ATEL_ACTOR_CHARACTER:
        for (i = 0; i < 2; i++) {
            a->attachments.bindings.parts.characters[i] = 0;
            a->attachments.bindings.parts.elementIds[i] = 0;
            a->attachments.modelIds[i] = 0;
            a->attachments.clipFlags[i].enabled = 1;
            a->attachments.clipFlags[i].mode = 0;
            a->attachments.clipFlags[i].rest = 0;
        }
        a->attachmentMask = 0;
        a->flags34.b.triggerEnabled = 1;
        for (i = 0; i < ATEL_PARTICLE_SLOTS; i++) {
            a->particles[i].position.x = 0;
            a->particles[i].position.y = 0;
            a->particles[i].idAndFlags = 0;
            a->particles[i].target = 0;
            a->particles[i].position.z = 0;
        }
        /* fallthrough */
    case ATEL_ACTOR_LINE:
    case ATEL_ACTOR_BOX:
    case ATEL_ACTOR_COMPACT_LINE:
    case ATEL_ACTOR_COMPACT_BOX:
        pos->targetActor = ATEL_NO_ACTOR;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
        pos->speed = 0.0f;
        pos->halfHeight = 0.0f;
        pos->px = 0.0f;
        pos->py = 0.0f;
        pos->pz = 0.0f;
        pos->interactionHalfHeight = -1.0f;
        pos->moveYaw = 0.0f;
        pos->movePitch = 0.0f;
        pos->pose.rotation.yaw = 0.0f;
        pos->pose.rotation.pitch = 0.0f;
        pos->pose.rotation.roll = 0.0f;
        pos->interaction.facingAngle = 1.0471976f;
        pos->f4C = 1.0471976f;
        if (type == ATEL_ACTOR_CHARACTER) {
            pos->f44 = 1.0f;
            pos->interaction.radius = 2.0f;
            pos->contactRadius = 1.5f;
            pos->halfHeight = 5.0f;
            a->movementDelayFrames = 10;
            for (i = ATEL_ACTOR_ARGS - 1; i >= 0; i--) {
                a->scriptValues.args[i] = 0;
            }
            a->scriptValues.scalar = 0;
        } else {
            pos->halfHeight = -1.0f;
            pos->contactRadius = 1.0f;
            pos->interaction.radius = 0.0f;
            pos->f44 = 0.0f;
        }
        break;
    }
    switch (hdr->type) {
    case ATEL_ACTOR_CHARACTER:
        a->systemEventMask = SYSTEM_EVENTS_ALL & ~(1 << ATEL_EVENT_TOUCH);
        break;
    case ATEL_ACTOR_NO_POSITION:
        a->systemEventMask = 0;
        break;
    case ATEL_ACTOR_LINE:
    case ATEL_ACTOR_BOX:
    case ATEL_ACTOR_COMPACT_LINE:
    case ATEL_ACTOR_COMPACT_BOX:
        a->systemEventMask = SYSTEM_EVENTS_ALL;
        break;
    }
    Atel_InitFreeSignals(a);
    if (clearMyWork != 0) {
        AtelClearActorLocalVars(a);
    }
    {
        /* Entry 0 initializes the actor at high priority. Entry 1 runs at the base level. */
        ActorBind *base = AtelGetSlotBind(a, 0);
        sig.request.sender = ATEL_NO_ACTOR;
        sig.controller = base->controller;
        sig.bin = base->bin;
        sig.index = base->index;
        sig.request.level = 7;
        sig.request.receiver = id;
        sig.request.kind = ATEL_SIGNAL_REQUEST;
        sig.request.entry = 0;
    }
    AtelRegistSignal2(&sig.request);
    sig.request.level = 0;
    sig.request.entry = 1;
    AtelRegistSignal2(&sig.request);
    AtelDecodeSignal(id, ATEL_DECODE_ANY_LEVEL);
}

s32 AtelGetMyBufferSize(ScrBlobQ *bin) {
    int count;
    int i;
    int size = 0;
    ActorHdr *hdr;

    count = AtelGetActorNumber(bin);
    for (i = 0; i < count; i++) {
        hdr = AtelGetIndexWork(bin, i);
        size += ((hdr->localBytes + 15) / 16) * 16;
    }
    return size;
}

void AtelInitSourceCodeDebugWork(int id, AtelDbgWork *src)
{
    if (src != 0) {
        Actor *x = AtelGetBasicWork(id);
        int i = src->count - 1;
        i = (i >= 0) ? ((i < ATEL_DEBUG_BUFFERS) ? i : ATEL_DEBUG_BUFFERS - 1) : 0;
        for (; i >= 0; i--) {
            x->data.debugBuffers[i] = src->entries[i].buffer;
        }
    }
}

void AtelRemoveCtrlWork(int i) {
    EvGameState *r = AtelGetCtrlWork(i);

    r->flags.w &= ~ATEL_CTRL_ACTIVE;
    r->script = 0;
}

void Event_SetPlayer(int id)
{
    ActorState *st;
    EvGameState *s;
    float x, y, z;

    g_AtelCurCtrlWork->controlledActorId = id;
    if (id != ATEL_NO_ACTOR) {
        st = AtelGetPosWorkAdrs(AtelGetBasicWork(id));
        s = g_AtelCurCtrlWork;
        x = st->x;
        y = st->y;
        z = st->z;
        s->motion.previous[0] = x;
        s->motion.previous[1] = y;
        s->motion.previous[2] = z;
        s->motion.current[0] = x;
        s->motion.current[1] = y;
        s->motion.current[2] = z;
    }
}

void AtelSetMenuExecStatus(int v);

void Atel_ResetMsgWindowBank(s32 mode) {
    s32 old = AtelGetMenuExecStatus();
    AtelMessageWindow *win;
    s32 i;

    AtelSetMenuExecStatus(mode);
    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        win = AtelGetMesWinWork(i);
        win->x = 0;
        win->y = 0;
        win->width = MENU_SCREEN_W;
        win->height = MENU_SCREEN_H;
        win->col.w = 0x50000080;
#ifndef FFX_ATEL_SHORT_WINDOW
        win->extraTypeFlags = 0;
#endif
        win->message = g_AtelEmptyMessage;
        win->status = TO_MSG_IDLE;
        win->options = 0;
        win->alignment = 0;
        win->flags = 0;
        win->initialChoice = 0;
        win->cancelChoice = 0;
    }
    AtelSetMenuExecStatus(old);
}

void AtelResetMsgWindowBanks(void) {
    int i = 0;

    do {
        Atel_ResetMsgWindowBank(i);
        i++;
    } while (i < 2);
}

int Atel_GetWindowStatus(int id) {
    return AtelGetMesWinWork(id)->status;
}


/* Give the last waiting window focus and restore player control after battle and choices. */
void AtelUpdateWindowStatus(void)
{
    int activeWindow = 0;
    int refresh = 0;
    int hasSelection = 0;
    int i;

    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        AtelMessageWindow *window = AtelGetMesWinWork(i);
        window->status = TOGetWindowStatus(i);
        if (window->status == TO_MSG_CLEAR) {
            window->status = TO_MSG_IDLE;
        }
        if (window->status != TO_MSG_IDLE) {
            if (window->flags & ATEL_MSG_CHOICE) {
                hasSelection = 1;
            }
        }
        if (window->status == TO_MSG_OPEN) {
            if (window->flags & (ATEL_MSG_CHOICE | ATEL_MSG_WAIT | ATEL_MSG_WAIT_CHOICE)) {
                activeWindow = i;
            }
        }
    }
    if (g_AtelCurCtrlWork->controllerId == ATEL_EVENT_CTRL) {
        if (g_AtelCurCtrlWork->ucRecoveryFrames != 0 && !AtelCheckMenuOtakaraFlag() && !AtelGetMenuExecStatus() && !MsBattleCheck_thunk()) {
            int c = g_AtelCurCtrlWork->ucRecoveryFrames;
            c--;
            if (c == 0) {
                g_AtelCurCtrlWork->flags.init.ucRecovery = 0;
                refresh = 1;
                ATEL_TRACE(g_AtelTraceRecoverUC);
            }
            if (c < 0) {
                c = 0;
            }
            g_AtelCurCtrlWork->ucRecoveryFrames = c;
        }
        if (g_AtelCurCtrlWork->flags.init.selecting != hasSelection) {
            if (!(g_AtelCurCtrlWork->flags.u & ATEL_CTRL_BLOCK_ON_CHOICE)) {
                g_AtelCurCtrlWork->flags.init.selecting = 0;
            } else {
                g_AtelCurCtrlWork->flags.init.selecting = hasSelection;
            }
            refresh = 1;
        }
        if (refresh) {
            Atel_UcRestore();
        }
        g_AtelCurCtrlWork->flags.init.hideMap = ((g_AtelCurCtrlWork->flags.u & (ATEL_CTRL_UC | ATEL_CTRL_SELECTING)) != ATEL_CTRL_UC);
    }
    TOSetMessageWindowFocus(activeWindow);
}

/* Return 2 for a choice, 1 for an ordinary message awaiting input and 0 for no blocking window. */
int Atel_WindowsBusy(void)
{
    int i;
    AtelMessageWindow *window;
    u8 flags;

    for (i = 0; i < TO_MESSAGE_SLOTS; i++)
    {
        window = AtelGetMesWinWork(i);
        if ((u32)(window->status - TO_MSG_OPENING) < 2U)
        {
            flags = window->flags;
            if (flags & (ATEL_MSG_CHOICE | ATEL_MSG_WAIT_CHOICE))
                return ATEL_WINDOWS_CHOICE;
            if (window->options)
                return ATEL_WINDOWS_WAIT;
            if (flags & ATEL_MSG_WAIT)
                return ATEL_WINDOWS_WAIT;
        }
    }
    return ATEL_WINDOWS_IDLE;
}

void AtelSetVibrateStreamExt(AtelRumbleBank *v) {
    g_AtelCurCtrlWork->rumbleBank = v;
}

/* A multi-script battle controller supplies its counts separately in AtelBattleSetUp. */
EvGameState *AtelRequireCtrlWork(int controllerId, ScrBlobQ *script, u8 *actorWork, s32 actorWorkSize)
{
    EvGameState *r;
    int i;

    ATEL_TRACE(g_AtelTraceCtrlSeparator);
    ATEL_TRACE(g_AtelTraceCtrlExec, controllerId);
    ATEL_TRACE(g_AtelTraceCtrlBasic, actorWork);
    ATEL_TRACE(g_AtelTraceCtrlSeparator);
    r = AtelGetCtrlWork(controllerId);

    r->flags.init.active = 0;
    r->flags.init.closeMessage = 0;
    r->flags.init.initDone = 0;
    r->flags.init.eventJump = 1;
    r->flags.init.disableHyouka = 0;
    r->flags.init.debugNoEncounter = 0;
    r->flags.init.skipWalk = 0;
    r->flags.init.b9 = 0;
    r->flags.init.b14 = 0;
    r->flags.init.guideMap = 1;
    r->flags.init.selecting = 0;
    r->flags.init.rewardMessage = 0;
    r->flags.init.ucRecovery = 0;
    r->flags.init.blockOnChoice = 1;
    r->flags.init.battleState = ATEL_BATTLE_NONE;
    r->flags.init.interactLove = 1;
    r->flags.init.userControl = 0;
    r->flags.init.controlCharacter = 0;
    r->flags.init.savedActor = 0;
    r->flags.init.hyoukaMenu = 1;
    r->flags.init.b13 = 0;
    r->flags.init.cameraWater = 0;
    r->flags.init.inWater = 0;
    r->flags.init.overrideWater = 0;
    r->flags.init.waterKick = 1;
    r->flags.init.minimapCtrlTop = 1;
    r->flags.init.forceMap = 0;
    r->eventFlags.b.encounters = 1;
    r->eventFlags.b.jumpPending = 0;
    r->eventFlags.b.pauseRequested = 0;
    r->eventFlags.b.pauseEnabled = 1;
    r->eventFlags.b.inputReady = 0;
#ifndef FFX_TARGET_JP
    r->eventFlags.b.b5 = 0;
#endif
    r->actorWork = actorWork;
    r->actorWorkSize = actorWorkSize;
    r->onInit = AtelExecInitFunc;
    r->femaleLoveGain = 4;
    r->maleLoveGain = 2;
    r->lastLoveParamId = 0xFF;
    r->initPass = 0;
    r->getActor = 0;
    r->onOpcode = 0;
    r->saveVars = 0;
    r->externalVars = 0;
    r->onEvent = 0;
    r->beforeExec = 0;
    r->afterExec = 0;
    r->allowSignal = 0;
    r->messages = 0;
    r->controllerId = controllerId;
    r->rumbleBank = 0;
    r->ucRecoveryFrames = 0;
    r->w200 = 0;
    r->sepHeader = 0;
    r->scripts = 0;
    r->scriptFlags = 0;
    r->activeFrames = 0;
    r->resolveLocal = 0;
    r->debugMode = ATEL_DEBUG_NORMAL;
    r->controlledActorId = ATEL_NO_ACTOR;
    r->script = script;
    r->motion.previous[0] = 0;
    r->motion.previous[1] = 0;
    r->motion.previous[2] = 0;
    r->motion.previous[3] = 1.0f;
    r->motion.current[3] = 1.0f;
    r->interactionActorId = ATEL_NO_ACTOR;
    r->flags.init.hideMap = 1;
    r->flags.init.blitzMap = 1;
    r->flags.init.drawMap = 0;
#ifdef FFX_TARGET_JP
    r->eventFlags.b.b5 = 0;
#endif
    r->eventFlags.b.resetEnabled = 1;
#ifndef FFX_TARGET_JP
    r->voiceWait = -1;
#endif
    r->motion.current[0] = 0;
    r->motion.current[1] = 0;
    r->motion.current[2] = 0;
    r->interactionActive = 0;
    r->interactionScore = 0;
    r->interactionRadiusBonus = 0;
    r->cameraWaterLevel = 0;
    if (script != 0) {
        r->actorCount = AtelGetActorNumber(script);
        r->namespaceCount = AtelGetNamespaceNumber(script);
        r->h12 = r->actorCount;
        r->lineCount = AtelGetLineNumber(script);
        r->eventLineCount = AtelGetELineNumber(script);
        r->backgroundCount = AtelGetBgNumber(script);
    } else {
        r->actorCount = 0;
        r->namespaceCount = 0;
        r->h12 = 0;
        r->lineCount = 0;
        r->eventLineCount = 0;
        r->backgroundCount = 0;
    }
    AtelClearCtrlBreakPointers(controllerId);
    for (i = 0; i < 32; i++) {
        r->subA4[i].b0 = 0;
        r->subA4[i].b1 = 0;
    }
    for (i = 7; i >= 0; i--) {
        r->pairs1A4[i].w0 = 0;
    }
    AtelClearBasicWorkCache();
    return r;
}

void AtelSetUpCtrlWork(int i) {
    EvGameState *w = AtelGetCtrlWork(i);

    w->flags.w |= ATEL_CTRL_ACTIVE;
    if (w->actorWork == 0) {
        AtelReportError(0, ATEL_ERROR_NO_ACTOR_WORK);
    }
    if (w->getActor == 0) {
        w->getActor = AtelGetBasicWork;
    }
    if (w->saveVars == 0) {
        w->saveVars = &TkGetSaveEventAddress()->eventVars;
    }
    if (w->onEvent == 0) {
        w->onEvent = Atel_CtrlExec;
    }
    if (w->beforeExec == 0) {
        w->beforeExec = Atel_WorkerPlaceChr;
    }
    if (w->afterExec == 0) {
        w->afterExec = Atel_WorkerFrame;
    }
    if (w->allowSignal == 0) {
        w->allowSignal = AtelAllowSignalDefault;
    }
}

void AtelClearCtrlWorkActive(int id)
{
    EvGameState *r;

    AtelClearBasicWorkCache();
    r = AtelGetCtrlWork(id);
    r->activeFrames = 0;
    r->flags.w &= ~ATEL_CTRL_ACTIVE;
}

int AtelGetCtrlWorkStatus(int id)
{
    return AtelGetCtrlWork(id)->flags.byte & ATEL_CTRL_ACTIVE;
}

void AtelUcOff(void)
{
    int i = 0;
    int total = AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork);

    for (; i < total; i++) {
        int type = AtelGetActorType(i);
        if (type == ATEL_ACTOR_CHARACTER) {
            Actor *a = AtelGetBasicWork(i);
            ActorState *pos = AtelGetPosWorkAdrs(a);
            if (a->bindingType == ATEL_BIND_CHARACTER) {
                if (a->flags34.w & ATEL_ACTOR_USER_CONTROLLED) {
                    a->flags34.b.userControlled = 0;
                    pos->speed = 0.0f;
                    if (a->character) {
                        Ch_SetSp(a->character, 0.0f);
                    }
                }
            }
        }
    }
    Sg_SetPlayer(0);
    g_AtelCurCtrlWork->flags.init.userControl = 0;
}

void AtelUcOn(void)
{
    int set = 0;
    int i;
    int total = AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork);

    if (!(g_AtelCurCtrlWork->flags.u & ATEL_CTRL_UC_BLOCKED)) {
        for (i = 0; i < total; i++) {
            if (AtelGetActorType(i) == ATEL_ACTOR_CHARACTER) {
                Actor *a = AtelGetBasicWork(i);
                int enabled;
                if (g_AtelCurCtrlWork->flags.u & ATEL_CTRL_CHAR) {
                    enabled = (a->flags34.u >> ATEL_ACTOR_CTRL_CHAR_ENABLED_SHIFT) & 1;
                } else {
                    enabled = (a->flags34.u >> ATEL_ACTOR_UC_ENABLED_SHIFT) & 1;
                }
                if (a->bindingType == ATEL_BIND_CHARACTER && a->boundPcId != ATEL_PC_NONE && enabled) {
                    a->flags34.b.userControlled = 1;
                    if (a->id == g_AtelCurCtrlWork->controlledActorId && a->character) {
                        Sg_SetPlayer(a->character);
                        set = 1;
                    }
                }
            }
        }
    }
    if (!set) {
        Sg_SetPlayer(0);
    }
    g_AtelCurCtrlWork->flags.init.userControl = 1;
}

void Atel_UcResume(void)
{
    int requested = (g_AtelCurCtrlWork->flags.u & (ATEL_CTRL_UC | ATEL_CTRL_CHAR)) != 0;

    AtelUcOff();
    if (!(g_AtelCurCtrlWork->flags.u & ATEL_CTRL_UC_BLOCKED) && requested) {
        AtelUcOn();
    }
}

void Atel_UcRestore(void)
{
    int wasEnabled = (g_AtelCurCtrlWork->flags.u >> ATEL_CTRL_UC_SHIFT) & 1;

    Atel_UcResume();
    g_AtelCurCtrlWork->flags.init.userControl = wasEnabled;
}

int AtelSetActorUcEnable(Actor *a, int on)
{
    if (on) {
        a->flags34.b.ucEnabled = 1;
    } else {
        a->flags34.b.ucEnabled = 0;
    }
    return a->flags34.b.ucEnabled;
}

int AtelSetActorUcEnableCtrlChar(Actor *a, int on)
{
    if (on) {
        a->flags34.b.ucCtrlCharEnabled = 1;
    } else {
        a->flags34.b.ucCtrlCharEnabled = 0;
    }
    return a->flags34.b.ucCtrlCharEnabled;
}

int AtelGetNowCtrlTopId(void)
{
    int actorId = g_AtelCurCtrlWork->controlledActorId;

    if (actorId == ATEL_NO_ACTOR) {
        actorId = -1;
    }
    return actorId;
}

int AtelEventGetNowCtrlTopId(void)
{
    EvGameState *a = AtelChangeCurrentCtrl(ATEL_EVENT_CTRL);
    int r = AtelGetNowCtrlTopId();

    AtelSetCurrentCtrl(a);
    return r;
}

int AtelGetTotalActorNumber(void)
{
    AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork);
    return g_AtelCurCtrlWork->actorCount;
}

int AtelGetTotalActorNumber2(void)
{
    EvGameState *s = g_AtelCurCtrlWork;
    int a = s->lineCount;
    int c = s->backgroundCount;
    int b = s->eventLineCount;

    return AtelGetCtrlworkActorTotal(s) - (a + b + c);
}

int AtelGetActorId(Actor *a) {
    return a->id;
}

int AtelGetActorController(Actor *a) {
    return a->config.half.hi & 0xF;
}

int AtelGetActorBin(Actor *a) {
    return (a->config.raw >> 20) & 0xF;
}

/* Save the original actor once, even when control changes several times before restoration. */
void AtelSetCtrlChar(int actorId)
{
    if (actorId >= 0) {
        if (!(g_AtelCurCtrlWork->flags.u & ATEL_CTRL_SAVED_ACTOR)) {
            g_AtelCurCtrlWork->flags.u |= ATEL_CTRL_SAVED_ACTOR;
            g_AtelCurCtrlWork->savedActorId = g_AtelCurCtrlWork->controlledActorId;
        }
    } else {
        if (g_AtelCurCtrlWork->flags.u & ATEL_CTRL_SAVED_ACTOR) {
            actorId = g_AtelCurCtrlWork->savedActorId;
            g_AtelCurCtrlWork->flags.w &= ~ATEL_CTRL_SAVED_ACTOR;
        } else {
            actorId = -1;
        }
    }
    if (g_AtelCurCtrlWork->controlledActorId != ATEL_NO_ACTOR) {
        AtelSetActorUcEnableCtrlChar(AtelGetBasicWork(g_AtelCurCtrlWork->controlledActorId), 0);
        Atel_UcRestore();
    }
    if (actorId >= 0 && actorId != ATEL_NO_ACTOR) {
        Event_SetPlayer(actorId);
        AtelSetActorUcEnableCtrlChar(AtelGetBasicWork(actorId), 1);
        g_AtelCurCtrlWork->flags.u |= ATEL_CTRL_CHAR;
    } else {
        g_AtelCurCtrlWork->flags.w &= ~ATEL_CTRL_CHAR;
    }
    Atel_UcRestore();
}

void Atel_ExecCtrlWorks(int from, int to)
{
    EvGameState *saved = g_AtelCurCtrlWork;
    int i;

    AtelUpdatePadState();
    for (i = from; i < to; i++) {
        AtelChangeCurrentCtrl(i);
        g_AtelCtrlWorkIndex = i;
        if (g_AtelCurCtrlWork->debugMode < ATEL_DEBUG_PAUSED) {
            if (g_AtelCurCtrlWork->flags.u & ATEL_CTRL_ACTIVE) {
                g_AtelCurCtrlWork->onEvent(g_AtelCurCtrlWork);
                if (g_AtelCurCtrlWork->flags.u & ATEL_CTRL_INIT_DONE) {
                    g_AtelCurCtrlWork->activeFrames++;
                }
            }
            if (g_AtelCurCtrlWork->debugMode == ATEL_DEBUG_STEP || g_AtelCurCtrlWork->debugMode == ATEL_DEBUG_RUN_TO_PAUSE) {
                g_AtelCurCtrlWork->debugMode = ATEL_DEBUG_PAUSED;
            }
        }
    }
    g_AtelCurCtrlWork = saved;
    AtelUpdateWindowStatus();
}

void AtelExec(void)
{
    Atel_ExecCtrlWorks(ATEL_EVENT_CTRL, ATEL_MENU_CTRL);
}

void AtelMenuExec(void)
{
    Atel_ExecCtrlWorks(ATEL_MENU_CTRL, ATEL_CTRL_COUNT);
}

void AtelInitActor(void)
{
    if (g_AtelCurCtrlWork->onInit) {
        g_AtelCurCtrlWork->onInit(g_AtelCurCtrlWork);
    }
}

void AtelRemoveTotal(void)
{
    AtelRemoveActorBuffer();
}

void AtelBindActorHeader(int id, ScrBlobQ *bin, int scriptFlags, int index)
{
    Actor *x;
    int i;
    ActorHdr *hdr;

    x = AtelGetBasicWork(id);
    hdr = AtelGetIndexWork(bin, index);
    x->blob = bin;
    x->scriptFlags = scriptFlags;
    x->hdr = hdr;
    for (i = ATEL_DEBUG_BUFFERS - 1; i >= 0; i--) {
        x->data.debugBuffers[i] = 0;
    }
}
