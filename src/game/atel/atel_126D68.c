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

Chr *TkCh_Allocate2(int id, int v);

s32 Native_0007_ChrDetachModel(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    AtelBindElemOff(a, v);
    return 1;
}

s32 Native_019d_BindOff(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 _cond;
    s32 temp_20;
    s32 var_17;
    s32 var_6;
    u16 temp_5;
    u8 temp_3;

    temp_20 = AtelPopStackInteger(a, ctx);
    temp_3 = a->bindingType;
    switch (temp_3) {
    case ATEL_BIND_NONE:
    case 3:
        break;
    case ATEL_BIND_GROUP:
    case ATEL_BIND_DOBJ:
        AtelSetBindObject(a);
        break;
    case ATEL_BIND_CHARACTER:
        if (a->character != 0) {
            for (var_17 = 0; var_17 < 2; var_17++) {
                AtelPushStackInteger(a, ctx, var_17);
                Native_0007_ChrDetachModel(a, op, ctx);
            }
            ATEL_TRACE(g_AtelTraceChDispose, a->id, a->character);
            TkCh_Dispose(a->character);
            ATEL_TRACE(g_AtelTraceChDisposeDone);
            a->flags38.raw &= ~0x10;
            if (temp_20 != 0) {
                ChN_DataDispose((s32) a->bindingId, 0);
                temp_5 = a->bindingId;
                printf(g_AtelChNDataDisposeFmt, temp_5, temp_5);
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
    actor->bindingId = (u16) resource;
    actor->bindingType = ATEL_BIND_CHARACTER;
    AtelSetPos3d(actor, 0, state->x, state->y, state->z);
    if (game->controllerId == 0)
    {
        if (actor->bindingType == ATEL_BIND_CHARACTER)
        {
            if (actor->character != 0)
            {
                ATEL_TRACE(g_AtelTraceSetFootIndex, resource, actor->config.bytes.soundId);
                Ch_SoundSetId(actor->character, actor->config.bytes.soundId);
            }
        }
        SndEventSetPcToActorFoot((s32) actor->config.bytes.soundId, (s32) actor->id);
    }
    if (actor->flags38.raw & 0x20)
    {
        AtelBindEff2On(actor, 0);
    }
    if (actor->flags38.raw & 0x40)
    {
        AtelBindEff2On(actor, 1);
    }
    if (actor->flags38.raw & 0x80)
    {
        AtelBindEff2On(actor, 2);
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
    out->characterLoad.phase = 0;
}

s32 Native_0203_ChrLoadModel_Poll(Actor *a, AtelOpState *st)
{
    s32 r = 0;
    SysVt *vt = GetCD();
    s32 chr = st->characterLoad.character;
    s32 state = st->characterLoad.phase;

    switch (state) {
    case 0:
        if (AtelGetBindMaskStatus() != 0) {
            break;
        }
        state = 1;
    case 1:
        if (vt->f8(1) != 0) {
            break;
        }
        if (TkSndReportStatus() != 0) {
            break;
        }
        if (MovieIsActive() != 0) {
            break;
        }
        Atel_SetBindMask(a->id);
    case 2:
        ChN_ReadSystemMGRPstart(chr, 0);
        state = 3;
    case 3:
        if (ChN_ReadSystemMGRPsync(chr, 0) == 1) {
            break;
        }
        Ch_DataRead(chr);
        state = 4;
    case 4:
        r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
        if (Ch_DataReadSync(chr) == 1) {
            r = 0;
        }
        break;
    }
    st->characterLoad.phase = state;
    return r;
}

int Native_0203_ChrLoadModel_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int r;

    AtelPushStackInteger(a, ctx, op->characterLoad.character); /* op was filled by Native_0203_ChrLoadModel (same opcode record) */
    r = Native_0001_SetModel(a, op, ctx);
    Atel_ClearBindMask(a->id);
    return r;
}

extern Chr *TkCh_Allocate(int id);
extern void TkCh_BindToElem(int a, Chr *b, Chr *c, int d, int e);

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
        ActorAttachment *elements = a->attachments.bindings.entries + 2;
        characterEntry = &characters[slot];
        elementEntry = &elements[slot];
        characterEntry->character = character;
        elementEntry->value = elementId;
    }
    Ch_SoundSetId(characterEntry->character, 0xF);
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
    int n;
    int m;

    AtelPopStackInteger(a, ctx);
    n = AtelPopStackInteger(a, ctx);
    m = AtelPopStackInteger(a, ctx);
    Native_0005_WorkerDetach(a, op, ctx);
    a->bindingType = ATEL_BIND_CAMERA;
    a->bindingId = m;
    MsBindCamera(a, m, n);
    if (m == 1) {
        a->flags34.w |= 0x100000;
    } else {
        a->flags34.w &= ~0x100000;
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
    float v = AtelPopStackFloat(a, ctx);

    AtelSetMoveArrivalRadius(a, a->slotIdx, v);
    return v;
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
    sptr v = AtelPopStackInteger(a, ctx);

    ATEL_TRACE(g_AtelTraceSgSetPlayer, v);
    Sg_SetPlayer((Chr *)v);
    ATEL_TRACE(g_AtelTraceSgSetPlayerDone);
    return v;
}

int Native_0012_SetPosXZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x = AtelPopStackFloat(a, ctx);

    AtelSetPos(a, 0, AtelPopStackFloat(a, ctx), x);
    return 0;
}

int Native_0013_SetPosXYZ(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float z, y, x;

    AtelGetCurCtrlWork();
    z = AtelPopStackFloat(a, ctx);
    y = AtelPopStackFloat(a, ctx);
    x = AtelPopStackFloat(a, ctx);
    AtelSetPos3d(a, 0, x, y, z);
    return 0;
}

int Native_0125_SetPosXZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x = AtelPopStackFloat(a, ctx);

    AtelSetPos(a, 1, AtelPopStackFloat(a, ctx), x);
    return 0;
}

int Native_0126_SetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);

    AtelSetPos3d(a, 1, x, y, z);
    return 0;
}

int Native_0014_MoveTargetXZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x = AtelPopStackFloat(a, ctx);

    Atel_SetLevelVectorsXZ(a, AtelPopStackFloat(a, ctx), x);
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
    Atel_SetLevelTarget(a, AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_003c_TurnToWorker(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Atel_TurnToWorker(a, AtelPopStackInteger(a, ctx));
    return 0;
}
