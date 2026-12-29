/* tu_075 0x141ff0-0x143910: low; ~Atel (config/tu_map.tsv) */
/* Signals between script actors: a request is queued at the receiving actor by its level, and a signal above the
 * actor's current level starts the entry point it names; a waiting sender gets a reply at the start or at the end.
 * The second part gives access to the position and rotation of the event actors, and updates the water flag and the
 * random encounters, fed with the distance the player walked. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_movie.h"
#include "ffx/atel_actor_table.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceFreeSignalActor[];
extern const char g_AtelTraceFreeSignalList[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

void AtelChangeBinaryHeader(Actor *a, ActorBind *s) {
    EvGameState *res = AtelGetCtrlWork(s->controller);
    ScrBlobQ **tab = res->scripts;
    ScrBlobQ *first;
    int second;

    if (tab) {
        first = tab[s->bin];
        if (res->scriptFlags) {
            second = res->scriptFlags[s->bin];
        } else {
            second = 0;
        }
        AtelBindActorHeader(a->id, first, second, s->index);
    }
}

void AtelStartSignal(Actor *a, AtelSignal *n) {
    ActorBind *s;
    int slot;
    int w;

    if (n) {
        slot = n->meta.half.flags & 0xF;
        w = n->entry;
        s = AtelGetSlotBind(a, slot);
        a->slotIdx = slot;
        a->signalEntry = w;
        AtelGetSlotBind(a, slot)->callDepth = 0;
        s->bin = n->bin;
        s->index = n->index;
        s->controller = n->controller;
        AtelInitLevelMove(a, s, slot);
        AtelChangeBinaryHeader(a, s);
        AtelSetBindPCOffset(a, s, AtelGetEntryPoint(a, w));
    }
}

int AtelDecodeCommand(int id, int c) {
    return Script_Run(AtelGetBasicWork(id), c, 1);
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

int AtelRegistSignalMain(AtelSignalRequest *r, int x)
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

    (void)x;
    if (receiver == 0xFFFF) {
        return 0;
    }
    a = AtelGetBasicWork(receiver);
    type = a->hdr->type;
    if (type < 7) {
        if (type >= 5) {
            if (level >= ATEL_COMPACT_SLOTS) {
                level = ATEL_COMPACT_SLOTS - 1;
            }
        }
    }
    n = (AtelSignal *)a->freeSignals.next;
    if (n == 0) {
        AtelReportError(a, 3);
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
    n->meta.bits.state = 1;
    n->meta.bits.fresh = 1;
    if (kind == 3) {
        AtelLinkSigWorkButtom((AtelSignalLink *)&a->signals, (AtelSignalLink *)n);
    } else {
        int lv = (n->meta.raw >> 16) & 0xF;
        AtelSignal *cur = a->signals.first;

        if (cur == 0) {
            AtelSignal *head = (AtelSignal *)&a->signals.first;

            head->next = n;
            n->prev = head;
            n->next = 0;
        } else {
            for (; cur != 0; ) {
                AtelSignal *next = cur->next;

                if (cur->meta.bits.kind == 3) {
                    AtelLinkSigWorkPrev((AtelSignalLink *)cur, (AtelSignalLink *)n);
                    break;
                }
                if (cur->meta.bits.level < lv) {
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
    if (g_AtelCurCtrlWork->controllerId == 0 && sender != 0xFFFF) {
        Actor *src = AtelGetBasicWork(sender);

        if (src->flags34.w & ATEL_PROPAGATE_CYCLE) {
            a->flags34.b.queuedCycles = 1;
        }
    }
    return 1;
}

int AtelRegistSignal2(AtelSignalRequest *r) {
    if (r->receiver == 0xFFFF) {
        return 0;
    }
    return AtelRegistSignalMain(r, -1);
}

int AtelRegistSignal(int a, int b, int c, int d, int e) {
    AtelSignalRequest r;

    r.sender = a;
    r.receiver = b;
    r.kind = c;
    r.level = d;
    r.entry = e;
    return AtelRegistSignal2(&r);
}

int AtelRegistSignal2WithoutSameLevel(AtelSignalRequest *r) {
    AtelSignal *n;

    if (r->receiver == 0xFFFF) {
        return 0;
    }
    for (n = AtelGetBasicWork(r->receiver)->signals.first; n != 0; n = n->next) {
        if (n->meta.bytes.kind != 3 && (n->meta.half.flags & 0xF) == r->level) {
            return 0;
        }
    }
    return AtelRegistSignalMain(r, -1);
}

int AtelRegistSignalWithoutSameLevel(int a, int b, int c, int d, int e) {
    AtelSignalRequest r;

    r.sender = a;
    r.receiver = b;
    r.kind = c;
    r.level = d;
    r.entry = e;
    return AtelRegistSignal2WithoutSameLevel(&r);
}

int AtelRegistSignal2WithoutSameTag(AtelSignalRequest *r) {
    AtelSignal *n;

    if (r->receiver == 0xFFFF) {
        return 0;
    }
    for (n = AtelGetBasicWork(r->receiver)->signals.first; n != 0; n = n->next) {
        if (n->meta.bytes.kind != 3 && n->entry == r->entry) {
            return 0;
        }
    }
    return AtelRegistSignalMain(r, -1);
}

int AtelRegistSignalWithoutSameTag(int a, int b, int c, int d, int e) {
    AtelSignalRequest r;

    r.sender = a;
    r.receiver = b;
    r.kind = c;
    r.level = d;
    r.entry = e;
    return AtelRegistSignal2WithoutSameTag(&r);
}

void AtelReplyToReqSw(Actor *a, AtelSignal *n) {
    if (n && n->meta.bytes.kind == 1) {
        AtelRegistSignal(a->id, n->sender, 3, n->meta.half.flags & 0xF, n->entry);
    }
}

void AtelReplyToReqEw(Actor *a, AtelSignal *n) {
    if (n && n->meta.bytes.kind == 2) {
        AtelRegistSignal(a->id, n->sender, 3, n->meta.half.flags & 0xF, n->entry);
    }
}

int AtelGetRequestLevel(int id) {
    return AtelGetBasicWork(id)->slotIdx;
}

int AtelIsSignalQueued(int id, int x) {
    AtelSignal *n = AtelGetBasicWork(id)->signals.first;
    AtelSignal *next;
    int r = 0;

    while (n != 0) {
        next = n->next;
        if (n->meta.bytes.kind != 3 && n->entry == x) {
            r = 1;
            break;
        }
        n = next;
    }
    return r;
}

int Atel_HasSignalFromLevel(int id, int x) {
    AtelSignal *n = AtelGetBasicWork(id)->signals.first;
    AtelSignal *next;
    int r = 0;

    while (n != 0) {
        next = n->next;
        if (n->meta.bytes.kind != 3 && (n->meta.half.flags & 0xF) >= x) {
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

    if (!(a->flags34.w & 2)) {
        return;
    }
    if (!(a->flags34.w & 4)) {
        if (!(a->flags34.w & 0x400000)) {
            if (MsBattleCheck_thunk() != 0) {
                return;
            }
        }
    }
    if (!(a->flags34.w & 8)) {
        return;
    }
    pick = 0;
    {
        int cur = a->slotIdx;
        if (level < 0) {
            level = cur;
        }
    }
    if (level >= 10) {
        level = -1;
    }
    head = a->signals.first;
    if (head != 0 && head->meta.bytes.kind != 3 && (head->meta.half.flags & 0xF) > level) {
        pick = head;
    }
    if (pick != 0) {
        if ((pick->meta.raw & 0x700000) == 0x100000) {
            AtelStartSignal(a, pick);
            AtelReplyToReqSw(a, pick);
            pick->meta.bits.state = 2;
        } else {
            a->slotIdx = pick->meta.bits.level;
            AtelChangeBinaryHeader(a, AtelGetSlotBind(a, a->slotIdx));
        }
        a->activeSignal = pick;
    }
    head = a->signals.first;
    while (head != 0) {
        AtelSignal *next = head->next;
        head->meta.raw &= ~0x800000;
        head = next;
    }
}

void AtelFlushSignalsFromLevel(Actor *a, int b, int c) {
    AtelSignal *n;
    AtelSignal *next;
    int kind;

    b++;
    for (n = a->signals.first; n != 0; n = next) {
        next = n->next;
        if (n->meta.bits.level < b) {
            continue;
        }
        kind = (n->meta.raw >> 20) & 7;
        if (c == 2 && (n->meta.raw & 0x800000)) {
            continue;
        }
        switch (kind) {
        case 1:
            AtelReplyToReqSw(a, n);
            /* fallthrough */
        case 2:
            if (c != 1) {
                AtelReplyToReqEw(a, n);
            }
            break;
        }
        if (c == 1 && kind == 2) {
            continue;
        }
        AtelReleaseSignalNode(a, n);
        if (a->activeSignal == n) {
            a->activeSignal = 0;
        }
    }
}

void AtelSkipReqLevel(int id, int x) {
    AtelFlushSignalsFromLevel(AtelGetBasicWork(id), x, 0);
}

void AtelSkipReqLevel2(int id, int v) {
    AtelFlushSignalsFromLevel(AtelGetBasicWork(id), v, 1);
}

int AtelGetActorType(int id) {
    if (id < 0 || id >= AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork)) {
        return 7;
    }
    return AtelGetBasicWork(id)->hdr->type;
}

void AtelInitLevelMove(Actor *a, ActorBind *s, int n) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorMovement *temp_v0;
    ActorRotation *temp_v1;

    if (a->hdr->type == 1) {
        temp_v0 = &a->movements[n];
        temp_v1 = &a->rotations[n];
        s->movement = temp_v0;
        s->rotation = temp_v1;
        temp_v0->progress = 0.0f;
        temp_v0->durationOrStep = 0.0f;
        temp_v0->targetActor = 0;
        temp_v1->targetActor = 0;
        temp_v0->flags = 0;
        temp_v1->flags = 0;
        temp_v0->start.x = st->x;
        temp_v0->start.y = st->y;
        temp_v0->start.z = st->z;
        temp_v0->spline = 0;
        temp_v0->target.x = st->x;
        temp_v0->target.y = st->y;
        temp_v0->target.z = st->z;
        temp_v0->acceleration = 0.0f;
        temp_v0->f18 = 0.0f;
        temp_v0->f44 = 0.0f;
        temp_v0->f48 = 0.0f;
        temp_v1->target.yaw = 0.0f;
        temp_v1->target.pitch = 0.0f;
        temp_v1->target.roll = 0.0f;
        temp_v1->delta.yaw = 0.0f;
        temp_v1->delta.pitch = 0.0f;
        temp_v1->delta.roll = 0.0f;
    }
}

void AtelInitLevelMoveParams(Actor *a, ActorBind *b, s32 n) {
    ActorMovement *temp_3;
    ActorRotation *temp_4;

    temp_3 = &a->movements[n];
    temp_3->speed = 0.0f;
    temp_3->yawStep = 3.1415927f;
    temp_3->pitchStep = 3.1415927f;
    temp_4 = &a->rotations[n];
    temp_4->speed = 0.049087387f;
    temp_4->alternateSpeed = 0.049087387f;
    temp_4->pitchStep = 0.049087387f;
    temp_3->frameLimit = 0x5A;
    temp_3->elapsedFrames = 0;
    temp_4->rollStep = 0.049087387f;
    temp_4->frameLimit = 0x5A;
    temp_4->elapsedFrames = 0;
    b->movement = temp_3;
    temp_3->arrivalRadius = 1.0f;
    b->rotation = temp_4;
}

void AtelResetLevel(Actor *a, int n)
{
    ActorBind *slot;

    AtelGetSlotBind(a, n)->callDepth = 0;
    slot = AtelGetSlotBind(a, n);
    AtelChangeBinaryHeader(a, slot);
    AtelSetBindPCOffset(a, slot, AtelGetEntryPoint(a, 0));
    slot->waitKind = 0;
    if (a->hdr->type == 1) {
        AtelInitLevelMove(a, slot, n);
    }
    slot->floatReg = 0.0f;
}

void AtelExecReturn(s32 id, s32 b, s32 c)
{
    Actor *actor;
    ActorBind *binding;

    actor = AtelGetBasicWork(id);
    AtelReplyToReqEw(actor, actor->activeSignal);
    AtelReleaseSignalNode(actor, actor->activeSignal);
    actor->activeSignal = 0;
    if (b >= 0)
    {
        AtelFlushSignalsFromLevel(actor, b, 2);
    }
    AtelDecodeSignal(id, 0xA);
    if (c != 0)
    {
        binding = AtelGetSlotBind(actor, (s32) actor->slotIdx);
        AtelResetLevel(actor, (s32) actor->slotIdx);
        AtelChangeBinaryHeader(actor, binding);
        AtelSetBindPCOffset(actor, binding, AtelGetEntryPoint(actor, 1));
    }
    actor->flags34.w |= 0x10;
}

void AtelExecReturn2(int id, int b, int c) {
    if (AtelGetBasicWork(id)->slotIdx != 0) {
        AtelExecReturn(id, b, c);
    }
}

void AtelExecReturnForce(s32 arg0, s32 arg1, s32 arg2)
{
    Actor *actor;
    ActorBind *binding;

    actor = AtelGetBasicWork(arg0);
    AtelReplyToReqEw(actor, actor->activeSignal);
    AtelReleaseSignalNode(actor, actor->activeSignal);
    actor->activeSignal = 0;
    if (arg1 >= 0)
    {
        AtelFlushSignalsFromLevel(actor, arg1, 0);
    }
    AtelDecodeSignal(arg0, 0xA);
    if (arg2 != 0)
    {
        binding = AtelGetSlotBind(actor, (s32) actor->slotIdx);
        AtelResetLevel(actor, (s32) actor->slotIdx);
        AtelChangeBinaryHeader(actor, binding);
        AtelSetBindPCOffset(actor, binding, AtelGetEntryPoint(actor, 1));
    }
    actor->flags34.w |= 0x10;
}

void AtelExecReturnForce2(int id, int b, int c) {
    if (AtelGetBasicWork(id)->slotIdx != 0) {
        AtelExecReturn(id, b, c);
    }
}

void Atel_GetEventActorPos(int id, float *px, float *py, float *pz) {
    EvGameState *old = AtelChangeCurrentCtrl(0);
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

void Atel_GetEventActorRot(int id, float *a, float *b, float *c) {
    EvGameState *old = AtelChangeCurrentCtrl(0);
    ActorState *st;

    if (id < 0 || id >= AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork)) {
        id = g_AtelCurActorIndex;
    }
    st = AtelGetPosWorkAdrs(AtelGetBasicWork(id));
    if (a) {
        *a = st->pose.rotation.pitch;
    }
    if (c) {
        *c = st->pose.rotation.roll;
    }
    if (b) {
        *b = st->pose.rotation.yaw;
    }
    AtelSetCurrentCtrl(old);
}

void AtelSetBattleStatus(int v) {
    EvGameState *old = AtelChangeCurrentCtrl(0);

    g_AtelCurCtrlWork->f210.b.b0 = (v != 0);
    AtelSetCurrentCtrl(old);
}

int AtelGetBattleStatus(void) {
    EvGameState *old = AtelChangeCurrentCtrl(0);
    int r = g_AtelCurCtrlWork->f210.b.b0;

    AtelSetCurrentCtrl(old);
    return r;
}

void Atel_SetSaveEvent13Bit1(int v) {
    TkGetSaveEventAddress()->control10.b.b25 = (v != 0);
}

int AtelGetBattleStatusSys(void) {
    return TkGetSaveEventAddress()->control10.b.b25;
}

void AtelSetBattleStatusDummyEnc(int v) {
    TkGetSaveEventAddress()->control10.b.b26 = (v != 0);
}

int AtelGetBattleStatusDummyEnc(void) {
    return TkGetSaveEventAddress()->control10.b.b26;
}

int AtelGetMapWaterFlag(void) {
    SaveData *r = TkGetSaveEventAddress();
    int v;

    if (MsBattleCheck_thunk() != 0) {
        return 0;
    }
    v = yiGetMapFlags();
    if (v >= 0) {
        r->x29 = v & 1;
    }
    return r->x29;
}

void AtelSetInWater(int v);

void AtelUpdateWaterStatus(void) {
    float pos[4];
    EvGameState *old = AtelChangeCurrentCtrl(0);

    if (AtelGetMapWaterFlag() == 0) {
        if (g_AtelCurCtrlWork->flags.w & 0x10000) {
            MsCameraGetPosNow(1, pos);
            if (((EvGameState *)g_AtelCurCtrlWork)->cameraWaterLevel <= pos[1]) {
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
void AtelUpdateBattleStatus(void)
{
    int enc = 0;
    int walk = 0;
    SysVt *cd = GetCD();
    float enc_dist = 0.0f;

    AtelChangeCurrentCtrl(0);
    if (AtelGetCtrlWorkStatus(0) != 0) {
        SaveData *rec = TkGetSaveEventAddress();
        float dist;
        if (((u32)g_AtelCurCtrlWork->f210.w >> 1) & 1) {
            MsBattleExeClear();
        }
        dist = TkMtSquareRoot(TkMtSquareAdd(
            g_AtelCurCtrlWork->motion.previous[0] - g_AtelCurCtrlWork->motion.current[0],
            g_AtelCurCtrlWork->motion.previous[1] - g_AtelCurCtrlWork->motion.current[1],
            g_AtelCurCtrlWork->motion.previous[2] - g_AtelCurCtrlWork->motion.current[2]));
        if (g_AtelCurCtrlWork->controlledActorId != 0xFFFF && (g_AtelCurCtrlWork->flags.w & 0x8400051AU) == 0xA && g_AtelCurCtrlWork->activeFrames >= 7) {
            u32 w = g_AtelCurCtrlWork->f210.w;
            if ((w & 1) && (rec->control10.flags & 0x6000000)) {
                if (!((w >> 2) & 1)) {
                    enc_dist = dist;
                    enc = 1;
                }
            }
            walk = 1;
        }
        if (walk != 0 && MsBattleCheck_thunk() == 0 && !(g_AtelCurCtrlWork->flags.w & 0x3000000)) {
            MsWalkAbilityProcess(dist);
        }
        if (MsBattleCheck_thunk() == 0 && !(g_AtelCurCtrlWork->flags.w & 0x3000000) && SndIsReadStatus_thunk() == 0 && cd->f8(1) == 0 && enc != 0) {
            int a = Atel_GetBattleMapId(AtelGetNowEventJumpMapNo());
            int b = AtelGetBattleSceneGroup();
            MsBattleEncountExe(a, b, enc_dist);
        }
    }
    g_AtelCurCtrlWork->flags.w &= ~0x100;
    g_AtelCurCtrlWork->flags.w &= ~0x200;
}

void AtelSetEventActorPos(int id, float x, float y, float z) {
    EvGameState *old = AtelChangeCurrentCtrl(0);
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

void AtelSetEventActorRot(int id, float x, float y, float z) {
    EvGameState *old = AtelChangeCurrentCtrl(0);
    ActorState *st;

    if (id < 0 || id >= AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork)) {
        id = g_AtelCurActorIndex;
    }
    st = AtelGetPosWorkAdrs(AtelGetBasicWork(id));
    st->pose.rotation.pitch = x;
    st->pose.rotation.yaw = y;
    st->pose.rotation.roll = z;
    AtelSetCurrentCtrl(old);
}

void AtelGetEventActorPosRot(int id, int mode, float *a, float *b, float *c) {
    EvGameState *old = AtelChangeCurrentCtrl(0);
    ActorState *st;

    if (id < 0 || id >= AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork)) {
        id = g_AtelCurActorIndex;
    }
    st = AtelGetPosWorkAdrs(AtelGetBasicWork(id));
    if (mode) {
        if (a) {
            *a = st->pose.rotation.pitch;
        }
        if (b) {
            *b = st->pose.rotation.yaw;
        }
        if (c) {
            *c = st->pose.rotation.roll;
        }
    } else {
        if (a) {
            *a = st->x;
        }
        if (b) {
            *b = st->y;
        }
        if (c) {
            *c = st->z;
        }
    }
    AtelSetCurrentCtrl(old);
}

void AtelSetEventActorPosRot(int id, int mode, float x, float y, float z) {
    EvGameState *old = AtelChangeCurrentCtrl(0);
    ActorState *st;

    if (id < 0 || id >= AtelGetCtrlworkActorTotal(g_AtelCurCtrlWork)) {
        id = g_AtelCurActorIndex;
    }
    st = AtelGetPosWorkAdrs(AtelGetBasicWork(id));
    if (mode) {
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
