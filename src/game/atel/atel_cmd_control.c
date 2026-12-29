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
#include "ffx/battle_ids.h"

enum { COPY_ALL_AXES = 0xff };

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceSetPc[];
extern const char g_AtelTracePartyFootIndex[];
extern const char g_AtelTraceSameLinePos[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

int Native_0036_WorkerStopMoveAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int workerId = AtelPopStackInteger(a, ctx);
    Actor *worker = AtelGetBasicWork(workerId);
    int slot;

    for (slot = 0; slot < ATEL_ACTOR_SLOTS; slot++) {
        Script_StopMove(worker, slot);
    }
    return 0;
}

int Native_0077_WorkerStopMove(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int workerId = AtelPopStackInteger(a, ctx);

    Script_StopMove(AtelGetBasicWork(workerId), ATEL_CURRENT_SLOT);
    return 0;
}

int Native_0037_WorkerStopTurnAll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int workerId = AtelPopStackInteger(a, ctx);
    Actor *worker = AtelGetBasicWork(workerId);
    int slot;

    for (slot = 0; slot < ATEL_ACTOR_SLOTS; slot++) {
        Script_StopTurn(worker, slot);
    }
    return 0;
}

int Native_0078_WorkerStopTurn(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int workerId = AtelPopStackInteger(a, ctx);

    Script_StopTurn(AtelGetBasicWork(workerId), ATEL_CURRENT_SLOT);
    return 0;
}

int Native_0033_GetWorkerId(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int id = AtelPopStackInteger(a, ctx);
    Actor *worker;

    if (id < 0) {
        worker = a;
    } else {
        worker = AtelGetBasicWork(id);
    }
    return worker->id;
}

float Native_0038_GetWorkerX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int workerId = AtelPopStackInteger(a, ctx);

    return AtelGetPosWorkAdrs(AtelGetBasicWork(workerId))->x;
}

float Native_0039_GetWorkerY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int workerId = AtelPopStackInteger(a, ctx);

    return AtelGetPosWorkAdrs(AtelGetBasicWork(workerId))->y;
}

float Native_003a_GetWorkerZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int workerId = AtelPopStackInteger(a, ctx);

    return AtelGetPosWorkAdrs(AtelGetBasicWork(workerId))->z;
}

int Native_0034_EnableTrigger(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int event = AtelPopStackInteger(a, ctx);

    a->systemEventMask |= 1 << event;
    return event;
}

int Native_0035_DisableTrigger(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int event = AtelPopStackInteger(a, ctx);

    a->systemEventMask &= ~(1 << event);
    return 0;
}

int Native_003d_CopyTurnAnglesAll(Actor *a) {
    Atel_CopyTurnAngles(a, COPY_ALL_AXES);
    return 0;
}

int Native_003e_CopyTurnAngles(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int axes = AtelPopStackInteger(a, ctx);

    Atel_CopyTurnAngles(a, axes);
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
    EvGameState *game = AtelGetCurCtrlWork();
    int pcId = AtelPopStackInteger(a, ctx);
    int userControl;
    int footId;

    if (a->hdr->type == ATEL_ACTOR_CHARACTER) {
        a->boundPcId = pcId;
        TkChSetBattleChrNum(a);
    }
    userControl = 0;
    if (pcId == BTL_TIDUS) {
        userControl = 1;
    }
    AtelSetActorUcEnable(a, userControl);
    Atel_UcRestore();
    ATEL_TRACE(g_AtelTraceSetPc, pcId);
    if (pcId < 0 || pcId >= ATEL_PC_COUNT) {
        footId = ATEL_FOOT_DEFAULT;
    } else {
        footId = pcId;
    }
    if (game->controllerId == ATEL_EVENT_CTRL) {
        if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
            ATEL_TRACE(g_AtelTracePartyFootIndex, footId);
            Ch_SoundSetId(a->character, footId);
        }
        a->config.bytes.soundId = footId;
        SndEventSetPcToActorFoot(footId, a->id);
    }
    return pcId;
}

int Native_0158_SetFootSoundId(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int footId = AtelPopStackInteger(a, ctx);

    if (AtelGetCurCtrlWork()->controllerId == ATEL_EVENT_CTRL) {
        if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
            Ch_SoundSetId(a->character, footId);
        }
        a->config.bytes.soundId = footId;
        SndEventSetPcToActorFoot(footId, a->id);
    }
    return footId;
}

int Native_0159_WorkerSetFootSoundId(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EvGameState *game = AtelGetCurCtrlWork();
    int footId = AtelPopStackInteger(a, ctx);
    int workerId = AtelPopStackInteger(a, ctx);
    Actor *worker = AtelGetBasicWork(workerId);

    if (game->controllerId == ATEL_EVENT_CTRL) {
        if (worker->bindingType == ATEL_BIND_CHARACTER && worker->character != 0) {
            Ch_SoundSetId(worker->character, footId);
        }
        worker->config.bytes.soundId = footId;
        SndEventSetPcToActorFoot(footId, worker->id);
    }
    return footId;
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
    float x, y, endY, endZ;
#ifdef FFX_TARGET_SEP28
    float z;
#else
    register float z EE_ONLY(__asm__("$f22")); /* DEBT(REG): without this, start Z and end X trade registers. */
#endif
    float endX;

    endZ = AtelPopStackFloat(a, ctx);
    endY = AtelPopStackFloat(a, ctx);
    endX = AtelPopStackFloat(a, ctx);
    z = AtelPopStackFloat(a, ctx);
    y = AtelPopStackFloat(a, ctx);
    x = AtelPopStackFloat(a, ctx);
    {
#ifdef FFX_TARGET_SEP28
        int kind = a->hdr->type;
        int lineType;
        if (x == endX && z == endZ) {
            ATEL_TRACE(g_AtelTraceSameLinePos, x, y, z, a->id);
        }
#else
        register ActorHdr *hdr EE_ONLY(__asm__("$2")) = a->hdr; /* DEBT(REG): otherwise the type load uses a0. */
        int kind = hdr->type;
        register int lineType EE_ONLY(__asm__("$2")); /* DEBT(REG): load the type before the comparison constant. */
#endif
        lineType = ATEL_ACTOR_LINE;
        if (kind == lineType || kind == ATEL_ACTOR_COMPACT_LINE) {
            st->x = x;
            st->y = y;
            st->z = z;
            st->pose.lineEnd.x = endX;
            st->pose.lineEnd.y = endY;
            st->pose.lineEnd.z = endZ;
            st->halfHeight = -1.0f;
            a->flags34.w |= ATEL_TRIGGER_ENABLED | ATEL_TRIGGER_DIRTY;
            return 1;
        }
    }
    return 0;
}

int Native_009b_TriggerSetLineVec(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    /* DEBT(CAST): splitting end into an ID and a pointer shifts the live
     * arguments out of s1..s3. AtelVarRef also changes the load offsets. */
    float *end = (float *)AtelPopStackInteger(a, ctx);
    int startId = AtelPopStackInteger(a, ctx);
    float *start;

    start = AtelGetRealVarAdrs(a, startId);
    end = AtelGetRealVarAdrs(a, (u32)(uptr)end);
    AtelPushStackFloat(a, ctx, *start++);
    AtelPushStackFloat(a, ctx, *start++);
    AtelPushStackFloat(a, ctx, *start);
    AtelPushStackFloat(a, ctx, *end++);
    AtelPushStackFloat(a, ctx, *end++);
    AtelPushStackFloat(a, ctx, *end);
    return Native_0054_TriggerSetLine(a, op, ctx);
}

int Native_0055_TriggerSetHalfHeight(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    ActorState *st = AtelGetPosWorkAdrs(a);
    float halfHeight = AtelPopStackFloat(a, ctx);
    u8 type = a->hdr->type;

    if (type == ATEL_ACTOR_LINE || type == ATEL_ACTOR_COMPACT_LINE ||
        type == ATEL_ACTOR_BOX || type == ATEL_ACTOR_COMPACT_BOX) {
        st->halfHeight = halfHeight;
        a->flags34.b.triggerDirty = 1;
        return 1;
    }
    return 0;
}

int Native_0056_TriggerSetActive(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int enabled = AtelPopStackInteger(a, ctx) != 0;
    u8 type = a->hdr->type;

    if (type == ATEL_ACTOR_LINE || type == ATEL_ACTOR_BOX ||
        type == ATEL_ACTOR_COMPACT_LINE || type == ATEL_ACTOR_COMPACT_BOX) {
        a->flags34.w = (a->flags34.w & ~ATEL_TRIGGER_ENABLED) |
                       (enabled << ATEL_TRIGGER_ENABLED_SHIFT) | ATEL_TRIGGER_DIRTY;
        return 1;
    }
    return 0;
}

int Native_0132_WorkerTriggerSetActive(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int enabled = AtelPopStackInteger(a, ctx);
    int workerId = AtelPopStackInteger(a, ctx);
    Actor *worker = AtelGetBasicWork(workerId);
    u8 type;

    if (enabled) {
        enabled = 1;
    }
    type = worker->hdr->type;
    if (type == ATEL_ACTOR_LINE || type == ATEL_ACTOR_BOX ||
        type == ATEL_ACTOR_COMPACT_LINE || type == ATEL_ACTOR_COMPACT_BOX) {
        worker->flags34.w = (worker->flags34.w & ~ATEL_TRIGGER_ENABLED) |
                            ((enabled & 1) << ATEL_TRIGGER_ENABLED_SHIFT) | ATEL_TRIGGER_DIRTY;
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
    if (type == ATEL_ACTOR_BOX || type == ATEL_ACTOR_COMPACT_BOX) {
        position->x = x;
        position->y = y;
        position->z = z;
        a->flags34.w |= ATEL_TRIGGER_ENABLED | ATEL_TRIGGER_DIRTY;
        return 1;
    }
    return 0;
}

s32 Native_0059_TriggerSetBoxSize(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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
    if (type == ATEL_ACTOR_BOX || type == ATEL_ACTOR_COMPACT_BOX) {
        position->pose.box.halfWidth = halfWidth;
        position->pose.box.halfDepth = halfDepth;
        position->halfHeight = halfHeight;
        a->flags34.w |= ATEL_TRIGGER_DIRTY;
        return 1;
    }
    return 0;
}

int Native_0058_TriggerSetBoxSizeXZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackFloat(a, ctx, -1.0f);
    return Native_0059_TriggerSetBoxSize(a, op, ctx);
}

int Native_005a_TriggerSetPointYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    float yaw = AtelPopStackFloat(a, ctx);

    if (a->hdr->type == ATEL_ACTOR_BOX || a->hdr->type == ATEL_ACTOR_COMPACT_BOX) {
        st->pose.box.yaw = yaw;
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
    int requested = AtelPopStackInteger(a, ctx);
    int enabled = AtelSetActorUcEnable(a, requested);

    Atel_UcRestore();
    return enabled;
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
    int messageId = AtelPopStackInteger(a, ctx);
    int windowId = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *window = AtelGetMesWinWork(windowId);

    window->message = Msg_Text(messageId);
    window->alternateMessage = Msg_Text1(messageId);
#ifdef FFX_TARGET_JP
    window->options = AtelGetMessageOptions(messageId);
#else
    window->options = AtelGetMessageOptions(messageId, TkGetSaveConfigEnglish());
#endif
    return 0;
}

int Native_0141_MsgSetTextVar(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    /* Reuse the operand for the address. AtelVarRef adds a saved register. */
    sptr text = AtelPopStackInteger(a, ctx);
    int options = AtelPopStackInteger(a, ctx);
    int windowId = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *window;

    text = (sptr)AtelGetRealVarAdrs(a, text);
    window = AtelGetMesWinWork(windowId);
    window->alternateMessage = window->message = (char *)text;
    window->options = options;
    return 0;
}

int Native_015a_MsgSetTextRaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    sptr textAddress = AtelPopStackInteger(a, ctx);
    int options = AtelPopStackInteger(a, ctx);
    int windowId = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *window = AtelGetMesWinWork(windowId);

    window->alternateMessage = window->message = (char *)textAddress;
    window->options = options;
    return 0;
}

int Native_007b_MsgGetSizePacked(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int messageId = AtelPopStackInteger(a, ctx);
    char *text;

#ifdef FFX_TARGET_JP
    if (AtelGetSaveConfigHiragana()) {
#else
    if (TkGetSaveConfigEnglish()) {
#endif
        text = Msg_Text1(messageId);
    } else {
        text = Msg_Text(messageId);
    }
    return TOGetMessageSizePackedStub(text);
}

int Native_0065_MsgSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int alignment = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int x = AtelPopStackInteger(a, ctx);
    int windowId = AtelPopStackInteger(a, ctx);
    AtelMessageWindow *window = AtelGetMesWinWork(windowId);

    window->alignment = alignment;
    window->x = x;
    window->y = y;
    return 0;
}

int Native_0066_MsgSetStyle(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int mode = AtelPopStackInteger(a, ctx);
    int windowId = AtelPopStackInteger(a, ctx);

    AtelGetMesWinWork(windowId)->mode = mode;
    return windowId;
}

int Native_009d_MsgSetFlags(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int messageType = AtelPopStackInteger(a, ctx);
    int windowId = AtelPopStackInteger(a, ctx);

    AtelGetMesWinWork(windowId)->messageType = messageType;
    return windowId;
}
