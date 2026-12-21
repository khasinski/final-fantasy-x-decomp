/* tu_093 0x152420-0x1530d8: low; ~Ch (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

int func_00152420(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int r1;
    int r2;
    Actor *r3;
    Chr *r4;

    r1 = AtelPopStackInteger(a, ctx);
    r2 = AtelPopStackInteger(a, ctx);
    r3 = AtelGetBasicWork(r2);
    r4 = AtelGetCharHandle(r3);
    if (r4 == 0) {
        return 0;
    }
    func_00105750(r4, r1);
    return 0;
}

int func_00152490(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    if (chr == 0) {
        return 0;
    }
    return Ch_MotionGetFrame(chr);
}

int Native_5052_ChrAttachDirectOffset(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    int v = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);

    if (c == 0) {
        return 0;
    }
    if (id != -1) {
        Ch_BindToElemDirectOfs(c, AtelGetCharHandle(AtelGetBasicWork(id)), v, x, y, z);
    } else {
        Ch_BindToElemDirectOfs(c, 0, 0, x, y, z);
    }
    return 0;
}

int Native_5053_ChrGetElemDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    Chr *chr;

    v1 = AtelPopStackInteger(a, ctx);
    chr = AtelGetCharHandle(AtelGetBasicWork(AtelPopStackInteger(a, ctx)));
    if (chr == 0) {
        return 0;
    }
    return Ch_ElemGetDirect(chr, v1);
}

int Native_5054_ChrSetPartHide(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    int v2;
    Chr *chr;

    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    chr = AtelGetCharHandle(a);
    if (chr == 0) {
        return 0;
    }
    return graphicCharacterInstanceSetMeshSegmentAlpha(chr, v2, v1);
}

int Native_5055_ChrGetPartHide(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    Chr *chr;

    v1 = AtelPopStackInteger(a, ctx);
    chr = AtelGetCharHandle(a);
    if (chr == 0) {
        return 0;
    }
    return Ch_ModelGetHide(chr, v1);
}

int Native_5056_ChrSetBoneUpdate(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    if (chr == 0) {
        return 0;
    }
    return Ch_SetCalcNorm(chr, v1);
}

int func_00152780(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    Chr *chr;

    v1 = AtelPopStackInteger(a, ctx);
    chr = AtelGetCharHandle(AtelGetBasicWork(AtelPopStackInteger(a, ctx)));
    if (chr == 0) {
        return 0;
    }
    return Ch_SetCalcNorm(chr, v1);
}

int Native_5058_ChrAllBoneUpdate(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    func_00107C40(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_5059_ChrSetSysMotion(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;
    int v2;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    if (chr == 0) {
        return 0;
    }
    Ch_SetSysMotion(chr, v2, v1);
    return 0;
}

int Native_505a_ChrSetClutBase(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;
    int v2;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    if (chr == 0) {
        return 0;
    }
    return Ch_TextureSetImageBase(chr, v2, v1);
}

int Native_505b_ChrSetImageBase(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;
    int v2;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    if (chr == 0) {
        return 0;
    }
    return Ch_TextureSetClutBase(chr, v2, v1);
}

int func_00152998(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    if (chr == 0) {
        return 0;
    }
    Ch_MotionSetNextHokan(chr, v1);
    return 0;
}

int func_001529F8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    if (chr == 0) {
        return 0;
    }
    return func_00105E48(chr);
}

float func_00152A30(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    if (chr == 0) {
        return 0.0f;
    }
    return Ch_GetSp(chr);
}

int func_00152A68(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    int r2;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackInteger(a, ctx);
    if (r1 == 0) {
        return 0;
    }
    Ch_MotionSetLoop(r1, r2);
    return 0;
}

int func_00152AC8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    if (chr == 0) {
        return 0;
    }
    Ch_IdEnableShade(chr, v1);
    return 0;
}

int func_00152B28(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    ChN_ReadSystemMGRPstart(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

void func_00152B88(Actor *a, int *p, ScriptCtx *ctx)
{
    p[3] = 0;
    p[2] = AtelPopStackInteger(a, ctx);
    p[1] = AtelPopStackInteger(a, ctx);
    p[0] = AtelPopStackInteger(a, ctx);
}

int func_00152BF0(int a, int *p)
{
    if (p[2]) {
        p[3] = ChN_ReadSystemMGRPsync(p[0], p[1]);
    } else if (ChN_ReadSystemMGRPsync(p[0], p[1]) != 0) {
        return 0;
    }
    return 5;
}

s32 func_00152C48(int a, s32 *b)
{
    return b[3];
}

int func_00152C50(Actor *a, int *p, ScriptCtx *ctx)
{
    p[3] = 0;
    p[2] = 0;
    p[1] = AtelPopStackInteger(a, ctx);
    return p[0] = AtelPopStackInteger(a, ctx);
}

int func_00152CB0(int a, int *p)
{
    if (p[2]) {
        p[3] = ChN_ReadSystemMGRPsync(p[0], p[1]);
        return 5;
    }
    return ChN_ReadSystemMGRPsync(p[0], p[1]) == 0;
}

s32 func_00152D00(int a, s32 *b)
{
    return b[3];
}

int func_00152D08(int *p)
{
    if (p[2]) {
        p[3] = Ch_DataReadSync(p[0]);
        return 5;
    }
    return Ch_DataReadSync(p[0]) == 0;
}

int func_00152D58(Actor *a, int *p, ScriptCtx *ctx)
{
    p[3] = 0;
    p[2] = AtelPopStackInteger(a, ctx);
    return p[0] = AtelPopStackInteger(a, ctx);
}

int func_00152DB0(int a, int *p)
{
    return func_00152D08(p);
}

s32 func_00152DD0(int a, s32 *b)
{
    return b[3];
}

int Native_504f_ChrDataReadSync(Actor *a, int *p, ScriptCtx *ctx)
{
    p[3] = 0;
    p[2] = 0;
    return p[0] = AtelPopStackInteger(a, ctx);
}

int Native_504f_ChrDataReadSync_Poll(int a, int *p)
{
    return func_00152D08(p);
}

s32 func_00152E30(int a, s32 *b)
{
    return b[3];
}

int func_00152E38(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Ch_ReadEventMgrpAsync(AtelPopStackInteger(a, ctx));
    return 0;
}

int func_00152E60(Actor *a, int *p, ScriptCtx *ctx)
{
    p[3] = 0;
    return p[0] = AtelPopStackInteger(a, ctx);
}

int func_00152E90(Actor *a, int *p, ScriptCtx *ctx)
{
    return Ch_ReadEventMgrp(p[0]) == 0;
}

s32 func_00152EB8(int a, s32 *b)
{
    return b[3];
}

int func_00152EC0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    if (chr == 0) {
        return 0;
    }
    Ch_DrawSetCull(chr, v1);
    return 0;
}

int func_00152F20(void)
{
    return Ch_ReadSync(1) == 0;
}

int func_00152F40(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    if (chr == 0) {
        return 0;
    }
    return Ch_SetKeepFps(chr, v1);
}

int func_00152FA0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    int r2;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackInteger(a, ctx);
    if (r1 == 0) {
        return 0;
    }
    Ch_PLightSetEnable(r1, r2);
    return 0;
}

int func_00153000(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    if (chr == 0) {
        return 0;
    }
    return Ch_PLightGetEnable(chr);
}

int func_00153038(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;
    int v2;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    if (chr == 0) {
        return 0;
    }
    Ch_PLightSetEnableMask(chr, v2, v1);
    return 0;
}

int func_001530B0(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Ch_DataRead(AtelPopStackInteger(a, ctx));
}
