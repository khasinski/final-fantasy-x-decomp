/* tu_046 0x126d68-0x127970: low; ~Atel (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/atel_misc_ext.h"

Chr *TkCh_Allocate2(int id, int v);

s32 Native_0007_ChrDetachModel(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    AtelBindElemOff(a, v);
    return 1;
}

s32 func_00126DA0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 _cond;
    s32 temp_20;
    s32 var_17;
    s32 var_6;
    u16 temp_5;
    u8 temp_3;

    temp_20 = AtelPopStackInteger(a, ctx);
    temp_3 = a->bindingType;
    switch (temp_3) {
    case 0:
    case 3:
        break;
    case 4:
    case 5:
        AtelSetBindObject(a);
        break;
    case 1:
        if (a->character != 0) {
            for (var_17 = 0; var_17 < 2; var_17++) {
                AtelPushStackInteger(a, ctx, var_17);
                Native_0007_ChrDetachModel(a, op, ctx);
            }
            TkCh_Dispose(a->character);
            a->flags38.raw &= ~0x10;
            if (temp_20 != 0) {
                ChN_DataDispose((s32) a->bindingId, 0);
                temp_5 = a->bindingId;
                func_002EF240(D_0056A420, temp_5, temp_5);
            }
            a->character = 0;
        }
        break;
    case 2:
        MsBindOffCamera(a);
        break;
    }
    a->bindingType = ATEL_BIND_NONE;
    a->bindingId = 0;
    return 0;
}

int func_00126EC8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 0);
    return func_00126DA0(a, op, ctx);
}

s32 func_00126F20(Actor *actor, AtelOpState *op, ScriptCtx *script)
{
    ActorState *state;
    Chr *chr;
    EvGameState *game;
    s32 resource;

    game = AtelGetCurCtrlWork();
    state = AtelGetPosWorkAdrs(actor);
    func_00126EC8(actor, op, script);
    resource = AtelPopStackInteger(actor, script);
    actor->character = TkCh_Allocate2(resource, actor->id);
    TkChSetBattleChrNum(actor);
    Ch_SoundSetId(actor->character, actor->config.bytes.soundId);
    Ch_SetDirF(actor->character, state->moveYaw);
    Ch_SetRot(actor->character, state->moveYaw);
    actor->bindingId = (u16) resource;
    actor->bindingType = ATEL_BIND_CHARACTER;
    AtelSetPos3d(actor, 0, state->x, state->y, state->z);
    if (game->controllerId == 0)
    {
        if (actor->bindingType == ATEL_BIND_CHARACTER)
        {
            chr = actor->character;
            if (chr != 0)
            {
                Ch_SoundSetId(chr, actor->config.bytes.soundId);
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

s32 func_00127088(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return func_00126F20(a, op, ctx);
}

void func_001270A8(Actor *a, AtelOpState *out, ScriptCtx *ctx)
{
    out->characterLoad.character = AtelPopStackInteger(a, ctx);
    out->characterLoad.phase = 0;
}

s32 MsVoiceStanby(Actor *a, AtelOpState *st)
{
    s32 r = 0;
    SysVt *vt = GetCD();
    s32 chr = st->characterLoad.character;
    s32 state = st->characterLoad.phase;

    switch (state) {
    case 0:
        if (func_00138638() != 0) {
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
        if (func_0015A550() != 0) {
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
        r = 5;
        if (Ch_DataReadSync(chr) == 1) {
            r = 0;
        }
        break;
    }
    st->characterLoad.phase = state;
    return r;
}

int func_001271F8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int r;

    AtelPushStackInteger(a, ctx, op->characterLoad.character); /* op was filled by func_001270A8 (same opcode record) */
    r = func_00126F20(a, op, ctx);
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
        a->attachmentMask |= 1 << slot;
        a->attachments.modelIds[slot] = modelId;
    }
    return 1;
}

int func_001273D8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int n;
    int m;

    AtelPopStackInteger(a, ctx);
    n = AtelPopStackInteger(a, ctx);
    m = AtelPopStackInteger(a, ctx);
    func_00126EC8(a, op, ctx);
    a->bindingType = ATEL_BIND_CAMERA;
    a->bindingId = m;
    MsBindCamera(a, m, n);
    if (m == 1) {
        a->flags34.w |= 0x100000;
    } else {
        a->flags34.w &= ~0x100000;
    }
    AtelPushStackInteger(a, ctx, 2);
    func_0012ACA0(a, op, ctx);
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

s32 func_00127538(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    a->bindingId = AtelPopStackInteger(a, ctx);
    a->bindingType = ATEL_BIND_DOBJ;
    return 0;
}

s32 Native_0008_NoOp(void)
{
    return 0;
}

float func_00127578(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float v = AtelPopStackFloat(a, ctx);

    func_0013B3F8(a, a->slotIdx, v);
    return v;
}

Chr *Native_0009_ChrGetHandle(Actor *a)
{
    return AtelGetCharHandle(a);
}

typedef union ChrContactWord {
    float value;
    u8 bytes[4];
    u16 halves[2];
} ChrContactWord;

u8 func_001275E0(Chr *chr)
{
    ChrContactWord z;
    z.value = chr->triangle[1][2];
    return z.bytes[2];
}

u16 func_001275E8(Chr *chr)
{
    ChrContactWord z;
    z.value = chr->triangle[1][2];
    return z.halves[0];
}

int func_001275F0(Actor *a)
{
    return AtelGetActorType(a->id);
}

s32 Native_000c_SgSetPlayer(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    s32 v = AtelPopStackInteger(a, ctx);

    Sg_SetPlayer((Chr *)v);
    return v;
}

int Native_0012_SetPosXZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x = AtelPopStackFloat(a, ctx);

    AtelSetPos(a, 0, AtelPopStackFloat(a, ctx), x);
    return 0;
}

int func_001276B0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float z, y, x;

    AtelGetCurCtrlWork();
    z = AtelPopStackFloat(a, ctx);
    y = AtelPopStackFloat(a, ctx);
    x = AtelPopStackFloat(a, ctx);
    AtelSetPos3d(a, 0, x, y, z);
    return 0;
}

int func_00127738(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float x = AtelPopStackFloat(a, ctx);

    AtelSetPos(a, 1, AtelPopStackFloat(a, ctx), x);
    return 0;
}

int func_001277A0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int func_00127880(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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
