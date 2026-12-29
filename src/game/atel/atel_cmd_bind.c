/* tu_046 0x126d68-0x127970: low; ~Atel (config/tu_map.tsv) */
/* Native functions of the Atel event script (many of 0001 to 0017 and some later ones), reached through native table
 * 0. They bind a worker to a character model, a camera or another object and release it again, attach extra models to
 * a character, and load a model from disc over several frames. Others return the binding of a worker, set its
 * position, and set the target of its next move or turn. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/atel_misc_ext.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceChDispose[];
extern const char g_AtelTraceChDisposeDone[];
extern const char g_AtelTraceChAllocate[];
extern const char g_AtelTraceChAllocateDone[];
extern const char g_AtelTraceChSoundSetId[];
extern const char g_AtelTraceSetFootIndex[];
extern const char g_AtelTraceChAllocateElem[];
extern const char g_AtelTraceChAllocateElemDone[];
extern const char g_AtelTraceSgSetPlayer[];
extern const char g_AtelTraceSgSetPlayerDone[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

/* AtelSetPos and AtelSetPos3d can reset the previous position too. */
enum { POSITION_NORMAL, POSITION_RESET_PREVIOUS };
enum { MODEL_ATTACHMENT_SLOTS = 2 };

enum ModelLoadPhase {
    MODEL_WAIT_BIND,
    MODEL_WAIT_IO,
    MODEL_READ_GROUP,
    MODEL_WAIT_GROUP,
    MODEL_WAIT_DATA
};

Chr *TkCh_Allocate2(int modelId, int actorId);

s32 Native_0007_ChrDetachModel(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 slot = AtelPopStackInteger(a, ctx);

    AtelBindElemOff(a, slot);
    return 1;
}

s32 Native_019d_BindOff(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 disposeData = AtelPopStackInteger(a, ctx);
    s32 slot;
    u16 modelId;

    switch (a->bindingType) {
    case ATEL_BIND_NONE:
    case 3: /* Only a binding ID is stored by Native_0003_WorkerSetType3. */
        break;
    case ATEL_BIND_GROUP:
    case ATEL_BIND_DOBJ:
        AtelSetBindObject(a);
        break;
    case ATEL_BIND_CHARACTER:
        if (a->character != 0) {
            for (slot = 0; slot < MODEL_ATTACHMENT_SLOTS; slot++) {
                AtelPushStackInteger(a, ctx, slot);
                Native_0007_ChrDetachModel(a, op, ctx);
            }
            ATEL_TRACE(g_AtelTraceChDispose, a->id, a->character);
            TkCh_Dispose(a->character);
            ATEL_TRACE(g_AtelTraceChDisposeDone);
            a->flags38.raw &= ~ATEL_BIND_EFFECT;
            if (disposeData != 0) {
                ChN_DataDispose(a->bindingId, 0);
                modelId = a->bindingId;
                printf(g_AtelChNDataDisposeFmt, modelId, modelId);
            }
            a->character = 0;
        }
        break;
    case ATEL_BIND_CAMERA:
        MsBindOffCamera(a);
        break;
    }
    a->bindingType = ATEL_BIND_NONE;
    a->bindingId = 0;
    return 0;
}

int Native_0005_WorkerDetach(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 0);
    return Native_019d_BindOff(a, op, ctx);
}

s32 Native_0001_SetModel(Actor *actor, AtelOpState *op, ScriptCtx *script)
{
    ActorState *state;
    EvGameState *game;
    s32 resource;

    game = AtelGetCurCtrlWork();
    state = AtelGetPosWorkAdrs(actor);
    Native_0005_WorkerDetach(actor, op, script);
    resource = AtelPopStackInteger(actor, script);
    ATEL_TRACE(g_AtelTraceChAllocate, actor->id, resource);
    actor->character = TkCh_Allocate2(resource, actor->id);
    ATEL_TRACE(g_AtelTraceChAllocateDone);
    TkChSetBattleChrNum(actor);
    Ch_SoundSetId(actor->character, actor->config.bytes.soundId);
    ATEL_TRACE(g_AtelTraceChSoundSetId, actor->config.bytes.soundId);
    Ch_SetDirF(actor->character, state->moveYaw);
    Ch_SetRot(actor->character, state->moveYaw);
    actor->bindingId = resource;
    actor->bindingType = ATEL_BIND_CHARACTER;
    AtelSetPos3d(actor, POSITION_NORMAL, state->x, state->y, state->z);
    if (game->controllerId == ATEL_EVENT_CTRL)
    {
        if (actor->bindingType == ATEL_BIND_CHARACTER)
        {
            if (actor->character != 0)
            {
                ATEL_TRACE(g_AtelTraceSetFootIndex, resource, actor->config.bytes.soundId);
                Ch_SoundSetId(actor->character, actor->config.bytes.soundId);
            }
        }
        SndEventSetPcToActorFoot(actor->config.bytes.soundId, actor->id);
    }
    if (actor->flags38.raw & ATEL_BIND_EFFECT2_0)
    {
        AtelBindEff2On(actor, ATEL_EFFECT_WALK);
    }
    if (actor->flags38.raw & ATEL_BIND_EFFECT2_1)
    {
        AtelBindEff2On(actor, ATEL_EFFECT_BREATH);
    }
    if (actor->flags38.raw & ATEL_BIND_EFFECT2_2)
    {
        AtelBindEff2On(actor, ATEL_EFFECT_WATER);
    }
    return 0;
}

s32 Native_0134_ChrLoadAlias(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Native_0001_SetModel(a, op, ctx);
}

void Native_0203_ChrLoadModel(Actor *a, AtelOpState *out, ScriptCtx *ctx)
{
    out->characterLoad.character = AtelPopStackInteger(a, ctx);
    out->characterLoad.phase = MODEL_WAIT_BIND;
}

/* Hold the bind mask from the first disc read until SetModel in the result
 * handler. Ready stages fall through in the same interpreter tick. */
s32 Native_0203_ChrLoadModel_Poll(Actor *a, AtelOpState *st)
{
    s32 poll = 0;
    SysVt *cd = GetCD();
    s32 modelId = st->characterLoad.character;
    s32 phase = st->characterLoad.phase;

    switch (phase) {
    case MODEL_WAIT_BIND:
        if (AtelGetBindMaskStatus() != 0) {
            break;
        }
        phase = MODEL_WAIT_IO;
    case MODEL_WAIT_IO:
        if (cd->f8(1) != 0) {
            break;
        }
        if (TkSndReportStatus() != 0) {
            break;
        }
        if (MovieIsActive() != 0) {
            break;
        }
        Atel_SetBindMask(a->id);
    case MODEL_READ_GROUP:
        ChN_ReadSystemMGRPstart(modelId, 0);
        phase = MODEL_WAIT_GROUP;
    case MODEL_WAIT_GROUP:
        if (ChN_ReadSystemMGRPsync(modelId, 0) == 1) {
            break;
        }
        Ch_DataRead(modelId);
        phase = MODEL_WAIT_DATA;
    case MODEL_WAIT_DATA:
        poll = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
        if (Ch_DataReadSync(modelId) == 1) {
            poll = 0;
        }
        break;
    }
    st->characterLoad.phase = phase;
    return poll;
}

int Native_0203_ChrLoadModel_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int result;

    AtelPushStackInteger(a, ctx, op->characterLoad.character);
    result = Native_0001_SetModel(a, op, ctx);
    Atel_ClearBindMask(a->id);
    return result;
}

extern Chr *TkCh_Allocate(int id);
extern void TkCh_BindToElem(int modelId, Chr *attachment, Chr *owner, int elementId, int slot);

s32 Native_0006_ChrAttachModel(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int elementId = AtelPopStackInteger(a, ctx);
    int modelId = AtelPopStackInteger(a, ctx);
    u32 slot = AtelPopStackInteger(a, ctx);
    Chr *character;
    ActorAttachment *characterEntry;
    ActorAttachment *elementEntry;

    AtelPushStackInteger(a, ctx, slot);
    Native_0007_ChrDetachModel(a, op, ctx);
    if (a->character == 0) {
        return 0;
    }
    if (modelId == 0) {
        return 0;
    }
    ATEL_TRACE(g_AtelTraceChAllocateElem, a->id, modelId);
    character = TkCh_Allocate(modelId);
    {
        ActorAttachment *characters = a->attachments.bindings.entries;
        ActorAttachment *elements = a->attachments.bindings.entries + MODEL_ATTACHMENT_SLOTS;
        characterEntry = &characters[slot];
        elementEntry = &elements[slot];
        characterEntry->character = character;
        elementEntry->value = elementId;
    }
    Ch_SoundSetId(characterEntry->character, ATEL_FOOT_DEFAULT);
    if (characterEntry->character != 0) {
        TkCh_BindToElem(a->bindingId, characterEntry->character, a->character, elementEntry->value, slot);
        Ch_SetGravMode(characterEntry->character, 0);
        Ch_EnMapID(characterEntry->character, 0);
        Ch_SetShadowMode(characterEntry->character, 0);
        Ch_EnClip(characterEntry->character, a->attachments.clipFlags[slot].enabled);
        Ch_Vu1SetClipmode(characterEntry->character, a->attachments.clipFlags[slot].mode);
        ATEL_TRACE(g_AtelTraceChAllocateElemDone);
        a->attachmentMask |= 1 << slot;
        a->attachments.modelIds[slot] = modelId;
    }
    return 1;
}

int Native_0002_AttachCamera(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int cameraIndex;
    int cameraKind;

    AtelPopStackInteger(a, ctx); /* The third camera argument is ignored. */
    cameraIndex = AtelPopStackInteger(a, ctx);
    cameraKind = AtelPopStackInteger(a, ctx);
    Native_0005_WorkerDetach(a, op, ctx);
    a->bindingType = ATEL_BIND_CAMERA;
    a->bindingId = cameraKind;
    MsBindCamera(a, cameraKind, cameraIndex);
    if (cameraKind == 1) {
        a->flags34.w |= ATEL_CAMERA_ATTACHED;
    } else {
        a->flags34.w &= ~ATEL_CAMERA_ATTACHED;
    }
    AtelPushStackInteger(a, ctx, 2);
    Native_007f_SetTriggerMode(a, op, ctx);
    return 0;
}

s32 Native_0003_WorkerSetType3(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    a->bindingId = AtelPopStackInteger(a, ctx);
    a->bindingType = 3;
    return 0;
}

s32 Native_0004_WorkerSetType4(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    a->bindingId = AtelPopStackInteger(a, ctx);
    a->bindingType = ATEL_BIND_GROUP;
    return 0;
}

s32 Native_0197_WorkerAttachDobj(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    a->bindingId = AtelPopStackInteger(a, ctx);
    a->bindingType = ATEL_BIND_DOBJ;
    return 0;
}

s32 Native_0008_NoOp(void)
{
    return 0;
}

float Native_0017_SetArriveRadius(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float radius = AtelPopStackFloat(a, ctx);

    AtelSetMoveArrivalRadius(a, a->slotIdx, radius);
    return radius;
}

Chr *Native_0009_ChrGetHandle(Actor *a)
{
    return AtelGetCharHandle(a);
}

u8 Native_000a_GetBindingType(Actor *a)
{
    return a->bindingType;
}

u16 Native_000b_GetBindingId(Actor *a)
{
    return a->bindingId;
}

int Native_0076_GetOwnWorkerType(Actor *a)
{
    return AtelGetActorType(a->id);
}

sptr Native_000c_SgSetPlayer(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    sptr character = AtelPopStackInteger(a, ctx);

    ATEL_TRACE(g_AtelTraceSgSetPlayer, character);
    Sg_SetPlayer((Chr *)character);
    ATEL_TRACE(g_AtelTraceSgSetPlayerDone);
    return character;
}

int Native_0012_SetPosXZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float z = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);

    AtelSetPos(a, POSITION_NORMAL, x, z);
    return 0;
}

int Native_0013_SetPosXYZ(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float z, y, x;

    AtelGetCurCtrlWork();
    z = AtelPopStackFloat(a, ctx);
    y = AtelPopStackFloat(a, ctx);
    x = AtelPopStackFloat(a, ctx);
    AtelSetPos3d(a, POSITION_NORMAL, x, y, z);
    return 0;
}

int Native_0125_SetPosXZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float z = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);

    AtelSetPos(a, POSITION_RESET_PREVIOUS, x, z);
    return 0;
}

int Native_0126_SetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);

    AtelSetPos3d(a, POSITION_RESET_PREVIOUS, x, y, z);
    return 0;
}

int Native_0014_MoveTargetXZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float z = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);

    Atel_SetLevelVectorsXZ(a, x, z);
    return 0;
}

int Native_0015_MoveSetTarget(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);

    Atel_SetLevelVectors(a, x, y, z);
    return 0;
}

int Native_003b_MoveSetTargetWorker(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int targetId = AtelPopStackInteger(a, ctx);

    Atel_SetLevelTarget(a, targetId);
    return 0;
}

int Native_003c_TurnToWorker(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int targetId = AtelPopStackInteger(a, ctx);

    Atel_TurnToWorker(a, targetId);
    return 0;
}

#ifndef FFX_PARTIAL_EE
#include "atel_native_0.h"

/* The EE dispatcher passes the same registers to each native. Some
 * implementations consume only a prefix of those arguments. Keep the
 * four slots distinct, including operations with just a poll handler. */
#define INT_RESULT(fn)   { .intResult = (AtelIntResult)(fn) }
#define FLOAT_RESULT(fn) { .floatResult = (AtelFloatResult)(fn) }
#define POLL(fn)         { .poll = (AtelPoll)(fn) }
#define WAIT(start, test) { .invoke = (AtelInvoke)(start), .poll = (AtelPoll)(test) }
#define WAIT_INT(start, test, result) \
    { .invoke = (AtelInvoke)(start), .poll = (AtelPoll)(test), .intResult = (AtelIntResult)(result) }

AtelOperation g_AtelNativeTableId0[0x25b] PAL_DATA("atel0") = {
    [0x000] = WAIT(Native_0000_WaitFrames, Native_0000_WaitFrames_Poll),
    [0x001] = INT_RESULT(Native_0001_SetModel),
    [0x002] = INT_RESULT(Native_0002_AttachCamera),
    [0x003] = INT_RESULT(Native_0003_WorkerSetType3),
    [0x004] = INT_RESULT(Native_0004_WorkerSetType4),
    [0x005] = INT_RESULT(Native_0005_WorkerDetach),
    [0x006] = INT_RESULT(Native_0006_ChrAttachModel),
    [0x007] = INT_RESULT(Native_0007_ChrDetachModel),
    [0x008] = INT_RESULT(Native_0008_NoOp),
    [0x009] = INT_RESULT(Native_0009_ChrGetHandle),
    [0x00a] = INT_RESULT(Native_000a_GetBindingType),
    [0x00b] = INT_RESULT(Native_000b_GetBindingId),
    [0x00c] = INT_RESULT(Native_000c_SgSetPlayer),
    [0x00d] = INT_RESULT(Native_000d_GetLastEventJumpId),
    [0x00e] = INT_RESULT(Native_000e_GetLastEventJumpIndex),
    [0x00f] = INT_RESULT(Native_000f_GetNowEventJumpId),
    [0x010] = INT_RESULT(Native_0010_GetNowEventJumpIndex),
    [0x011] = INT_RESULT(Native_0011_MapChange),
    [0x012] = INT_RESULT(Native_0012_SetPosXZ),
    [0x013] = INT_RESULT(Native_0013_SetPosXYZ),
    [0x014] = INT_RESULT(Native_0014_MoveTargetXZ),
    [0x015] = INT_RESULT(Native_0015_MoveSetTarget),
    [0x016] = FLOAT_RESULT(Native_0016_MoveSetSpeed),
    [0x017] = FLOAT_RESULT(Native_0017_SetArriveRadius),
    [0x018] = INT_RESULT(Native_0018_MoveStart),
    [0x019] = INT_RESULT(Native_0019_TurnStart),
    [0x01a] = POLL(Native_001a_MoveWait),
    [0x01b] = POLL(Native_001b_TurnWait),
    [0x01c] = FLOAT_RESULT(Native_001c_MoveSetFrames),
    [0x01d] = FLOAT_RESULT(Native_001d_TurnSetFrames),
    [0x01e] = FLOAT_RESULT(Native_001e_FloatDropTop),
    [0x01f] = FLOAT_RESULT(Native_001f_GetYawToMoveTarget),
    [0x020] = FLOAT_RESULT(Native_0020_GetPitchToMoveTarget),
    [0x021] = FLOAT_RESULT(Native_0021_MoveSetYaw),
    [0x022] = FLOAT_RESULT(Native_0022_TurnSetAngle),
    [0x023] = FLOAT_RESULT(Native_0023_SetMoveYaw),
    [0x024] = FLOAT_RESULT(Native_0024_SetMovePitch),
    [0x025] = FLOAT_RESULT(Native_0025_PosSetYaw),
    [0x026] = FLOAT_RESULT(Native_0026_SetRotPitch),
    [0x027] = FLOAT_RESULT(Native_0027_SetRotRoll),
    [0x028] = FLOAT_RESULT(Native_0028_TurnSetYaw),
    [0x029] = FLOAT_RESULT(Native_0029_TurnSetPitch),
    [0x02a] = FLOAT_RESULT(Native_002a_TurnSetPitch),
    [0x02b] = FLOAT_RESULT(Native_002b_MoveSetYawStep),
    [0x02c] = FLOAT_RESULT(Native_002c_MoveSetPitchStep),
    [0x02d] = FLOAT_RESULT(Native_002d_SetArriveRadiusAll),
    [0x02e] = FLOAT_RESULT(Native_002e_TurnSetSpeed),
    [0x02f] = FLOAT_RESULT(Native_002f_TurnSetPitchStep),
    [0x030] = FLOAT_RESULT(Native_0030_TurnSetRollStep),
    [0x031] = INT_RESULT(Native_0031_EnableOwnUserControl),
    [0x032] = INT_RESULT(Native_0032_DisableOwnUserControl),
    [0x033] = INT_RESULT(Native_0033_GetWorkerId),
    [0x034] = INT_RESULT(Native_0034_EnableTrigger),
    [0x035] = INT_RESULT(Native_0035_DisableTrigger),
    [0x036] = INT_RESULT(Native_0036_WorkerStopMoveAll),
    [0x037] = INT_RESULT(Native_0037_WorkerStopTurnAll),
    [0x038] = FLOAT_RESULT(Native_0038_GetWorkerX),
    [0x039] = FLOAT_RESULT(Native_0039_GetWorkerY),
    [0x03a] = FLOAT_RESULT(Native_003a_GetWorkerZ),
    [0x03b] = INT_RESULT(Native_003b_MoveSetTargetWorker),
    [0x03c] = INT_RESULT(Native_003c_TurnToWorker),
    [0x03d] = INT_RESULT(Native_003d_CopyTurnAnglesAll),
    [0x03e] = INT_RESULT(Native_003e_CopyTurnAngles),
    [0x03f] = FLOAT_RESULT(Native_003f_TurnGetSavedYaw),
    [0x040] = FLOAT_RESULT(Native_0040_TurnGetSavedPitch),
    [0x041] = FLOAT_RESULT(Native_0041_TurnGetSavedRoll),
    [0x042] = INT_RESULT(Native_0042_SetPartyIndex),
    [0x043] = INT_RESULT(Native_0043_SetPlayer),
    [0x044] = INT_RESULT(Native_0044_PadHeld),
    [0x045] = INT_RESULT(Native_0045_PadRepeat),
    [0x046] = INT_RESULT(Native_0046_PadPressed),
    [0x047] = INT_RESULT(Native_0047_PadMapButtons),
    [0x048] = INT_RESULT(Native_0048_PadHeldRaw),
    [0x049] = INT_RESULT(Native_0049_PadRepeatRaw),
    [0x04a] = INT_RESULT(Native_004a_PadPressedRaw),
    [0x04b] = INT_RESULT(Native_004b_PadGetButtonsLow),
    [0x04c] = INT_RESULT(Native_004c_PadIsHeld),
    [0x04d] = INT_RESULT(Native_004d_PadIsPressed),
    [0x04e] = INT_RESULT(Native_004e_PadTestMapButton),
    [0x04f] = INT_RESULT(Native_004f_PadIsRepeat),
    [0x050] = INT_RESULT(Native_0050_PadIsHeldRaw),
    [0x051] = INT_RESULT(Native_0051_PadIsPressedRaw),
    [0x052] = INT_RESULT(Native_0052_PadTestButtonBit),
    [0x053] = INT_RESULT(Native_0053_PadIsRepeatRaw),
    [0x054] = INT_RESULT(Native_0054_TriggerSetLine),
    [0x055] = INT_RESULT(Native_0055_TriggerSetHalfHeight),
    [0x056] = INT_RESULT(Native_0056_TriggerSetActive),
    [0x057] = INT_RESULT(Native_0057_TriggerSetPoint),
    [0x058] = INT_RESULT(Native_0058_TriggerSetBoxSizeXZ),
    [0x059] = INT_RESULT(Native_0059_TriggerSetBoxSize),
    [0x05a] = INT_RESULT(Native_005a_TriggerSetPointYaw),
    [0x05b] = INT_RESULT(Native_005b_SetTouchRange),
    [0x05c] = INT_RESULT(Native_005c_TriggerSetActive2),
    [0x05d] = INT_RESULT(Native_005d_ControlEnable),
    [0x05e] = INT_RESULT(Native_005e_ControlDisable),
    [0x05f] = POLL(Native_005f_halt),
    [0x060] = INT_RESULT(Native_0060_SetOwnUserControl),
    [0x061] = FLOAT_RESULT(Native_0061_SetTalkRange),
    [0x062] = FLOAT_RESULT(func_00129C38),
    [0x063] = FLOAT_RESULT(Native_0063_SetTalkAngle),
    [0x064] = INT_RESULT(Native_0064_MsgSetText),
    [0x065] = INT_RESULT(Native_0065_MsgSetPos),
    [0x066] = INT_RESULT(Native_0066_MsgSetStyle),
    [0x067] = INT_RESULT(Native_0067_MsgSetSizePacked),
    [0x068] = INT_RESULT(Native_0068_MsgSetSize),
    [0x069] = INT_RESULT(Native_0069_MsgSetInitialCancelChoice),
    [0x06a] = INT_RESULT(Native_006a_MsgOpen),
    [0x06b] = INT_RESULT(Native_006b_MsgClose),
    [0x06c] = FLOAT_RESULT(Native_006c_MoveSetSpeedAll),
    [0x06d] = FLOAT_RESULT(Native_006d_MoveSetYawStepAll),
    [0x06e] = FLOAT_RESULT(Native_006e_MoveSetPitchStepAll),
    [0x06f] = FLOAT_RESULT(Native_006f_TurnSetSpeedAll),
    [0x070] = FLOAT_RESULT(Native_0070_TurnSetPitchStepAll),
    [0x071] = FLOAT_RESULT(Native_0071_TurnSetRollStepAll),
    [0x072] = INT_RESULT(Native_0072_MoveSetFrameLimit),
    [0x073] = INT_RESULT(Native_0073_TurnSetFrameLimit),
    [0x074] = INT_RESULT(Native_0074_MoveSetFrameLimitAll),
    [0x075] = INT_RESULT(Native_0075_TurnSetFrameLimitAll),
    [0x076] = INT_RESULT(Native_0076_GetOwnWorkerType),
    [0x077] = INT_RESULT(Native_0077_WorkerStopMove),
    [0x078] = INT_RESULT(Native_0078_WorkerStopTurn),
    [0x079] = INT_RESULT(Native_0079_Echo),
    [0x07a] = INT_RESULT(Native_007a_LineExtend),
    [0x07b] = INT_RESULT(Native_007b_MsgGetSizePacked),
    [0x07c] = WAIT_INT(Native_007c_MsgWait, Native_007c_MsgWait_Poll, Native_007c_MsgWait_Result),
    [0x07d] = WAIT_INT(Native_007d_MsgSelect, Native_007d_MsgSelect_Poll, Native_007d_MsgSelect_Result),
    [0x07e] = INT_RESULT(Native_007e_GetCtrlTopId),
    [0x07f] = INT_RESULT(Native_007f_SetTriggerMode),
    [0x080] = FLOAT_RESULT(Native_0080_GetEntranceX),
    [0x081] = FLOAT_RESULT(Native_0081_GetEntranceY),
    [0x082] = FLOAT_RESULT(Native_0082_GetEntranceZ),
    [0x083] = FLOAT_RESULT(Native_0083_GetEntranceYaw),
    [0x084] = WAIT_INT(Native_0084_MsgWaitEx, Native_0084_MsgWaitEx_Poll, Native_0084_MsgWaitEx_Result),
    [0x085] = INT_RESULT(Native_0085_SetTouchRange),
    [0x086] = INT_RESULT(Native_0086_GetEventJumpMap),
    [0x087] = INT_RESULT(Native_0087_GetNowEventJumpId),
    [0x088] = INT_RESULT(Native_0088_GetLastEventJumpMapNo),
    [0x089] = INT_RESULT(Native_0089_GetLastEventJumpId),
    [0x08a] = INT_RESULT(Native_008a_GetMapCameraId),
    [0x08b] = INT_RESULT(Native_008b_LineGetCrossSide),
    [0x08c] = INT_RESULT(Native_008c_GetActiveFrames),
    [0x08d] = FLOAT_RESULT(func_00129D08),
    [0x08e] = FLOAT_RESULT(Native_008e_SetHalfHeight),
    [0x08f] = INT_RESULT(Native_008f_MsgIsReady),
    [0x090] = FLOAT_RESULT(Native_0090_GetMoveYaw),
    [0x091] = FLOAT_RESULT(Native_0091_GetYaw),
    [0x092] = FLOAT_RESULT(Native_0092_GetMoveYawOf),
    [0x093] = FLOAT_RESULT(Native_0093_GetWorkerYaw),
    [0x094] = FLOAT_RESULT(Native_0094_MoveSetAcceleration),
    [0x095] = FLOAT_RESULT(Native_0095_SetYaw),
    [0x096] = FLOAT_RESULT(Native_0096_SetPitch),
    [0x097] = INT_RESULT(Native_0097_MsgGetState),
    [0x098] = INT_RESULT(Native_0098_VarSetCurLevel),
    [0x099] = INT_RESULT(Native_0099_SetPosOnSpline),
    [0x09a] = INT_RESULT(Native_009a_SetTargetActor),
    [0x09b] = INT_RESULT(Native_009b_TriggerSetLineVec),
    [0x09c] = INT_RESULT(Native_009c_SetPosOnSpline3),
    [0x09d] = INT_RESULT(Native_009d_MsgSetFlags),
    [0x09e] = INT_RESULT(Native_009e_MsgSetValue),
    [0x09f] = INT_RESULT(Native_009f_MsgSetMacroValue),
    [0x0a0] = INT_RESULT(Native_00a0_MsgSetMacroType),
    [0x0a1] = INT_RESULT(Native_00a1_MsgWinSetColor),
    [0x0a2] = INT_RESULT(Native_00a2_MsgWinSetColorBytes),
    [0x0a3] = INT_RESULT(Native_00a3_GetWorkerPos),
    [0x0a4] = FLOAT_RESULT(Native_00a4_WorkerDistance),
    [0x0a5] = FLOAT_RESULT(Native_00a5_WorkerDistanceXZ),
    [0x0a6] = INT_RESULT(Native_00a6_Random),
    [0x0a7] = INT_RESULT(Native_00a7_WorkerDisable),
    [0x0a8] = INT_RESULT(Native_00a8_WorkerEnable),
    [0x0a9] = INT_RESULT(Native_00a9_Random16),
    [0x0aa] = INT_RESULT(Native_00aa_SetBattleStatus),
    [0x0ab] = INT_RESULT(Native_00ab_MapChange),
    [0x0ac] = INT_RESULT(Native_00ac_SetSaveDicValue),
    [0x0ad] = INT_RESULT(Native_00ad_SetSaveDicIndex),
    [0x0ae] = INT_RESULT(Native_00ae_GetSaveDic),
    [0x0af] = INT_RESULT(Native_00af_SetBattleSceneGroup),
    [0x0b0] = INT_RESULT(Native_00b0_GetBattleSceneGroup),
    [0x0b1] = FLOAT_RESULT(Native_00b1_MoveSetArcStartSpeedY),
    [0x0b2] = INT_RESULT(Native_00b2_SgEnableTkAnti),
    [0x0b3] = INT_RESULT(Native_00b3_SetTkAntiX),
    [0x0b4] = INT_RESULT(Native_00b4_SetTkAntiY),
    [0x0b5] = INT_RESULT(Native_00b5_SetTkAntiB),
    [0x0b6] = INT_RESULT(Native_00b6_GetTkAntiX),
    [0x0b7] = INT_RESULT(Native_00b7_GetTkAntiY),
    [0x0b8] = INT_RESULT(Native_00b8_GetTkAntiB),
    [0x0b9] = INT_RESULT(Native_00b9_SgTkAntiEnabled),
    [0x0ba] = INT_RESULT(Native_00ba_ClearSystemEntries),
    [0x0bb] = INT_RESULT(Native_00bb_SetMapFadeFrames),
    [0x0bc] = INT_RESULT(Native_00bc_SetMapFadeType),
    [0x0bd] = INT_RESULT(Native_00bd_SkipRequestLevels),
    [0x0be] = INT_RESULT(Native_00be_SetEventJumpEnable),
    [0x0bf] = FLOAT_RESULT(Native_00bf_GetEntranceAtX),
    [0x0c0] = FLOAT_RESULT(Native_00c0_GetEntranceAtY),
    [0x0c1] = FLOAT_RESULT(Native_00c1_GetEntranceAtZ),
    [0x0c2] = FLOAT_RESULT(Native_00c2_GetEntranceAtYaw),
    [0x0c3] = INT_RESULT(Native_00c3_TurnIsActive),
    [0x0c4] = INT_RESULT(Native_00c4_MoveIsActive),
    [0x0c5] = INT_RESULT(Native_00c5_SetTurnMotions),
    [0x0c6] = INT_RESULT(Native_00c6_GetTurnKind),
    [0x0c7] = INT_RESULT(Native_00c7_GetTurnMotion),
    [0x0c8] = INT_RESULT(Native_00c8_GetTurnFrames),
    [0x0c9] = FLOAT_RESULT(Native_00c9_GetEntranceAtCameraEntry),
    [0x0ca] = INT_RESULT(Native_00ca_PartyAdd),
    [0x0cb] = INT_RESULT(Native_00cb_PartyRemove),
    [0x0cc] = INT_RESULT(Native_00cc_PartyIsJoined),
    [0x0cd] = INT_RESULT(Native_00cd_WorkerInParty),
    [0x0ce] = INT_RESULT(Native_00ce_SetMovementDelay),
    [0x0cf] = INT_RESULT(Native_00cf_SetScalar),
    [0x0d0] = INT_RESULT(Native_00d0_GetScalar),
    [0x0d1] = INT_RESULT(Native_00d1_StopMoveAll),
    [0x0d2] = INT_RESULT(Native_00d2_StopTurnAll),
    [0x0d3] = INT_RESULT(Native_00d3_StopMove),
    [0x0d4] = INT_RESULT(Native_00d4_StopTurn),
    [0x0d5] = WAIT_INT(Native_00d5_VoiceStandby, Native_00d5_VoiceStandby_Poll, Native_00d5_VoiceStandby_Result),
    [0x0d6] = WAIT_INT(Native_00d6_VoiceStart, Native_00d6_VoiceStart_Poll, Native_00d6_VoiceStart_Result),
    [0x0d7] = INT_RESULT(Native_00d7_VoiceStop),
    [0x0d8] = INT_RESULT(Native_00d8_VoiceIsPlaying),
    [0x0d9] = POLL(Native_00d9_SoundWait),
    [0x0da] = INT_RESULT(Native_00da_GetBattleStatus),
    [0x0db] = WAIT(Native_00db_EventEffectRead, Native_00db_EventEffectRead_Poll),
    [0x0dc] = WAIT(Native_00dc_EventEffectStart, Native_00dc_EventEffectStart_Poll),
    [0x0dd] = INT_RESULT(Native_00dd_EventEffectGetStat),
    [0x0de] = POLL(Native_00de_EventEffectWaitEnd),
    [0x0df] = INT_RESULT(Native_00df_SfxPlay),
    [0x0e0] = INT_RESULT(Native_00e0_SndSepStop),
    [0x0e1] = INT_RESULT(Native_00e1_GetBattleStatusSys),
    [0x0e2] = INT_RESULT(Native_00e2_SetBattleStatusSys),
    [0x0e3] = FLOAT_RESULT(Native_00e3_TurnSetAlternateSpeed),
    [0x0e4] = FLOAT_RESULT(Native_00e4_TurnSetAlternateSpeedAll),
    [0x0e5] = INT_RESULT(Native_00e5_MsgSetSelectLocksControl),
    [0x0e6] = INT_RESULT(Native_00e6_PartyIsInSlot),
    [0x0e7] = INT_RESULT(Native_00e7_PartySwapIn),
    [0x0e8] = INT_RESULT(Native_00e8_PartyGetMembers),
    [0x0e9] = INT_RESULT(Native_00e9_SetHyoukaMenuEnable),
    [0x0ea] = INT_RESULT(Native_00ea_GetHyoukaMenuEnable),
    [0x0eb] = INT_RESULT(Native_00eb_GetSlotIndex),
    [0x0ec] = INT_RESULT(Native_00ec_PartyGetSlot),
    [0x0ed] = INT_RESULT(Native_00ed_GetBoundPcId),
    [0x0ee] = INT_RESULT(Native_00ee_WorkerIsUserControlled),
    [0x0ef] = INT_RESULT(Native_00ef_MinimapSetOwnVisible),
    [0x0f0] = INT_RESULT(Native_00f0_LineSetTable),
    [0x0f1] = INT_RESULT(Native_00f1_LineGetActorSide),
    [0x0f2] = INT_RESULT(Native_00f2_MinimapSetBlizFlag),
    [0x0f3] = INT_RESULT(Native_00f3_MinimapSetCorner),
    [0x0f4] = FLOAT_RESULT(Native_00f4_AngleToPoint),
    [0x0f5] = FLOAT_RESULT(Native_00f5_PitchToPoint),
    [0x0f6] = WAIT(Native_00f6_WaitWorkerSignal, Native_00f6_WaitWorkerSignal_Poll),
    [0x0f7] = WAIT(Native_00f7_WaitPartySignal, Native_00f7_WaitPartySignal_Poll),
    [0x0f8] = INT_RESULT(Native_00f8_DebugVarMemset),
    [0x0f9] = INT_RESULT(Native_00f9_GetEventNewGame),
    [0x0fa] = INT_RESULT(Native_00fa_SetEventNewGame),
    [0x0fb] = INT_RESULT(Native_00fb_MsgGetInputCursor),
    [0x0fc] = INT_RESULT(Native_00fc_SetSaveEventBit),
    [0x0fd] = INT_RESULT(Native_00fd_SfxPlayEx),
    [0x0fe] = INT_RESULT(Native_00fe_SndSepVolumeDirect),
    [0x0ff] = INT_RESULT(Native_00ff_SndSepPanDirect),
    [0x100] = INT_RESULT(Native_0100_SndSepVolumeTranslate),
    [0x101] = INT_RESULT(Native_0101_SndSepPanTranslate),
    [0x102] = WAIT_INT(Native_0102_MusicLoad, Native_0102_MusicLoad_Poll, Native_0102_MusicLoad_Result),
    [0x103] = INT_RESULT(Native_0103_MusicClearIfTrack),
    [0x104] = INT_RESULT(Native_0104_MusicPlay),
    [0x105] = WAIT_INT(Native_0105_MusicWaitLoaded, Native_0105_MusicWaitLoaded_Poll, Native_0105_MusicWaitLoaded_Result),
    [0x106] = INT_RESULT(Native_0106_Snd3dSetVar),
    [0x107] = INT_RESULT(Native_0107_Snd3dSetActorSource),
    [0x108] = INT_RESULT(Native_0108_Snd3dSetPos),
    [0x109] = INT_RESULT(Native_0109_Snd3dCalc),
    [0x10a] = INT_RESULT(Native_010a_Snd3dStop),
    [0x10b] = INT_RESULT(Native_010b_MapJump),
    [0x10c] = INT_RESULT(Native_010c_MapChangeDefault),
    [0x10d] = INT_RESULT(Native_010d_ImportantSetIndexed),
    [0x10e] = INT_RESULT(Native_010e_GetAlbhedFlg),
    [0x10f] = INT_RESULT(Native_010f_MsgSetNumberInput),
    [0x110] = INT_RESULT(Native_0110_MsgGetInputValue),
    [0x111] = INT_RESULT(Native_0111_PartyPushMembers),
    [0x112] = INT_RESULT(Native_0112_PartyPopMembers),
    [0x113] = INT_RESULT(Native_0113_PartyHasBackup),
    [0x114] = INT_RESULT(Native_0114_SetWaterOverride),
    [0x115] = INT_RESULT(Native_0115_BgSepSetWaterKickEnable),
    [0x116] = INT_RESULT(Native_0116_WorkerQueueOneCycle),
    [0x117] = INT_RESULT(Native_0117_WorkerQueueCyclePropagate),
    [0x118] = INT_RESULT(Native_0118_WorkerQueueTwoCycles),
    [0x119] = INT_RESULT(Native_0119_ChrGetEquipModel),
    [0x11a] = INT_RESULT(Native_011a_LoadEventTexList),
    [0x11b] = INT_RESULT(Native_011b_SpriteShow),
    [0x11c] = INT_RESULT(Native_011c_SpriteHide),
    [0x11d] = INT_RESULT(Native_011d_SpriteSetAlpha),
    [0x11e] = INT_RESULT(Native_011e_SpriteSetBrightness),
    [0x11f] = INT_RESULT(Native_011f_SpriteSetPos),
    [0x120] = INT_RESULT(Native_0120_SpriteSetScale),
    [0x121] = INT_RESULT(Native_0121_PadGetBoundAnalog),
    [0x122] = INT_RESULT(Native_0122_PadGetAnalog),
    [0x123] = INT_RESULT(Native_0123_Echo),
    [0x124] = INT_RESULT(Native_0124_Echo),
    [0x125] = INT_RESULT(Native_0125_SetPosXZ),
    [0x126] = INT_RESULT(Native_0126_SetPos),
    [0x127] = INT_RESULT(Native_0127_WorkerInTouchRange),
    [0x128] = INT_RESULT(Native_0128_WorkerInRadius),
    [0x129] = INT_RESULT(Native_0129_SpriteSetColor),
    [0x12a] = INT_RESULT(Native_012a_SpriteSetFlag),
    [0x12b] = INT_RESULT(Native_012b_SetInteractLoveParamEnable),
    [0x12c] = INT_RESULT(Native_012c_SetInteractLoveParamGain),
    [0x12d] = INT_RESULT(Native_012d_GetLoveParam),
    [0x12e] = INT_RESULT(Native_012e_AddLoveParam),
    [0x12f] = INT_RESULT(Native_012f_SubLoveParam),
    [0x130] = INT_RESULT(Native_0130_SetLoveParam),
    [0x131] = INT_RESULT(Native_0131_ClearEventFlag),
    [0x132] = INT_RESULT(Native_0132_WorkerTriggerSetActive),
    [0x133] = INT_RESULT(Native_0133_WorkerTriggerSetActive),
    [0x134] = INT_RESULT(Native_0134_ChrLoadAlias),
    [0x135] = INT_RESULT(Native_0135_GetGil),
    [0x136] = INT_RESULT(Native_0136_GiveGil),
    [0x137] = INT_RESULT(Native_0137_PayGil),
    [0x138] = INT_RESULT(Native_0138_SetGil),
    [0x139] = WAIT_INT(Native_0139_MsgNumberInput, Native_0139_MsgNumberInput_Poll, Native_0139_MsgNumberInput_Result),
    [0x13a] = WAIT_INT(Native_013a_MsgNumberInputEx, Native_013a_MsgNumberInputEx_Poll, Native_013a_MsgNumberInputEx_Result),
    [0x13b] = WAIT_INT(Native_013b_MsgChoice, Native_013b_MsgChoice_Poll, Native_013b_MsgChoice_Result),
    [0x13c] = WAIT_INT(Native_013c_MsgChoiceEx, Native_013c_MsgChoiceEx_Poll, Native_013c_MsgChoiceEx_Result),
    [0x13d] = WAIT(Native_013d_SndTransSepGroup, Native_013d_SndTransSepGroup_Poll),
    [0x13e] = INT_RESULT(Native_013e_WorkerSetRunInBattleEnd),
    [0x13f] = INT_RESULT(Native_013f_MacroDicText),
    [0x140] = INT_RESULT(Native_0140_MsgBuildChoiceText),
    [0x141] = INT_RESULT(Native_0141_MsgSetTextVar),
    [0x142] = INT_RESULT(Native_0142_BitIndex),
    [0x143] = INT_RESULT(Native_0143_BgSepFadeOut),
    [0x144] = INT_RESULT(Native_0144_BgSepFadeIn),
    [0x145] = INT_RESULT(Native_0145_MinimapSetPos),
    [0x146] = INT_RESULT(Native_0146_MinimapSetSize),
    [0x147] = INT_RESULT(Native_0147_MinimapSetOwnMarker),
    [0x148] = INT_RESULT(Native_0148_MinimapSetMarker),
    [0x149] = INT_RESULT(Native_0149_MinimapSetCtrlTopMarker),
    [0x14a] = INT_RESULT(Native_014a_SetBattleEndStatus),
    [0x14b] = INT_RESULT(Native_014b_SndSetFoot3d),
    [0x14c] = INT_RESULT(Native_014c_SndSetFoot3dSlot),
    [0x14d] = INT_RESULT(Native_014d_GetMaxLoveParamIndex),
    [0x14e] = FLOAT_RESULT(Native_014e_GetAngleFromCenter),
    [0x14f] = INT_RESULT(Native_014f_AngleDiffWithin),
    [0x150] = INT_RESULT(Native_0150_SndFoot3dOn),
    [0x151] = INT_RESULT(Native_0151_SndFoot3dOnSlot),
    [0x152] = INT_RESULT(Native_0152_SndFoot3dOff),
    [0x153] = INT_RESULT(Native_0153_SndFoot3dOffSlot),
    [0x154] = INT_RESULT(Native_0154_SndFootOn),
    [0x155] = INT_RESULT(Native_0155_SndFootOnSlot),
    [0x156] = INT_RESULT(Native_0156_SndFootOff),
    [0x157] = INT_RESULT(Native_0157_SndFootOffSlot),
    [0x158] = INT_RESULT(Native_0158_SetFootSoundId),
    [0x159] = INT_RESULT(Native_0159_WorkerSetFootSoundId),
    [0x15a] = INT_RESULT(Native_015a_MsgSetTextRaw),
    [0x15b] = WAIT_INT(Native_015b_GiveEventReward, Native_015b_GiveEventReward_Poll, Native_015b_GiveEventReward_Result),
    [0x15c] = INT_RESULT(Native_015c_SetFootKickStay),
    [0x15d] = INT_RESULT(Native_015d_MinimapSetForceDraw),
    [0x15e] = INT_RESULT(Native_015e_MinimapSetDrawFlag),
    [0x15f] = INT_RESULT(Native_015f_ImportantSet),
    [0x160] = INT_RESULT(Native_0160_ImportantGet),
    [0x161] = INT_RESULT(Native_0161_ImportantReset),
    [0x162] = INT_RESULT(Native_0162_SndKinuOn),
    [0x163] = INT_RESULT(Native_0163_SndKinuOnSlot),
    [0x164] = INT_RESULT(Native_0164_SndKinuOff),
    [0x165] = INT_RESULT(Native_0165_SndKinuOffSlot),
    [0x166] = INT_RESULT(Native_0166_MusicStart),
    [0x167] = INT_RESULT(Native_0167_MusicSetReplayPoint),
    [0x168] = INT_RESULT(Native_0168_MusicPlayFast),
    [0x169] = INT_RESULT(Native_0169_MusicSetMute),
    [0x16a] = INT_RESULT(Native_016a_MusicVolumeDirect),
    [0x16b] = INT_RESULT(Native_016b_MusicVolumeTranslate),
    [0x16c] = INT_RESULT(Native_016c_MusicStopCurrent),
    [0x16d] = INT_RESULT(Native_016d_MusicStop),
    [0x16e] = INT_RESULT(Native_016e_SetMapMarkerPos),
    [0x16f] = INT_RESULT(Native_016f_BackupEventJump),
    [0x170] = INT_RESULT(Native_0170_BackupEventJump),
    [0x171] = INT_RESULT(Native_0171_CharRestoreHp),
    [0x172] = INT_RESULT(Native_0172_CharRestoreMp),
    [0x173] = FLOAT_RESULT(Native_0173_GetMovePitch),
    [0x174] = FLOAT_RESULT(Native_0174_GetRotPitch),
    [0x175] = FLOAT_RESULT(Native_0175_GetMovePitchOf),
    [0x176] = FLOAT_RESULT(Native_0176_GetRotPitchOf),
    [0x177] = INT_RESULT(Native_0177_WorkerSetRunInBattle),
    [0x178] = INT_RESULT(Native_0178_GetEffectFlag),
    [0x179] = WAIT(Native_0179_WaitEffectFlag, Native_0179_WaitEffectFlag_Poll),
    [0x17a] = INT_RESULT(Native_017a_SetEffectFlag),
    [0x17b] = INT_RESULT(Native_017b_ClearEffectFlag),
    [0x17c] = INT_RESULT(Native_017c_MusicMultiStart),
    [0x17d] = INT_RESULT(Native_017d_MusicMultiStart),
    [0x17e] = INT_RESULT(Native_017e_MusicCrossStart),
    [0x17f] = INT_RESULT(Native_017f_CurMusicVolumeDirect),
    [0x180] = INT_RESULT(Native_0180_CurMusicVolumeTranslate),
    [0x181] = FLOAT_RESULT(Native_0181_GetRotRoll),
    [0x182] = FLOAT_RESULT(Native_0182_GetRotRollOf),
    [0x183] = FLOAT_RESULT(Native_0183_StopTurnSetRotRoll),
    [0x184] = INT_RESULT(Native_0184_MusicTempoDirect),
    [0x185] = INT_RESULT(Native_0185_MusicTempoTranslate),
    [0x186] = INT_RESULT(Native_0186_MusicPitchDirect),
    [0x187] = INT_RESULT(Native_0187_MusicPitchTranslate),
    [0x188] = INT_RESULT(Native_0188_MusicFadeOut),
    [0x189] = WAIT(Native_0189_SetMapIdPage, Native_0189_SetMapIdPage_Poll),
    [0x18a] = INT_RESULT(Native_018a_SetEffectFlags2Bit),
    [0x18b] = INT_RESULT(Native_018b_ClearEffectFlags2Bit),
    [0x18c] = INT_RESULT(Native_018c_SfxPitchDirect),
    [0x18d] = INT_RESULT(Native_018d_SfxPitchTranslate),
    [0x18e] = INT_RESULT(Native_018e_VoiceVolumeDirect),
    [0x18f] = INT_RESULT(Native_018f_VoiceVolumeTranslate),
    [0x190] = INT_RESULT(Native_0190_VoicePanDirect),
    [0x191] = INT_RESULT(Native_0191_VoicePanTranslate),
    [0x192] = FLOAT_RESULT(Native_0192_SetInteractionRadiusBonus),
    [0x193] = INT_RESULT(Native_0193_SndTrackRequest),
    [0x194] = INT_RESULT(Native_0194_SetAlternatePortrait),
    [0x195] = POLL(Native_0195_WaitEffectStateZero_Poll),
    [0x196] = INT_RESULT(Native_0196_FpBindAttached),
    [0x197] = INT_RESULT(Native_0197_WorkerAttachDobj),
    [0x198] = INT_RESULT(Native_0198_AttachAnimDobj),
    [0x199] = INT_RESULT(Native_0199_AttachAnimOwnDobj),
    [0x19a] = INT_RESULT(Native_019a_AttachChrDobj),
    [0x19b] = INT_RESULT(Native_019b_AttachChrOwnDobj),
    [0x19c] = INT_RESULT(Native_019c_GetSubTitleIfVoiceOn),
    [0x19d] = INT_RESULT(Native_019d_BindOff),
    [0x19e] = INT_RESULT(Native_019e_IsCtrl0Running),
    [0x19f] = INT_RESULT(Native_019f_IsCtrlRunning),
    [0x1a0] = INT_RESULT(Native_01a0_SndSepPlay),
    [0x1a1] = INT_RESULT(Native_01a1_DobjSetMimeParam),
    [0x1a2] = INT_RESULT(Native_01a2_DobjSetMimeParam3),
    [0x1a3] = INT_RESULT(Native_01a3_DobjSetMimeParam2),
    [0x1a4] = INT_RESULT(Native_01a4_DobjSetMimeParam1),
    [0x1a5] = INT_RESULT(Native_01a5_TexSwapSetFrame),
    [0x1a6] = INT_RESULT(Native_01a6_PartyFillSlots),
    [0x1a7] = WAIT_INT(Native_01a7_BtlGet, Native_01a7_BtlGet_Poll, Native_01a7_BtlGet_Result),
    [0x1a8] = INT_RESULT(Native_01a8_GetChrKills),
    [0x1a9] = INT_RESULT(Native_01a9_GetChrBattles),
    [0x1aa] = INT_RESULT(Native_01aa_GetChrKnockouts),
    [0x1ab] = INT_RESULT(Native_01ab_GetBattleCount),
    [0x1ac] = INT_RESULT(Native_01ac_GetMonsterCapture),
    [0x1ad] = INT_RESULT(Native_01ad_AddMonsterCapture),
    [0x1ae] = INT_RESULT(Native_01ae_RemoveMonsterCapture),
    [0x1af] = INT_RESULT(Native_01af_AddMonsterCaptureN),
    [0x1b0] = INT_RESULT(Native_01b0_MovieSetTexture),
    [0x1b1] = INT_RESULT(Native_01b1_MovieRelease),
    [0x1b2] = INT_RESULT(Native_01b2_GetItemCount),
    [0x1b3] = { 0 },
    [0x1b4] = INT_RESULT(Native_01b4_IsShoutVoiceRead),
    [0x1b5] = INT_RESULT(Native_01b5_TextureVideoPlay),
    [0x1b6] = INT_RESULT(Native_01b6_EquipHasUnmarked),
    [0x1b7] = INT_RESULT(Native_01b7_ChangeWeaponWakka),
    [0x1b8] = INT_RESULT(Native_01b8_EquipMarkFirst),
    [0x1b9] = INT_RESULT(Native_01b9_EquipUnmarkFirst),
    [0x1ba] = INT_RESULT(Native_01ba_ChrGetEquipModel),
    [0x1bb] = INT_RESULT(Native_01bb_GetMusicPlayState),
    [0x1bc] = INT_RESULT(Native_01bc_SetForcePlaceId),
    [0x1bd] = INT_RESULT(Native_01bd_SetWaterBattleEffect),
    [0x1be] = INT_RESULT(Native_01be_GetWaterBattleEffect),
    [0x1bf] = INT_RESULT(Native_01bf_SetNotAuronPatchFlag),
    [0x1c0] = INT_RESULT(Native_01c0_SetEffectParam),
    [0x1c1] = INT_RESULT(Native_01c1_MovieStopKeepBuffers),
    [0x1c2] = INT_RESULT(Native_01c2_MovieLoad),
    [0x1c3] = INT_RESULT(Native_01c3_SetBattleEnd),
    [0x1c4] = INT_RESULT(Native_01c4_SetDispatchBattleEndSignals),
    [0x1c5] = WAIT_INT(Native_01c5_AlBhedDictionary, Native_01c5_AlBhedDictionary_Poll, Native_01c5_AlBhedDictionary_Result),
    [0x1c6] = INT_RESULT(Native_01c6_TakeFirstCallFlag),
    [0x1c7] = INT_RESULT(Native_01c7_GetCdSizeKb),
    [0x1c8] = INT_RESULT(Native_01c8_DisposeAnimOwnDobj),
    [0x1c9] = INT_RESULT(Native_01c9_DisposeAnimDobj),
    [0x1ca] = INT_RESULT(Native_01ca_SetOwnKeepBattlePos),
    [0x1cb] = INT_RESULT(Native_01cb_SetKeepBattlePos),
    [0x1cc] = INT_RESULT(Native_01cc_GetNowPlayMusic),
    [0x1cd] = INT_RESULT(Native_01cd_GetMusicNumber),
    [0x1ce] = INT_RESULT(Native_01ce_BindEffDrawOn),
    [0x1cf] = INT_RESULT(Native_01cf_BindEffDrawOff),
    [0x1d0] = INT_RESULT(Native_01d0_SetOwnKeepBattleMotion),
    [0x1d1] = WAIT(Native_01d1_WaitFrames, Native_01d1_WaitFrames_Poll),
    [0x1d2] = INT_RESULT(Native_01d2_MsgTextMatchesSave),
    [0x1d3] = INT_RESULT(Native_01d3_SetReverbPlaySwitch),
    [0x1d4] = INT_RESULT(Native_01d4_ChrSetEnClip),
    [0x1d5] = INT_RESULT(Native_01d5_CdQueueModuleRead),
    [0x1d6] = INT_RESULT(Native_01d6_VoiceGetStreamPos),
    [0x1d7] = INT_RESULT(Native_01d7_CdQueueSector),
    [0x1d8] = INT_RESULT(Native_01d8_VibrateStartLevel),
    [0x1d9] = INT_RESULT(Native_01d9_SetRikkuName),
    [0x1da] = INT_RESULT(Native_01da_VibrateStartLevel3),
    [0x1db] = INT_RESULT(Native_01db_VibrateStop),
    [0x1dc] = INT_RESULT(Native_01dc_VibrateStop3),
    [0x1dd] = WAIT(Native_01dd_VibrateWaitSlot, Native_01dd_VibrateWaitSlot_Poll),
    [0x1de] = WAIT(Native_01de_VibrateWait3, Native_01de_VibrateWait3_Poll),
    [0x1df] = INT_RESULT(Native_01df_SetKeepBattleMotion),
    [0x1e0] = INT_RESULT(Native_01e0_ChrSetEffectLevel),
    [0x1e1] = INT_RESULT(Native_01e1_ChrGetEffectLevel),
    [0x1e2] = INT_RESULT(Native_01e2_EnableHamonEffect),
    [0x1e3] = INT_RESULT(Native_01e3_DisableHamonEffect),
    [0x1e4] = INT_RESULT(Native_01e4_SetHamonWave),
    [0x1e5] = INT_RESULT(Native_01e5_SetHamonColor),
    [0x1e6] = INT_RESULT(Native_01e6_SetHamonFadeLine),
    [0x1e7] = INT_RESULT(Native_01e7_MusicPhraseStart),
    [0x1e8] = INT_RESULT(Native_01e8_SepClear),
    [0x1e9] = WAIT_INT(Native_01e9_MsgCloseWait, Native_01e9_MsgCloseWait_Poll, Native_01e9_MsgCloseWait_Result),
    [0x1ea] = INT_RESULT(Native_01ea_VibrateSetStreamExt),
    [0x1eb] = INT_RESULT(Native_01eb_VibrateSetStreamCommon),
    [0x1ec] = INT_RESULT(Native_01ec_VibrateSetStream),
    [0x1ed] = INT_RESULT(Native_01ed_DebugHang),
    [0x1ee] = INT_RESULT(Native_01ee_VibrateStop1),
    [0x1ef] = INT_RESULT(Native_01ef_VibrateStop2),
    [0x1f0] = FLOAT_RESULT(Native_01f0_SetHalfTurnAngle),
    [0x1f1] = FLOAT_RESULT(Native_01f1_GetHalfTurnAngle),
    [0x1f2] = INT_RESULT(Native_01f2_GetSummonJoinMask),
    [0x1f3] = INT_RESULT(Native_01f3_SummonChoiceText),
    [0x1f4] = INT_RESULT(Native_01f4_MaskNthBitHigh),
    [0x1f5] = INT_RESULT(Native_01f5_MenuSetDummyControlerFlag),
    [0x1f6] = INT_RESULT(Native_01f6_SetDummyCtrlPending),
    [0x1f7] = INT_RESULT(Native_01f7_BtlEndMovieFadeout),
    [0x1f8] = INT_RESULT(Native_01f8_MusicFadeOutTrack),
    [0x1f9] = INT_RESULT(Native_01f9_PartyRemoveClearBit4),
    [0x1fa] = INT_RESULT(Native_01fa_GetMenuHelpExtArg),
    [0x1fb] = INT_RESULT(Native_01fb_GetMenuHelpExtMode),
    [0x1fc] = INT_RESULT(Native_01fc_LearnCommand),
    [0x1fd] = INT_RESULT(Native_01fd_ForgetCommand),
    [0x1fe] = INT_RESULT(Native_01fe_GetSaveCommand),
    [0x1ff] = INT_RESULT(Native_01ff_FootSoundOn),
    [0x200] = INT_RESULT(Native_0200_FootSoundOnChr),
    [0x201] = INT_RESULT(Native_0201_FootSoundOff),
    [0x202] = INT_RESULT(Native_0202_FootSoundOffChr),
    [0x203] = WAIT_INT(Native_0203_ChrLoadModel, Native_0203_ChrLoadModel_Poll, Native_0203_ChrLoadModel_Result),
    [0x204] = FLOAT_RESULT(Native_0204_SetInteractionHalfHeight),
    [0x205] = INT_RESULT(Native_0205_BindEffWalkOn),
    [0x206] = INT_RESULT(Native_0206_BindEffWalkOff),
    [0x207] = INT_RESULT(Native_0207_BindEffBreathOn),
    [0x208] = INT_RESULT(Native_0208_BindEffBreathOff),
    [0x209] = INT_RESULT(Native_0209_BindEffWaterOn),
    [0x20a] = INT_RESULT(Native_020a_BindEffWaterOff),
    [0x20b] = INT_RESULT(Native_020b_SetOwnKeepBattlePosParty),
    [0x20c] = INT_RESULT(Native_020c_SetKeepBattlePosParty),
    [0x20d] = INT_RESULT(Native_020d_SetSphereMonitor),
    [0x20e] = INT_RESULT(Native_020e_GetSphereMonitor),
    [0x20f] = INT_RESULT(Native_020f_SetForceBattleMap),
    [0x210] = INT_RESULT(Native_0210_SetHelpEventFlag),
    [0x211] = INT_RESULT(Native_0211_ClearHelpEventFlag),
    [0x212] = INT_RESULT(Native_0212_SetCameraWaterLevel),
    [0x213] = INT_RESULT(Native_0213_ChrGetAttachBone),
    [0x214] = INT_RESULT(Native_0214_ChrGetOptposElem),
    [0x215] = INT_RESULT(Native_0215_SetLegendAbility),
    [0x216] = WAIT_INT(Native_0216_LearnCommandMsg, Native_0216_LearnCommandMsg_Poll, Native_0216_LearnCommandMsg_Result),
    [0x217] = INT_RESULT(Native_0217_BtlGetInit),
    [0x218] = INT_RESULT(Native_0218_GetMonsterCapture),
    [0x219] = INT_RESULT(Native_0219_AddMonsterCaptureN),
    [0x21a] = INT_RESULT(Native_021a_CountCapturesGroup0),
    [0x21b] = INT_RESULT(Native_021b_CountCapturesGroup1),
    [0x21c] = INT_RESULT(Native_021c_CountCapturesAll),
    [0x21d] = INT_RESULT(Native_021d_EquipBrotherhood),
    [0x21e] = INT_RESULT(Native_021e_InitHamonParam),
    [0x21f] = INT_RESULT(Native_021f_EnableLoveParam),
    [0x220] = INT_RESULT(Native_0220_DisableLoveParam),
    [0x221] = INT_RESULT(func_00134EB0),
    [0x222] = INT_RESULT(func_00134EE0),
    [0x223] = INT_RESULT(Native_0223_SetVibrateConfig),
    [0x224] = INT_RESULT(Native_0224_GetVibrateConfig),
    [0x225] = INT_RESULT(Native_0225_ShopSetRatio),
    [0x226] = INT_RESULT(Native_0226_FpSetDisp),
    [0x227] = INT_RESULT(Native_0227_SetDispatchBattleEndSignals),
    [0x228] = INT_RESULT(Native_0228_TurnTargetDistance),
    [0x229] = INT_RESULT(Native_0229_SetBattleEndElem0Off),
    [0x22a] = INT_RESULT(Native_022a_SetBattleEndElem1Off),
    [0x22b] = WAIT(Native_022b_WaitAbilityMapStart, Native_022b_WaitAbilityMapStart_Poll),
    [0x22c] = INT_RESULT(Native_022c_MenuSetDummyAnalogControler),
    [0x22d] = WAIT(Native_022d_WaitPadButton, Native_022d_WaitPadButton_Poll),
    [0x22e] = INT_RESULT(Native_022e_SetMcfpInWater),
    [0x22f] = INT_RESULT(Native_022f_ChrSetVu1Clipmode),
    [0x230] = INT_RESULT(Native_0230_SetOwnKeepBattleResHide),
    [0x231] = INT_RESULT(Native_0231_SetKeepBattleResHide),
    [0x232] = WAIT(Native_0232_PulseDummyCtrlPending, Native_0232_PulseDummyCtrlPending_Poll),
    [0x233] = INT_RESULT(Native_0233_SetMainFrameRatio),
    [0x234] = INT_RESULT(Native_0234_FlushAlbhedDic),
    [0x235] = INT_RESULT(Native_0235_GetAlbhedDicBits),
    [0x236] = INT_RESULT(Native_0236_MsgGetText),
    [0x237] = INT_RESULT(Native_0237_BuildChoiceText),
    [0x238] = INT_RESULT(Native_0238_GetEventFlag),
    [0x239] = INT_RESULT(Native_0239_SetEventFlag),
    [0x23a] = INT_RESULT(Native_023a_SetDolby),
    [0x23b] = INT_RESULT(Native_023b_GetHelpEventFlag),
    [0x23c] = INT_RESULT(Native_023c_AllHelpEventFlags),
    [0x23d] = INT_RESULT(Native_023d_SetStartGame),
    [0x23e] = INT_RESULT(Native_023e_SepLock),
    [0x23f] = INT_RESULT(Native_023f_SetShapeEnable),
    [0x240] = INT_RESULT(Native_0240_SetWeaponInvisible),
    [0x241] = INT_RESULT(Native_0241_SetPauseEnable),
    [0x242] = INT_RESULT(Native_0242_GetHddStatus),
    [0x243] = INT_RESULT(Native_0243_GetHddInstallError),
    [0x244] = INT_RESULT(Native_0244_ChrFieldModeUpdate),
    [0x245] = INT_RESULT(Native_0245_EtBindDefaultSetBit11),
    [0x246] = INT_RESULT(Native_0246_EtBindDefaultClearBit13),
    [0x247] = INT_RESULT(Native_0247_EtBindDefaultSetBit13),
    [0x248] = INT_RESULT(Native_0248_EtBindDefaultClearBit12),
    [0x249] = INT_RESULT(Native_0249_EtBindDefaultSetBit12),
    [0x24a] = INT_RESULT(Native_024a_SetHddConfig),
    [0x24b] = INT_RESULT(Native_024b_ChrSetHideEvent),
    [0x24c] = INT_RESULT(Native_024c_ForceDisableHide),
    [0x24d] = INT_RESULT(Native_024d_SetSoftResetEnable),
    [0x24e] = INT_RESULT(Native_024e_SetVoiceWait),
    [0x24f] = INT_RESULT(Native_024f_PadRepeat2),
    [0x250] = INT_RESULT(Native_0250_PadRepeat2Raw),
    [0x251] = INT_RESULT(Native_0251_PadIsRepeat2),
    [0x252] = INT_RESULT(Native_0252_PadIsRepeat2Raw),
    [0x253] = INT_RESULT(Native_0253_GetLang),
    [0x254] = INT_RESULT(Native_0254_SetSphereGridType),
    [0x255] = INT_RESULT(Native_0255_GetSphereGridType),
    [0x256] = INT_RESULT(Native_0256_MsgWinSetItalic),
    [0x257] = INT_RESULT(Native_0257_MsgWinClearExtraFlags),
    [0x258] = WAIT(Native_0258_SetEnglishMode, Native_0258_SetEnglishMode_Poll),
    [0x259] = FLOAT_RESULT(Native_0259_SetMessageSpeed),
    [0x25a] = INT_RESULT(Native_025a_GetAsiaMode),
};

#undef WAIT_INT
#undef WAIT
#undef POLL
#undef FLOAT_RESULT
#undef INT_RESULT
#endif
