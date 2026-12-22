/* tu_014 0x110158-0x1106a8: medium; ~Ch (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_shade.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

float Ch_GetGrav(Chr *chr)
{
    return chr->f510;
}

void Ch_AddGrav(Chr *chr, float v)
{
    chr->f510 += v;
}

void Ch_ResetPos(Chr *chr)
{
    chr->u828.s.h82E = -1;
}

float Ch_GetJimen(Chr *chr)
{
    return chr->f178;
}

void Ch_SetPos(Chr *chr, float x, float z)
{
    chr->position.value.x = x;
    chr->position.value.z = z;
    chr->previousPosition = chr->position;
    chr->u828.s.h82E = -1;
    chr->flags.raw |= 0x2000000;
}

void Ch_GetPosSg(void)
{
    D_00303860 = 0x1;
}

void Ch_SetPos3(Chr *chr, float x, float y, float z)
{
    if (D_00303860 != 0) {
        D_00303860 = 0;
        return;
    }
    chr->position.value.x = x;
    chr->position.value.y = y;
    chr->position.value.z = z;
    chr->previousPosition = chr->position;
    chr->u828.s.h82E = -1;
    chr->flags.raw |= 0x2000000;
}

void Ch_GetPos(Chr *chr, float *x, float *y, float *z)
{
    if (x) {
        *x = chr->position.value.x;
    }
    if (y) {
        *y = chr->position.value.y;
    }
    if (z) {
        *z = chr->position.value.z;
    }
}

void Ch_SetSp(Chr *chr, float v)
{
    chr->f160 = v;
}

void Ch_AddY(Chr *chr, float v)
{
    chr->position.value.y += v;
}

void Ch_SetVelY(Chr *chr, float v)
{
    chr->displacement[1] = v * 0.05f;
}

float Ch_GetSp(Chr *chr)
{
    return chr->f160;
}

float Ch_GetRot(Chr *chr)
{
    float f = chr->f164;

    while (f > 3.141592f) {
        f -= 6.283184f;
    }
    while (f < -3.141592f) {
        f += 6.283184f;
    }
    return f;
}

float Ch_GetDir(Chr *chr)
{
    return chr->f174;
}

void Ch_SetRot(Chr *chr, float v)
{
    chr->f164 = v;
}

void Ch_SetDir(Chr *chr, float v)
{
    chr->f174 = v;
}

void Ch_SetDirF(void *chr, float v)
{
    Ch_SetRot(chr, v);
    Ch_SetDir(chr, v);
}

s32 Ch_EnRotHokan(Chr *chr, s32 v)
{
    s32 old = FLAGS_BIT(chr, 10);

    FLAGS_SET(chr, 10, v);
    return old;
}

void Ch_ResetMotion(Chr *chr)
{
    chr->vm.h1C = 0;
    chr->vm.b2A = 0; /* DEBT(ORDER): scheduler needs this order to emit the original sequence */
    chr->vm.w24 = 1;
}

void Chr_FadeSet(FloatTween *t, float v, s32 frames)
{
    t->dst = v;
    t->frames = frames;
    if (frames == 0) {
        t->cur = v;
    }
}

void Ch_SetShade(Chr *chr, float v, s32 frames)
{
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_SHADE_SCALE], v, frames);
}

void Ch_SetShadeID(Chr *chr, float v, s32 frames);

void Ch_SetShadeIDRelation(Chr *chr, float v, s32 frames)
{
    Chr *p;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active && p != chr && p->p1A8 == chr) {
            Ch_SetShadeID(p, v, frames);
        }
    }
}

void Ch_SetShadeID(Chr *chr, float v, s32 frames)
{
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_LINKED_SCALE], v, frames);
    Ch_SetShadeIDRelation(chr, v, frames);
}

void Ch_SetShadeCol(Chr *chr, float x, float y, float z, s32 frames)
{
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_SHADE_R], x, frames);
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_SHADE_G], y, frames);
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_SHADE_B], z, frames);
}

void Ch_SetShadeColEffect(Chr *chr, float x, float y, float z)
{
    chr->fC0 = x;
    chr->fC4 = y;
    chr->fC8 = z;
}

void Ch_SetTransparent(Chr *chr, float v, s32 frames)
{
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_ALPHA], v, frames);
}

void Ch_SetSpecularAlpha(Chr *chr, float v, s32 frames)
{
    Chr_FadeSet(&chr->tweens[CHR_TWEEN_EFFECT], v, frames);
}

void Ch_SetMotionType(Chr *chr, int v)
{
    chr->b192 = v;
}

void Ch_SetFieldMode(Chr *chr, int v)
{
    chr->fieldMode = v;
}

s8 Ch_GetFieldMode(Chr *chr)
{
    return chr->fieldMode;
}

void Ch_SetJimen(Chr *chr, float v)
{
    chr->f178 = v;
}

void Ch_EnMapID(Chr *chr, int v)
{
    FLAGS_SET(chr, 7, 1 - v);
    if (FLAGS_BIT(chr, 7)) {
        chr->normal[0] = 0;
        chr->normal[1] = -1.0f;
        chr->normal[2] = 0;
        Ch_IdEnableShade(chr, 0);
    } else {
        Ch_IdEnableShade(chr, 1);
    }
}

void Ch_EnGravity(Chr *chr, s32 v)
{
}

s32 Ch_EnBodyHit(Chr *chr, int b)
{
    s64 old = chr->flags.raw;

    chr->flags.raw = (old & ~0x100) | (((1 - b) & 1) << 8);
    return (s32)(old >> 8) & 1;
}

s32 Ch_GetBodyHit(Chr *chr)
{
    return ~(s32)(chr->flags.raw >> 8) & 1;
}

s32 Ch_GetClip(Chr *chr)
{
    return FLAGS_BIT(chr, 11);
}

s32 Ch_EnClip(Chr *chr, s32 v)
{
    s32 old = FLAGS_BIT(chr, 11);

    FLAGS_SET(chr, 11, v);
    return old;
}

void Ch_DisableID(Chr *chr, s32 v)
{
    Ch_EnMapID(chr, ~v & 1);
}

void Ch_DisableGravity(Chr *chr, s32 v)
{
    Ch_EnGravity(chr, ~v & 1);
}

void Ch_DisableBodyHit(Chr *chr, s32 v)
{
    Ch_EnBodyHit(chr, ~v & 1);
}
