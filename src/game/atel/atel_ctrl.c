/* tu_077 0x143bd0-0x145938: low; ~Atel (config/tu_map.tsv) */
/* Sets up and runs the script controllers. It fills the controller and actor work with default values when an event,
 * battle or menu script starts, and runs the active controllers: 0 to 5 for event and battle from the event frame, 6
 * from the menu. It also tracks the message windows, and switches the player's control of the character on and off. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_movie.h"
#include "ffx/atel_actor_table.h"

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
    EvGameState *old = AtelChangeCurrentCtrl(0);
    int r = g_AtelCurCtrlWork->script->h18;

    AtelSetCurrentCtrl(old);
    return r;
}

int AtelRequestMapCamera(ScrBlobQ *a) {
    int x = a->h18;
    int r = 0;
    int t;

    if (x != 0xFFFF) {
        t = AtelGetBinHdrCamInfo(a, -1)->entrance;
        if (t != 0) {
            AtelRegistSignal(0xFFFF, x, 0, 1, t);
            r = 1;
        }
    }
    return r;
}

void Atel_FreeLineSignals(Actor *a)
{
    int type = a->hdr->type;
    AtelExtraSignalPool *pool;
    AtelSignalNode *node;
    AtelSignalLink *head;
    AtelSignalLink *next;
    int remaining;

    if (type < 7) {
        if (type >= 5) {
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

    if (type < 7) {
        if (type >= 5) {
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

int Script_LineActorSide(Actor *a, int id)
{
    int type = a->hdr->type;
    int res = -1;
    AtelExtraSignalPool *pool;
    AtelSignal *signal;
    int i;

    if (type < 7) {
        if (type >= 5) {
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

    if (type < 7) {
        if (type >= 5) {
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

void Atel_SetLineTable(Actor *a, AtelExtraSignalPool *v) {
    int type = a->hdr->type;

    if (type < 7) {
        if (type >= 5) {
            a->work.compact.extraPool = v;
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

    if (type < 7) {
        head = &a->freeSignals;
        if (type >= 5) {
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
    int flag = arg->initialize;
    int id = arg->id;
    int p2 = arg->controller;
    int p3 = arg->bin;
    int p4 = arg->index;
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
    for (i = 7; i >= 0; i--) {
        a->data.debugBuffers[i] = 0;
    }
    if (flag == 0) {
        return;
    }
    a->config.origin.controller = p2;
    a->config.origin.bin = p3;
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
        case 5:
        case 6:
            for (j = 0; j < ATEL_COMPACT_SLOTS; j++) {
                ActorBind *b = AtelGetSlotBind(a, j);
                b->controller = p2;
                b->bin = p3;
                b->index = p4;
                AtelResetLevel(a, j);
            }
            break;
        default:
            for (j = 0; j < ATEL_ACTOR_SLOTS; j++) {
                bind = AtelGetSlotBind(a, j);
                bind->controller = p2;
                bind->bin = p3;
                bind->index = p4;
                AtelResetLevel(a, j);
                if (a->hdr->type == 1) {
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
    a->flags34.b.execState = 1;
    a->flags34.b.triggerMode = 0;
    a->flags34.b.b15 = 0;
    a->flags34.b.triggerDirty = 0;
    a->flags34.b.crossingSide = ATEL_CROSSING_UNSET;
    a->flags34.b.cameraAttached = 0;
    a->flags34.b.cameraOpUnattached = 0;
    a->flags38.bits.b0 = 0;
    a->flags38.bits.b1 = 0;
    a->flags38.bits.b2 = 0;
    a->flags38.bits.b3 = 0;
    a->flags38.bits.b4 = 0;
    a->flags38.bits.b5 = 1;
    a->flags38.bits.b6 = 0;
    a->flags38.bits.b7 = 0;
    a->flags38.bits.b8 = 0;
    a->flags38.bits.b9 = 0;
    a->flags38.bits.b10 = 0;
    a->flags38.bits.b11 = 0;
    a->flags38.bits.b12 = 0;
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
    a->config.bytes.soundId = 0xF;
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
    case 4:
        a->flags34.b.triggerEnabled = 1;
        break;
    case 1:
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
    case 2:
    case 3:
    case 5:
    case 6:
        pos->targetActor = 0xFFFF;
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
        if (type == 1) {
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
    case 1:
        a->systemEventMask = 0xF7;
        break;
    case 4:
        a->systemEventMask = 0;
        break;
    case 2:
    case 3:
    case 5:
    case 6:
        a->systemEventMask = 0xFF;
        break;
    }
    Atel_InitFreeSignals(a);
    if (clearMyWork != 0) {
        AtelClearActorLocalVars(a);
    }
    {
        ActorBind *b0 = AtelGetSlotBind(a, 0);
        sig.request.sender = 0xFFFF;
        sig.controller = b0->controller;
        sig.bin = b0->bin;
        sig.index = b0->index;
        sig.request.level = 7;
        sig.request.receiver = id;
        sig.request.kind = 0;
        sig.request.entry = 0;
    }
    AtelRegistSignal2(&sig.request);
    sig.request.level = 0;
    sig.request.entry = 1;
    AtelRegistSignal2(&sig.request);
    AtelDecodeSignal(id, 10);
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
        i = (i >= 0) ? ((i < 8) ? i : 7) : 0;
        for (; i >= 0; i--) {
            x->data.debugBuffers[i] = src->entries[i].buffer;
        }
    }
}

void AtelRemoveCtrlWork(int i) {
    EvGameState *r = AtelGetCtrlWork(i);

    r->flags.w &= ~1;
    r->script = 0;
}

void Event_SetPlayer(int id)
{
    ActorState *st;
    EvGameState *s;
    float x, y, z;

    g_AtelCurCtrlWork->controlledActorId = id;
    if (id != 0xFFFF) {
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
    for (i = 0; i < 8; i++) {
        win = AtelGetMesWinWork(i);
        win->x = 0;
        win->y = 0;
        win->width = 0x200;
        win->height = 0x1A0;
        win->col.w = 0x50000080;
#ifndef FFX_ATEL_SHORT_WINDOW
        win->extraTypeFlags = 0;
#endif
        win->message = g_AtelEmptyMessage;
        win->status = 0;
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


void AtelUpdateWindowStatus(void)
{
#ifdef FFX_TARGET_SEP28
    /* DEBT(REG): keep the active window in s6 across the recovery trace. */
    register int activeWindow EE_ONLY(__asm__("$22")) = 0;
#else
    int activeWindow = 0;
#endif
    int refresh = 0;
    int hasSelection = 0;
    int i;

    for (i = 0; i < 8; i++) {
        AtelMessageWindow *window = AtelGetMesWinWork(i);
        window->status = TOGetWindowStatus(i);
        if (window->status == 4) {
            window->status = 0;
        }
        if (window->status != 0) {
            if (window->flags & 2) {
                hasSelection = 1;
            }
        }
        if (window->status == 2) {
            if (window->flags & 0x32) {
                activeWindow = i;
            }
        }
    }
    if (g_AtelCurCtrlWork->controllerId == 0) {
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
            if (!(g_AtelCurCtrlWork->flags.u & 0x800)) {
                g_AtelCurCtrlWork->flags.init.selecting = 0;
            } else {
                g_AtelCurCtrlWork->flags.init.selecting = hasSelection;
            }
            refresh = 1;
        }
        if (refresh) {
            Atel_UcRestore();
        }
        g_AtelCurCtrlWork->flags.init.hideMap = ((g_AtelCurCtrlWork->flags.u & 0x402) != 2);
    }
    TOSetMessageWindowFocus(activeWindow);
}

int Atel_WindowsBusy(void)
{
    int i;
    AtelMessageWindow *window;
    u8 flags;

    for (i = 0; i < 8; i++)
    {
        window = AtelGetMesWinWork(i);
        if ((u32)(window->status - 1) < 2U)
        {
            flags = window->flags;
            if (flags & 0x22)
                return 2;
            if (window->options)
                return 1;
            if (flags & 0x10)
                return 1;
        }
    }
    return 0;
}

void AtelSetVibrateStreamExt(AtelRumbleBank *v) {
    g_AtelCurCtrlWork->rumbleBank = v;
}

EvGameState *AtelRequireCtrlWork(int a0, ScrBlobQ *a1, u8 *actorWork, s32 actorWorkSize)
{
    EvGameState *r;
    int i;

    ATEL_TRACE(g_AtelTraceCtrlSeparator);
    ATEL_TRACE(g_AtelTraceCtrlExec, a0);
    ATEL_TRACE(g_AtelTraceCtrlBasic, actorWork);
    ATEL_TRACE(g_AtelTraceCtrlSeparator);
    r = AtelGetCtrlWork(a0);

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
    r->flags.init.battleState = 0;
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
    r->f210.b.b0 = 1;
    r->f210.b.b1 = 0;
    r->f210.b.b2 = 0;
    r->f210.b.b3 = 1;
    r->f210.b.b4 = 0;
#ifndef FFX_TARGET_JP
    r->f210.b.b5 = 0;
#endif
    r->actorWork = actorWork;
    r->actorWorkSize = actorWorkSize;
    r->onInit = AtelExecInitFunc;
    r->femaleLoveGain = 4;
    r->maleLoveGain = 2;
    r->lastLoveParamId = 0xFF;
    r->w20C = 0;
    r->getActor = 0;
    r->onOpcode = 0;
    r->saveVars = 0;
    r->externalVars = 0;
    r->onEvent = 0;
    r->beforeExec = 0;
    r->afterExec = 0;
    r->allowSignal = 0;
    r->messages = 0;
    r->controllerId = a0;
    r->rumbleBank = 0;
    r->ucRecoveryFrames = 0;
    r->w200 = 0;
    r->sepHeader = 0;
    r->scripts = 0;
    r->scriptFlags = 0;
    r->activeFrames = 0;
    r->resolveLocal = 0;
    r->debugMode = 0;
    r->controlledActorId = 0xFFFF;
    r->script = a1;
    r->motion.previous[0] = 0;
    r->motion.previous[1] = 0;
    r->motion.previous[2] = 0;
    r->motion.previous[3] = 1.0f;
    r->motion.current[3] = 1.0f;
    r->interactionActorId = 0xFFFF;
    r->flags.init.hideMap = 1;
    r->flags.init.blitzMap = 1;
    r->flags.init.drawMap = 0;
#ifdef FFX_TARGET_JP
    r->f210.b.b5 = 0;
#endif
    r->f210.b.b6 = 1;
#ifndef FFX_TARGET_JP
    r->w214 = -1;
#endif
    r->motion.current[0] = 0;
    r->motion.current[1] = 0;
    r->motion.current[2] = 0;
    r->interactionActive = 0;
    r->interactionScore = 0;
    r->interactionRadiusBonus = 0;
    r->cameraWaterLevel = 0;
    if (a1 != 0) {
        r->actorCount = AtelGetActorNumber(a1);
        r->namespaceCount = AtelGetNamespaceNumber(a1);
        r->h12 = r->actorCount;
        r->lineCount = AtelGetLineNumber(a1);
        r->eventLineCount = AtelGetELineNumber(a1);
        r->backgroundCount = AtelGetBgNumber(a1);
    } else {
        r->actorCount = 0;
        r->namespaceCount = 0;
        r->h12 = 0;
        r->lineCount = 0;
        r->eventLineCount = 0;
        r->backgroundCount = 0;
    }
    AtelClearCtrlBreakPointers(a0);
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

    w->flags.w |= 1;
    if (w->actorWork == 0) {
        AtelReportError(0, 8);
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
    r->flags.w &= ~1;
}

int AtelGetCtrlWorkStatus(int id)
{
    return AtelGetCtrlWork(id)->flags.byte & 1;
}

void AtelUcOff(void)
{
    int i = 0;
    int total = AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork);

    for (; i < total; i++) {
        int type = AtelGetActorType(i);
        if (type == 1) {
            Actor *a = AtelGetBasicWork(i);
            ActorState *pos = AtelGetPosWorkAdrs(a);
            if (a->bindingType == type) {
                if (a->flags34.w & 0x20) {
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

    if (!(g_AtelCurCtrlWork->flags.u & 0x84000400)) {
        for (i = 0; i < total; i++) {
            if (AtelGetActorType(i) == 1) {
                Actor *a = AtelGetBasicWork(i);
                int ok;
                if (g_AtelCurCtrlWork->flags.u & 0x20) {
                    ok = (a->flags34.u >> 19) & 1;
                } else {
                    ok = (a->flags34.u >> 9) & 1;
                }
                if (a->bindingType == ATEL_BIND_CHARACTER && a->boundPcId != ATEL_PC_NONE && ok) {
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
    int f = (g_AtelCurCtrlWork->flags.u & 0x22) != 0;

    AtelUcOff();
    if (!(g_AtelCurCtrlWork->flags.u & 0x84000400) && f) {
        AtelUcOn();
    }
}

void Atel_UcRestore(void)
{
    int f = (g_AtelCurCtrlWork->flags.u >> 1) & 1;

    Atel_UcResume();
    g_AtelCurCtrlWork->flags.init.userControl = f;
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
    int h = g_AtelCurCtrlWork->controlledActorId;

    if (h == 0xFFFF) {
        h = -1;
    }
    return h;
}

int AtelEventGetNowCtrlTopId(void)
{
    EvGameState *a = AtelChangeCurrentCtrl(0);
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

void AtelSetCtrlChar(int v)
{
    if (v >= 0) {
        if (!(g_AtelCurCtrlWork->flags.u & 0x40)) {
            g_AtelCurCtrlWork->flags.u |= 0x40;
            g_AtelCurCtrlWork->savedActorId = g_AtelCurCtrlWork->controlledActorId;
        }
    } else {
        if (g_AtelCurCtrlWork->flags.u & 0x40) {
            v = g_AtelCurCtrlWork->savedActorId;
            g_AtelCurCtrlWork->flags.w &= ~0x40;
        } else {
            v = -1;
        }
    }
    if (g_AtelCurCtrlWork->controlledActorId != 0xFFFF) {
        AtelSetActorUcEnableCtrlChar(AtelGetBasicWork(g_AtelCurCtrlWork->controlledActorId), 0);
        Atel_UcRestore();
    }
    if (v >= 0 && v != 0xFFFF) {
        Event_SetPlayer(v);
        AtelSetActorUcEnableCtrlChar(AtelGetBasicWork(v), 1);
        g_AtelCurCtrlWork->flags.u |= 0x20;
    } else {
        g_AtelCurCtrlWork->flags.w &= ~0x20;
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
        if (g_AtelCurCtrlWork->debugMode < 3) {
            if (g_AtelCurCtrlWork->flags.u & 1) {
                g_AtelCurCtrlWork->onEvent(g_AtelCurCtrlWork);
                if (g_AtelCurCtrlWork->flags.u & 8) {
                    g_AtelCurCtrlWork->activeFrames++;
                }
            }
            if (g_AtelCurCtrlWork->debugMode == 1 || g_AtelCurCtrlWork->debugMode == 2) {
                g_AtelCurCtrlWork->debugMode = 3;
            }
        }
    }
    g_AtelCurCtrlWork = saved;
    AtelUpdateWindowStatus();
}

void AtelExec(void)
{
    Atel_ExecCtrlWorks(0, 6);
}

void AtelMenuExec(void)
{
    Atel_ExecCtrlWorks(6, 7);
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

void AtelBindActorHeader(int id, ScrBlobQ *bin, int aux, int index)
{
    Actor *x;
    int i;
    ActorHdr *hdr;

    x = AtelGetBasicWork(id);
    hdr = AtelGetIndexWork(bin, index);
    x->blob = bin;
    x->scriptFlags = aux;
    x->hdr = hdr;
    for (i = 7; i >= 0; i--) {
        x->data.debugBuffers[i] = 0;
    }
}
