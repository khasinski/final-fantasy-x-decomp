/* tu_015 0x1106a8-0x110910: low; ~Ch (config/tu_map.tsv) */
/* Small set and get functions for the fields of a character object (Chr), next part after ch_func.c. The hide
 * functions keep separate bits for the event, the effect and the battle, so a character shows only when no side hides
 * it. The others set scale, offset, gravity mode, motion speed, an extra matrix, the motion numbers for automatic
 * movement, the speed at which it runs, shadow mode, push weight and clip distance. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ch_func_check.h"

s32 Chr_SetHideFlags(Chr *chr, int on, int mask)
{
    s32 old = (chr->hideFlags & mask) != 0;

    if (on) {
        chr->hideFlags |= mask;
    } else {
        chr->hideFlags &= ~mask;
        chr->clothState.flags |= 1L << CHR_CLOTH_SETTLE;
    }
    return old;
}

s32 Ch_SetHideEvent(Chr *chr, s32 on)
{
    CH_FUNC_CHECK(chr, 276);
    return Chr_SetHideFlags(chr, on, CHR_HIDE_EVENT);
}

s32 Ch_SetHideEffect(Chr *chr, s32 on)
{
    CH_FUNC_CHECK(chr, 281);
    return Chr_SetHideFlags(chr, on, CHR_HIDE_EFFECT);
}

s32 Ch_SetHideBattle(Chr *chr, s32 on)
{
    CH_FUNC_CHECK(chr, 286);
    return Chr_SetHideFlags(chr, on, CHR_HIDE_BATTLE);
}

s8 Ch_GetHide(Chr *chr)
{
    CH_FUNC_CHECK(chr, 291);
    return chr->hideFlags;
}

s32 Ch_GetHideEvent(Chr *chr)
{
    CH_FUNC_CHECK(chr, 296);
    return (u8)chr->hideFlags & CHR_HIDE_EVENT;
}

void Ch_SetScaleAll(Chr *chr, float v)
{
    CH_FUNC_CHECK(chr, 302);
    chr->scaleX = chr->scaleY = chr->scaleZ = v;
}

void Ch_SetScale(Chr *chr, s32 mask, float x, float y, float z)
{
    CH_FUNC_CHECK(chr, 309);
    if (mask & 1) {
        chr->scaleX = x;
    }
    if (mask & 2) {
        chr->scaleY = y;
    }
    if (mask & 4) {
        chr->scaleZ = z;
    }
}

void Ch_SetOffset(Chr *chr, float x, float y, float z)
{
    CH_FUNC_CHECK(chr, 316);
    chr->offsetX = x;
    chr->offsetY = y;
    chr->offsetZ = z;
}

float Ch_GetScaleX(Chr *chr)
{
    CH_FUNC_CHECK(chr, 321);
    return chr->scaleX;
}

float Ch_GetScaleY(Chr *chr)
{
    CH_FUNC_CHECK(chr, 322);
    return chr->scaleY;
}

float Ch_GetScaleZ(Chr *chr)
{
    CH_FUNC_CHECK(chr, 323);
    return chr->scaleZ;
}

void Ch_GetScale(Chr *chr, float *x, float *y, float *z)
{
    CH_FUNC_CHECK(chr, 326);
    if (x) {
        *x = chr->scaleX;
    }
    if (y) {
        *y = chr->scaleY;
    }
    if (z) {
        *z = chr->scaleZ;
    }
}

void Ch_SetGravMode(Chr *chr, int v)
{
    CH_FUNC_CHECK(chr, 334);
    chr->gravityMode = v;
}

s8 Ch_GetGravMode(Chr *chr)
{
    CH_FUNC_CHECK(chr, 339);
    return chr->gravityMode;
}

void Ch_SetMotionSpeed(Chr *chr, int v)
{
    CH_FUNC_CHECK(chr, 344);
    chr->motionSpeed = v;
}

s16 Ch_GetMotionSpeed(Chr *chr)
{
    CH_FUNC_CHECK(chr, 349);
    return chr->motionSpeed;
}

void Ch_SetOrgMatrix(Chr *chr, float *matrix)
{
    CH_FUNC_CHECK(chr, 354);
    chr->orgMatrix = matrix;
}

void Ch_SetOrgMatrixScale(Chr *chr, float v)
{
    CH_FUNC_CHECK(chr, 359);
    chr->orgMatrixScale = v;
}

float *Ch_GetOrgMatrix(Chr *chr)
{
    CH_FUNC_CHECK(chr, 364);
    return chr->orgMatrix;
}

void Ch_SetHiju(Chr *chr, float v)
{
    CH_FUNC_CHECK(chr, 369);
    chr->hiju = v;
}

void Ch_MotionSetMoves(Chr *chr, s32 i, s32 v)
{
    CH_FUNC_CHECK(chr, 379);
    if (v == -1) {
        chr->moves[i] = g_ChrDefaultMoves[i];
    } else {
        chr->moves[i] = v;
    }
}

float Ch_MoveSetChgRun(Chr *chr, float v)
{
    float old;

    CH_FUNC_CHECK(chr, 389);
    old = chr->runSpeed;

    if (0.0f < v) {
        chr->runSpeed = v;
    } else {
        chr->runSpeed = 18.0f;
    }
    return old;
}

s8 Ch_SetShadowMode(Chr *chr, int v)
{
    s8 old;

    CH_FUNC_CHECK(chr, 401);
    old = chr->shadowMode;

    chr->shadowMode = v;
    return old;
}

float Ch_SetWeight(Chr *chr, float v)
{
    float old;

    CH_FUNC_CHECK(chr, 409);
    old = chr->weight;

    chr->weight = v;
    return old;
}

float Ch_SetClipZ(Chr *chr, float v)
{
    float old;

    CH_FUNC_CHECK(chr, 417);
    old = chr->clipZ / 10.0f;

    chr->clipZ = v * 10.0f;
    return old;
}

s8 Ch_GetResHide(Chr *chr)
{
    CH_FUNC_CHECK(chr, 424);
    return chr->hideFlags;
}

#ifdef FFX_TARGET_OPM
void Ch_SetResHide(Chr *chr, int v)
#else
void Ch_SetResHide(Chr *chr, s8 v)
#endif
{
    CH_FUNC_CHECK(chr, 429);
    chr->hideFlags = v;
}

#ifndef FFX_PARTIAL_EE
/* Ch_MotionSetMoves restores the indexed default when the caller passes -1. */
s32 g_ChrDefaultMoves[20] PAL_DATA("chr_default_moves") = {
    0, 1, 2, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 1, 2, 3
};
#endif
