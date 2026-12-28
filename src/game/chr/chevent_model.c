/* tu_093 0x152420-0x1530d8: low; ~Ch (config/tu_map.tsv) */
/* ATEL script functions of the character group (0x504e to 0x506c), continuing chevent_motion.c. One part starts reads of
 * character data and motion groups and waits until they are loaded. The other sets or reads details of a character:
 * hidden model parts, texture and palette base in GS memory, motion blend and loop count, map shade, culling and
 * point lights. The work is done by the Ch_ and ChN_ functions of chr/. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/chr_event_assert.h"

int Native_5050_ChrSetMotionSeqLevelOf(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int r1;
    int r2;
    Actor *r3;
    Chr *r4;

    r1 = AtelPopStackInteger(a, ctx);
    r2 = AtelPopStackInteger(a, ctx);
    r3 = AtelGetBasicWork(r2);
    r4 = AtelGetCharHandle(r3);
    CHR_EVENT_ASSERT(r4, 960);
    if (r4 == 0) {
        return 0;
    }
    Ch_MotionSetSeqLevel(r4, r1);
    return 0;
}

int Native_5051_ChrGetMotionFrame(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 969);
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

    CHR_EVENT_ASSERT(c, 985);
    if (c == 0) {
        return 0;
    }
    if (id != -1) {
        Chr *bound = AtelGetCharHandle(AtelGetBasicWork(id));

        CHR_EVENT_ASSERT_BIND(bound, 991);
        Ch_BindToElemDirectOfs(c, bound, v, x, y, z);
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
    CHR_EVENT_ASSERT(chr, 1006);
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
    CHR_EVENT_ASSERT(chr, 1017);
    if (chr == 0) {
        return 0;
    }
    return Ch_ModelSetHide(chr, v2, v1);
}

int Native_5055_ChrGetPartHide(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    Chr *chr;

    v1 = AtelPopStackInteger(a, ctx);
    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 1025);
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
    CHR_EVENT_ASSERT(chr, 1085);
    if (chr == 0) {
        return 0;
    }
    return Ch_SetCalcNorm(chr, v1);
}

int Native_5057_ChrSetBoneUpdate(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    Chr *chr;

    v1 = AtelPopStackInteger(a, ctx);
    chr = AtelGetCharHandle(AtelGetBasicWork(AtelPopStackInteger(a, ctx)));
    CHR_EVENT_ASSERT(chr, 1095);
    if (chr == 0) {
        return 0;
    }
    return Ch_SetCalcNorm(chr, v1);
}

int Native_5058_ChrAllBoneUpdate(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Ch_AllSetCalcNorm(AtelPopStackInteger(a, ctx));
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
    CHR_EVENT_ASSERT(chr, 1114);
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
    CHR_EVENT_ASSERT(chr, 1126);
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
    CHR_EVENT_ASSERT(chr, 1135);
    if (chr == 0) {
        return 0;
    }
    return Ch_TextureSetClutBase(chr, v2, v1);
}

int Native_505c_ChrSetNextMotionBlend(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 1144);
    if (chr == 0) {
        return 0;
    }
    Ch_MotionSetNextHokan(chr, v1);
    return 0;
}

int Native_505d_ChrGetMotion(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 1152);
    if (chr == 0) {
        return 0;
    }
    return Ch_MotionGetSequence(chr);
}

float Native_505e_ChrGetSpeed(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 1162);
    if (chr == 0) {
        return 0.0f;
    }
    return Ch_GetSp(chr);
}

int Native_505f_ChrSetMotionLoop(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    int r2;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(r1, 1171);
    if (r1 == 0) {
        return 0;
    }
    Ch_MotionSetLoop(r1, r2);
    return 0;
}

int Native_5060_ChrEnableShade(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 1181);
    if (chr == 0) {
        return 0;
    }
    Ch_IdEnableShade(chr, v1);
    return 0;
}

int Native_5061_ChrReadMgrp(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    ChN_ReadSystemMGRPstart(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

void Native_5062_ChrSyncSystemMgrp(Actor *a, int *p, ScriptCtx *ctx)
{
    p[3] = 0;
    p[2] = AtelPopStackInteger(a, ctx);
    p[1] = AtelPopStackInteger(a, ctx);
    p[0] = AtelPopStackInteger(a, ctx);
}

int Native_5062_ChrSyncSystemMgrp_Poll(int a, int *p)
{
    if (p[2]) {
        p[3] = ChN_ReadSystemMGRPsync(p[0], p[1]);
    } else if (ChN_ReadSystemMGRPsync(p[0], p[1]) != 0) {
        return 0;
    }
    return ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}

s32 Native_5062_ChrSyncSystemMgrp_Result(int a, s32 *b)
{
    return b[3];
}

int Native_5063_ChrSyncSystemMgrp(Actor *a, int *p, ScriptCtx *ctx)
{
    p[3] = 0;
    p[2] = 0;
    p[1] = AtelPopStackInteger(a, ctx);
    return p[0] = AtelPopStackInteger(a, ctx);
}

int Native_5063_ChrSyncSystemMgrp_Poll(int a, int *p)
{
    if (p[2]) {
        p[3] = ChN_ReadSystemMGRPsync(p[0], p[1]);
        return ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    }
    return ChN_ReadSystemMGRPsync(p[0], p[1]) == 0;
}

s32 Native_5063_ChrSyncSystemMgrp_Result(int a, s32 *b)
{
    return b[3];
}

int Atel_ChrDataReadSyncPoll(int *p)
{
    if (p[2]) {
        p[3] = Ch_DataReadSync(p[0]);
        return ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    }
    return Ch_DataReadSync(p[0]) == 0;
}

int Native_5064_ChrDataReadSync(Actor *a, int *p, ScriptCtx *ctx)
{
    p[3] = 0;
    p[2] = AtelPopStackInteger(a, ctx);
    return p[0] = AtelPopStackInteger(a, ctx);
}

int Native_5064_ChrDataReadSync_Poll(int a, int *p)
{
    return Atel_ChrDataReadSyncPoll(p);
}

s32 Native_5064_ChrDataReadSync_Result(int a, s32 *b)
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
    return Atel_ChrDataReadSyncPoll(p);
}

s32 Native_504f_ChrDataReadSync_Result(int a, s32 *b)
{
    return b[3];
}

#ifdef FFX_TARGET_OPM
extern char g_ChrEventReadMgrpStart[], g_ChrEventReadMgrpWait[];
#endif

int Native_5065_ChrReadEventMgrp(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int id = AtelPopStackInteger(a, ctx);

    Ch_ReadEventMgrpAsync(id);
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_ChrEventReadMgrpStart, id);
#endif
    return 0;
}

int Native_5066_ChrSyncEventMgrp(Actor *a, int *p, ScriptCtx *ctx)
{
    p[3] = 0;
    return p[0] = AtelPopStackInteger(a, ctx);
}

int Native_5066_ChrSyncEventMgrp_Poll(Actor *a, int *p, ScriptCtx *ctx)
{
    if (Ch_ReadEventMgrp(p[0]) != 0) {
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_ChrEventReadMgrpWait, p[0]);
#endif
        return 0;
    }
    return 1;
}

s32 Native_5066_ChrSyncEventMgrp_Result(int a, s32 *b)
{
    return b[3];
}

int Native_5067_ChrSetDrawCull(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 1350);
    if (chr == 0) {
        return 0;
    }
    Ch_DrawSetCull(chr, v1);
    return 0;
}

int Native_5068_WaitCdIdle(void)
{
    return Ch_ReadSync(1) == 0;
}

int Native_5069_ChrSetKeepFps(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 1371);
    if (chr == 0) {
        return 0;
    }
    return Ch_SetKeepFps(chr, v1);
}

int Native_506a_ChrSetPlightEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    int r2;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(r1, 1379);
    if (r1 == 0) {
        return 0;
    }
    Ch_PLightSetEnable(r1, r2);
    return 0;
}

int Native_506b_ChrGetPlightEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 1387);
    if (chr == 0) {
        return 0;
    }
    return Ch_PLightGetEnable(chr);
}

int Native_506c_ChrSetPlightMask(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;
    int v2;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 1396);
    if (chr == 0) {
        return 0;
    }
    Ch_PLightSetEnableMask(chr, v2, v1);
    return 0;
}

int Native_504e_ChrLoad(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Ch_DataRead(AtelPopStackInteger(a, ctx));
}
