/* tu_090 0x1508a0-0x150d70: low; unk_1508A0 (config/tu_map.tsv) */
/* Script functions 5004 to 500f and 5011 of the Atel scripts, which work on the character of the calling actor. They
 * test and release its motion and set its scale, visibility, weight, ground height and body collision; 500c does
 * nothing, and the last one frees a motion group of its model. If the actor has no character, they change nothing and
 * return 0. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/chr_event_assert.h"

#ifdef FFX_TARGET_OPM
extern char g_ChrEventGravModeWarning[];
#endif

int Native_5004_ChrMotionActive(Actor *a)
{
    Chr *c = AtelGetCharHandle(a);

    CHR_EVENT_ASSERT(c, 86);
    if (c == 0) {
        return 0;
    }
    return c->vm.waitMotion != 0;
}

int Native_5005_ChrReleaseMotion(Actor *a)
{
    Chr *c = AtelGetCharHandle(a);

    CHR_EVENT_ASSERT(c, 98);
    if (!c) {
        return 0;
    }
    Ch_ResetMotion(c);
    return 0;
}

int Native_5007_ChrSetScale(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    float r2;
    float r3;
    float r4;
    int r5;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackFloat(a, ctx);
    r3 = AtelPopStackFloat(a, ctx);
    r4 = AtelPopStackFloat(a, ctx);
    r5 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(r1, 117);
    if (r1 == 0) {
        return 0;
    }
    Ch_SetScale(r1, r5, r4, r3, r2);
    return 0;
}

int Native_5006_ChrSetScaleAll(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    float r2;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackFloat(a, ctx);
    CHR_EVENT_ASSERT(r1, 125);
    if (r1 == 0) {
        return 0;
    }
    Ch_SetScaleAll(r1, r2);
    return 0;
}

int Native_5008_ChrHide(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 133);
    if (chr == 0) {
        return 0;
    }
    Ch_SetHideEvent(chr, v1);
    return 0;
}

float Native_5009_ChrSetPushWeight(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    float v = AtelPopStackFloat(a, ctx);

    CHR_EVENT_ASSERT(c, 141);
    if (c == 0) {
        return 0.0f;
    }
    return Ch_SetWeight(c, v);
}

int Native_500b_ChrSetGroundHeight(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    float r2;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackFloat(a, ctx);
    CHR_EVENT_ASSERT(r1, 148);
    if (r1 == 0) {
        return 0;
    }
    Ch_SetJimen(r1, r2);
    return 0;
}

int Native_500a_ChrSetHiju(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    float v = AtelPopStackFloat(a, ctx);

    CHR_EVENT_ASSERT(c, 157);
    if (c == 0) {
        return 0;
    }
    EE_PROTO(int (*)(), Ch_SetHiju)(c, v); /* DEBT(CAST): called unprototyped in the original (float promoted to double) */
    return 0;
}

int Native_500e_ChrSetGroundFollow(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 167);
    if (chr == 0) {
        return 0;
    }
    Ch_DisableID(chr, v1);
    return 0;
}

int Native_500c_DropArg(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);

    AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(c, 175);
    if (c == 0) {
        return 0;
    }
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_ChrEventGravModeWarning);
#endif
    return 0;
}

int Native_500f_ChrSetBodyHit(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 184);
    if (chr == 0) {
        return 0;
    }
    Ch_DisableBodyHit(chr, v1);
    return 0;
}

int Native_500d_ChrSetHideEvent(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 192);
    if (chr == 0) {
        return 0;
    }
    Ch_SetHideEvent(chr, v1);
    return 0;
}

int Native_5011_ChrDisposeSystemMgrp(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    int v = AtelPopStackInteger(a, ctx);

    CHR_EVENT_ASSERT(c, 201);
    if (c == 0) {
        return 0;
    }
    ChN_DisposeSystemMGRP(c->id, v);
    return 0;
}
