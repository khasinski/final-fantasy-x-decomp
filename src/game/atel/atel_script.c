/* tu_074 0x13ca80-0x141ff0: low; ~Atel (config/tu_map.tsv) */
/* The interpreter of the event script bytecode (Atel). Its main function runs one actor: it fetches commands, works
 * on the actor's stack and variables, calls the natives and sends requests to other actors. The default handlers
 * around each run are here too: they move and turn the actor, copy that to its character model, and test whether the
 * player touches it or crosses its trigger line or box. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/movie_work.h"
#ifdef FFX_TARGET_SEP28
extern char g_AtelAcrossRequest[], g_AtelForcePosFmt[], g_AtelForcePosX[], g_AtelForcePosY[], g_AtelForcePosZ[];
extern char g_AtelMoveWarningFmt[], g_AtelExecSpaceFmt[], g_AtelExecCharFmt[], g_AtelExecPcFmt[];
extern char g_AtelSystemCommandFmt[], g_AtelBadOpcodeFmt[];

#define ATEL_TRACE_CROSS() { \
    if (g_AtelCurCtrlWork->flags.w & ATEL_CTRL_RUNNING_ACTORS) { \
        printf(g_AtelAcrossRequest); \
    } \
}
#else
#define ATEL_TRACE_CROSS() ((void)0)
#endif

int Math_FacingWithin(float yaw, float angle, float x, float z, float targetX, float targetZ);
void Ch_SetVelY(Chr *chr, float v);

int AtelGetJumpTarget(Actor *actor, int index) {
    return ((int *)((char *)actor->blob + actor->hdr->jumpTargetsOffset))[index];
}

int AtelGetJumpTargetFromID(int id, int index) {
    return AtelGetJumpTarget(AtelGetBasicWork(id), index);
}

/* Changing the PC starts a new instruction, including the first poll of a native. */
void AtelSetBindPCOffset(Actor *actor, ActorBind *bind, int offset) {
    bind->externalState = 0;
    bind->pc = (char *)actor->blob + actor->blob->codeOffset + offset;
}

void AtelSetPC(int id, int slot, int offset) {
    Actor *actor = AtelGetBasicWork(id);

    AtelSetBindPCOffset(actor, AtelGetSlotBind(actor, slot), offset);
}

int AtelGetBindPCOffset(Actor *actor, ActorBind *bind) {
    return bind->pc - ((char *)actor->blob + actor->blob->codeOffset);
}

/* In a nested call the callee supplies the jump table. The code base stays with the executing actor. */
void AtelJumpToTarget(Actor *actor, ActorBind *bind, int index) {
    if (bind->callDepth <= 0) {
        AtelSetBindPCOffset(actor, bind, AtelGetJumpTarget(actor, index));
    } else {
        AtelSetBindPCOffset(actor, bind, AtelGetJumpTarget(AtelGetBasicWork(bind->callActors[bind->callDepth - 1]), index));
    }
}

char *AtelGetBindPC(Actor *actor, ActorBind *bind) {
    return bind->pc;
}

char *AtelGetCodeAddress(Actor *s, int off) {
    return (char *)s->blob + s->blob->codeOffset + off;
}

char *AtelGetOffsetTableEntry(Actor *s, int i) {
    ActorHdr *h = s->hdr;
    char *b = (char *)s->blob;
    u32 *offset = (u32 *)(b + h->offsetTableOffset);
    offset += i;
    return b + *offset;
}

int AtelGetVarDescCount(Actor *s, int i) {
    ActorHdr *h = s->hdr;
    AtelVarDescriptor *table = (AtelVarDescriptor *)((char *)s->blob + h->varDescriptorsOffset);
    table += i;
    return table->count;
}

int AtelGetVarArrayRange(Actor *s, int i) {
    ActorHdr *h = s->hdr;
    AtelVarDescriptor *table = (AtelVarDescriptor *)((char *)s->blob + h->varDescriptorsOffset);
    table += i;
    return table->rowStride;
}

u32 AtelGetVarInfoAdrs(Actor *s, int i) {
    ActorHdr *h = s->hdr;
    AtelVarDescriptor *table = (AtelVarDescriptor *)((char *)s->blob + h->varDescriptorsOffset);
    table += i;
    return table->operand;
}

int AtelCommandHasOperand(int opcode) {
    return opcode & 0x80;
}

/* The bytecode stores a little-endian operand after an opcode with bit 7 set.
 * A breakpoint replaces the opcode, so resuming can explicitly request the operand. */
int AtelFetchCommandMain(int forceOperand, u8 *pc) {
    int opcode = pc[0];
    int operand;

    if (AtelCommandHasOperand(opcode) || forceOperand) {
        opcode &= 0x7F;
        operand = pc[1] | (pc[2] << 8);
    } else {
        operand = 0;
    }
    return (opcode << 24) | operand;
}

int AtelFetchCommand(Actor *s, ActorBind *e) {
    return AtelFetchCommandMain(0, (u8 *)AtelGetBindPC(s, e));
}

void AtelSkipCommand(Actor *actor, ActorBind *bind, int savedOpcode) {
    int opcode;
    int pos;
    int step;

    if (savedOpcode < 0) {
        opcode = *(u8 *)AtelGetBindPC(actor, bind);
    } else {
        opcode = savedOpcode & 0xFF;
    }
    pos = AtelGetBindPCOffset(actor, bind);
    step = AtelCommandHasOperand(opcode) ? 3 : 1;
    AtelSetBindPCOffset(actor, bind, pos + step);
}

void AtelSkipCommandFromID(int id, int savedOpcode) {
    Actor *actor = AtelGetBasicWork(id);

    AtelSkipCommand(actor, AtelGetSlotBind(actor, actor->slotIdx), savedOpcode);
}

void AtelPushStackFloat(Actor *a, ScriptCtx *ctx, float f) {
    int n = ctx->argc;

    if (n >= ATEL_STACK_LIMIT) {
        AtelReportError(a, ATEL_ERROR_STACK_OVERFLOW);
        return;
    }
    ctx->tag[n] = ATEL_STACK_FLOAT;
    /* A float member assignment omits the stack frame used by the overflow call. */
    ctx->values[n++].integer = *(int *)&f;
    ctx->argc = n;
}

int Script_TopTwoInts(Actor *a, ScriptCtx *k)
{
    if (k->tag[k->argc - 1] == k->tag[k->argc - 2]) {
        if (k->tag[k->argc - 1] == ATEL_STACK_INTEGER) {
            return 1;
        }
    }
    return 0;
}

void AtelPushStackInteger(Actor *a, ScriptCtx *ctx, sptr v) {
    int n = ctx->argc;

    if (n >= ATEL_STACK_LIMIT) {
        AtelReportError(a, ATEL_ERROR_STACK_OVERFLOW);
        return;
    }
    ctx->tag[n] = ATEL_STACK_INTEGER;
    ctx->values[n++].integer = v;
    ctx->argc = n;
}

sptr AtelPopStackInteger(Actor *a, ScriptCtx *ctx) {
    int n = ctx->argc;
    sptr r;

    if (n <= 0) {
        AtelReportError(a, ATEL_ERROR_STACK_UNDERFLOW);
        return 0;
    }
    n--;
    if (ctx->tag[n] == ATEL_STACK_INTEGER) {
        r = ctx->values[n].integer;
    } else {
        r = (int)(n + ctx->values)->real;
    }
    ctx->argc = n;
    return r;
}

sptr AtelFetchStackInteger(Actor *a, ScriptCtx *ctx) {
    int n = ctx->argc;
    sptr r;

    if (n <= 0) {
        AtelReportError(a, ATEL_ERROR_STACK_UNDERFLOW);
        return 0;
    }
    n--;
    if (ctx->tag[n] == ATEL_STACK_INTEGER) {
        r = ctx->values[n].integer;
    } else {
        r = (int)(n + ctx->values)->real;
    }
    return r;
}

float AtelPopStackFloat(Actor *a, ScriptCtx *ctx) {
    /* Keep the stack in a2 until the underflow branch, where printf needs the PC offset. */
    register sptr stackOrPc __asm__("$6") = (sptr)ctx;
    int n = ((ScriptCtx *)stackOrPc)->argc;
    float r;

    if (n <= 0) {
        ActorBind *b;
        char *fmt;
        int id;
        printf(g_AtelPopStackFloatFmt);
        b = AtelGetSlotBind(a, a->slotIdx);
        fmt = g_AtelStackIdPcFmt;
        id = a->id;
        stackOrPc = AtelGetBindPCOffset(a, b);
        printf(fmt, id, stackOrPc);
        AtelReportError(a, ATEL_ERROR_STACK_UNDERFLOW);
        return 0.0f;
    }
    n--;
    if (((ScriptCtx *)stackOrPc)->tag[n] == ATEL_STACK_FLOAT) {
        r = (n + ((ScriptCtx *)stackOrPc)->values)->real;
    } else {
        r = (float)(n + ((ScriptCtx *)stackOrPc)->values)->integer;
    }
    ((ScriptCtx *)stackOrPc)->argc = n;
    return r;
}

void *AtelGetVarAdrs(Actor *a, int i) {
    return AtelGetRealVarAdrs(a, AtelGetVarInfoAdrs(a, i));
}

enum AtelVarKind AtelGetVarType(Actor *s, int i) {
    return AtelGetVarInfoAdrs(s, i) >> ATEL_VAR_KIND_SHIFT;
}

int AtelGetVarDescCount_thunk(Actor *s, int i) {
    return AtelGetVarDescCount(s, i);
}

int AtelGetValueIncValue(enum AtelVarKind kind) {
    int r = 0;

    switch (kind) {
    case ATEL_VAR_U16:
    case ATEL_VAR_S16:
        r = 2;
        break;
    case ATEL_VAR_U32:
    case ATEL_VAR_S32:
    case ATEL_VAR_FLOAT:
        r = 4;
        break;
    case ATEL_VAR_U8:
    case ATEL_VAR_S8:
    case ATEL_VAR_BYTE7:
        r = 1;
        break;
    }
    return r;
}

/* Array access saturates at either end of the range, independently of value clipping on stores. */
void *AtelGetValueAdrs(Actor *a, int idx, int n) {
    u32 w = AtelGetVarInfoAdrs(a, idx);
    enum AtelVarKind kind = w >> ATEL_VAR_KIND_SHIFT;
    int cnt = AtelGetVarDescCount(a, idx);
    char *addr = AtelGetRealVarAdrs(a, w);

    if (n < 0) {
        n = 0;
    }
    if (n >= cnt) {
        n = cnt - 1;
    }
    return addr + AtelGetValueIncValue(kind) * n;
}

void AtelSetValueInteger(Actor *a, int idx, int n, int val, int clamp)
{
    void *p = AtelGetValueAdrs(a, idx, n);
    enum AtelVarKind kind = AtelGetVarType(a, idx);

    switch (kind) {
    case ATEL_VAR_U8:
        if (clamp) {
            int hi = 255;
            int t = val > -1 ? val : 0;

            if (t > hi) {
                t = hi;
            }
            val = t;
        }
        *(u8 *)p = val;
        break;
    case ATEL_VAR_S8:
        if (clamp) {
            int hi = 127;
            int t = val > -129 ? val : -128;

            if (t > hi) {
                t = hi;
            }
            val = t;
        }
        *(s8 *)p = val;
        break;
    case ATEL_VAR_U16:
        if (clamp) {
            int hi = 65535;
            int t = val > -1 ? val : 0;

            if (t > hi) {
                t = hi;
            }
            val = t;
        }
        *(u16 *)p = val;
        break;
    case ATEL_VAR_S16:
        if (clamp) {
            int hi = 32767;
            int t = val > -32769 ? val : -32768;

            if (t > hi) {
                t = hi;
            }
            val = t;
        }
        *(s16 *)p = val;
        break;
    case ATEL_VAR_U32:
    case ATEL_VAR_S32:
        *(s32 *)p = val;
        break;
    case ATEL_VAR_FLOAT:
        *(float *)p = val;
        break;
    }
}

void AtelSetValueFloat(Actor *a, int idx, int n, int clamp, float f)
{
    void *p = AtelGetValueAdrs(a, idx, n);
    enum AtelVarKind kind = AtelGetVarType(a, idx);
    int val = (int)f;

    switch (kind) {
    case ATEL_VAR_U8:
        if (clamp) {
            int hi = 255;
            int t = val > -1 ? val : 0;

            if (t > hi) {
                t = hi;
            }
            val = t;
        }
        *(u8 *)p = val;
        break;
    case ATEL_VAR_S8:
        if (clamp) {
            int hi = 127;
            int t = val > -129 ? val : -128;

            if (t > hi) {
                t = hi;
            }
            val = t;
        }
        *(s8 *)p = val;
        break;
    case ATEL_VAR_U16:
        if (clamp) {
            int hi = 65535;
            int t = val > -1 ? val : 0;

            if (t > hi) {
                t = hi;
            }
            val = t;
        }
        *(u16 *)p = val;
        break;
    case ATEL_VAR_S16:
        if (clamp) {
            int hi = 32767;
            int t = val > -32769 ? val : -32768;

            if (t > hi) {
                t = hi;
            }
            val = t;
        }
        *(s16 *)p = val;
        break;
    case ATEL_VAR_U32:
    case ATEL_VAR_S32:
        *(s32 *)p = val;
        break;
    case ATEL_VAR_FLOAT:
        *(float *)p = f;
        break;
    }
}

int AtelGetValueInteger(Actor *a, int idx, int n)
{
    void *p = AtelGetValueAdrs(a, idx, n);
    int r = 0;

    switch (AtelGetVarType(a, idx)) {
    case ATEL_VAR_U8:
        r = *(u8 *)p;
        break;
    case ATEL_VAR_S8:
        r = *(s8 *)p;
        break;
    case ATEL_VAR_U16:
        r = *(u16 *)p;
        break;
    case ATEL_VAR_S16:
        r = *(s16 *)p;
        break;
    case ATEL_VAR_U32:
    case ATEL_VAR_S32:
        r = *(s32 *)p;
        break;
    case ATEL_VAR_FLOAT:
        r = (int)*(float *)p;
        break;
    }
    return r;
}

float AtelGetValueFloat(Actor *a, int idx, int n)
{
    void *p = AtelGetValueAdrs(a, idx, n);
    enum AtelVarKind kind = AtelGetVarType(a, idx);
    float r = 0;

    switch (kind) {
    case ATEL_VAR_U8:
        r = *(u8 *)p;
        break;
    case ATEL_VAR_S8:
        r = *(s8 *)p;
        break;
    case ATEL_VAR_U16:
        r = *(u16 *)p;
        break;
    case ATEL_VAR_S16:
        r = *(s16 *)p;
        break;
    case ATEL_VAR_U32:
        r = *(u32 *)p;
        break;
    case ATEL_VAR_S32:
        r = *(s32 *)p;
        break;
    case ATEL_VAR_FLOAT:
        r = *(float *)p;
        break;
    }
    return r;
}

void Script_PushVar(Actor *a, ScriptCtx *ctx, int idx, int element) {
    if ((AtelGetVarInfoAdrs(a, idx) >> ATEL_VAR_KIND_SHIFT) == ATEL_VAR_FLOAT) {
        AtelPushStackFloat(a, ctx, AtelGetValueFloat(a, idx, element));
    } else {
        AtelPushStackInteger(a, ctx, AtelGetValueInteger(a, idx, element));
    }
}

void AtelPushVarFirstElem(Actor *a, ScriptCtx *ctx, int idx) {
    Script_PushVar(a, ctx, idx, 0);
}

void Script_PushVarElem(Actor *a, ScriptCtx *ctx, int idx) {
    Script_PushVar(a, ctx, idx, AtelPopStackInteger(a, ctx));
}

/* Preserve the bank and scalar tag when indexing a reference on the VM stack. */
void Script_PushVarRef(Actor *a, ScriptCtx *ctx, int idx) {
    int base = AtelGetVarInfoAdrs(a, idx);
    enum AtelVarKind kind = AtelGetVarType(a, idx);
    int element = AtelPopStackInteger(a, ctx);
    int count = AtelGetVarDescCount(a, idx);

    if (element < 0) {
        element = 0;
    }
    if (element >= count) {
        element = count - 1;
    }
    AtelPushStackInteger(a, ctx, base + AtelGetValueIncValue(kind) * element);
}

int AtelGetStackCount(ScriptCtx *p) {
    return p->argc;
}

void AtelSetStackCount(ScriptCtx *p, int v) {
    p->argc = v;
}

void AtelClearStack(ScriptCtx *p) {
    AtelSetStackCount(p, 0);
}

AtelSignal *AtelSearchReplySignal(Actor *a, ActorBind *op) {
    AtelOpState *pending = &op->pending;
    u16 entry = pending->signal.entry;
    u16 level = pending->signal.level;
    u16 sender = pending->signal.actor;
    AtelSignal *reply = 0;
    AtelSignal *n;
    AtelSignal *next;

    for (n = a->signals.first; n != 0; n = next) {
        next = n->next;
        if (n->meta.bytes.kind == ATEL_SIGNAL_REPLY && n->sender == sender && n->entry == entry &&
            (n->meta.half.flags & ATEL_SIGNAL_LEVEL_MASK) == level) {
            reply = n;
        }
    }
    return reply;
}

float AtelGetFrameAdvance(Actor *a) {
    return a->frameScale * g_AtelGameSpeed;
}

void AtelSetActorSpeed(int id, float f) {
    AtelGetBasicWork(id)->frameScale = f;
}

void AtelSetGameSpeed(float f) {
    g_AtelGameSpeed = f;
}

int AtelGetDistanceToPoint(Actor *a, float radius, float x, float y, float z) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return Math_InRadius(radius, x - st->x, y - st->y, z - st->z);
}

int AtelGetDistanceXZToPoint(Actor *a, float radius, float x, float y, float z) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return Math_InRadius(radius, x - st->x, 0.0f, z - st->z);
}

void Atel_CalcSpline(float *out, ScriptSpline *path, float f) {
    if (f < 0.0f) {
        f = 0.0f;
    }
    if (f > 1.0f) {
        f = 1.0f;
    }
    TkMtCalcSpline(out, path->points, path->count, f);
}

void Atel_CalcSplineTangent(float *out, ScriptSpline *path, float f) {
    if (f < 0.0f) {
        f = 0.0f;
    }
    if (f > 1.0f) {
        f = 1.0f;
    }
    TkMtCalcSplineTangent(out, path->points, path->count, f);
}

void Atel_CalcSpline3Tangent(float *out, ScriptSpline *path, float f) {
    if (f < 0.0f) {
        f = 0.0f;
    }
    if (f > 1.0f) {
        f = 1.0f;
    }
    TkMtCalcSpline3Tangent(out, path->points, path->count, f);
}

void Atel_CalcSpline3(float *out, ScriptSpline *path, float f) {
    if (f < 0.0f) {
        f = 0.0f;
    }
    if (f > 1.0f) {
        f = 1.0f;
    }
    TkMtCalcSpline3(out, path->points, path->count, f);
}

/* Retain the previous position for trigger crossings and encounter distance. */
void Atel_SyncWorkerPos(Actor *a, ActorBind *op)
{
    ActorState *st = AtelGetPosWorkAdrs(a);
    EvGameState *g;

    st->px = st->x;
    st->py = st->y;
    st->pz = st->z;
    if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
        Ch_GetPos(a->character, &st->x, &st->y, &st->z);
        a->config.bytes.savedFieldMode = Ch_GetFieldMode(a->character);
    }
    g = g_AtelCurCtrlWork;
    if (a->id == g->controlledActorId) {
        g->motion.previous[0] = g->motion.current[0];
        g->motion.previous[1] = g->motion.current[1];
        g->motion.previous[2] = g->motion.current[2];
        g->motion.previous[3] = g->motion.current[3];
        g->motion.current[0] = st->x;
        g->motion.current[1] = st->y;
        g->motion.current[2] = st->z;
        g->motion.current[3] = 1.0f;
        if (a->character != 0) {
            AtelSetBattleSceneGroup(Ch_IdGetEncount(a->character));
            AtelSetSaveDicIndex(Ch_IdGetDictionary(a->character));
        } else {
            AtelSetBattleSceneGroup(0);
            AtelSetSaveDicIndex(0);
        }
    }
}

float Math_AngleStepMode(int mode, float a, float b, float c);

/* Ease an overdue turn faster, up to eight times the requested angular step. */
enum { ATEL_LAST_ELAPSED_FRAME = 0x7ffe };
void Atel_MoveUpdate(Actor *a, ActorBind *op)
{
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorMovement *s = op->movement;
    int flags = s->flags;
    float scale;
    float d[3];
    float pos[4];
    float out[2];

    if ((flags & (ATEL_MOVE_FACE_TARGET | ATEL_MOVE_TRACK_ACTOR)) ==
        (ATEL_MOVE_FACE_TARGET | ATEL_MOVE_TRACK_ACTOR)) {
        Atel_SetLevelTarget(a, s->targetActor);
    }
    scale = 1.0f;
    flags &= ~ATEL_MOVE_OPTIONS;
    if (s->frameLimit > 0 || flags == ATEL_MOVE_ARC || flags == ATEL_MOVE_LINEAR) {
        if (s->elapsedFrames < ATEL_LAST_ELAPSED_FRAME) {
            s->elapsedFrames++;
        }
        if (s->frameLimit < s->elapsedFrames) {
            scale = (float)s->elapsedFrames / (float)s->frameLimit;
            if (scale > 8.0f) {
                scale = 8.0f;
            }
        }
    }
    switch (flags) {
    case ATEL_MOVE_XZ:
        s->target.y = st->y;
        /* fallthrough */
    case ATEL_MOVE_XYZ:
        if (s->flags & ATEL_MOVE_FACE_TARGET) {
            float tx = s->target.x;
            float ty = s->target.y;
            float tz = s->target.z;
            if (tx == st->x && tz == st->z) {
                if (ty < st->y) {
                    st->movePitch = -3.1415927f;
                } else {
                    st->movePitch = 3.1415927f;
                }
            } else {
                float r0, r1;
                Math_YawPitchTo(&out[0], &out[1], st->x, st->y, st->z, tx, ty, tz);
                r0 = s->yawStep;
                r1 = s->pitchStep;
                if (s->flags & ATEL_MOVE_SNAP_DIRECTION) {
                    r0 = r1 = 6.2831855f;
                }
                r0 *= scale;
                r1 *= scale;
                st->moveYaw = Math_AngleStep(st->moveYaw, out[0], r0);
                st->movePitch = Math_AngleStep(st->movePitch, out[1], r1);
            }
        }
        d[0] = s->target.x - st->x;
        d[1] = s->target.y - st->y;
        d[2] = s->target.z - st->z;
        {
            float spd = s->speed;
            float len = TkMtSquareRoot(TkMtSquareAdd(d[0], d[1], d[2]));
            float div = 10.0f;
            if (a->bindingType == ATEL_BIND_GROUP || a->bindingType == ATEL_BIND_DOBJ) {
                div = 1.0f;
            }
            if (len <= spd / div) {
                spd = len * div;
                s->flags |= ATEL_MOVE_REACHED;
            }
            st->speed = spd;
        }
        break;
    case ATEL_MOVE_ACCEL_XZ:
        s->target.y = st->y;
        /* fallthrough */
    case ATEL_MOVE_ACCEL_XYZ:
        d[0] = s->target.x - st->x;
        d[1] = s->target.y - st->y;
        d[2] = s->target.z - st->z;
        {
            float len = TkMtSquareRoot(TkMtSquareAdd(d[0], d[1], d[2]));
            float spd = st->speed;
            float maxSpd = s->speed;
            float brake;
            spd += s->acceleration;
            brake = TkMtSquareRoot((s->acceleration + s->acceleration) * len);
            if (brake < maxSpd) {
                spd = (spd < 0.001f) ? 0.001f : ((spd > brake) ? brake : spd);
            }
            spd = (spd < 0.001f) ? 0.001f : ((spd > maxSpd) ? maxSpd : spd);
            st->speed = spd;
            if (len <= spd / 10.0f) {
                s->flags |= ATEL_MOVE_REACHED;
            }
        }
        break;
    case ATEL_MOVE_LINEAR:
        {
            float t = s->progress / s->durationOrStep;
            float u;
            s->progress += 1.0f;
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;
            u = 1.0f - t;
            st->x = s->start.x * u + s->target.x * t;
            st->y = s->start.y * u + s->target.y * t;
            st->z = s->start.z * u + s->target.z * t;
            st->speed = 0.0f;
        }
        break;
    case ATEL_MOVE_SPLINE:
    case ATEL_MOVE_SPLINE_ALT:
        {
            float t = s->progress / s->durationOrStep;
            s->progress += 1.0f;
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;
            if (s->spline != 0) {
                if (flags == ATEL_MOVE_SPLINE) {
                    Atel_CalcSpline(pos, s->spline, t);
                } else {
                    Atel_CalcSpline3(pos, s->spline, t);
                }
                Math_YawPitchTo(&st->moveYaw, &st->movePitch, st->x, st->y, st->z, pos[0], pos[1], pos[2]);
                st->speed = TkMtSquareRoot(TkMtSquareAdd(pos[0] - st->x, pos[1] - st->y, pos[2] - st->z));
            } else {
                s->progress = s->durationOrStep + 1.0f;
                st->speed = 0.0f;
            }
        }
        break;
    case ATEL_MOVE_ARC:
        {
            float t;
            float u;
            float nx, ny, nz;
            if (s->elapsedFrames >= a->movementDelayFrames) {
                s->progress += 1.0f;
                t = s->progress / s->durationOrStep;
                if (s->progress >= s->durationOrStep) {
                    t = 1.0f;
                    s->flags |= ATEL_MOVE_REACHED;
                }
            } else {
                t = 0.0f;
            }
            u = 1.0f - t;
            nx = s->target.x * t + s->start.x * u;
            nz = s->target.z * t + s->start.z * u;
            ny = (s->f18 + (s->acceleration * 0.5f) * t) * t + s->start.y;
            st->speed = 0.0f;
            st->x = nx;
            st->z = nz;
            st->y = ny;
        }
        break;
    case ATEL_MOVE_IDLE:
    case 8:
    case 10:
    case 11:
    default:
        st->speed = 0.0f;
        break;
    }
}

enum {
    TURN_IDLE = 0, TURN_STEP = 1, TURN_EASE_STEP = 2,
    TURN_LINEAR = 3, TURN_EASE_IN_OUT = 4, TURN_CONTINUOUS = 5
};

void Atel_TurnUpdate(Actor *a, void *op)
{
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorMovement *movement = ((ActorBind *)op)->movement;
    float scale = 1.0f;
    float ease = 1.0f;
    u16 flags;
    float spd;
    float t;
    float d0, d1, d2;

    /* A separate rotation pointer changes the allocation of s0 through s3. */
    op = ((ActorBind *)op)->rotation;
#define s ((ActorRotation *)op)
    flags = s->flags;
    if (s->frameLimit > 0) {
        if (s->elapsedFrames < ATEL_LAST_ELAPSED_FRAME) {
            s->elapsedFrames++;
        }
        if (s->frameLimit < s->elapsedFrames) {
            scale = (float)s->elapsedFrames / (float)s->frameLimit;
            if (scale > 8.0f) {
                scale = 8.0f;
            }
        }
    }
    if (flags & ATEL_ROT_ALT_SPEED) {
        spd = s->alternateSpeed;
    } else {
        spd = s->speed;
    }
    switch (flags & ATEL_ROT_MODE) {
    case TURN_IDLE:
        break;
    case TURN_EASE_STEP: {
        float f = s->progress;
        float u;
        f += s->durationOrStep;
        if (f < 0.0f) {
            f = 0.0f;
        }
        if (f >= 1.0f) {
            if (s->target.yaw == st->pose.rotation.yaw) {
                s->flags = (s->flags & ~ATEL_ROT_MODE) | TURN_STEP;
            }
            f = 1.0f;
        }
        s->progress = f;
        u = f - 0.5f;
        ease = (u * -4.0f * u + 1.0f) * 0.6f + 0.4f;
        if (ease < 0.0f) {
            ease = 0.0f;
        }
        if (ease > 1.0f) {
            ease = 1.0f;
        }
    }
    /* fallthrough */
    case TURN_STEP:
    case TURN_CONTINUOUS:
        if (flags & ATEL_ROT_FACE_TARGET) {
            int mode = 0;
            float ox, oy;
            if (flags & ATEL_ROT_POSITIVE) {
                mode = 1;
            }
            if (flags & ATEL_ROT_NEGATIVE) {
                mode = 2;
            }
            if (flags & ATEL_ROT_TRACK_ACTOR) {
                Atel_TurnToWorker(a, s->targetActor);
            }
            Math_YawPitchTo(&ox, &oy, st->x, st->y, st->z, movement->target.x, movement->target.y, movement->target.z);
            s->delta.yaw = Math_WrapAngle(s->delta.yaw + ox - s->target.yaw);
            s->delta.pitch = Math_WrapAngle(s->delta.pitch + oy - s->target.pitch);
            s->target.yaw = ox;
            s->target.pitch = oy;
            st->pose.rotation.yaw = Math_AngleStepMode(mode, st->pose.rotation.yaw, s->target.yaw, spd * ease * scale);
            st->pose.rotation.pitch = Math_AngleStepMode(mode, st->pose.rotation.pitch, s->target.pitch, s->pitchStep * ease * scale);
        } else {
            st->pose.rotation.yaw = Math_WrapAngle(st->pose.rotation.yaw + s->speed);
            st->pose.rotation.pitch = Math_WrapAngle(st->pose.rotation.pitch + s->pitchStep);
            st->pose.rotation.roll = Math_WrapAngle(st->pose.rotation.roll + s->rollStep);
        }
        break;
    case TURN_LINEAR: {
        float f = s->progress + 1.0f;
        t = f / s->durationOrStep;
        s->progress = f;
        if (t < 0.0f) {
            t = 0.0f;
        }
        if (t > 1.0f) {
            t = 1.0f;
        }
        if (flags & ATEL_ROT_FACE_TARGET) {
            float ox, oy;
            if (flags & ATEL_ROT_TRACK_ACTOR) {
                Atel_TurnToWorker(a, s->targetActor);
            }
            Math_YawPitchTo(&ox, &oy, st->x, st->y, st->z, movement->target.x, movement->target.y, movement->target.z);
            s->delta.yaw = Math_WrapAngle(s->delta.yaw + ox - s->target.yaw);
            s->delta.pitch = Math_WrapAngle(s->delta.pitch + oy - s->target.pitch);
        }
        if (t >= 1.0f) {
            st->pose.rotation.yaw = s->target.yaw;
            st->pose.rotation.pitch = s->target.pitch;
            st->pose.rotation.roll = s->target.roll;
        } else if (t == 0.0f) {
            st->pose.rotation.yaw = Math_WrapAngle(s->target.yaw + s->delta.yaw);
            st->pose.rotation.pitch = Math_WrapAngle(s->target.pitch + s->delta.pitch);
            st->pose.rotation.roll = Math_WrapAngle(s->target.roll + s->delta.roll);
        } else {
            float u;
            d0 = 0.0f;
            d1 = 0.0f;
            d2 = 0.0f;
            if (flags & ATEL_ROT_POSITIVE) {
                if (s->delta.yaw > 0.0f) {
                    d0 = -6.2831855f;
                }
                if (s->delta.pitch > 0.0f) {
                    d1 = -6.2831855f;
                }
                if (s->delta.roll > 0.0f) {
                    d2 = -6.2831855f;
                }
            }
            if (flags & ATEL_ROT_NEGATIVE) {
                if (s->delta.yaw < 0.0f) {
                    d0 = 6.2831855f;
                }
                if (s->delta.pitch < 0.0f) {
                    d1 = 6.2831855f;
                }
                if (s->delta.roll < 0.0f) {
                    d2 = 6.2831855f;
                }
            }
            u = 1.0f - t;
            st->pose.rotation.yaw = Math_WrapAngle(s->target.yaw + (s->delta.yaw + d0) * u);
            st->pose.rotation.pitch = Math_WrapAngle(s->target.pitch + (s->delta.pitch + d1) * u);
            st->pose.rotation.roll = Math_WrapAngle(s->target.roll + (s->delta.roll + d2) * u);
        }
        break;
    }
    case TURN_EASE_IN_OUT: {
        float f = s->progress + 1.0f;
        t = f / s->durationOrStep;
        s->progress = f;
        if (t < 0.0f) {
            t = 0.0f;
        }
        if (t > 1.0f) {
            t = 1.0f;
        }
        if (flags & ATEL_ROT_FACE_TARGET) {
            float ox, oy;
            if (flags & ATEL_ROT_TRACK_ACTOR) {
                Atel_TurnToWorker(a, s->targetActor);
            }
            Math_YawPitchTo(&ox, &oy, st->x, st->y, st->z, movement->target.x, movement->target.y, movement->target.z);
            s->delta.yaw = Math_WrapAngle(s->delta.yaw + ox - s->target.yaw);
            s->delta.pitch = Math_WrapAngle(s->delta.pitch + oy - s->target.pitch);
        }
        if (t >= 0.5f) {
            t = 1.0f - t;
            t = 1.0f - (t + t) * t;
        } else {
            t = t * (t + t);
        }
        if (t >= 1.0f) {
            st->pose.rotation.yaw = s->target.yaw;
            st->pose.rotation.pitch = s->target.pitch;
            st->pose.rotation.roll = s->target.roll;
        } else if (t <= 0.0f) {
            st->pose.rotation.yaw = Math_WrapAngle(s->delta.yaw + s->target.yaw);
            st->pose.rotation.pitch = Math_WrapAngle(s->delta.pitch + s->target.pitch);
            st->pose.rotation.roll = Math_WrapAngle(s->delta.roll + s->target.roll);
        } else {
            float u;
            d0 = 0.0f;
            d1 = 0.0f;
            d2 = 0.0f;
            if (flags & ATEL_ROT_POSITIVE) {
                if (s->delta.yaw > 0.0f) {
                    d0 = -6.2831855f;
                }
                if (s->delta.pitch > 0.0f) {
                    d1 = -6.2831855f;
                }
                if (s->delta.roll > 0.0f) {
                    d2 = -6.2831855f;
                }
            }
            if (flags & ATEL_ROT_NEGATIVE) {
                if (s->delta.yaw < 0.0f) {
                    d0 = 6.2831855f;
                }
                if (s->delta.pitch < 0.0f) {
                    d1 = 6.2831855f;
                }
                if (s->delta.roll < 0.0f) {
                    d2 = 6.2831855f;
                }
            }
            u = 1.0f - t;
            st->pose.rotation.yaw = Math_WrapAngle(s->target.yaw + (s->delta.yaw + d0) * u);
            st->pose.rotation.pitch = Math_WrapAngle(s->target.pitch + (s->delta.pitch + d1) * u);
            st->pose.rotation.roll = Math_WrapAngle(s->target.roll + (s->delta.roll + d2) * u);
        }
        break;
    }
    }
    if (flags & ATEL_ROT_SYNC_DIRECTION) {
        st->moveYaw = st->pose.rotation.yaw;
        st->movePitch = st->pose.rotation.pitch;
    }
#undef s
}

void Atel_SyncChrDir(Actor *a) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
        st->moveYaw = Ch_GetDir(a->character);
    }
}

void Atel_SyncChrRot(Actor *a) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
        st->pose.rotation.yaw = Math_WrapAngle(Ch_GetRot(a->character));
    }
}

void AtelSyncChrRotFromDir(Actor *a) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
        st->pose.rotation.yaw = Math_WrapAngle(Ch_GetDir(a->character));
    }
}

void Atel_ApplyChrDir(Actor *a, ActorBind *op) {
    float f = AtelGetPosWorkAdrs(a)->moveYaw;

    if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
        Ch_SetDir(a->character, f);
    }
}

void AtelApplyChrRot(Actor *a, ActorBind *op) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorRotation *s = op->rotation;
    float f = st->pose.rotation.yaw;
    u16 flags = s->flags;

    if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
        Ch_SetRot(a->character, f);
    }
    switch (flags & ATEL_ROT_MODE) {
    case TURN_CONTINUOUS:
        break;
    case TURN_LINEAR:
    case TURN_EASE_IN_OUT:
        if (s->progress > s->durationOrStep && !(s->flags & ATEL_ROT_KEEP_ACTIVE)) {
            s->flags &= (ATEL_ROT_SYNC_DIRECTION | ATEL_ROT_KEEP_ACTIVE);
            Script_StopTurn(a, ATEL_CURRENT_SLOT);
        }
        /* fallthrough */
    default:
        if (st->pose.rotation.yaw == s->target.yaw) {
            if ((!(s->flags & ATEL_ROT_CHECK_PITCH) || st->pose.rotation.pitch == s->target.pitch) &&
                (!(s->flags & ATEL_ROT_CHECK_ROLL) || st->pose.rotation.roll == s->target.roll)) {
                if (!(s->flags & ATEL_ROT_KEEP_ACTIVE)) {
                    s->flags &= (ATEL_ROT_SYNC_DIRECTION | ATEL_ROT_KEEP_ACTIVE);
                    Script_StopTurn(a, ATEL_CURRENT_SLOT);
                }
            }
        }
        break;
    }
}

void Atel_SetLevelTarget(Actor *a, int v) {
    ActorBind *b = AtelGetSlotBind(a, a->slotIdx);
    ActorState *st = AtelGetPosWorkAdrs(AtelGetBasicWork(v));

    b->movement->targetActor = v;
    Atel_SetLevelVectors(a, st->x, st->y, st->z);
}

void Atel_TurnToPoint(Actor *a, float x, float y, float z) {
    ActorRotation *s = AtelGetSlotBind(a, a->slotIdx)->rotation;
    ActorState *st = AtelGetPosWorkAdrs(a);
    float out[2];

    Math_YawPitchTo(&out[0], &out[1], st->x, st->y, st->z, x, y, z);
    s->target.yaw = out[0];
    s->target.pitch = out[1];
}

void Atel_TurnToWorker(Actor *a, int v) {
    ActorBind *b = AtelGetSlotBind(a, a->slotIdx);
    ActorState *st;

    b->rotation->targetActor = v;
    st = AtelGetPosWorkAdrs(AtelGetBasicWork(v));
    Atel_TurnToPoint(a, st->x, st->y, st->z);
}

static inline unsigned int AtelMoveMode(u16 flags)
{
    return flags & ATEL_MOVE_MODE;
}

void AtelApplyMoveToChr(Actor *a, ActorBind *op_p)
{
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorMovement *s = op_p->movement;
    float spd = 0.0f;

    if (s->flags != 0) {
        spd = st->speed;
    }
    if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
        int m = Ch_GetFieldMode(a->character);
        if (m != 0) {
            if (m == 2) {
                float sx = sinf(st->movePitch) * spd;

                spd *= cosf(st->movePitch);
                Ch_SetVelY(a->character, sx);
            }
        } else {
            switch (AtelMoveMode(s->flags)) {
            case ATEL_MOVE_XYZ:
            case ATEL_MOVE_ACCEL_XYZ: {
                float sx;
                sx = sinf(st->movePitch) * spd;
                spd *= cosf(st->movePitch);
                Ch_SetVelY(a->character, sx);
                break;
            }
            case ATEL_MOVE_SPLINE:
            case ATEL_MOVE_SPLINE_ALT: {
                float sx;
                spd *= cosf(st->movePitch);
                sx = sinf(st->movePitch) * spd;
                spd *= 10.0f;
                Ch_SetVelY(a->character, sx * 10.0f);
                break;
            }
            case ATEL_MOVE_LINEAR:
            case ATEL_MOVE_ARC:
                if (a->character != 0) {
                    spd = 0.0f;
                    Ch_SetPos3_thunk(a->character, st->x, st->y, st->z);
                }
                break;
            }
        }
        Ch_SetSp(a->character, spd);
    }

    switch (AtelMoveMode(s->flags)) {
    case ATEL_MOVE_IDLE:
        switch (a->bindingType) {
        case ATEL_BIND_CHARACTER:
            if (a->character != 0 && (s->flags & ATEL_MOVE_SNAP_POSITION)) {
                Ch_SetPos3_thunk(a->character, s->target.x, s->target.y, s->target.z);
                s->flags &= ~ATEL_MOVE_SNAP_POSITION;
            }
            break;
        case ATEL_BIND_GROUP:
        case ATEL_BIND_DOBJ:
            AtelSetBindObject(a);
            break;
        }
        break;
    case ATEL_MOVE_LINEAR:
    case ATEL_MOVE_ARC:
        if (s->progress > s->durationOrStep) {
            Script_StopMove(a, ATEL_CURRENT_SLOT);
            s->flags = 0;
            st->x = s->target.x;
            st->y = s->target.y;
            st->z = s->target.z;
        }
        break;
    case ATEL_MOVE_SPLINE:
    case ATEL_MOVE_SPLINE_ALT:
        if (s->progress > s->durationOrStep) {
            Script_StopMove(a, ATEL_CURRENT_SLOT);
            s->flags = 0;
            s->spline = 0;
        }
        break;
    default: {
        int r;
        if (s->flags & ATEL_MOVE_CHECK_HEIGHT) {
            r = AtelGetDistanceToPoint(a, s->arrivalRadius, s->target.x, s->target.y, s->target.z);
        } else {
            r = AtelGetDistanceXZToPoint(a, s->arrivalRadius, s->target.x, s->target.y, s->target.z);
        }
        if (r != 0) {
            if (AtelMoveMode(s->flags)) {
                Script_StopMove(a, ATEL_CURRENT_SLOT);
            }
            s->flags = 0;
        }
        if (s->flags & ATEL_MOVE_REACHED) {
            if (AtelMoveMode(s->flags)) {
                Script_StopMove(a, ATEL_CURRENT_SLOT);
                s->flags &= ATEL_MOVE_SNAP_POSITION;
            }
        }
        break;
    }
    }
}

int Math_SegmentsCross(float *a, float *b, float *c, float *d);
float Math_CrossHeightGap(float *a, float *b, float *c, float *d);

/* The default crossing stores the side on the line actor. Extra targets each retain their own side. */
void Atel_CheckLineCross(Actor *a, ActorBind *op, int id, AtelCrossingTarget *entry) {
    float start[4];
    float end[4];
    float previous[4];
    float current[4];
    ActorState *st = AtelGetPosWorkAdrs(a);
    float halfHeight;

    if (id == ATEL_NO_ACTOR) {
        previous[0] = g_AtelCurCtrlWork->motion.previous[0];
        previous[1] = g_AtelCurCtrlWork->motion.previous[1];
        previous[2] = g_AtelCurCtrlWork->motion.previous[2];
        current[0] = g_AtelCurCtrlWork->motion.current[0];
        current[1] = g_AtelCurCtrlWork->motion.current[1];
        current[2] = g_AtelCurCtrlWork->motion.current[2];
    } else {
        ActorState *target = AtelGetPosWorkAdrs(AtelGetBasicWork(id));
        previous[0] = target->px;
        previous[1] = target->py;
        previous[2] = target->pz;
        current[0] = target->x;
        current[1] = target->y;
        current[2] = target->z;
    }
    start[0] = st->x;
    start[1] = st->y;
    start[2] = st->z;
    end[0] = st->pose.lineEnd.x;
    end[1] = st->pose.lineEnd.y;
    end[2] = st->pose.lineEnd.z;
    halfHeight = st->halfHeight;
    if (previous[0] != current[0] || previous[2] != current[2] || (a->flags34.w & ATEL_TRIGGER_DIRTY)) {
        int res;
        a->flags34.w &= ~ATEL_TRIGGER_DIRTY;
        res = Math_SegmentsCross(previous, current, start, end);
        if (res != 0) {
            float d = Math_CrossHeightGap(previous, current, start, end);
            if (halfHeight <= 0.0f || d <= halfHeight) {
                if (entry == 0) {
                    if (res > 0) {
                        a->flags34.w = (a->flags34.w & ~ATEL_ACTOR_CROSSING_SIDE) |
                                       (ATEL_CROSSING_POSITIVE << ATEL_ACTOR_CROSSING_SIDE_SHIFT);
                    } else {
                        a->flags34.w &= ~ATEL_ACTOR_CROSSING_SIDE;
                    }
                    AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, a->id, ATEL_EVENT_CROSS);
                    ATEL_TRACE_CROSS();
                } else {
                    if (res > 0) {
                        entry->side = ATEL_CROSSING_POSITIVE;
                    } else {
                        entry->side = ATEL_CROSSING_NONPOSITIVE;
                    }
                    AtelEventSystemRequestQueueEntry(ATEL_NO_ACTOR, a->id, ATEL_EVENT_CROSS, entry->signalEntry);
                    ATEL_TRACE_CROSS();
                }
            }
        }
    }
}

void Atel_CheckLineCrosses(Actor *a, ActorBind *op) {
    AtelExtraSignalPool *pool;
    int i;

    Atel_CheckLineCross(a, op, AtelGetPosWorkAdrs(a)->targetActor, 0);
    pool = a->work.compact.extraPool;
    if (pool) {
        for (i = 0; i < ATEL_CROSSING_TARGETS; i++) {
            u16 id = pool->targets[i].actorId;
            u16 signalEntry = pool->targets[i].signalEntry;

            if (id != ATEL_CROSSING_UNUSED && signalEntry) {
                Atel_CheckLineCross(a, op, id, &pool->targets[i]);
            }
        }
    }
}

float Math_SegmentNearestT(float *a, float *b, float *c);

void Atel_CheckLineTouch(Actor *a, ActorBind *op, Actor *target) {
    float start[4];
    float end[4];
    float previous[4];
    float current[4];
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorState *st2 = AtelGetPosWorkAdrs(target);
    int crossed = 0;
    float halfHeight;
    float t;
    float cx, cy, cz;
    float dist2;
    int prev;

    start[0] = st->x;
    start[1] = st->y;
    start[2] = st->z;
    end[0] = st->pose.lineEnd.x;
    end[1] = st->pose.lineEnd.y;
    end[2] = st->pose.lineEnd.z;
    previous[0] = g_AtelCurCtrlWork->motion.previous[0];
    previous[1] = g_AtelCurCtrlWork->motion.previous[1];
    previous[2] = g_AtelCurCtrlWork->motion.previous[2];
    current[0] = g_AtelCurCtrlWork->motion.current[0];
    current[1] = g_AtelCurCtrlWork->motion.current[1];
    current[2] = g_AtelCurCtrlWork->motion.current[2];
    halfHeight = st->halfHeight;
    if (previous[0] != current[0] || previous[2] != current[2] || (a->flags34.w & ATEL_TRIGGER_DIRTY)) {
        a->flags34.w &= ~ATEL_TRIGGER_DIRTY;
        crossed = Math_SegmentsCross(previous, current, start, end);
        if (crossed != 0) {
            float d = Math_CrossHeightGap(previous, current, start, end);
            if (halfHeight <= 0.0f || d <= halfHeight) {
                if (crossed > 0) {
                    a->flags34.w = (a->flags34.w & ~ATEL_ACTOR_CROSSING_SIDE) |
                                   (ATEL_CROSSING_POSITIVE << ATEL_ACTOR_CROSSING_SIDE_SHIFT);
                } else {
                    a->flags34.w &= ~ATEL_ACTOR_CROSSING_SIDE;
                }
                crossed = 1;
                AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, a->id, ATEL_EVENT_CROSS);
                ATEL_TRACE_CROSS();
            } else {
                crossed = 0;
            }
        }
    }
    t = Math_SegmentNearestT(current, start, end);
    {
        float playerX = current[0];
        float playerY = current[1];
        float playerZ = current[2];

        cx = (end[0] - start[0]) * t + start[0];
        cz = (end[2] - start[2]) * t + start[2];
        cy = (end[1] - start[1]) * t + start[1];
        dist2 = TkMtSquareAdd(cx - playerX, 0.0f, cz - playerZ);
        /* Reading the bitfield directly changes the branch delay slot. */
        prev = (a->flags34.u >> ATEL_ACTOR_TOUCHING_SHIFT) & 1;
        t = st->contactRadius * st->contactRadius;
        if (dist2 <= t && (halfHeight <= 0.0f || (playerY <= cy + halfHeight && cy - halfHeight <= playerY))) {
            a->flags34.w |= ATEL_ACTOR_TOUCHING;
            AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, a->id, ATEL_EVENT_TOUCH);
            if (!prev) {
                AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, a->id, ATEL_EVENT_ENTER);
            }
        } else {
            a->flags34.w &= ~ATEL_ACTOR_TOUCHING;
            if (crossed) {
                AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, a->id, ATEL_EVENT_ENTER);
            }
            if (prev == 1 || crossed) {
                AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, a->id, ATEL_EVENT_LEAVE);
            }
        }
        if ((a->systemEventMask & (1 << ATEL_EVENT_INTERACT)) && g_AtelCurCtrlWork->interactionActive == 1) {
            float r = st->interaction.radius + g_AtelCurCtrlWork->interactionRadiusBonus;
            t = r * r;

            if (dist2 <= t && (halfHeight <= 0.0f || (playerY <= cy + halfHeight && cy - halfHeight <= playerY))) {
                if (g_AtelCurCtrlWork->interactionActorId == ATEL_NO_ACTOR || t < g_AtelCurCtrlWork->interactionScore) {
                    if (Math_FacingWithin(st2->pose.rotation.yaw, st->interaction.facingAngle, playerX, playerZ, cx, cz)) {
                        g_AtelCurCtrlWork->interactionScore = t;
                        g_AtelCurCtrlWork->interactionActorId = a->id;
                    }
                }
            }
        }
    }
}

/* Each endpoint has a bit per face it lies beyond, in box space.
 * A common bit rules out a crossing. */
enum {
    BOX_POS_X = 1, BOX_NEG_X = 2,
    BOX_POS_Z = 4, BOX_NEG_Z = 8,
    BOX_POS_Y = 16, BOX_NEG_Y = 32
};

void Atel_CheckBoxTouch(Actor *a, ActorBind *op)
{
    ActorState *st;
    float sx, sy, sz;
    float angle;
    float hz, hx;
    float halfHeight;
    float prev_x, prev_y, prev_z;
    float cur_x, cur_y, cur_z;
    float s, c;
    int startMask, endMask;
    int crossed = 0;
    int inside = 0;
    int prev;

    st = AtelGetPosWorkAdrs(a);
    sy = st->y;
    hz = st->pose.box.halfDepth;
    angle = -st->pose.box.yaw;
    hx = st->pose.box.halfWidth;
    halfHeight = st->halfHeight;
    sx = st->x;
    sz = st->z;
    if (st->targetActor == ATEL_NO_ACTOR) {
        EvGameState *g = g_AtelCurCtrlWork;
        prev_x = g->motion.previous[0];
        prev_y = g->motion.previous[1];
        prev_z = g->motion.previous[2];
        cur_x = g->motion.current[0];
        cur_y = g->motion.current[1];
        cur_z = g->motion.current[2];
    } else {
        ActorState *st2 = AtelGetPosWorkAdrs(AtelGetBasicWork(st->targetActor));
        prev_x = st2->px;
        prev_y = st2->py;
        prev_z = st2->pz;
        cur_x = st2->x;
        cur_y = st2->y;
        cur_z = st2->z;
    }
    s = sinf(angle);
    c = cosf(angle);
    prev_x -= sx;
    prev_z -= sz;
    cur_x -= sx;
    cur_z -= sz;
    a->flags34.w &= ~ATEL_TRIGGER_DIRTY;
    {
        float px = c * prev_x + (-s) * prev_z;
        float pz = s * prev_x + c * prev_z;
        prev_x = px;
        prev_z = pz;
        sx = c * cur_x + (-s) * cur_z;
        sz = s * cur_x + c * cur_z;
    }
    prev_y -= sy;
    cur_y -= sy;
    startMask = 0;
    endMask = 0;
    if (prev_x >= hx) {
        startMask |= BOX_POS_X;
    }
    if (prev_x <= -hx) {
        startMask |= BOX_NEG_X;
    }
    if (prev_z >= hz) {
        startMask |= BOX_POS_Z;
    }
    if (prev_z <= -hz) {
        startMask |= BOX_NEG_Z;
    }
    if (halfHeight > 0.0f) {
        if (prev_y >= halfHeight) {
            startMask |= BOX_POS_Y;
        }
        if (prev_y <= -halfHeight) {
            startMask |= BOX_NEG_Y;
        }
    }
    prev_x = sx;
    prev_z = sz;
    if (sx >= hx) {
        prev_x = hx;
        endMask |= BOX_POS_X;
    }
    if (sx <= -hx) {
        prev_x = -hx;
        endMask |= BOX_NEG_X;
    }
    if (sz >= hz) {
        prev_z = hz;
        endMask |= BOX_POS_Z;
    }
    if (sz <= -hz) {
        prev_z = -hz;
        endMask |= BOX_NEG_Z;
    }
    if (halfHeight > 0.0f) {
        if (cur_y >= halfHeight) {
            endMask |= BOX_POS_Y;
        }
        if (cur_y <= -halfHeight) {
            endMask |= BOX_NEG_Y;
        }
    }
    if ((startMask & endMask) == 0) {
        if ((startMask | endMask) != 0) {
            crossed = 1;
        }
    }
    prev = (a->flags34.u >> ATEL_ACTOR_TOUCHING_SHIFT) & 1;
    if (endMask == 0) {
        a->flags34.w |= ATEL_ACTOR_INSIDE_BOX;
        inside = 1;
    } else {
        a->flags34.w &= ~ATEL_ACTOR_INSIDE_BOX;
        if (halfHeight <= 0.0f || (prev_y <= halfHeight && prev_y >= -halfHeight)) {
            if (TkMtSquareAdd(sx - prev_x, 0.0f, sz - prev_z) <= st->contactRadius * st->contactRadius) {
                inside = 1;
            }
        }
    }
    a->flags34.w = (a->flags34.w & ~ATEL_ACTOR_TOUCHING) | (inside << ATEL_ACTOR_TOUCHING_SHIFT);
    if (inside) {
        if (!prev) {
            AtelEventSystemRequestFreeEntry(ATEL_NO_ACTOR, a->id, ATEL_EVENT_ENTER);
        }
    } else {
        if (crossed && !prev) {
            AtelEventSystemRequestFreeEntry(ATEL_NO_ACTOR, a->id, ATEL_EVENT_ENTER);
        }
        if (prev == 1 || crossed) {
            AtelEventSystemRequestFreeEntry(ATEL_NO_ACTOR, a->id, ATEL_EVENT_LEAVE);
        }
    }
}

void Atel_CheckBoxTrigger(Actor *a, ActorBind *op, Actor *target)
{
    ActorState *st;
    ActorState *st2;
    float angle;
    float prev_x, prev_y, prev_z;
    float cur_x, cur_y, cur_z;
    float hz, hx, halfHeight;
    float endX, startCos, startSin, endCos, endZ;
    int startMask;
    int crossed = 0;
    int inside = 0;
    int endMask = 0;
    int prev;

    st = AtelGetPosWorkAdrs(a);
    st2 = AtelGetPosWorkAdrs(target);
    angle = -st->pose.box.yaw;
    endX = st->x;
    prev_x = g_AtelCurCtrlWork->motion.previous[0];
    prev_y = g_AtelCurCtrlWork->motion.previous[1];
    prev_x -= endX;
    cur_y = g_AtelCurCtrlWork->motion.current[1];
    startCos = st->z;
    prev_y -= st->y;
    prev_z = g_AtelCurCtrlWork->motion.previous[2];
    cur_y -= st->y;
    cur_z = g_AtelCurCtrlWork->motion.current[2];
    hx = st->pose.box.halfWidth;
    prev_z -= startCos;
    cur_x = g_AtelCurCtrlWork->motion.current[0];
    cur_z -= startCos;
    hz = st->pose.box.halfDepth;
    halfHeight = st->halfHeight;
    cur_x -= endX;
    /* Reuse the center coordinates during rotation. Separate start and
     * end vectors force a spill across the EE sine and cosine calls. */
    startCos = cosf(angle) * prev_x;
    endX = startCos - sinf(angle) * prev_z;
    startSin = sinf(angle) * prev_x;
    prev_x = endX;
    prev_z = startSin + cosf(angle) * prev_z;
    endCos = cosf(angle) * cur_x;
    endX = endCos - sinf(angle) * cur_z;
    endZ = sinf(angle) * cur_x;
    endZ = endZ + cosf(angle) * cur_z;
    a->flags34.w &= ~ATEL_TRIGGER_DIRTY;
    startMask = 0;
    if (prev_x >= hx) {
        startMask |= BOX_POS_X;
    }
    if (prev_x <= -hx) {
        startMask |= BOX_NEG_X;
    }
    if (prev_z >= hz) {
        startMask |= BOX_POS_Z;
    }
    if (prev_z <= -hz) {
        startMask |= BOX_NEG_Z;
    }
    if (halfHeight > 0.0f) {
        if (prev_y >= halfHeight) {
            startMask |= BOX_POS_Y;
        }
        if (prev_y <= -halfHeight) {
            startMask |= BOX_NEG_Y;
        }
    }
    /* Reuse the start point for the nearest point on the box. */
    prev_x = endX;
    prev_z = endZ;
    if (endX >= hx) {
        prev_x = hx;
        endMask |= BOX_POS_X;
    }
    if (endX <= -hx) {
        prev_x = -hx;
        endMask |= BOX_NEG_X;
    }
    if (endZ >= hz) {
        prev_z = hz;
        endMask |= BOX_POS_Z;
    }
    if (endZ <= -hz) {
        prev_z = -hz;
        endMask |= BOX_NEG_Z;
    }
    if (halfHeight > 0.0f) {
        if (cur_y >= halfHeight) {
            endMask |= BOX_POS_Y;
        }
        if (cur_y <= -halfHeight) {
            endMask |= BOX_NEG_Y;
        }
    }
    if ((startMask & endMask) == 0) {
        if ((startMask | endMask) != 0) {
            crossed = 1;
        }
    }
    if (crossed && !(a->flags34.w & ATEL_ACTOR_INSIDE_BOX)) {
        AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, a->id, ATEL_EVENT_CROSS);
    }
    prev = (a->flags34.u >> ATEL_ACTOR_TOUCHING_SHIFT) & 1;
    if (endMask == 0) {
        a->flags34.w |= ATEL_ACTOR_INSIDE_BOX;
        inside = 1;
    } else {
        a->flags34.w &= ~ATEL_ACTOR_INSIDE_BOX;
        if (halfHeight <= 0.0f || (prev_y <= halfHeight && prev_y >= -halfHeight)) {
            if (TkMtSquareAdd(endX - prev_x, 0.0f, endZ - prev_z) <= st->contactRadius * st->contactRadius) {
                inside = 1;
            }
        }
    }
    a->flags34.w = (a->flags34.w & ~ATEL_ACTOR_TOUCHING) | (inside << ATEL_ACTOR_TOUCHING_SHIFT);
    if (inside) {
        AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, a->id, ATEL_EVENT_TOUCH);
        if (!prev) {
            AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, a->id, ATEL_EVENT_ENTER);
        }
    } else {
        if (crossed && !prev) {
            AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, a->id, ATEL_EVENT_ENTER);
        }
        if (prev == 1 || crossed) {
            AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, a->id, ATEL_EVENT_LEAVE);
        }
    }
    if (a->systemEventMask & (1 << ATEL_EVENT_INTERACT)) {
        int hit = 0;
        if (g_AtelCurCtrlWork->interactionActive == 1) {
            float r = st->interaction.radius + g_AtelCurCtrlWork->interactionRadiusBonus;
            float r2 = r * r;

            if (endMask == 0) {
                hit = 1;
            } else if ((halfHeight <= 0.0f || (prev_y <= halfHeight && prev_y >= -halfHeight)) &&
                       TkMtSquareAdd(endX - prev_x, 0.0f, endZ - prev_z) <= r2) {
                hit = 1;
            }
            if (hit) {
                if (g_AtelCurCtrlWork->interactionActorId == ATEL_NO_ACTOR || r2 < g_AtelCurCtrlWork->interactionScore) {
                    if (Math_FacingWithin(st2->pose.rotation.yaw, st->interaction.facingAngle, g_AtelCurCtrlWork->motion.current[0], g_AtelCurCtrlWork->motion.current[2], st->x, st->z)) {
                        g_AtelCurCtrlWork->interactionScore = r2;
                        g_AtelCurCtrlWork->interactionActorId = a->id;
                    }
                }
            }
        }
    }
}

float fabsf(float);
int Atel_CheckTouchTalk(Actor *a, ActorBind *op, Actor *player)
{
    enum { CONTROL_FLAGS = ATEL_ACTOR_USER_CONTROLLED | ATEL_ACTOR_UC_ENABLED | ATEL_ACTOR_CTRL_CHAR_ENABLED };
    int ret = 0;
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorState *st2 = AtelGetPosWorkAdrs(player);
    int hit;
    float cy, py, cx, pz, px, cz;
    float halfHeight;
    float dist;
    u32 flags;
    int characterBinding = ATEL_BIND_CHARACTER;
    HOST_ONLY(hit = ret;)
    __asm__("" : "=r"(hit) : "0"(ret)); /* A direct assignment folds both zeroes and changes the saved registers. */

    flags = a->flags34.w;
    halfHeight = st->halfHeight;
    px = st->x;
    py = st->y;
    pz = st->z;
    cx = g_AtelCurCtrlWork->motion.current[0];
    cy = g_AtelCurCtrlWork->motion.current[1];
    cz = g_AtelCurCtrlWork->motion.current[2];
    if (a->bindingType != characterBinding) {
        return 0;
    }
    a->flags34.w = flags & ~ATEL_TRIGGER_DIRTY;
    if (fabsf(cy - py) < halfHeight) {
        float t = TkMtSquareAdd(cx - px, 0.0f, cz - pz);
        dist = st->contactRadius * st->contactRadius;
        if (t <= dist) {
            hit = 1;
        }
    }
    if (hit != 0) {
        ret = AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, a->id, ATEL_EVENT_TOUCH);
    }
    a->flags34.w = (a->flags34.w & ~ATEL_ACTOR_TOUCHING) | (hit << ATEL_ACTOR_TOUCHING_SHIFT);
    if (a->systemEventMask & (1 << ATEL_EVENT_INTERACT)) {
        hit = 0;
        if (g_AtelCurCtrlWork->interactionActive == 1) {
            float r;
            float r2;
            px = st->x;
            py = st->y;
            pz = st->z;
            cx = g_AtelCurCtrlWork->motion.current[0];
            cy = g_AtelCurCtrlWork->motion.current[1];
            cz = g_AtelCurCtrlWork->motion.current[2];
            if (st->interactionHalfHeight < 0.0f) {
                dist = TkMtSquareAdd(cx - px, cy - py, cz - pz);
            } else {
                dist = TkMtSquareAdd(cx - px, 0.0f, cz - pz);
            }
            r = st->interaction.radius + g_AtelCurCtrlWork->interactionRadiusBonus;
            r2 = r * r;
            if (st->interactionHalfHeight < 0.0f) {
                if (dist < r2) {
                    if ((a->flags34.w & CONTROL_FLAGS) == 0) {
                        hit = 1;
                    }
                }
            } else {
                if (dist < r2 && (a->flags34.w & CONTROL_FLAGS) == 0 && fabsf(cy - py) < st->interactionHalfHeight) {
                    hit = 1;
                }
            }
            if (hit != 0) {
                if (g_AtelCurCtrlWork->interactionActorId == ATEL_NO_ACTOR || dist < g_AtelCurCtrlWork->interactionScore) {
                    if (Math_FacingWithin(st2->pose.rotation.yaw, st->interaction.facingAngle, cx, cz, px, pz)) {
                        g_AtelCurCtrlWork->interactionScore = dist;
                        g_AtelCurCtrlWork->interactionActorId = a->id;
                    }
                }
            }
        }
    }
    return ret;
}

void Atel_ApplyPolarMove(Actor *a, ActorBind *op)
{
    ActorBind *bind;
    ActorState *st;
    float speed;
    float d[4];
    float pos[4];

    switch (a->bindingType) {
    case ATEL_BIND_CAMERA:
    case 3:
    case ATEL_BIND_GROUP:
    case ATEL_BIND_DOBJ:
        bind = AtelGetSlotBind(a, a->slotIdx);
        st = AtelGetPosWorkAdrs(a);
        speed = st->speed;
        if (a->bindingType != ATEL_BIND_GROUP && a->bindingType != ATEL_BIND_DOBJ) {
            speed *= AtelGetPolarMoveSpeedScale();
        } else {
            speed /= 10.0f;
        }
        Math_PolarToVector(d, speed, st->moveYaw, st->movePitch);
        st->x += d[0];
        st->y += d[1];
        st->z += d[2];
        switch (a->bindingType) {
        case ATEL_BIND_CAMERA:
            if (bind->movement->flags != 0 || bind->rotation->flags != 0) {
                pos[0] = st->x;
                pos[1] = st->y;
                pos[2] = st->z;
                pos[3] = 1.0f;
                MsCameraSetRect(a->cameraHandle, 1, pos);
            }
            break;
        case ATEL_BIND_GROUP:
        case ATEL_BIND_DOBJ:
            AtelSetBindObject(a);
            break;
        }
        break;
    }
}

void Atel_WorkerPlaceChr(Actor *a, ActorBind *op)
{
    ActorState *st;

    if (a->hdr->type != ATEL_ACTOR_CHARACTER) {
        return;
    }
    if (a->character != 0 && (a->flags38.raw & ATEL_FORCE_POSITION)) {
        ActorState *pos = AtelGetPosWorkAdrs(a);

        Ch_SetPos3_thunk(a->character, pos->x, pos->y - 0.1f, pos->z);
        EE_PROTO(s32 (*)(void *), Ch_ClothReset)(a->character);
#ifdef FFX_TARGET_SEP28
        printf(g_AtelForcePosFmt, a->id);
        printf(g_AtelForcePosX, pos->x);
        printf(g_AtelForcePosY, pos->y - 0.1f);
        printf(g_AtelForcePosZ, pos->z);
#endif
        a->flags38.raw &= ~ATEL_FORCE_POSITION;
    }
    Atel_SyncWorkerPos(a, op);
    if (a->flags38.raw & ATEL_KEEP_BATTLE_POS) {
        if (g_AtelCurCtrlWork->flags.w & ATEL_CTRL_BATTLE_MASK) {
            st = AtelGetPosWorkAdrs(a);
            Atel_SyncChrDir(a);
            st->pose.rotation.yaw = st->moveYaw;
        }
    }
}

void Atel_WorkerFrame(Actor *a, ActorBind *op)
{
    u16 id;

    if (!(a->flags34.w & ATEL_TRIGGER_ENABLED)) {
        return;
    }
    id = g_AtelCurCtrlWork->controlledActorId;
    switch (a->hdr->type) {
    case ATEL_ACTOR_LINE:
        if (id != ATEL_NO_ACTOR) {
            Atel_CheckLineTouch(a, op, AtelGetBasicWork(id));
        }
        break;
    case ATEL_ACTOR_COMPACT_LINE:
        Atel_CheckLineCrosses(a, op);
        break;
    case ATEL_ACTOR_BOX:
        if (id != ATEL_NO_ACTOR) {
            Atel_CheckBoxTrigger(a, op, AtelGetBasicWork(id));
        }
        break;
    case ATEL_ACTOR_COMPACT_BOX:
        Atel_CheckBoxTouch(a, op);
        break;
    case ATEL_ACTOR_CHARACTER:
        Atel_MoveUpdate(a, op);
        Atel_TurnUpdate(a, op);
        if (!(a->flags34.w & ATEL_ACTOR_USER_CONTROLLED)) {
            AtelApplyMoveToChr(a, op);
            Atel_ApplyChrDir(a, op);
            AtelApplyChrRot(a, op);
            Atel_ApplyPolarMove(a, op);
        } else {
#ifdef FFX_TARGET_SEP28
            if (op->movement->flags) {
                printf(g_AtelMoveWarningFmt, a->id);
            }
#endif
            Atel_SyncChrDir(a);
            Atel_SyncChrRot(a);
        }
        if (id != ATEL_NO_ACTOR) {
            Atel_CheckTouchTalk(a, op, AtelGetBasicWork(id));
        }
        break;
    }
}

int AtelAllowSignalDefault(void) {
    return 1;
}

int Script_OpReqSw(u8 op, Actor *a, ActorBind *bind, ScriptCtx *ctx, int unusedRunning)
{
    int ok = 1;
    int x, y, z;
    int res;

    switch (op) {
    case 0x4C:
    case 0x4D:
    case 0x4E:
        ok = g_AtelCurCtrlWork->allowSignal();
        break;
    }
    x = AtelPopStackInteger(a, ctx);
    y = AtelPopStackInteger(a, ctx);
    z = AtelPopStackInteger(a, ctx);
    if (ok && x) {
        switch (op) {
        case 0x4B:
        case 0x4E:
            res = AtelRegistSignalWithoutSameTag(a->id, y, 1, z, x);
            break;
        case 0x4A:
        case 0x4D:
            res = AtelRegistSignal(a->id, y, 1, z, x);
            break;
        case 0x37:
        default:
            res = AtelRegistSignalWithoutSameLevel(a->id, y, 1, z, x);
            break;
        }
    } else {
        res = 0;
    }
    AtelPushStackInteger(a, ctx, res);
    if (res) {
        AtelOpState *slot = &bind->pending;

        slot->signal.entry = x;
        slot->signal.actor = y;
        slot->signal.level = z;
        bind->waitKind = 1;
    }
    return 0;
}

int Script_OpReqEw(u8 op, Actor *a, ActorBind *bind, ScriptCtx *ctx, int unusedRunning)
{
    int ok = 1;
    int x, y, z;
    int res;

    switch (op) {
    case 0x51:
    case 0x52:
    case 0x53:
        ok = g_AtelCurCtrlWork->allowSignal();
        break;
    }
    x = AtelPopStackInteger(a, ctx);
    y = AtelPopStackInteger(a, ctx);
    z = AtelPopStackInteger(a, ctx);
    if (ok && x) {
        switch (op) {
        case 0x50:
        case 0x53:
            res = AtelRegistSignalWithoutSameTag(a->id, y, 2, z, x);
            break;
        case 0x4F:
        case 0x52:
            res = AtelRegistSignal(a->id, y, 2, z, x);
            break;
        case 0x38:
        default:
            res = AtelRegistSignalWithoutSameLevel(a->id, y, 2, z, x);
            break;
        }
    } else {
        res = 0;
    }
    AtelPushStackInteger(a, ctx, res);
    if (res) {
        AtelOpState *slot = &bind->pending;

        slot->signal.entry = x;
        slot->signal.actor = y;
        slot->signal.level = z;
        bind->waitKind = 1;
    }
    return 0;
}

void Script_OpReq(u8 op, void *unused, Actor *a, ScriptCtx *ctx)
{
    int ok = 1;
    int x, y, z;
    int res;

    switch (op) {
    case 0x47:
    case 0x48:
    case 0x49:
        ok = g_AtelCurCtrlWork->allowSignal();
        break;
    }
    x = AtelPopStackInteger(a, ctx);
    y = AtelPopStackInteger(a, ctx);
    z = AtelPopStackInteger(a, ctx);
    if (ok && x) {
        switch (op) {
        case 0x46:
        case 0x49:
            res = AtelRegistSignalWithoutSameTag(a->id, y, 0, z, x);
            break;
        case 0x45:
        case 0x48:
            res = AtelRegistSignal(a->id, y, 0, z, x);
            break;
        case 0x36:
        default:
            res = AtelRegistSignalWithoutSameLevel(a->id, y, 0, z, x);
            break;
        }
    } else {
        res = 0;
    }
    AtelPushStackInteger(a, ctx, res);
}

extern int g_ScriptOp75ConstTable[];
int AtelGetEntryPoint(Actor *a, int n);
int AtelGetPartyWorker(int id);
int Script_SetCrossingTarget(Actor *a, int id, int signalEntry);

#ifdef FFX_TARGET_SEP28
/* DEBT(TYPE): preserve the preview's distinct calls for array and table opcodes. */
#define ATEL_STORE_FLOAT_ELEM EE_PROTO(int (*)(Actor *, int, int, int, float), AtelSetValueFloat)
#define ATEL_PUSH_TABLE_INT EE_PROTO(int (*)(Actor *, ScriptCtx *, sptr), AtelPushStackInteger)
/* The preview reads each constant pool offset into v1, leaving a3 for the scaled index. */
#define ATEL_CONST_OFFSET(name) register int name EE_ONLY(__asm__("$3"))
#else
#define ATEL_STORE_FLOAT_ELEM AtelSetValueFloat
#define ATEL_PUSH_TABLE_INT AtelPushStackInteger
#define ATEL_CONST_OFFSET(name) int name
#endif

int Script_Run(Actor *a, int mode, int cbFlag)
{
    ActorBind *bind;
    ScriptCtx *ctx;
    int running;
    int advance;
    int savedOp;
    int flag10;
    int ret;
    int steps;
    u32 op;
    u32 arg;
    int res;
    int b;
    AtelOpState *slot;

    if (!(a->flags34.w & 2)) {
        return 0;
    }
    if (!(a->flags34.w & 4)) {
        if (!(a->flags34.w & 0x400000)) {
            if (MsBattleCheck_thunk()) {
                return 0;
            }
        }
    }
    {
        u8 st = ((u8 *)g_AtelCurCtrlWork)[3] & 3;
        if (st == 1 || (st == 2 && (s32)a->flags34.w >= 0)) {
            return 0;
        }
    }

    ctx = &a->stack;
    bind = AtelGetSlotBind(a, a->slotIdx);
    {
        float acc = a->frameAccumulator;
        acc += AtelGetFrameAdvance(a);
        if (AtelGetFrameAdvance(a) >= 1.0f) {
            acc -= 1.0f;
            running = 1;
        } else {
            running = 0;
        }
        ret = 0;
        a->frameAccumulator = acc;
        if (acc >= 1.0f) {
            ret = 1;
        }
    }
    flag10 = 1;
    savedOp = -1;
    if (cbFlag) {
        g_AtelCurCtrlWork->beforeExec(a, bind);
    }

check_wait:
    switch (bind->waitKind) {
    case 2:
        if (AtelIsSignalQueued(bind->pending.signal.actor, bind->pending.signal.entry) != 0) {
            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        bind->waitKind = 0;
        goto check_wait; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 1: {
        void *node = AtelSearchReplySignal(a, bind);
        if (node == 0) {
            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        AtelDeleteSignal(a->id, node);
        bind->waitKind = 0;
        break;
    }
    case 0:
        break;
    default:
        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
    }

    a->flags34.w = (a->flags34.w & ~0x1C00) | 0x400;
#ifdef FFX_TARGET_SEP28
    steps = 0;
next_step:
#else
    for (steps = 0;;)
#endif
    {
        if (++steps > 0x10000) {
            running = 0;
            a->flags34.w = (a->flags34.w & ~0x1C00) | 0x1400;
#ifdef FFX_TARGET_SEP28
            printf(g_AtelExecSpaceFmt, g_AtelCurCtrlWork->controllerId);
            printf(g_AtelExecCharFmt, a->id);
            printf(g_AtelExecPcFmt, AtelGetBindPCOffset(a, bind));
#endif
            AtelReportError(a, 6);
        }
        if (mode == 1) {
            if (!running) {
                if (AtelGetStackCount(ctx)) {
                    flag10 = 0;
                }
#ifdef FFX_TARGET_SEP28
                goto done;
#else
                break;
#endif
            }
        } else {
            if (!running && !AtelGetStackCount(ctx)) {
#ifdef FFX_TARGET_SEP28
                goto done;
#else
                break;
#endif
            }
        }

        arg = op = AtelFetchCommand(a, bind);
        advance = 1;
        flag10 = 1;
        arg &= 0xFFFFFF;
        op >>= 24;

    dispatch:
    switch (op) {
    case 0x40: {
        AtelBreakpoint *e = g_AtelCurCtrlWork->breakpoints;
        int i;
        a->flags34.w &= ~0x1C00;
        advance = 0;
        running = 0;
        for (i = 0; i < 4; i++, e++) {
            char *pc = AtelGetBindPC(a, bind);
            savedOp = e->savedOpcode;
            if (e->key >= 0 && e->address == pc) {
                if (e->resume != 0 || mode == 1) {
                    int raw;
                    int flg;
                    e->resume = 0;
                    advance = 1;
                    running = 1;
                    raw = savedOp;
                    flg = AtelCommandHasOperand((u8)raw);
                    arg = AtelFetchCommandMain(flg, (u8 *)AtelGetBindPC(a, bind)) & 0xFFFFFF;
                    op = raw & 0xFFFFFF7Fu;
                    op = (u8)op;
                    goto dispatch; /* DEBT(GOTO): preserve ee-gcc CFG */
                } else {
                    e->resume = 1;
                    ret |= 0x8000;
                    mode = 1;
                    break;
                }
            }
        }
        break;
    }
    case 0x01: {
        int x;
        b = AtelPopStackInteger(a, ctx);
        x = AtelPopStackInteger(a, ctx);
        res = x;
        if (res != 0 || b != 0) {
            res = 1;
        }
        AtelPushStackInteger(a, ctx, res);
        break;
    }
    case 0x02:
        b = AtelPopStackInteger(a, ctx);
        if (AtelPopStackInteger(a, ctx) == 0 || b == 0) {
            res = 0;
        } else {
            res = 1;
        }
        AtelPushStackInteger(a, ctx, res);
        break;
    case 0x05: {
        int x;
        b = AtelPopStackInteger(a, ctx);
        x = AtelPopStackInteger(a, ctx);
        AtelPushStackInteger(a, ctx, x & b);
        break;
    }
    case 0x03: {
        int x;
        b = AtelPopStackInteger(a, ctx);
        x = AtelPopStackInteger(a, ctx);
        AtelPushStackInteger(a, ctx, x | b);
        break;
    }
    case 0x04: {
        int x;
        b = AtelPopStackInteger(a, ctx);
        x = AtelPopStackInteger(a, ctx);
        AtelPushStackInteger(a, ctx, x ^ b);
        break;
    }
    case 0x06:
    case 0x07: {
        res = 0;
        if (Script_TopTwoInts(a, ctx)) {
            int x;
            b = AtelPopStackInteger(a, ctx);
            x = AtelPopStackInteger(a, ctx);
            res = (x == b);
        } else {
            float bf = AtelPopStackFloat(a, ctx);
            float xf = AtelPopStackFloat(a, ctx);
            if (bf == xf) {
                res = 1;
            }
        }
        if (op == 7) {
            res = !res;
        }
        AtelPushStackInteger(a, ctx, res);
        break;
    }
    case 0x08:
    case 0x0D: {
        res = 0;
        if (Script_TopTwoInts(a, ctx)) {
            u32 y = AtelPopStackInteger(a, ctx);
            u32 x = AtelPopStackInteger(a, ctx);
            res = (y < x);
        } else {
            float bf = AtelPopStackFloat(a, ctx);
            float xf = AtelPopStackFloat(a, ctx);
            if (bf < xf) {
                res = 1;
            }
        }
        if (op == 0x0D) {
            res = !res;
        }
        AtelPushStackInteger(a, ctx, res);
        break;
    }
    case 0x09:
    case 0x0C: {
        res = 0;
        if (Script_TopTwoInts(a, ctx)) {
            u32 y = AtelPopStackInteger(a, ctx);
            u32 x = AtelPopStackInteger(a, ctx);
            res = (y <= x);
        } else {
            float bf = AtelPopStackFloat(a, ctx);
            float xf = AtelPopStackFloat(a, ctx);
            if (bf <= xf) {
                res = 1;
            }
        }
        if (op == 0x09) {
            res = !res;
        }
        AtelPushStackInteger(a, ctx, res);
        break;
    }
    case 0x0A:
    case 0x0F: {
        res = 0;
        if (Script_TopTwoInts(a, ctx)) {
            int x;
            b = AtelPopStackInteger(a, ctx);
            x = AtelPopStackInteger(a, ctx);
            res = (b < x);
        } else {
            float bf = AtelPopStackFloat(a, ctx);
            float xf = AtelPopStackFloat(a, ctx);
            if (bf < xf) {
                res = 1;
            }
        }
        if (op == 0x0F) {
            res = !res;
        }
        AtelPushStackInteger(a, ctx, res);
        break;
    }
    case 0x0B:
    case 0x0E: {
        res = 0;
        if (Script_TopTwoInts(a, ctx)) {
            int x;
            b = AtelPopStackInteger(a, ctx);
            x = AtelPopStackInteger(a, ctx);
            res = (b <= x);
        } else {
            float bf = AtelPopStackFloat(a, ctx);
            float xf = AtelPopStackFloat(a, ctx);
            if (bf <= xf) {
                res = 1;
            }
        }
        if (op == 0x0B) {
            res = !res;
        }
        AtelPushStackInteger(a, ctx, res);
        break;
    }
    case 0x10: {
        int x;
        b = AtelPopStackInteger(a, ctx);
        x = AtelPopStackInteger(a, ctx);
        AtelPushStackInteger(a, ctx, (x >> b) & 1);
        break;
    }
    case 0x11: {
        int x;
        b = AtelPopStackInteger(a, ctx);
        x = AtelPopStackInteger(a, ctx);
        AtelPushStackInteger(a, ctx, ((x >> b) & 1) ^ 1);
        break;
    }
    case 0x12: {
        int x;
        b = AtelPopStackInteger(a, ctx);
        x = AtelPopStackInteger(a, ctx);
        AtelPushStackInteger(a, ctx, x << b);
        break;
    }
    case 0x13: {
        int x;
        b = AtelPopStackInteger(a, ctx);
        x = AtelPopStackInteger(a, ctx);
        AtelPushStackInteger(a, ctx, x >> b);
        break;
    }
    case 0x14:
        if (Script_TopTwoInts(a, ctx)) {
            int x;
            b = AtelPopStackInteger(a, ctx);
            x = AtelPopStackInteger(a, ctx);
            AtelPushStackInteger(a, ctx, x + b);
        } else {
            float bf = AtelPopStackFloat(a, ctx);
            float xf = AtelPopStackFloat(a, ctx);
            AtelPushStackFloat(a, ctx, xf + bf);
        }
        break;
    case 0x15:
        if (Script_TopTwoInts(a, ctx)) {
            int x;
            b = AtelPopStackInteger(a, ctx);
            x = AtelPopStackInteger(a, ctx);
            AtelPushStackInteger(a, ctx, x - b);
        } else {
            float bf = AtelPopStackFloat(a, ctx);
            float xf = AtelPopStackFloat(a, ctx);
            AtelPushStackFloat(a, ctx, xf - bf);
        }
        break;
    case 0x16:
        if (Script_TopTwoInts(a, ctx)) {
            int x;
            b = AtelPopStackInteger(a, ctx);
            x = AtelPopStackInteger(a, ctx);
            AtelPushStackInteger(a, ctx, x * b);
        } else {
            float bf = AtelPopStackFloat(a, ctx);
            float xf = AtelPopStackFloat(a, ctx);
            AtelPushStackFloat(a, ctx, xf * bf);
        }
        break;
    case 0x17:
        if (Script_TopTwoInts(a, ctx)) {
            int x;
            b = AtelPopStackInteger(a, ctx);
            x = AtelPopStackInteger(a, ctx);
            AtelPushStackInteger(a, ctx, x / b);
        } else {
            float bf = AtelPopStackFloat(a, ctx);
            float xf = AtelPopStackFloat(a, ctx);
            AtelPushStackFloat(a, ctx, xf / bf);
        }
        break;
    case 0x18: {
        int x;
        b = AtelPopStackInteger(a, ctx);
        x = AtelPopStackInteger(a, ctx);
        AtelPushStackInteger(a, ctx, x % b);
        break;
    }
    case 0x19:
        res = AtelPopStackInteger(a, ctx);
        if (res != 0) {
            res = 0;
        } else {
            res = 1;
        }
        AtelPushStackInteger(a, ctx, res);
        break;
    case 0x1C: {
        int x = AtelPopStackInteger(a, ctx);
        AtelPushStackInteger(a, ctx, ~x);
        break;
    }
    case 0x1A: {
        float xf = AtelPopStackFloat(a, ctx);
        AtelPushStackFloat(a, ctx, -xf);
        break;
    }
#ifdef FFX_TARGET_SEP28
    case 0x76:
        printf(g_AtelSystemCommandFmt, arg);
        break;
#endif
    case 0x22:
        Script_PushVarElem(a, ctx, arg);
        break;
    case 0x27:
        Script_PushVarRef(a, ctx, arg);
        break;
    case 0x23: {
        u32 v = AtelGetVarInfoAdrs(a, arg);
        enum AtelVarKind kind = v >> ATEL_VAR_KIND_SHIFT;
        AtelGetVarDescCount(a, arg);
        AtelGetRealVarAdrs(a, v);
        if (kind != ATEL_VAR_FLOAT) {
            int val = AtelPopStackInteger(a, ctx);
            int idx = AtelPopStackInteger(a, ctx);
            AtelSetValueInteger(a, arg, idx, val, 0);
        } else {
            float f = AtelPopStackFloat(a, ctx);
            int idx = AtelPopStackInteger(a, ctx);
            ATEL_STORE_FLOAT_ELEM(a, arg, idx, 0, f);
        }
        break;
    }
    case 0x24: {
        u32 v = AtelGetVarInfoAdrs(a, arg);
        enum AtelVarKind kind = v >> ATEL_VAR_KIND_SHIFT;
        AtelGetVarDescCount(a, arg);
        AtelGetRealVarAdrs(a, v);
        if (kind != ATEL_VAR_FLOAT) {
            int val = AtelPopStackInteger(a, ctx);
            int idx = AtelPopStackInteger(a, ctx);
            AtelSetValueInteger(a, arg, idx, val, 1);
        } else {
            float f = AtelPopStackFloat(a, ctx);
            int idx = AtelPopStackInteger(a, ctx);
            ATEL_STORE_FLOAT_ELEM(a, arg, idx, 1, f);
        }
        break;
    }
    case 0x1F:
        AtelPushVarFirstElem(a, ctx, arg);
        break;
    case 0x20: {
        u32 v = AtelGetVarInfoAdrs(a, arg);
        enum AtelVarKind kind = v >> ATEL_VAR_KIND_SHIFT;
        AtelGetVarDescCount(a, arg);
        AtelGetRealVarAdrs(a, v);
        if (kind != ATEL_VAR_FLOAT) {
            int val = AtelPopStackInteger(a, ctx);
            AtelSetValueInteger(a, arg, 0, val, 0);
        } else {
            float f = AtelPopStackFloat(a, ctx);
            AtelSetValueFloat(a, arg, 0, 0, f);
        }
        break;
    }
    case 0x21: {
        u32 v = AtelGetVarInfoAdrs(a, arg);
        enum AtelVarKind kind = v >> ATEL_VAR_KIND_SHIFT;
        AtelGetVarDescCount(a, arg);
        AtelGetRealVarAdrs(a, v);
        if (kind != ATEL_VAR_FLOAT) {
            int val = AtelPopStackInteger(a, ctx);
            AtelSetValueInteger(a, arg, 0, val, 1);
        } else {
            float f = AtelPopStackFloat(a, ctx);
            AtelSetValueFloat(a, arg, 0, 1, f);
        }
        break;
    }
    case 0x26:
        AtelPushStackFloat(a, ctx, bind->floatReg);
        break;
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
        AtelPushStackInteger(a, ctx, a->intRegs[op - 0x67]);
        break;
    case 0x6B:
    case 0x6C:
    case 0x6D:
    case 0x6E:
    case 0x6F:
    case 0x70:
    case 0x71:
    case 0x72:
    case 0x73:
    case 0x74:
        AtelPushStackFloat(a, ctx, a->floatRegs[op - 0x6B]);
        break;
    case 0x59:
    case 0x5A:
    case 0x5B:
    case 0x5C:
        a->intRegs[op - 0x59] = AtelPopStackInteger(a, ctx);
        break;
    case 0x5D:
    case 0x5E:
    case 0x5F:
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x66:
        a->floatRegs[op - 0x5D] = AtelPopStackFloat(a, ctx);
        break;
    case 0x75:
        ATEL_PUSH_TABLE_INT(a, ctx, g_ScriptOp75ConstTable[arg]);
        break;
    case 0x28:
        AtelPushStackInteger(a, ctx, bind->intRegs[0]);
        break;
    case 0x29:
        AtelPushStackInteger(a, ctx, bind->intRegs[1]);
        break;
    case 0x2A:
        bind->intRegs[0] = AtelPopStackInteger(a, ctx);
        break;
    case 0x2C:
        bind->intRegs[1] = AtelPopStackInteger(a, ctx);
        break;
    case 0x2B:
        AtelPushStackInteger(a, ctx, AtelFetchStackInteger(a, ctx));
        break;
    case 0x2D:
        {
            ATEL_CONST_OFFSET(offset) = a->hdr->intConstantsOffset;
            AtelPushStackInteger(a, ctx, ((int *)((u8 *)a->blob + offset))[arg]);
        }
        break;
    case 0x2E:
        AtelPushStackInteger(a, ctx, (s16)arg);
        break;
    case 0x2F:
        {
            ATEL_CONST_OFFSET(offset) = a->hdr->floatConstantsOffset;
            AtelPushStackFloat(a, ctx, ((float *)((u8 *)a->blob + offset))[arg]);
        }
        break;
    case 0x55:
        bind->intRegs[0] = AtelPopStackInteger(a, ctx);
    case 0x30:
        advance = 0;
        AtelJumpToTarget(a, bind, arg);
        break;
    case 0x56:
        bind->intRegs[0] = AtelPopStackInteger(a, ctx);
    case 0x31:
        res = bind->intRegs[0];
        if (res != 0) {
            advance = 0;
            AtelJumpToTarget(a, bind, arg);
        }
        break;
    case 0x57:
        bind->intRegs[0] = AtelPopStackInteger(a, ctx);
    case 0x32:
        res = bind->intRegs[0];
        if (res == 0) {
            advance = 0;
            AtelJumpToTarget(a, bind, arg);
        }
        break;
    case 0x33: {
        int depth = bind->callDepth;
        if (depth >= 3) {
            AtelReportError(a, 4);
        } else {
            int off = AtelGetBindPCOffset(a, bind) + 3;
            advance = 0;
            bind->returnOffsets[depth] = off;
            bind->callActors[depth] = arg;
            depth++;
            bind->callDepth = depth;
            AtelSetBindPCOffset(a, bind, AtelGetEntryPoint(AtelGetBasicWork(arg), 0));
        }
        break;
    }
    case 0x34: {
        int depth = bind->callDepth;
        if (depth <= 0) {
            AtelReportError(a, 5);
        } else {
            depth--;
            advance = 0;
            AtelSetBindPCOffset(a, bind, bind->returnOffsets[depth]);
            bind->callDepth = depth;
        }
        break;
    }
    case 0x35:
    case 0x58: {
        int r = 1;
        a->flags34.w = (a->flags34.w & ~0x1C00) | 0x400;
        advance = 0;
        running = 0;
        switch (bind->externalState) {
        case 0:
            slot = &bind->pending;
            bind->externalState = r;
            AtelCallNative(arg, a, slot, ctx);
            /* fallthrough */
        case 1:
            slot = &bind->pending;
            r = AtelPollNative(arg, a, slot);
            if (r & ATEL_POLL_CLEAR_FLAG_3) {
                flag10 = 0;
            }
            if (r & ATEL_POLL_CONTINUE) {
                running = 1;
            } else {
                running = 0;
            }
            if (r & ATEL_POLL_DONE) {
                AtelCallNativeWithResult(arg, a, slot, ctx);
                advance = 1;
                bind->externalState = 0;
                if (op == 0x58) {
                    bind->floatReg = AtelPopStackFloat(a, ctx);
                }
            }
            break;
        }
        break;
    }
    case 0x25:
        bind->floatReg = AtelPopStackFloat(a, ctx);
        break;
    case 0x39: {
        int x = AtelPopStackInteger(a, ctx);
        int y = AtelPopStackInteger(a, ctx);
        int z = AtelPopStackInteger(a, ctx);
        res = AtelGetPartyWorker(y);
        if (x != 0 && res >= 0) {
            res = AtelRegistSignalWithoutSameLevel(a->id, res, 0, z, x);
        } else {
            res = 0;
        }
        AtelPushStackInteger(a, ctx, res);
        break;
    }
    case 0x36:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
        Script_OpReq(op, bind, a, ctx);
        break;
    case 0x3A: {
        int x, z, id, r;
        x = AtelPopStackInteger(a, ctx);
        b = AtelPopStackInteger(a, ctx);
        z = AtelPopStackInteger(a, ctx);
        id = AtelGetPartyWorker(b);
        if (x != 0 && id >= 0) {
            r = AtelRegistSignalWithoutSameLevel(a->id, id, 1, z, x);
        } else {
            r = 0;
        }
        AtelPushStackInteger(a, ctx, r);
        if (r != 0) {
            slot = &bind->pending;
            slot->signal.entry = x;
            slot->signal.actor = id;
            slot->signal.level = z;
            bind->waitKind = 1;
        }
        running = 0;
        a->flags34.w = (a->flags34.w & ~0x1C00) | 0x800;
        break;
    }
    case 0x37:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
        running = Script_OpReqSw(op, a, bind, ctx, running);
        a->flags34.w = (a->flags34.w & ~0x1C00) | 0x800;
        break;
    case 0x3B: {
        int x, z, id, r;
        x = AtelPopStackInteger(a, ctx);
        b = AtelPopStackInteger(a, ctx);
        z = AtelPopStackInteger(a, ctx);
        id = AtelGetPartyWorker(b);
        if (x != 0 && id >= 0) {
            r = AtelRegistSignalWithoutSameLevel(a->id, id, 2, z, x);
        } else {
            r = 0;
        }
        AtelPushStackInteger(a, ctx, r);
        if (r != 0) {
            slot = &bind->pending;
            slot->signal.entry = x;
            slot->signal.actor = id;
            slot->signal.level = z;
            bind->waitKind = 1;
        }
        running = 0;
        a->flags34.w = (a->flags34.w & ~0x1C00) | 0x800;
        break;
    }
    case 0x38:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
        running = Script_OpReqEw(op, a, bind, ctx, running);
        a->flags34.w = (a->flags34.w & ~0x1C00) | 0x800;
        break;
    case 0x78: {
        int x = AtelPopStackInteger(a, ctx);
        int y = AtelPopStackInteger(a, ctx);
        int id = AtelGetPartyWorker(y);
        if (AtelIsSignalQueued(id, x) != 0 && id >= 0) {
            bind->pending.signal.actor = id;
            bind->pending.signal.entry = x;
            running = 0;
            a->flags34.w = (a->flags34.w & ~0x1C00) | 0x400;
            bind->waitKind = 2;
        }
        break;
    }
    case 0x77: {
        int x = AtelPopStackInteger(a, ctx);
        int id = AtelPopStackInteger(a, ctx);
        if (AtelIsSignalQueued(id, x) != 0) {
            bind->pending.signal.actor = id;
            bind->pending.signal.entry = x;
            running = 0;
            a->flags34.w = (a->flags34.w & ~0x1C00) | 0x400;
            bind->waitKind = 2;
        }
        break;
    }
    case 0x79: {
        int z = AtelPopStackInteger(a, ctx);
        int y = AtelPopStackInteger(a, ctx);
        int x = AtelPopStackInteger(a, ctx);
        AtelSetSystemEntry(a, x, y, z);
        break;
    }
    case 0x7A: {
        int y = AtelPopStackInteger(a, ctx);
        int x = AtelPopStackInteger(a, ctx);
        AtelPushStackInteger(a, ctx, Script_SetCrossingTarget(a, x, y));
        break;
    }
    case 0x54:
        a->flags34.w = (a->flags34.w & ~0x1C00) | 0x1000;
        running = 0;
        advance = 0;
        AtelExecReturn(a->id, 0, 0);
        break;
    case 0x3C:
        a->flags34.w = (a->flags34.w & ~0x1C00) | 0xC00;
        advance = 0;
        running = 0;
        if (g_AtelCurCtrlWork->onOpcode != 0) {
            g_AtelCurCtrlWork->onOpcode(a->id, op);
        } else {
            AtelExecReturn(a->id, -1, 0);
        }
        break;
    case 0x3D: {
        int v;
        a->flags34.w = (a->flags34.w & ~0x1C00) | 0xC00;
        advance = 0;
        running = 0;
        v = AtelPopStackInteger(a, ctx);
        AtelExecReturn(a->id, v, 0);
        break;
    }
    case 0x3E:
        a->flags34.w = (a->flags34.w & ~0x1C00) | 0xC00;
        advance = 0;
        running = 0;
        if (g_AtelCurCtrlWork->onOpcode != 0) {
            g_AtelCurCtrlWork->onOpcode(a->id, op);
        } else {
            AtelExecReturn(a->id, -1, 1);
        }
        break;
    case 0x3F: {
        int v;
        a->flags34.w = (a->flags34.w & ~0x1C00) | 0xC00;
        advance = 0;
        running = 0;
        v = AtelPopStackInteger(a, ctx);
        AtelExecReturn(a->id, v, 1);
        break;
    }
    case 0x00:
    case 0x1D:
    case 0x1E:
#ifndef FFX_TARGET_SEP28
    case 0x76:
#endif
        break;
    default:
#ifdef FFX_TARGET_SEP28
        printf(g_AtelBadOpcodeFmt, AtelGetBindPCOffset(a, bind), op);
#endif
        AtelReportError(a, 7);
        advance = 0;
        break;
    }

        if (advance) {
            AtelSkipCommand(a, bind, savedOp);
        }
        savedOp = -1;
        if (mode == 1) {
            if (running) {
                ret |= 0x4000;
            }
            running = 0;
            ret &= 0xC000;
        }
#ifdef FFX_TARGET_SEP28
        goto next_step; /* DEBT(GOTO): keep the preview's execution limit check at the top. */
#endif
    }

done:
    bind = AtelGetSlotBind(a, a->slotIdx);
    if (cbFlag) {
        g_AtelCurCtrlWork->afterExec(a, bind);
    }
    a->flags34.w = (a->flags34.w & ~8) | ((flag10 & 1) << 3);
    return ret;
}

#ifndef FFX_PARTIAL_EE
/* Opcode 0x75 pushes a tagged value indexed by its operand. */
int g_ScriptOp75ConstTable[] PAL_DATA("atel_op75") = {
    0x5a000000, 0x5a000004, 0x5a000008, 0x5a00000c,
    0x6a000010, 0x6a000014, 0x6a000018, 0x6a00001c,
    0x6a000020, 0x6a000024, 0x6a000028, 0x6a00002c,
    0x6a000030, 0x6a000034
};
#endif
