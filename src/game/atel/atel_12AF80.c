/* tu_050 0x12af80-0x12b4f0: low; unk_12AF80 (config/tu_map.tsv) */
/* Field-script opcode handlers (module name unknown; no source-file string found). See ffx/w1.h. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

float func_0012AF80(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    ActorState *st = AtelGetPosWorkAdrs(a);

    return st->interactionHalfHeight = AtelPopStackFloat(a, ctx);
}

int func_0012AFD0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

float func_0012B078(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(a)->moveYaw;
}

float func_0012B098(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(a)->pose.rotation.pitch;
}

float func_0012B0B8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(a)->pose.rotation.roll;
}

float func_0012B0D8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetPosWorkAdrs(a)->movePitch;
}

float Native_0093_GetWorkerYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Native_0091_GetYaw(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), op, ctx);
}

float func_0012B148(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_0012B078(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), op, ctx);
}

float func_0012B198(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_0012B098(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), op, ctx);
}

float func_0012B1E8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_0012B0B8(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), op, ctx);
}

float func_0012B238(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_0012B0D8(AtelGetBasicWork(AtelPopStackInteger(a, ctx)), op, ctx);
}

float func_0012B288(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float v = AtelPopStackFloat(a, ctx);

    func_0013B4A0(a, v);
    return v;
}

float func_0012B2D0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

float func_0012B3A8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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

float func_0012B440(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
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
