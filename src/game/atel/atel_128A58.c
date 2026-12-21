/* tu_048 0x128a58-0x12a0b8: low; unk_128A58 (config/tu_map.tsv) */
/* Field-script opcode handlers (module name unknown; no source-file string found). See ffx/w1.h. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

int Native_0036_WorkerStopMoveAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Actor *t = AtelGetBasicWork(AtelPopStackInteger(a, ctx));
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; i++) {
        Script_StopMove(t, i);
    }
    return 0;
}

int func_00128AB8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_00128B50(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Script_StopTurn(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), -1);
    return 0;
}

int func_00128B88(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);
    Actor *t;

    if (id < 0) {
        t = a;
    } else {
        t = AtelGetBasicWork(id);
    }
    return t->id;
}

float func_00128BD0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(AtelGetBasicWork(AtelPopStackInteger(a, ctx)))->x;
}

float func_00128C00(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(AtelGetBasicWork(AtelPopStackInteger(a, ctx)))->y;
}

float func_00128C30(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(AtelGetBasicWork(AtelPopStackInteger(a, ctx)))->z;
}

int func_00128C60(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);

    a->systemEventMask |= 1 << n;
    return n;
}

int func_00128CA0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

float func_00128D40(Actor *a) {
    return get_ptr32_func(a, a->slotIdx)->rotation->saved.yaw;
}

float func_00128D68(Actor *a) {
    return get_ptr32_func(a, a->slotIdx)->rotation->saved.pitch;
}

float func_00128D90(Actor *a) {
    return get_ptr32_func(a, a->slotIdx)->rotation->saved.roll;
}

int func_00128DB8(Actor *a) {
    int id = a->id;

    Event_SetPlayer(id);
    return id;
}

int func_00128DE8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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
    func_001454C8(a, z);
    Atel_UcRestore();
    if (v < 0 || v >= 8) {
        s = 0xF;
    } else {
        s = v;
    }
    if (g->controllerId == 0) {
        if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
            Ch_SoundSetId(a->character, s);
        }
        a->config.bytes.soundId = s;
        SndEventSetPcToActorFoot(s, a->id);
    }
    return v;
}

int func_00128EC8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int func_00128F48(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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
    return func_002D26C8(0, 0, func_0013AAD8());
}

int Native_0045_PadRepeat(void) {
    return func_002D26C8(0, 0, AtelGetControlerRept());
}

int func_00129058(void) {
    return func_002D26C8(0, 0, func_0013AB08());
}

int func_00129088(void) {
    return func_002D26C8(0, 0, func_0013AB18());
}

int Native_0047_PadMapButtons(void) {
    return func_002D26C8(0, 0, func_0013AB28());
}

int Native_0048_PadHeldRaw(void)
{
    return func_0013AAD8();
}

int Native_0049_PadRepeatRaw(void)
{
    return AtelGetControlerRept();
}

int func_00129128(void)
{
    return func_0013AB08();
}

int Native_004a_PadPressedRaw(void)
{
    return func_0013AB18();
}

int Native_004b_PadGetButtonsLow(void)
{
    return func_0013AB28();
}

s32 Native_004c_PadIsHeld(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (func_002D26C8(0, 0, func_0013AAD8()) >> bit) & 1;
}

s32 Native_004f_PadIsRepeat(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (func_002D26C8(0, 0, AtelGetControlerRept()) >> bit) & 1;
}

s32 func_00129218(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (func_002D26C8(0, 0, func_0013AB08()) >> bit) & 1;
}

s32 Native_004d_PadIsPressed(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (func_002D26C8(0, 0, func_0013AB18()) >> bit) & 1;
}

s32 Native_004e_PadTestMapButton(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (func_002D26C8(0, 0, func_0013AB28()) >> bit) & 1;
}

s32 Native_0050_PadIsHeldRaw(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (func_0013AAD8() >> bit) & 1;
}

s32 Native_0053_PadIsRepeatRaw(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (AtelGetControlerRept() >> bit) & 1;
}

s32 func_00129360(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (func_0013AB08() >> bit) & 1;
}

s32 Native_0051_PadIsPressedRaw(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (func_0013AB18() >> bit) & 1;
}

s32 Native_0052_PadTestButtonBit(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 bit = AtelPopStackInteger(a, ctx);

    return (func_0013AB28() >> bit) & 1;
}

int func_00129408(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    ActorState *st = AtelGetPosWorkAdrs(a);
    float x, y, ry, rz;
    register float z __asm__("$f22"); /* DEBT(REG): keep the start Z in f22 across the final two pops. */
    float rx;

    rz = AtelPopStackFloat(a, ctx);
    ry = AtelPopStackFloat(a, ctx);
    rx = AtelPopStackFloat(a, ctx);
    z = AtelPopStackFloat(a, ctx);
    y = AtelPopStackFloat(a, ctx);
    x = AtelPopStackFloat(a, ctx);
    {
        register ActorHdr *hdr __asm__("$2") = a->hdr; /* DEBT(REG): load the header through v0 before reusing it for the line type. */
        int kind = hdr->type;
        register int lineType __asm__("$2") = 2; /* DEBT(REG): reuse v0 for the comparison after loading the actor type. */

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
    float *p2 = (float *)AtelPopStackInteger(a, ctx); /* DEBT(CAST): reuse the second operand for its resolved address */
    int i1 = AtelPopStackInteger(a, ctx);
    float *p1;

    p1 = AtelGetRealVarAdrs(a, i1);
    p2 = AtelGetRealVarAdrs(a, (int)p2);
    AtelPushStackFloat(a, ctx, *p1++);
    AtelPushStackFloat(a, ctx, *p1++);
    AtelPushStackFloat(a, ctx, *p1);
    AtelPushStackFloat(a, ctx, *p2++);
    AtelPushStackFloat(a, ctx, *p2++);
    AtelPushStackFloat(a, ctx, *p2);
    return func_00129408(a, op, ctx);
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

int func_001296B8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx) != 0;
    u8 t = a->hdr->type;

    if (t == 2 || t == 3 || t == 5 || t == 6) {
        a->flags34.w = (a->flags34.w & ~ATEL_TRIGGER_ENABLED) | (v << 7) | ATEL_TRIGGER_DIRTY;
        return 1;
    }
    return 0;
}

int func_00129738(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

s32 func_001297F0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return func_001296B8(a, op, ctx);
}

s32 func_00129810(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return func_00129738(a, op, ctx);
}

s32 func_00129830(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

int func_00129A78(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    st->contactRadius = AtelPopStackFloat(a, ctx);
    a->flags34.b.triggerDirty = 1;
    return 1;
}

int func_00129AD8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_00129A78(a, op, ctx);
}

int func_00129AF8(void) {
    AtelUcOn();
    return 1;
}

int func_00129B18(void) {
    AtelUcOff();
    return 0;
}

int func_00129B38(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int r = func_001454C8(a, AtelPopStackInteger(a, ctx));

    Atel_UcRestore();
    return r;
}

int func_00129B78(Actor *a) {
    func_001454C8(a, 1);
    Atel_UcRestore();
    return 1;
}

int func_00129BA0(Actor *a) {
    func_001454C8(a, 0);
    Atel_UcRestore();
    return 0;
}

void func_00129BC8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    st->interaction.radius = (int)AtelPopStackFloat(a, ctx);
    a->flags34.b.triggerDirty = 1;
}

void func_00129C38(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    st->f44 = (int)AtelPopStackFloat(a, ctx);
    a->flags34.b.triggerDirty = 1;
}

void func_00129CA8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    st->interaction.facingAngle = AtelPopStackFloat(a, ctx);
    a->flags34.b.triggerDirty = 1;
}

void func_00129D08(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    st->f4C = AtelPopStackFloat(a, ctx);
    a->flags34.b.triggerDirty = 1;
}

int func_00129D68(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int src = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *e = AtelGetMesWinWork(AtelPopStackInteger(a, ctx));

    e->message = Msg_Text(src);
    e->alternateMessage = Msg_Text1(src);
    e->options = func_0013A900(src, func_00138240());
    return 0;
}

int func_00129DF0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int r = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *e;

    p = (int)AtelGetRealVarAdrs(a, p);
    e = AtelGetMesWinWork(r);
    e->alternateMessage = e->message = (char *)p;
    e->options = q;
    return 0;
}

int func_00129E88(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *e = AtelGetMesWinWork(AtelPopStackInteger(a, ctx));

    e->alternateMessage = e->message = (char *)p;
    e->options = q;
    return 0;
}

int Native_007b_MsgGetText(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);
    char *v;

    if (func_00138240()) {
        v = Msg_Text1(id);
    } else {
        v = Msg_Text(id);
    }
    return func_00205DE0(v);
}

int func_00129F60(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int r = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *e = AtelGetMesWinWork(AtelPopStackInteger(a, ctx));

    e->alignment = p;
    e->x = r;
    e->y = q;
    return 0;
}

int func_00129FF8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);

    AtelGetMesWinWork(id)->mode = v;
    return id;
}

int func_0012A058(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);

    AtelGetMesWinWork(id)->messageType = v;
    return id;
}
