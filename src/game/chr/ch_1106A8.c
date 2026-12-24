/* tu_015 0x1106a8-0x110910: low; ~Ch (config/tu_map.tsv) */
/* Small set and get functions for the fields of a character object (Chr), next part after ch_110158.c. The hide
 * functions keep separate bits for the event, the effect and the battle, so a character shows only when no side hides
 * it. The others set scale, offset, gravity mode, motion speed, an extra matrix, the motion numbers for automatic
 * movement, the speed at which it runs, shadow mode, push weight and clip distance. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

s32 Chr_SetHideFlags(Chr *chr, int on, int mask)
{
    s32 old = (chr->hideFlags & mask) != 0;

    if (on) {
        chr->hideFlags |= mask;
    } else {
        chr->hideFlags &= ~mask;
        chr->u828.flags2 |= 1L << 34;
    }
    return old;
}

s32 Ch_SetHideEvent(Chr *a, s32 b)
{
    return Chr_SetHideFlags(a, b, 1);
}

s32 Ch_SetHideEffect(Chr *a, s32 b)
{
    return Chr_SetHideFlags(a, b, 2);
}

s32 Ch_SetHideBattle(Chr *a, s32 b)
{
    return Chr_SetHideFlags(a, b, 0x10);
}

s8 Ch_GetHide(Chr *chr)
{
    return chr->hideFlags;
}

s32 Ch_GetHideEvent(Chr *chr)
{
    return (u8)chr->hideFlags & 1;
}

void Ch_SetScaleAll(Chr *chr, float v)
{
    chr->scaleX = chr->scaleY = chr->scaleZ = v;
}

void Ch_SetScale(Chr *chr, s32 mask, float x, float y, float z)
{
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
    chr->offsetX = x;
    chr->offsetY = y;
    chr->offsetZ = z;
}

float Ch_GetScaleX(Chr *chr)
{
    return chr->scaleX;
}

float Ch_GetScaleY(Chr *chr)
{
    return chr->scaleY;
}

float Ch_GetScaleZ(Chr *chr)
{
    return chr->scaleZ;
}

void Ch_GetScale(Chr *chr, float *x, float *y, float *z)
{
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
    chr->gravityMode = v;
}

s8 Ch_GetGravMode(Chr *chr)
{
    return chr->gravityMode;
}

void Ch_SetMotionSpeed(Chr *chr, int v)
{
    chr->motionSpeed = v;
}

s16 Ch_GetMotionSpeed(Chr *chr)
{
    return chr->motionSpeed;
}

void Ch_SetOrgMatrix(Chr *chr, float *matrix)
{
    chr->orgMatrix = matrix;
}

void Ch_SetOrgMatrixScale(Chr *chr, float v)
{
    chr->orgMatrixScale = v;
}

float *Ch_GetOrgMatrix(Chr *chr)
{
    return chr->orgMatrix;
}

void Ch_SetHiju(Chr *chr, float v)
{
    chr->hiju = v;
}

void Ch_MotionSetMoves(Chr *chr, s32 i, s32 v)
{
    if (v == -1) {
        chr->moves[i] = g_ChrDefaultMoves[i];
    } else {
        chr->moves[i] = v;
    }
}

float Ch_MoveSetChgRun(Chr *chr, float v)
{
    float old = chr->runSpeed;

    if (0.0f < v) {
        chr->runSpeed = v;
    } else {
        chr->runSpeed = 18.0f;
    }
    return old;
}

s8 Ch_SetShadowMode(Chr *chr, int v)
{
    s8 old = chr->shadowMode;

    chr->shadowMode = v;
    return old;
}

float Ch_SetWeight(Chr *chr, float v)
{
    float old = chr->weight;

    chr->weight = v;
    return old;
}

float Ch_SetClipZ(Chr *chr, float v)
{
    float old = chr->clipZ / 10.0f;

    chr->clipZ = v * 10.0f;
    return old;
}

s8 Ch_GetResHide(Chr *chr)
{
    return chr->hideFlags;
}

void Ch_SetResHide(Chr *chr, s8 v)
{
    chr->hideFlags = v;
}
