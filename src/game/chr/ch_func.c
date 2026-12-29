/* tu_014 0x110158-0x1106a8: medium; ~Ch (config/tu_map.tsv) */
/* Small set and get functions for the fields of a character object (Chr): position, speed, facing and move direction,
 * falling speed and ground height, plus switches for map collision, body collision and clipping. A second group sets
 * the values that fade over some frames: shade, shade color, transparency and specular strength. Setting a position
 * makes the map collision look up the floor triangle again. Battle code, ATEL and chr.c use them. */
#include "common.h"
#include "ffx/chr_shade.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ch_func_check.h"

#ifdef FFX_TARGET_OPM
extern char g_ChFuncAngleExpr[], g_ChFuncCommonSource[], g_ChFuncAngleFmt[];
#endif

float Ch_GetGrav(Chr *chr)
{
    CH_FUNC_CHECK(chr, 9);
    return chr->grav;
}

void Ch_AddGrav(Chr *chr, float amount)
{
    CH_FUNC_CHECK(chr, 14);
    chr->grav += amount;
}

void Ch_ResetPos(Chr *chr)
{
    CH_FUNC_CHECK(chr, 19);
    chr->clothState.s.triangleIndex = -1;
}

float Ch_GetJimen(Chr *chr)
{
    CH_FUNC_CHECK(chr, 24);
    return chr->groundY;
}

void Ch_SetPos(Chr *chr, float x, float z)
{
    CH_FUNC_CHECK(chr, 29);
    chr->position.x = x;
    chr->position.z = z;
    chr->previousPosition = chr->position;
    chr->clothState.s.triangleIndex = -1;
    chr->flags.raw |= (1 << CHR_FLAG_MOVED);
}

void Ch_GetPosSg(void)
{
    g_ChrSkipNextSetPos3 = 0x1;
}

void Ch_SetPos3(Chr *chr, float x, float y, float z)
{
    CH_FUNC_CHECK(chr, 43);
    if (g_ChrSkipNextSetPos3 != 0) {
        g_ChrSkipNextSetPos3 = 0;
        return;
    }
    chr->position.x = x;
    chr->position.y = y;
    chr->position.z = z;
    chr->previousPosition = chr->position;
    chr->clothState.s.triangleIndex = -1;
    chr->flags.raw |= (1 << CHR_FLAG_MOVED);
}

void Ch_GetPos(Chr *chr, float *x, float *y, float *z)
{
    CH_FUNC_CHECK(chr, 57);
    if (x) {
        *x = chr->position.x;
    }
    if (y) {
        *y = chr->position.y;
    }
    if (z) {
        *z = chr->position.z;
    }
}

void Ch_SetSp(Chr *chr, float speed)
{
    CH_FUNC_CHECK(chr, 64);
    chr->speed = speed;
}

void Ch_AddY(Chr *chr, float amount)
{
    CH_FUNC_CHECK(chr, 69);
    chr->position.y += amount;
}

void Ch_SetVelY(Chr *chr, float speed)
{
    CH_FUNC_CHECK(chr, 74);
    chr->displacement[1] = speed * 0.05f;
}

float Ch_GetSp(Chr *chr)
{
    CH_FUNC_CHECK(chr, 79);
    return chr->speed;
}

float Ch_GetRot(Chr *chr)
{
    float f;

    CH_FUNC_CHECK(chr, 84);
    f = chr->rot;

#ifdef FFX_TARGET_OPM
    if (!(f < 62.83184f && f > -62.83184f)) {
        int ra;
        MIPS_STORE_RA_T7(&ra);
        Sg_AssertMsg(2, g_ChFuncAngleExpr, g_ChFuncCommonSource, 119, g_ChFuncAngleFmt, ra, f);
    } else
#endif
    {
        while (f > 3.141592f) {
            f -= 6.283184f;
        }
        while (f < -3.141592f) {
            f += 6.283184f;
        }
    }
    return f;
}

float Ch_GetDir(Chr *chr)
{
    CH_FUNC_CHECK(chr, 89);
    return chr->dir;
}

void Ch_SetRot(Chr *chr, float angle)
{
    CH_FUNC_CHECK(chr, 95);
#ifdef FFX_TARGET_OPM
    if (!(angle < 62.83184f && angle > -62.83184f)) {
        int ra;
        MIPS_STORE_RA_T7(&ra);
        Sg_AssertMsg(2, g_ChFuncAngleExpr, g_ChFuncSource, 101, g_ChFuncAngleFmt, ra, angle);
    }
#endif
    chr->rot = angle;
}

void Ch_SetDir(Chr *chr, float angle)
{
    CH_FUNC_CHECK(chr, 108);
    chr->dir = angle;
}

void Ch_SetDirF(void *chr, float angle)
{
    CH_FUNC_CHECK(chr, 113);
    Ch_SetRot(chr, angle);
    Ch_SetDir(chr, angle);
}

s32 Ch_EnRotHokan(Chr *chr, s32 on)
{
    s32 old;

    CH_FUNC_CHECK(chr, 120);
    old = FLAGS_BIT(chr, CHR_FLAG_SMOOTH_TURN);

    FLAGS_SET(chr, CHR_FLAG_SMOOTH_TURN, on);
    return old;
}

void Ch_ResetMotion(Chr *chr)
{
    CH_FUNC_CHECK(chr, 127);
    chr->vm.playing = 0;
    chr->vm.waitMotion = 0;
    chr->vm.restart = 1;
}

void Chr_FadeSet(FloatTween *tween, float target, s32 frames)
{
    tween->dst = target;
    tween->frames = frames;
    if (frames == 0) {
        tween->cur = target;
    }
}

void Ch_SetShade(Chr *chr, float target, s32 frames)
{
    CH_FUNC_CHECK(chr, 142);
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_SHADE_SCALE], target, frames);
}

void Ch_SetShadeID(Chr *chr, float target, s32 frames);

void Ch_SetShadeIDRelation(Chr *chr, float target, s32 frames)
{
    Chr *p;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active && p != chr && p->bindTarget == chr) {
            Ch_SetShadeID(p, target, frames);
        }
    }
}

void Ch_SetShadeID(Chr *chr, float target, s32 frames)
{
    CH_FUNC_CHECK(chr, 157);
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_LINKED_SCALE], target, frames);
    Ch_SetShadeIDRelation(chr, target, frames);
}

void Ch_SetShadeCol(Chr *chr, float x, float y, float z, s32 frames)
{
    CH_FUNC_CHECK(chr, 163);
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_SHADE_R], x, frames);
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_SHADE_G], y, frames);
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_SHADE_B], z, frames);
}

void Ch_SetShadeColEffect(Chr *chr, float x, float y, float z)
{
    CH_FUNC_CHECK(chr, 170);
    chr->shadeEffectR = x;
    chr->shadeEffectG = y;
    chr->shadeEffectB = z;
}

void Ch_SetTransparent(Chr *chr, float opacity, s32 frames)
{
    CH_FUNC_CHECK(chr, 177);
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_ALPHA], opacity, frames);
}

void Ch_SetSpecularAlpha(Chr *chr, float alpha, s32 frames)
{
    CH_FUNC_CHECK(chr, 182);
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_EFFECT], alpha, frames);
}

void Ch_SetMotionType(Chr *chr, int type)
{
    CH_FUNC_CHECK(chr, 187);
    chr->motionType = type;
}

void Ch_SetFieldMode(Chr *chr, int mode)
{
    CH_FUNC_CHECK(chr, 192);
    chr->fieldMode = mode;
}

s8 Ch_GetFieldMode(Chr *chr)
{
    CH_FUNC_CHECK(chr, 197);
    return chr->fieldMode;
}

void Ch_SetJimen(Chr *chr, float y)
{
    CH_FUNC_CHECK(chr, 202);
    chr->groundY = y;
}

void Ch_EnMapID(Chr *chr, int on)
{
    CH_FUNC_CHECK(chr, 207);
    FLAGS_SET(chr, CHR_FLAG_NO_MAP_ID, 1 - on);
    if (FLAGS_BIT(chr, CHR_FLAG_NO_MAP_ID)) {
        chr->normal[0] = 0;
        chr->normal[1] = -1.0f;
        chr->normal[2] = 0;
        Ch_IdEnableShade(chr, 0);
    } else {
        Ch_IdEnableShade(chr, 1);
    }
}

void Ch_EnGravity(Chr *chr, s32 on)
{
}

s32 Ch_EnBodyHit(Chr *chr, int on)
{
    s64 old;

    CH_FUNC_CHECK(chr, 224);
    old = chr->flags.raw;

    chr->flags.raw = (old & ~(1 << CHR_FLAG_NO_BODY_HIT)) | (((1 - on) & 1) << CHR_FLAG_NO_BODY_HIT);
    return (s32)(old >> 8) & 1;
}

s32 Ch_GetBodyHit(Chr *chr)
{
    CH_FUNC_CHECK(chr, 231);
    return ~(s32)(chr->flags.raw >> CHR_FLAG_NO_BODY_HIT) & 1;
}

s32 Ch_GetClip(Chr *chr)
{
    CH_FUNC_CHECK(chr, 236);
    return FLAGS_BIT(chr, CHR_FLAG_CLIP);
}

s32 Ch_EnClip(Chr *chr, s32 on)
{
    s32 old;

    CH_FUNC_CHECK(chr, 242);
    old = FLAGS_BIT(chr, CHR_FLAG_CLIP);

    FLAGS_SET(chr, CHR_FLAG_CLIP, on);
    return old;
}

void Ch_DisableID(Chr *chr, s32 disable)
{
    CH_FUNC_CHECK(chr, 249);
    Ch_EnMapID(chr, ~disable & 1);
}

void Ch_DisableGravity(Chr *chr, s32 disable)
{
    CH_FUNC_CHECK(chr, 254);
    Ch_EnGravity(chr, ~disable & 1);
}

void Ch_DisableBodyHit(Chr *chr, s32 disable)
{
    CH_FUNC_CHECK(chr, 259);
    Ch_EnBodyHit(chr, ~disable & 1);
}
