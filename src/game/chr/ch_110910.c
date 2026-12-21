/* tu_016 0x110910-0x110cd8: low; ~Ch (config/tu_map.tsv) */
#define Ch_AllSetThicknessEvent _hdr_Ch_AllSetThicknessEvent
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#undef Ch_AllSetThicknessEvent

float Ch_GetThickness(Chr *chr)
{
    return chr->param->f1C;
}

float Ch_SetThickness(Chr *chr, float v)
{
    float old = chr->f4F0;

    if (v <= 0.0f) {
        chr->f4F0 = chr->param->f1C;
    } else {
        chr->f4F0 = v;
    }
    return old;
}

float Ch_GetThicknessBtlCam(Chr *chr)
{
    return chr->f4F8;
}

void Ch_SetThicknessBtlCam(Chr *chr, float v)
{
    if (v < 0.0f) {
        chr->f4F8 = chr->param->f24;
    } else {
        chr->f4F8 = v;
    }
}

float Ch_GetCamHeight(Chr *chr)
{
    return chr->f500;
}

void Ch_SetCamHeight(Chr *chr, float v)
{
    if (v < 0.0f) {
        chr->f500 = chr->param->f2C;
    } else {
        chr->f500 = v;
    }
}

float Ch_GetFixHeight(Chr *chr)
{
    return chr->f4FC;
}

void Ch_SetFixHeight(Chr *chr, float v)
{
    if (v < 0.0f) {
        chr->f4FC = chr->param->f28;
    } else {
        chr->f4FC = v;
    }
}

float Ch_GetThicknessBtl(Chr *chr)
{
    return chr->param->f20;
}

void Ch_AllSetThicknessEvent(float fparg0) {
    Chr *var_16;

    var_16 = D_00300664;
    if (var_16 != &var_16[D_00300668]) {
        do {
            if (var_16->active != 0) {
                Ch_SetThickness(var_16, fparg0);
            }
            var_16++;
        } while (var_16 != &D_00300664[D_00300668]);
    }
}

void Ch_MotionSetHokan(Chr *chr, int v)
{
    chr->flags.raw &= ~0x10000;
    chr->vm.h2E = v;
    if (v == 0) {
        chr->u828.flags2 |= 1L << 34;
    }
}

void Ch_MotionSetNextHokan(Chr *chr, s32 v)
{
    if (v == -1) {
        chr->vm.h30 = 0;
    } else if (v != 0) {
        chr->vm.h30 = v;
    } else {
        chr->vm.h30 = 1;
    }
}

float Ch_GetDataScale(Chr *chr)
{
    return chr->param->f30;
}

void Ch_SetHideCalc(Chr *chr, int v)
{
    chr->b18D = v;
}

s32 Ch_GetHideCalc(Chr *chr)
{
    s32 r = 0;

    if (chr->b18D != 0 || FLAGS_BIT(chr, 13) || chr->tweens[CHR_TWEEN_ALPHA].cur == 0.0f) {
        r = 1;
    }
    return r;
}

void Ch_SetBattleChrNum(Chr *chr, s32 v)
{
    chr->w198 = v;
}

s16 Ch_IdGetPNum(Chr *chr)
{
    return chr->u828.s.h82E;
}

struct Oef2Hdr *Ch_EffectGetResidentPtr(Chr *chr)
{
    return chr->param->residentEffect;
}

s32 func_00110B70(Chr *chr)
{
    return chr->textureAnimSlot;
}

s32 Ch_EffectGetEffectLevel(Chr *chr)
{
    return chr->w404;
}

void Ch_EffectSetEffectLevel(Chr *chr, s32 v)
{
    chr->w404 = v;
}

s32 Ch_GetOverlapHit(Chr *chr)
{
    return FLAGS_BIT(chr, 30);
}

void Ch_SetOverlapHit(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 30, v);
}

s8 graphicCharacterInstanceSetMeshSegmentAlpha(Chr *chr, s32 i, s32 v)
{
    s8 old = chr->ents[i].b18;
    chr->ents[i].b18 = v & 1;
    return old;
}

s8 Ch_ModelGetHide(Chr *chr, s32 i)
{
    return chr->ents[i].b18;
}

s32 Ch_ModelGetNromPtr(Chr *chr, s32 i)
{
    return (s32)chr->ents[i].normals;
}

s32 Ch_ModelGetVtexPtr(Chr *chr, s32 i)
{
    return (s32)chr->ents[i].positions;
}

void func_00110C30(Chr *chr, s32 i, float v)
{
    chr->ents[i].f14 = v;
}

void func_00110C48(Chr *chr, float v)
{
    chr->f528 = v;
}

void Ch_SetChocobo(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 34, v);
}

void Ch_ClothSetEnable(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 22, v);
}

void Ch_Vu1SetClipmode(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 35, v);
}
