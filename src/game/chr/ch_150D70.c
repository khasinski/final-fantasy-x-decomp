/* tu_091 0x150d70-0x152308: low; ~Ch (config/tu_map.tsv) */
/* ATEL script functions of the character group (0x5013 to 0x5049). They play motions and sequences and wait for their
 * end, set shade, transparency, offset, gravity mode, shadow and motion speed, attach a character to a bone of
 * another one, and return bone positions and the map surface below. Most act on the character of the calling script,
 * some on an actor given by its id. Four of them free motion groups and character data. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/chr_event_assert.h"

int Native_5013_ChrSetFieldMode(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    int r2;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(r1, 220);
    if (r1 == 0) {
        return 0;
    }
    Ch_SetFieldMode(r1, r2);
    Ch_SetMotionType(r1, r2);
    return 0;
}

int Native_5014_ChrSetShade(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    int n = AtelPopStackInteger(a, ctx);
    float v = AtelPopStackFloat(a, ctx);

    CHR_EVENT_ASSERT(c, 230);
    if (c == 0) {
        return 0;
    }
    Ch_SetShade(c, v, n);
    return 0;
}

int Native_5015_ChrSetShadeColor(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    int n = AtelPopStackInteger(a, ctx);
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);

    CHR_EVENT_ASSERT(c, 241);
    if (c == 0) {
        return 0;
    }
    Ch_SetShadeCol(c, x, y, z, n);
    return 0;
}

int Native_5016_ChrSetOffset(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    float r2;
    float r3;
    float r4;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackFloat(a, ctx);
    r3 = AtelPopStackFloat(a, ctx);
    r4 = AtelPopStackFloat(a, ctx);
    CHR_EVENT_ASSERT(r1, 252);
    if (r1 == 0) {
        return 0;
    }
    Ch_SetOffset(r1, r4, r3, r2);
    return 0;
}

int Native_5017_chSetGravMode(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    int r2;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(r1, 263);
    if (r1 == 0) {
        return 0;
    }
    Ch_SetGravMode(r1, r2);
    return 0;
}

int Native_5018_ChrSetMotionSpeed(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    int r2;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(r1, 273);
    if (r1 == 0) {
        return 0;
    }
    Ch_SetMotionSpeed(r1, r2);
    return 0;
}

int Native_5019_ChrPlayMotionMarks(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_ChrPlayMotionByMode(a, c, 0, 0);
    return 0;
}

int Native_501a_ChrPlayMotion(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_ChrPlayMotionByMode(a, c, 1, 0);
    return 0;
}

int Native_501b_ChrSetSequence(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_ChrSetSequence(a, ctx, 0);
    return 0;
}

int Native_501d_ChrSetSequence(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_ChrSetSequence(a, ctx, 0);
    return 0;
}

void Native_501e_ChrWaitMotion(void) {
}

int Native_501e_ChrWaitMotion_Poll(Actor *a)
{
    Chr *c = AtelGetCharHandle(a);

    CHR_EVENT_ASSERT(c, 354);
    if (c == 0) {
        return 0;
    }
    return c->vm.waitMotion ? 0 : ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}

int Native_501f_ChrMotionActive(Actor *a)
{
    Chr *c = AtelGetCharHandle(a);

    CHR_EVENT_ASSERT(c, 369);
    if (c == 0) {
        return 0;
    }
    return c->vm.waitMotion != 0;
}

int Native_5020_ChrReleaseMotion2(Actor *a)
{
    Chr *c = AtelGetCharHandle(a);

    CHR_EVENT_ASSERT(c, 379);
    if (!c) {
        return 0;
    }
    Ch_ResetMotion(c);
    return 0;
}

int Native_5021_ChrSetMotionSpeed(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    int r2;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(r1, 389);
    if (r1 == 0) {
        return 0;
    }
    Ch_SetMotionSpeed(r1, r2);
    return 0;
}

int Native_5022_ChrSetMotionSeqLevel(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    int r2;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(r1, 399);
    if (r1 == 0) {
        return 0;
    }
    Ch_MotionSetSeqLevel(r1, r2);
    return 0;
}

int Native_5023_NoOp(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);

    AtelPopStackInteger(a, ctx);
    if (c == 0) {
        CHR_EVENT_ASSERT(c, 409);
        return 0;
    }
    return 0;
}

int Native_5024_NoOp(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);

    AtelPopStackInteger(a, ctx);
    if (c == 0) {
        CHR_EVENT_ASSERT(c, 419);
        return 0;
    }
    return 0;
}

int Native_5025_ChrSetAutoMotion(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;
    int v2;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 430);
    if (chr == 0) {
        return 0;
    }
    Ch_MotionSetMoves(chr, v2, v1);
    return 0;
}

int Native_5026_ChrGetElemPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    AtelVarRef z;
    AtelVarRef y;
    AtelVarRef x;
    int bone;
    int id;
    Chr *c;
    Vec4 out;

    z.id = AtelPopStackInteger(a, ctx);
    y.id = AtelPopStackInteger(a, ctx);
    x.id = AtelPopStackInteger(a, ctx);
    bone = AtelPopStackInteger(a, ctx);
    id = AtelPopStackInteger(a, ctx);
    x.real = AtelGetRealVarAdrs(a, x.id);
    y.real = AtelGetRealVarAdrs(a, y.id);
    z.real = AtelGetRealVarAdrs(a, z.id);
    c = AtelGetCharHandle(AtelGetBasicWork(id));
    CHR_EVENT_ASSERT(c, 453);
    if (c == 0) {
        return 0;
    }
    Ch_ElemGetPos(c, bone, 0, &out);
    if (x.real != 0) {
        *x.real = out.x;
    }
    if (y.real != 0) {
        *y.real = out.y;
    }
    if (z.real != 0) {
        *z.real = out.z;
    }
    return 0;
}

int Native_5027_ChrElemPosOffset(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    AtelVarRef z;
    AtelVarRef y;
    AtelVarRef x;
    float fz;
    float fy;
    float fx;
    int bone;
    int id;
    Chr *c;
    Vec4 out;
    Vec4 in;

    z.id = AtelPopStackInteger(a, ctx);
    y.id = AtelPopStackInteger(a, ctx);
    x.id = AtelPopStackInteger(a, ctx);
    fz = AtelPopStackFloat(a, ctx);
    fy = AtelPopStackFloat(a, ctx);
    fx = AtelPopStackFloat(a, ctx);
    bone = AtelPopStackInteger(a, ctx);
    id = AtelPopStackInteger(a, ctx);
    x.real = AtelGetRealVarAdrs(a, x.id);
    y.real = AtelGetRealVarAdrs(a, y.id);
    z.real = AtelGetRealVarAdrs(a, z.id);
    c = AtelGetCharHandle(AtelGetBasicWork(id));
    CHR_EVENT_ASSERT(c, 481);
    if (c == 0) {
        return 0;
    }
    in.x = fx;
    in.y = fy;
    in.z = fz;
    in.w = 1.0f;
    Ch_ElemGetPos(c, bone, &in, &out);
    if (x.real != 0) {
        *x.real = out.x;
    }
    if (y.real != 0) {
        *y.real = out.y;
    }
    if (z.real != 0) {
        *z.real = out.z;
    }
    return 0;
}

float Native_5028_ChrSetChgRun(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    float v = AtelPopStackFloat(a, ctx);

    CHR_EVENT_ASSERT(c, 499);
    if (c == 0) {
        return 0.0f;
    }
    return Ch_MoveSetChgRun(c, v);
}

int Native_5029_ChrSetShadowMode(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    int v = AtelPopStackInteger(a, ctx);

    CHR_EVENT_ASSERT(c, 508);
    if (c == 0) {
        return 0;
    }
    return Ch_SetShadowMode(c, v);
}

int Native_502a_ChrSetDistanceCull(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 517);
    if (chr == 0) {
        return 0;
    }
    return Ch_EnClip(chr, v1);
}

int Native_502b_NoOp(Actor *a) {
    Chr *c = AtelGetCharHandle(a);

    if (c == 0) {
        CHR_EVENT_ASSERT(c, 525);
        return 0;
    }
    return 0;
}

int Native_502c_ChrAttachDirect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    int v = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);

    CHR_EVENT_ASSERT(c, 558);
    if (c == 0) {
        return 0;
    }
    if (id != -1) {
        Chr *bound = AtelGetCharHandle(AtelGetBasicWork(id));

        CHR_EVENT_ASSERT_BIND(bound, 562);
        Ch_BindToElemDirect(c, bound, v);
    } else {
        Ch_BindToElemDirect(c, 0, 0);
    }
    return 0;
}

int Native_502d_ChrAttach(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    int v = AtelPopStackInteger(a, ctx);
    int id = AtelPopStackInteger(a, ctx);

    CHR_EVENT_ASSERT(c, 576);
    if (c == 0) {
        return 0;
    }
    if (id != -1) {
        Chr *bound = AtelGetCharHandle(AtelGetBasicWork(id));

        CHR_EVENT_ASSERT_BIND(bound, 580);
        Ch_BindToElem(c, bound, v);
    } else {
        Ch_BindToElem(c, 0, 0);
    }
    return 0;
}

int Native_502e_ChrGetMapId(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 593);
    if (chr == 0) {
        return 0;
    }
    return Ch_IdGetMap(chr);
}

int Native_502f_ChrMapIdOf(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(AtelGetBasicWork(AtelPopStackInteger(a, ctx)));
    CHR_EVENT_ASSERT(chr, 601);
    if (chr == 0) {
        return 0;
    }
    return Ch_IdGetMap(chr);
}

int Native_5030_ChrGetSoundId(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 609);
    if (chr == 0) {
        return 0;
    }
    return Ch_IdGetSound(chr);
}

int Native_5031_ChrSoundIdOf(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(AtelGetBasicWork(AtelPopStackInteger(a, ctx)));
    CHR_EVENT_ASSERT(chr, 617);
    if (chr == 0) {
        return 0;
    }
    return Ch_IdGetSound(chr);
}

int Native_5032_ChrPlayDefaultMotion(Actor *a)
{
    Chr *c = AtelGetCharHandle(a);

    CHR_EVENT_ASSERT(c, 625);
    if (!c) {
        return 0;
    }
    Ch_MotionCancel(c);
    return 0;
}

int Native_5033_ChrFadeAlpha(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    int n = AtelPopStackInteger(a, ctx);
    float v = AtelPopStackFloat(a, ctx);

    CHR_EVENT_ASSERT(c, 636);
    if (c == 0) {
        return 0;
    }
    Ch_SetTransparent(c, v, n);
    return 0;
}

int Native_5034_ChrSetMotionBlend(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 646);
    if (chr == 0) {
        return 0;
    }
    Ch_MotionSetHokan(chr, v1);
    return 0;
}

int Native_5035_ChrGetSeqFrame(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 655);
    if (chr == 0) {
        return 0;
    }
    return Ch_GetSeqFrame(chr);
}

int Ch_OptposGet_(Actor *actor, void *op, ScriptCtx *sc, int mode)
{
    int bone = 0;
    AtelVarRef z;
    AtelVarRef y;
    AtelVarRef x;
    int id;
    Chr *c;
    ChrVector pos;

    z.id = AtelPopStackInteger(actor, sc);
    y.id = AtelPopStackInteger(actor, sc);
    x.id = AtelPopStackInteger(actor, sc);
    if (mode == 0) {
        bone = AtelPopStackInteger(actor, sc);
    }
    id = AtelPopStackInteger(actor, sc);
    x.real = AtelGetRealVarAdrs(actor, x.id);
    y.real = AtelGetRealVarAdrs(actor, y.id);
    z.real = AtelGetRealVarAdrs(actor, z.id);
    c = AtelGetCharHandle(AtelGetBasicWork(id));
    CHR_EVENT_ASSERT(c, 680);
    if (c == 0) {
        return 0;
    }
    switch (mode) {
    case 0:
        Ch_OptposGet(c, bone, &pos);
        break;
    case 1:
        Ch_OptposGet(c, 0, &pos);
        break;
    case 2:
        pos = c->cameraRef;
        break;
    }
    if (x.real != 0) {
        *x.real = pos.x;
    }
    if (y.real != 0) {
        *y.real = pos.y;
    }
    if (z.real != 0) {
        *z.real = pos.z;
    }
    return 0;
}

int Native_5036_ChrGetOptPos(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Ch_OptposGet_(a, b, c, 0);
    return 0;
}

int Native_5037_ChrGetOptPos0(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Ch_OptposGet_(a, b, c, 1);
    return 0;
}

int Native_5038_ChrCamRefPos(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Ch_OptposGet_(a, b, c, 2);
    return 0;
}

float Native_5039_ChrSetHitRadiusScale(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    float v = AtelPopStackFloat(a, ctx);

    CHR_EVENT_ASSERT(c, 722);
    if (c == 0) {
        return 0.0f;
    }
    return Ch_SetThickness(c, v);
}

float Native_503a_ChrSetClipZ(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    float v = AtelPopStackFloat(a, ctx);

    CHR_EVENT_ASSERT(c, 731);
    if (c == 0) {
        return 0.0f;
    }
    return Ch_SetClipZ(c, v);
}

int Native_503b_ChrDisposeSystemMgrp(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;
    int v2;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 741);
    if (chr == 0) {
        return 0;
    }
    ChN_DisposeSystemMGRP(v2, v1);
    return 0;
}

int Native_503c_ChrDisposeMgrp(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Ch_DisposeMGRP(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_503d_ChrDisposeData(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    ChN_DataDispose(AtelPopStackInteger(a, ctx), 1);
    return 0;
}

int Native_503e_ChrDisposeData(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    ChN_DataDispose(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_503f_ChrSetSequence(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    Chr *chr;

    v1 = AtelPopStackInteger(a, ctx);
    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 781);
    if (chr == 0) {
        return 0;
    }
    Ch_SetSequence(chr, v1);
    return 0;
}

int Native_5040_ChrSetSequence(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    Chr *chr;

    v1 = AtelPopStackInteger(a, ctx);
    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 792);
    if (chr == 0) {
        return 0;
    }
    Ch_SetSequence(chr, v1);
    return 0;
}

int Atel_ChrPlayMotionByMode(Actor *actor, ScriptCtx *sc, int mode, int other)
{
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;
    Chr *c;

    v1 = AtelPopStackInteger(actor, sc);
    v2 = AtelPopStackInteger(actor, sc);
    v3 = AtelPopStackInteger(actor, sc);
    v4 = AtelPopStackInteger(actor, sc);
    v5 = AtelPopStackInteger(actor, sc);
    if (other) {
        c = AtelGetCharHandle(AtelGetBasicWork(AtelPopStackInteger(actor, sc)));
    } else {
        c = AtelGetCharHandle(actor);
    }
    CHR_EVENT_ASSERT(c, 813);
    if (c == 0) {
        return 0;
    }
    switch (mode) {
    case 0:
        Chr_PlayMotionMarks(c, v5, v4, v3, v2, v1);
        break;
    case 1:
        Ch_MotionSetLow2(c, v5, v4, v3, v2, v1);
        break;
    case 2:
        Chr_PlayMotionInclEnd(c, v5, v4, v3, v2, v1);
        break;
    }
    return 0;
}

int Native_5041_ChrPlayMotionMarks(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_ChrPlayMotionByMode(a, c, 0, 0);
    return 0;
}

int Native_5042_ChrPlayMotion2(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_ChrPlayMotionByMode(a, c, 1, 0);
    return 0;
}

int Native_5043_ChrPlayMarksOf(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_ChrPlayMotionByMode(a, c, 0, 1);
    return 0;
}

int Native_5044_ChrPlayMotionOf(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_ChrPlayMotionByMode(a, c, 1, 1);
    return 0;
}

int Native_5045_ChrPlayMarksOf(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_ChrPlayMotionByMode(a, c, 0, 1);
    return 0;
}

int Native_5046_ChrPlayMotionOf(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_ChrPlayMotionByMode(a, c, 1, 1);
    return 0;
}

int Atel_ChrSetSequence(Actor *a, ScriptCtx *ctx, int other)
{
    int v = AtelPopStackInteger(a, ctx);
    Chr *c;

    if (other) {
        a = AtelGetBasicWork(AtelPopStackInteger(a, ctx));
    }
    c = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(c, 866);
    if (c == 0) {
        return 0;
    }
    Ch_SetSequence(c, v);
    return 0;
}

int Native_5047_ChrSetSequenceOf(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_ChrSetSequence(a, ctx, 1);
    return 0;
}

int Native_5048_ChrSetSequenceOf(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_ChrSetSequence(a, ctx, 1);
    return 0;
}

void Native_5049_ChrWaitMotionOf(Actor *a, Chr **work, ScriptCtx *ctx)
{
    *work = AtelGetCharHandle(AtelGetBasicWork(AtelPopStackInteger(a, ctx)));
}

int Native_5049_ChrWaitMotionOf_Poll(Actor *a, Chr **work)
{
    Chr *c = *work;

    CHR_EVENT_ASSERT(c, 897);
    if (c == 0) {
        return 0;
    }
    return c->vm.waitMotion ? 0 : ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}
