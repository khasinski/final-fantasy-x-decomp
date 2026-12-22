/* tu_015 0x1106a8-0x110910: low; ~Ch (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

s32 Chr_SetHideFlags(Chr *chr, int on, int mask)
{
    s32 old = (chr->b18C & mask) != 0;

    if (on) {
        chr->b18C |= mask;
    } else {
        chr->b18C &= ~mask;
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
    return chr->b18C;
}

s32 Ch_GetHideEvent(Chr *chr)
{
    return (u8)chr->b18C & 1;
}

void Ch_SetScaleAll(Chr *chr, float v)
{
    chr->f60 = chr->f64 = chr->f68 = v;
}

void Ch_SetScale(Chr *chr, s32 mask, float x, float y, float z)
{
    if (mask & 1) {
        chr->f60 = x;
    }
    if (mask & 2) {
        chr->f64 = y;
    }
    if (mask & 4) {
        chr->f68 = z;
    }
}

void Ch_SetOffset(Chr *chr, float x, float y, float z)
{
    chr->f70 = x;
    chr->f74 = y;
    chr->f78 = z;
}

float Ch_GetScaleX(Chr *chr)
{
    return chr->f60;
}

float Ch_GetScaleY(Chr *chr)
{
    return chr->f64;
}

float Ch_GetScaleZ(Chr *chr)
{
    return chr->f68;
}

void Ch_GetScale(Chr *chr, float *x, float *y, float *z)
{
    if (x) {
        *x = chr->f60;
    }
    if (y) {
        *y = chr->f64;
    }
    if (z) {
        *z = chr->f68;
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
    chr->h75C = v;
}

s16 Ch_GetMotionSpeed(Chr *chr)
{
    return chr->h75C;
}

void Ch_SetOrgMatrix(Chr *chr, float *matrix)
{
    chr->orgMatrix = matrix;
}

void Ch_SetOrgMatrixScale(Chr *chr, float v)
{
    chr->f114 = v;
}

float *Ch_GetOrgMatrix(Chr *chr)
{
    return chr->orgMatrix;
}

void Ch_SetHiju(Chr *chr, float v)
{
    chr->f504 = v;
}

void Ch_MotionSetMoves(Chr *chr, s32 i, s32 v)
{
    if (v == -1) {
        chr->w768[i] = g_ChrDefaultMoves[i];
    } else {
        chr->w768[i] = v;
    }
}

float Ch_MoveSetChgRun(Chr *chr, float v)
{
    float old = chr->f17C;

    if (0.0f < v) {
        chr->f17C = v;
    } else {
        chr->f17C = 18.0f;
    }
    return old;
}

s8 Ch_SetShadowMode(Chr *chr, int v)
{
    s8 old = chr->b18F;

    chr->b18F = v;
    return old;
}

float Ch_SetWeight(Chr *chr, float v)
{
    float old = chr->f50C;

    chr->f50C = v;
    return old;
}

float Ch_SetClipZ(Chr *chr, float v)
{
    float old = chr->f180 / 10.0f;

    chr->f180 = v * 10.0f;
    return old;
}

s8 Ch_GetResHide(Chr *chr)
{
    return chr->b18C;
}

void Ch_SetResHide(Chr *chr, s8 v)
{
    chr->b18C = v;
}
