/* tu_048 0x128a58-0x12a0b8: low; unk_128A58 (config/tu_map.tsv) */
/* Atel script functions of table 0, which the script interpreter calls by opcode. They stop moves and turns of a
 * worker, read its position, bind it to a party character, read the pad, set the line and box triggers and the touch
 * and talk ranges of an actor, and switch the player control on and off. The last ones fill a message window (text,
 * place, style) that Native_006a_MsgOpen opens. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceSetPc[];
extern const char g_AtelTracePartyFootIndex[];
extern const char g_AtelTraceSameLinePos[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

int Native_0036_WorkerStopMoveAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Actor *t = AtelGetBasicWork(AtelPopStackInteger(a, ctx));
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; i++) {
        Script_StopMove(t, i);
    }
    return 0;
}

int Native_0077_WorkerStopMove(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Script_StopMove(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), -1);
    return 0;
}

int Native_0037_WorkerStopTurnAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Actor *t = AtelGetBasicWork(AtelPopStackInteger(a, ctx));
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; i++) {
        Script_StopTurn(t, i);
    }
    return 0;
}

int Native_0078_WorkerStopTurn(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Script_StopTurn(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), -1);
    return 0;
}

int Native_0033_GetWorkerId(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);
    Actor *t;

    if (id < 0) {
        t = a;
    } else {
        t = AtelGetBasicWork(id);
    }
    return t->id;
}

float Native_0038_GetWorkerX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(AtelGetBasicWork(AtelPopStackInteger(a, ctx)))->x;
}

float Native_0039_GetWorkerY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(AtelGetBasicWork(AtelPopStackInteger(a, ctx)))->y;
}

float Native_003a_GetWorkerZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(AtelGetBasicWork(AtelPopStackInteger(a, ctx)))->z;
}

int Native_0034_EnableTrigger(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);

    a->systemEventMask |= 1 << n;
    return n;
}

int Native_0035_DisableTrigger(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    a->systemEventMask &= ~(1 << AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_003d_CopyTurnAnglesAll(Actor *a) {
    Atel_CopyTurnAngles(a, 0xFF);
    return 0;
}

int Native_003e_CopyTurnAngles(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Atel_CopyTurnAngles(a, AtelPopStackInteger(a, ctx));
    return 0;
}

float Native_003f_TurnGetSavedYaw(Actor *a) {
    return AtelGetSlotBind(a, a->slotIdx)->rotation->saved.yaw;
}

float Native_0040_TurnGetSavedPitch(Actor *a) {
    return AtelGetSlotBind(a, a->slotIdx)->rotation->saved.pitch;
}

float Native_0041_TurnGetSavedRoll(Actor *a) {
    return AtelGetSlotBind(a, a->slotIdx)->rotation->saved.roll;
}

int Native_0043_SetPlayer(Actor *a) {
    int id = a->id;

    Event_SetPlayer(id);
    return id;
}

int Native_0042_SetPartyIndex(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EvGameState *g = AtelGetCurCtrlWork();
    int v = AtelPopStackInteger(a, ctx);
    int z;
    int s;

    if (a->hdr->type == 1) {
        a->boundPcId = v;
        TkChSetBattleChrNum(a);
    }
    z = 0;
    if (v == 0) {
        z = 1;
    }
    AtelSetActorUcEnable(a, z);
    Atel_UcRestore();
    ATEL_TRACE(g_AtelTraceSetPc, v);
    if (v < 0 || v >= 8) {
        s = 0xF;
    } else {
        s = v;
    }
    if (g->controllerId == 0) {
        if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
            ATEL_TRACE(g_AtelTracePartyFootIndex, s);
            Ch_SoundSetId(a->character, s);
        }
        a->config.bytes.soundId = s;
        SndEventSetPcToActorFoot(s, a->id);
    }
    return v;
}

int Native_0158_PartySlotSet(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    if (AtelGetCurCtrlWork()->controllerId == 0) {
        if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
            Ch_SoundSetId(a->character, v);
        }
        a->config.bytes.soundId = v;
        SndEventSetPcToActorFoot(v, a->id);
    }
    return v;
}

int Native_0159_PartySlotSetOf(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EvGameState *g = AtelGetCurCtrlWork();
    int v = AtelPopStackInteger(a, ctx);
    Actor *o = AtelGetBasicWork(AtelPopStackInteger(a, ctx));

    if (g->controllerId == 0) {
        if (o->bindingType == ATEL_BIND_CHARACTER && o->character != 0) {
            Ch_SoundSetId(o->character, v);
        }
        o->config.bytes.soundId = v;
        SndEventSetPcToActorFoot(v, o->id);
    }
    return v;
}

int Native_0044_PadHeld(void) {
    return TkGetControlerBind(0, 0, AtelGetPadHeld());
}

int Native_0045_PadRepeat(void) {
    return TkGetControlerBind(0, 0, AtelGetControlerRept());
}

int Native_024f_PadRepeat2(void) {
    return TkGetControlerBind(0, 0, AtelGetPadRept2());
}

int Native_0046_PadPressed(void) {
    return TkGetControlerBind(0, 0, AtelGetControler());
}

int Native_0047_PadMapButtons(void) {
    return TkGetControlerBind(0, 0, AtelGetPadTrigR());
}

int Native_0048_PadHeldRaw(void)
{
    return AtelGetPadHeld();
}

int Native_0049_PadRepeatRaw(void)
{
    return AtelGetControlerRept();
}

int Native_0250_PadRepeat2Raw(void)
{
    return AtelGetPadRept2();
}

int Native_004a_PadPressedRaw(void)
{
    return AtelGetControler();
}

int Native_004b_PadGetButtonsLow(void)
{
    return AtelGetPadTrigR();
}

s32 Native_004c_PadIsHeld(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (TkGetControlerBind(0, 0, AtelGetPadHeld()) >> bit) & 1;
}

s32 Native_004f_PadIsRepeat(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (TkGetControlerBind(0, 0, AtelGetControlerRept()) >> bit) & 1;
}

s32 Native_0251_PadIsRepeat2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (TkGetControlerBind(0, 0, AtelGetPadRept2()) >> bit) & 1;
}

s32 Native_004d_PadIsPressed(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (TkGetControlerBind(0, 0, AtelGetControler()) >> bit) & 1;
}

s32 Native_004e_PadTestMapButton(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (TkGetControlerBind(0, 0, AtelGetPadTrigR()) >> bit) & 1;
}

s32 Native_0050_PadIsHeldRaw(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (AtelGetPadHeld() >> bit) & 1;
}

s32 Native_0053_PadIsRepeatRaw(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (AtelGetControlerRept() >> bit) & 1;
}

s32 Native_0252_PadIsRepeat2Raw(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (AtelGetPadRept2() >> bit) & 1;
}

s32 Native_0051_PadIsPressedRaw(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (AtelGetControler() >> bit) & 1;
}

s32 Native_0052_PadTestButtonBit(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (AtelGetPadTrigR() >> bit) & 1;
}

int Native_0054_TriggerSetLine(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    ActorState *st = AtelGetPosWorkAdrs(a);
    float x, y, ry, rz;
#ifdef FFX_TARGET_SEP28
    float z;
#else
    register float z __asm__("$f22"); /* DEBT(REG): 4 off without it, the start Z and the end X change registers */
#endif
    float rx;

    rz = AtelPopStackFloat(a, ctx);
    ry = AtelPopStackFloat(a, ctx);
    rx = AtelPopStackFloat(a, ctx);
    z = AtelPopStackFloat(a, ctx);
    y = AtelPopStackFloat(a, ctx);
    x = AtelPopStackFloat(a, ctx);
    {
        register ActorHdr *hdr __asm__("$2") = a->hdr; /* DEBT(REG): 3 off without it */
        int kind = hdr->type;
        register int lineType __asm__("$2"); /* DEBT(REG): keep the type load before the constant. */
#ifdef FFX_TARGET_SEP28
        if (x == rx && z == rz) {
            ATEL_TRACE(g_AtelTraceSameLinePos, x, y, z, a->id);
        }
#endif
        lineType = 2;

        if (kind == lineType || kind == 5) {
            st->x = x;
            st->y = y;
            st->z = z;
            st->pose.lineEnd.x = rx;
            st->pose.lineEnd.y = ry;
            st->pose.lineEnd.z = rz;
            st->halfHeight = -1.0f;
            a->flags34.w |= ATEL_TRIGGER_ENABLED | ATEL_TRIGGER_DIRTY;
            return 1;
        }
    }
    return 0;
}

int Native_009b_TriggerSetLineVec(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float *p2 = (float *)AtelPopStackInteger(a, ctx); /* DEBT(CAST): the operand variable also holds its resolved address, 14 off with two variables */
    int i1 = AtelPopStackInteger(a, ctx);
    float *p1;

    p1 = AtelGetRealVarAdrs(a, i1);
    p2 = AtelGetRealVarAdrs(a, (u32)(uptr)p2);
    AtelPushStackFloat(a, ctx, *p1++);
    AtelPushStackFloat(a, ctx, *p1++);
    AtelPushStackFloat(a, ctx, *p1);
    AtelPushStackFloat(a, ctx, *p2++);
    AtelPushStackFloat(a, ctx, *p2++);
    AtelPushStackFloat(a, ctx, *p2);
    return Native_0054_TriggerSetLine(a, op, ctx);
}

int Native_0055_TriggerSetRadius(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    ActorState *st = AtelGetPosWorkAdrs(a);
    float f = AtelPopStackFloat(a, ctx);
    u8 t = a->hdr->type;

    if (t == 2 || t == 5 || t == 3 || t == 6) {
        st->halfHeight = f;
        a->flags34.b.triggerDirty = 1;
        return 1;
    }
    return 0;
}

int Native_0056_TriggerSetActive(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx) != 0;
    u8 t = a->hdr->type;

    if (t == 2 || t == 3 || t == 5 || t == 6) {
        a->flags34.w = (a->flags34.w & ~ATEL_TRIGGER_ENABLED) | (v << 7) | ATEL_TRIGGER_DIRTY;
        return 1;
    }
    return 0;
}

int Native_0132_WorkerTriggerSetActive(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);
    Actor *o = AtelGetBasicWork(AtelPopStackInteger(a, ctx));
    u8 t;

    if (v) {
        v = 1;
    }
    t = o->hdr->type;
    if (t == 2 || t == 3 || t == 5 || t == 6) {
        o->flags34.w = (o->flags34.w & ~ATEL_TRIGGER_ENABLED) | ((v & 1) << 7) | ATEL_TRIGGER_DIRTY;
        return 1;
    }
    return 0;
}

s32 Native_005c_TriggerSetActive2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Native_0056_TriggerSetActive(a, op, ctx);
}

s32 Native_0133_WorkerTriggerSetActive(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Native_0132_WorkerTriggerSetActive(a, op, ctx);
}

s32 Native_0057_TriggerSetPoint(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x;
    float y;
    float z;
    u8 type;
    ActorState *position;

    position = AtelGetPosWorkAdrs(a);
    z = AtelPopStackFloat(a, ctx);
    y = AtelPopStackFloat(a, ctx);
    x = AtelPopStackFloat(a, ctx);
    type = a->hdr->type;
    if ((type == 3) || (type == 6)) {
        position->x = x;
        position->y = y;
        position->z = z;
        a->flags34.w |= ATEL_TRIGGER_ENABLED | ATEL_TRIGGER_DIRTY;
        return 1;
    }
    return 0;
}

s32 Native_0059_TriggerSetPoint(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float halfWidth;
    float halfDepth;
    float halfHeight;
    u8 type;
    ActorState *position;

    position = AtelGetPosWorkAdrs(a);
    halfHeight = AtelPopStackFloat(a, ctx);
    halfDepth = AtelPopStackFloat(a, ctx);
    halfWidth = AtelPopStackFloat(a, ctx);
    type = a->hdr->type;
    if ((type == 3) || (type == 6)) {
        position->pose.box.halfWidth = halfWidth;
        position->pose.box.halfDepth = halfDepth;
        position->halfHeight = halfHeight;
        a->flags34.w |= ATEL_TRIGGER_DIRTY;
        return 1;
    }
    return 0;
}

int Native_0058_TriggerSetPointDefault(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackFloat(a, ctx, -1.0f);
    return Native_0059_TriggerSetPoint(a, op, ctx);
}

int Native_005a_TriggerSetPointYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    float v = AtelPopStackFloat(a, ctx);

    if (a->hdr->type == 3 || a->hdr->type == 6) {
        st->pose.box.yaw = v;
        a->flags34.b.triggerDirty = 1;
        return 0;
    }
    return 0;
}

int Native_0085_SetTouchRange(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    st->contactRadius = AtelPopStackFloat(a, ctx);
    a->flags34.b.triggerDirty = 1;
    return 1;
}

int Native_005b_SetTouchRange(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Native_0085_SetTouchRange(a, op, ctx);
}

int Native_005d_ControlEnable(void) {
    AtelUcOn();
    return 1;
}

int Native_005e_ControlDisable(void) {
    AtelUcOff();
    return 0;
}

int Native_0060_SetOwnUserControl(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int r = AtelSetActorUcEnable(a, AtelPopStackInteger(a, ctx));

    Atel_UcRestore();
    return r;
}

int Native_0031_EnableOwnUserControl(Actor *a) {
    AtelSetActorUcEnable(a, 1);
    Atel_UcRestore();
    return 1;
}

int Native_0032_DisableOwnUserControl(Actor *a) {
    AtelSetActorUcEnable(a, 0);
    Atel_UcRestore();
    return 0;
}

void Native_0061_SetTalkRange(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    st->interaction.radius = (int)AtelPopStackFloat(a, ctx);
    a->flags34.b.triggerDirty = 1;
}

void func_00129C38(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    st->f44 = (int)AtelPopStackFloat(a, ctx);
    a->flags34.b.triggerDirty = 1;
}

void Native_0063_SetTalkAngle(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    st->interaction.facingAngle = AtelPopStackFloat(a, ctx);
    a->flags34.b.triggerDirty = 1;
}

void func_00129D08(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    st->f4C = AtelPopStackFloat(a, ctx);
    a->flags34.b.triggerDirty = 1;
}

int Native_0064_MsgSetText(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int src = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *e = AtelGetMesWinWork(AtelPopStackInteger(a, ctx));

    e->message = Msg_Text(src);
    e->alternateMessage = Msg_Text1(src);
#ifdef FFX_TARGET_JP
    e->options = AtelGetMessageOptions(src);
#else
    e->options = AtelGetMessageOptions(src, TkGetSaveConfigEnglish());
#endif
    return 0;
}

int Native_0141_MsgSetTextVar(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    sptr p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int r = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *e;

    p = (sptr)AtelGetRealVarAdrs(a, p);
    e = AtelGetMesWinWork(r);
    e->alternateMessage = e->message = (char *)p;
    e->options = q;
    return 0;
}

int Native_015a_MsgSetTextRaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    sptr p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *e = AtelGetMesWinWork(AtelPopStackInteger(a, ctx));

    e->alternateMessage = e->message = (char *)p;
    e->options = q;
    return 0;
}

int Native_007b_MsgGetText(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);
    char *v;

#ifdef FFX_TARGET_JP
    if (AtelGetSaveConfigHiragana()) {
#else
    if (TkGetSaveConfigEnglish()) {
#endif
        v = Msg_Text1(id);
    } else {
        v = Msg_Text(id);
    }
    return TOGetMessageSizePackedStub(v);
}

int Native_0065_MsgSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int r = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *e = AtelGetMesWinWork(AtelPopStackInteger(a, ctx));

    e->alignment = p;
    e->x = r;
    e->y = q;
    return 0;
}

int Native_0066_MsgSetStyle(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);

    AtelGetMesWinWork(id)->mode = v;
    return id;
}

int Native_009d_MsgSetFlags(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);

    AtelGetMesWinWork(id)->messageType = v;
    return id;
}
