/* tu_138 0x18d0f8-0x18d7f8: medium; unk_18D0F8 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_image.h"

s32 func_0018D0F8(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    s32 temp_18;
    s32 temp_2;

    temp_18 = AtelPopStackInteger(arg0, arg2);
    temp_2 = AtelPopStackInteger(arg0, arg2);
    TkSetMapGroupDrawStatus(temp_2, temp_18);
    return temp_2;
}

s32 func_0018D158(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    s32 temp_2;

    temp_2 = AtelPopStackInteger(arg0, arg2);
    if (temp_2 != 0) {
        yiRenderEnable(0x10);
    } else {
        yiRenderDisable(0x10);
    }
    return temp_2;
}

s32 func_0018D1A8(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    s32 temp_18;
    s32 temp_2;

    temp_18 = AtelPopStackInteger(arg0, arg2);
    temp_2 = AtelPopStackInteger(arg0, arg2);
    if (temp_18 != 0) {
        pppFpIDon(temp_2 & 0xFFFF);
    } else {
        pppFpIDoff(temp_2 & 0xFFFF);
    }
    return temp_18;
}

s32 func_0018D218(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    s32 temp_18;
    s32 temp_2;

    temp_18 = AtelPopStackInteger(arg0, arg2);
    temp_2 = AtelPopStackInteger(arg0, arg2);
    if (temp_18 != 0) {
        pppFpIDdispOn(temp_2 & 0xFFFF);
    } else {
        pppFpIDdispOff(temp_2 & 0xFFFF);
    }
    return temp_18;
}

s32 func_0018D288(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    func_00269B08(AtelPopStackInteger(arg0, arg2) & 0xFFFF);
    return 1;
}

void func_0018D2B0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int wait = AtelPopStackInteger(a, ctx);
    int effect = AtelPopStackInteger(a, ctx);

    op->particle.effect.value = effect;
    op->particle.wait = wait;
}

int func_0018D310(Actor *a, AtelOpState *op) {
    int ret = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    switch (func_00269BA8(op->particle.effect.id)) {
    case FP_STATE_INACTIVE:
        break;
    case FP_STATE_ACTIVE:
        ret = 0;
        break;
    case FP_STATE_STOPPING:
        if (op->particle.wait != 0) {
            ret = 0;
        }
        break;
    }
    return ret;
}

void func_0018D388(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    AtelPushStackInteger(a, ctx, 1);
    func_0018D2B0(a, op, ctx);
}

int func_0018D3D8(Actor *a, AtelOpState *op) {
    return func_0018D310(a, op);
}

void func_0018D3F8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    func_0014D800(AtelPopStackInteger(a, ctx));
}

int Native_8006_MapJumpToEntrance_Poll(Actor *a, AtelOpState *op) {
    return 1;
}

int func_0018D420(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    func_00269E50();
    return 1;
}

int func_0018D440(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    func_00269EC0();
    return 1;
}

int func_0018D460(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1;

    n1 = AtelPopStackInteger(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    AtelBindFp(a, n0, n1);
    return 1;
}

int func_0018D4C0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    int id = AtelPopStackFloat(a, ctx);

    func_002EF240(D_0056D378, id, x, y, z);
    func_0014A650(a, id, x, y, z);
    return 1;
}

int func_0018D5B8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    func_0014A730(a, v >= 0 ? v : 0);
    return 1;
}

int Native_800c_FpSetDisp(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;

    func_00269B68(on);
    return on;
}

int Native_800e_MapPartGetCount(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_0019BC08();
}

int func_0018D658(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    func_0019BC38(AtelPopStackInteger(a, ctx));
    return 1;
}

int func_0018D680(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    func_0019BCA8(AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_8011_MapPartSetOffset(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0, n1, n2;

    n2 = AtelPopStackInteger(a, ctx);
    n1 = AtelPopStackInteger(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    func_0019BD10(n0, n1, n2);
    return 1;
}

int func_0018D720(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_0019BD88(AtelPopStackInteger(a, ctx));
}

int func_0018D748(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_0019BDF0(AtelPopStackInteger(a, ctx));
}

int func_0018D770(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n0;
    float f0;

    f0 = AtelPopStackFloat(a, ctx);
    n0 = AtelPopStackInteger(a, ctx);
    func_0019BE58(n0, f0);
    return 1;
}

float func_0018D7D0(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return func_0019BEC0(AtelPopStackInteger(a, ctx));
}
