/* tu_050 0x12af80-0x12b4f0: low; unk_12AF80 (config/tu_map.tsv) */
/* Atel script functions of table 0, which the script interpreter calls by opcode. They read the yaw, pitch and roll
 * of an actor or of another worker, and set them after stopping a turn that is running. A new yaw goes to the bound
 * chr character at once; all three angles also go to a bound map group or map object. The others set the move
 * acceleration and the interaction half height, and tell whether a message window has shown its text or is closed. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

float Native_0204_SetInteractionHalfHeight(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return st->interactionHalfHeight = AtelPopStackFloat(a, ctx);
}

int Native_008f_MsgIsReady(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int id = AtelPopStackInteger(a, ctx);
    int r;

    switch (AtelGetMesWinWork(id)->status) {
    case 0:
    case 3:
    case 4:
        return 1;
    case 2:
        r = TOGetMessageStatus(id);
        if (r == 3) {
            return 1;
        }
    }
    return 0;
}

float Native_0091_GetYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(a)->pose.rotation.yaw;
}

float Native_0090_GetMoveYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(a)->moveYaw;
}

float Native_0174_GetRotPitch(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(a)->pose.rotation.pitch;
}

float Native_0181_GetRotRoll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(a)->pose.rotation.roll;
}

float Native_0173_GetMovePitch(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(a)->movePitch;
}

float Native_0093_GetWorkerYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Native_0091_GetYaw(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), op, ctx);
}

float Native_0092_GetMoveYawOf(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Native_0090_GetMoveYaw(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), op, ctx);
}

float Native_0176_GetRotPitchOf(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Native_0174_GetRotPitch(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), op, ctx);
}

float Native_0182_GetRotRollOf(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Native_0181_GetRotRoll(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), op, ctx);
}

float Native_0175_GetMovePitchOf(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Native_0173_GetMovePitch(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), op, ctx);
}

float Native_0094_MoveSetAcceleration(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    AtelSetCurMoveAcceleration(a, v);
    return v;
}

float Native_0095_SetYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    float v;

    Script_StopTurn(a, -1);
    v = Math_WrapAngle(AtelPopStackFloat(a, ctx));
    st->moveYaw = v;
    st->pose.rotation.yaw = v;
    AtelSetMoveHokanMode(a, 0);
    switch (a->bindingType) {
    case ATEL_BIND_CHARACTER:
        if (a->character != 0) {
            Ch_SetDirF(a->character, st->moveYaw);
            Ch_SetRot(a->character, st->moveYaw);
        }
        break;
    case ATEL_BIND_GROUP:
    case ATEL_BIND_DOBJ:
        AtelSetBindObject(a);
        break;
    }
    return v;
}

float Native_0096_SetPitch(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    float v;

    Script_StopTurn(a, -1);
    v = Math_WrapAngle(AtelPopStackFloat(a, ctx));
    st->movePitch = v;
    st->pose.rotation.pitch = v;
    switch (a->bindingType) {
    case ATEL_BIND_GROUP:
    case ATEL_BIND_DOBJ:
        AtelSetBindObject(a);
        break;
    }
    return v;
}

float Native_0183_StopTurnSetRotRoll(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    float v;

    Script_StopTurn(a, -1);
    v = Math_WrapAngle(AtelPopStackFloat(a, ctx));
    st->pose.rotation.roll = v;
    AtelSetMoveHokanMode(a, 0);
    switch (a->bindingType) {
    case ATEL_BIND_CHARACTER:
        break;
    case ATEL_BIND_GROUP:
    case ATEL_BIND_DOBJ:
        AtelSetBindObject(a);
        break;
    }
    return v;
}
