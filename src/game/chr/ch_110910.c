/* tu_016 0x110910-0x110cd8: low; ~Ch (config/tu_map.tsv) */
/* Small set and get functions for the fields of a character object (Chr), last part after ch_1106A8.c. Body radius,
 * battle camera radius, camera height and fixed height fall back to the value of the model data when the argument is
 * negative. Others set motion blend frames, battle number, effect level and switches such as cloth and calculate-
 * while-hidden, or hide, fade and give the vertex and normal data of a single model part. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

float Ch_GetThickness(Chr *chr)
{
    return chr->param->thickness;
}

float Ch_SetThickness(Chr *chr, float v)
{
    float old = chr->thickness;

    if (v <= 0.0f) {
        chr->thickness = chr->param->thickness;
    } else {
        chr->thickness = v;
    }
    return old;
}

float Ch_GetThicknessBtlCam(Chr *chr)
{
    return chr->thicknessBtlCam;
}

void Ch_SetThicknessBtlCam(Chr *chr, float v)
{
    if (v < 0.0f) {
        chr->thicknessBtlCam = chr->param->thicknessBtlCam;
    } else {
        chr->thicknessBtlCam = v;
    }
}

float Ch_GetCamHeight(Chr *chr)
{
    return chr->camHeight;
}

void Ch_SetCamHeight(Chr *chr, float v)
{
    if (v < 0.0f) {
        chr->camHeight = chr->param->camHeight;
    } else {
        chr->camHeight = v;
    }
}

float Ch_GetFixHeight(Chr *chr)
{
    return chr->fixHeight;
}

void Ch_SetFixHeight(Chr *chr, float v)
{
    if (v < 0.0f) {
        chr->fixHeight = chr->param->fixHeight;
    } else {
        chr->fixHeight = v;
    }
}

float Ch_GetThicknessBtl(Chr *chr)
{
    return chr->param->thicknessBtl;
}

void Ch_AllSetThicknessEvent(float fparg0) {
    Chr *var_16;

    var_16 = g_ChrPool;
    if (var_16 != &var_16[g_ChrPoolCount]) {
        do {
            if (var_16->active != 0) {
                Ch_SetThickness(var_16, fparg0);
            }
            var_16++;
        } while (var_16 != &g_ChrPool[g_ChrPoolCount]);
    }
}

void Ch_MotionSetHokan(Chr *chr, int v)
{
    chr->flags.raw &= ~0x10000;
    chr->vm.hokanFrames = v;
    if (v == 0) {
        chr->u828.flags2 |= 1L << 34;
    }
}

void Ch_MotionSetNextHokan(Chr *chr, s32 v)
{
    if (v == -1) {
        chr->vm.nextHokan = 0;
    } else if (v != 0) {
        chr->vm.nextHokan = v;
    } else {
        chr->vm.nextHokan = 1;
    }
}

float Ch_GetDataScale(Chr *chr)
{
    return chr->param->dataScale;
}

void Ch_SetHideCalc(Chr *chr, int v)
{
    chr->hideCalc = v;
}

s32 Ch_GetHideCalc(Chr *chr)
{
    s32 r = 0;

    if (chr->hideCalc != 0 || FLAGS_BIT(chr, 13) || chr->tweens[CHR_TWEEN_ALPHA].cur == 0.0f) {
        r = 1;
    }
    return r;
}

void Ch_SetBattleChrNum(Chr *chr, s32 v)
{
    chr->battleChrNum = v;
}

s16 Ch_IdGetPNum(Chr *chr)
{
    return chr->u828.s.triangleIndex;
}

struct Oef2Hdr *Ch_EffectGetResidentPtr(Chr *chr)
{
    return chr->param->residentEffect;
}

s32 Ch_TextureGetAnimId(Chr *chr)
{
    return chr->textureAnimSlot;
}

s32 Ch_EffectGetEffectLevel(Chr *chr)
{
    return chr->effectLevel;
}

void Ch_EffectSetEffectLevel(Chr *chr, s32 v)
{
    chr->effectLevel = v;
}

s32 Ch_GetOverlapHit(Chr *chr)
{
    return FLAGS_BIT(chr, 30);
}

void Ch_SetOverlapHit(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 30, v);
}

s8 Ch_ModelSetHide(Chr *chr, s32 i, s32 v)
{
    s8 old = chr->ents[i].hidden;
    chr->ents[i].hidden = v & 1;
    return old;
}

s8 Ch_ModelGetHide(Chr *chr, s32 i)
{
    return chr->ents[i].hidden;
}

sptr Ch_ModelGetNromPtr(Chr *chr, s32 i)
{
    return (sptr)chr->ents[i].normals;
}

sptr Ch_ModelGetVtexPtr(Chr *chr, s32 i)
{
    return (sptr)chr->ents[i].positions;
}

void Ch_ModelSetAlpha(Chr *chr, s32 i, float v)
{
    chr->ents[i].alpha = v;
}

void Ch_SetHitHeight(Chr *chr, float v)
{
    chr->hitHeight = v;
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
