/* tu_016 0x110910-0x110cd8: low; ~Ch (config/tu_map.tsv) */
/* Small set and get functions for the fields of a character object (Chr), last part after ch_func_motion.c. Body radius,
 * battle camera radius, camera height and fixed height fall back to the value of the model data when the argument is
 * negative. Others set motion blend frames, battle number, effect level and switches such as cloth and calculate-
 * while-hidden, or hide, fade and give the vertex and normal data of a single model part. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ch_func_check.h"

#ifdef FFX_TARGET_OPM
#include "ffx/globals.h"
extern char g_ChFuncIndexExpr[], g_ChFuncHideError[], g_ChFuncHideFmt[], g_ChFuncHideTrace[];
extern char g_ChFuncNormFmt[], g_ChFuncVtexFmt[], g_ChFuncAlphaFmt[], g_ChFuncAlphaError[];
void DebugPrintf(char *fmt, ...);
#endif

float Ch_GetThickness(Chr *chr)
{
    CH_FUNC_CHECK(chr, 434);
    return chr->param->thickness;
}

float Ch_SetThickness(Chr *chr, float thickness)
{
    float old;

    CH_FUNC_CHECK(chr, 440);
    old = chr->thickness;

    if (thickness <= 0.0f) {
        chr->thickness = chr->param->thickness;
    } else {
        chr->thickness = thickness;
    }
    return old;
}

float Ch_GetThicknessBtlCam(Chr *chr)
{
    CH_FUNC_CHECK(chr, 451);
    return chr->thicknessBtlCam;
}

void Ch_SetThicknessBtlCam(Chr *chr, float thickness)
{
    CH_FUNC_CHECK(chr, 456);
    if (thickness < 0.0f) {
        chr->thicknessBtlCam = chr->param->thicknessBtlCam;
    } else {
        chr->thicknessBtlCam = thickness;
    }
}

float Ch_GetCamHeight(Chr *chr)
{
    CH_FUNC_CHECK(chr, 461);
    return chr->camHeight;
}

void Ch_SetCamHeight(Chr *chr, float height)
{
    CH_FUNC_CHECK(chr, 466);
    if (height < 0.0f) {
        chr->camHeight = chr->param->camHeight;
    } else {
        chr->camHeight = height;
    }
}

float Ch_GetFixHeight(Chr *chr)
{
    CH_FUNC_CHECK(chr, 471);
    return chr->fixHeight;
}

void Ch_SetFixHeight(Chr *chr, float height)
{
    CH_FUNC_CHECK(chr, 476);
    if (height < 0.0f) {
        chr->fixHeight = chr->param->fixHeight;
    } else {
        chr->fixHeight = height;
    }
}

float Ch_GetThicknessBtl(Chr *chr)
{
    CH_FUNC_CHECK(chr, 481);
    return chr->param->thicknessBtl;
}

void Ch_AllSetThicknessEvent(float fparg0) {
    Chr *chr;

    chr = g_ChrPool;
    if (chr != &chr[g_ChrPoolCount]) {
        do {
            if (chr->active != 0) {
                Ch_SetThickness(chr, fparg0);
            }
            chr++;
        } while (chr != &g_ChrPool[g_ChrPoolCount]);
    }
}

void Ch_MotionSetHokan(Chr *chr, int frames)
{
    CH_FUNC_CHECK(chr, 494);
    chr->flags.raw &= ~(1 << CHR_FLAG_HOKAN_ACTIVE);
    chr->vm.hokanFrames = frames;
    if (frames == 0) {
        chr->clothState.flags |= 1L << CHR_CLOTH_SETTLE;
    }
}

void Ch_MotionSetNextHokan(Chr *chr, s32 frames)
{
    CH_FUNC_CHECK(chr, 505);
    if (frames == -1) {
        chr->vm.nextHokan = 0;
    } else if (frames != 0) {
        chr->vm.nextHokan = frames;
    } else {
        chr->vm.nextHokan = 1;
    }
}

float Ch_GetDataScale(Chr *chr)
{
    CH_FUNC_CHECK(chr, 515);
    return chr->param->dataScale;
}

void Ch_SetHideCalc(Chr *chr, int on)
{
    CH_FUNC_CHECK(chr, 520);
    chr->hideCalc = on;
}

s32 Ch_GetHideCalc(Chr *chr)
{
    s32 r;

    CH_FUNC_CHECK(chr, 525);
    r = 0;

    if (chr->hideCalc != 0 || FLAGS_BIT(chr, CHR_FLAG_EFFECT_DRAWS) || chr->tweens[CHR_TWEEN_ALPHA].cur == 0.0f) {
        r = 1;
    }
    return r;
}

void Ch_SetBattleChrNum(Chr *chr, s32 num)
{
    CH_FUNC_CHECK(chr, 530);
    chr->battleChrNum = num;
}

s16 Ch_IdGetPNum(Chr *chr)
{
    CH_FUNC_CHECK(chr, 535);
    return chr->clothState.s.triangleIndex;
}

struct Oef2Hdr *Ch_EffectGetResidentPtr(Chr *chr)
{
    CH_FUNC_CHECK(chr, 540);
    return chr->param->residentEffect;
}

s32 Ch_TextureGetAnimId(Chr *chr)
{
    CH_FUNC_CHECK(chr, 545);
    return chr->textureAnimSlot;
}

s32 Ch_EffectGetEffectLevel(Chr *chr)
{
    CH_FUNC_CHECK(chr, 550);
    return chr->effectLevel;
}

void Ch_EffectSetEffectLevel(Chr *chr, s32 level)
{
    CH_FUNC_CHECK(chr, 555);
    chr->effectLevel = level;
}

s32 Ch_GetOverlapHit(Chr *chr)
{
    CH_FUNC_CHECK(chr, 560);
    return FLAGS_BIT(chr, CHR_FLAG_HEIGHT_HIT);
}

void Ch_SetOverlapHit(Chr *chr, s32 on)
{
    CH_FUNC_CHECK(chr, 565);
    FLAGS_SET(chr, CHR_FLAG_HEIGHT_HIT, on);
}

s8 Ch_ModelSetHide(Chr *chr, s32 i, s32 hide)
{
    s8 old;

    CH_FUNC_CHECK(chr, 571);
#ifdef FFX_TARGET_OPM
    if (i >= chr->hdr->modelCount) {
        DebugPrintf(g_ChFuncHideFmt, chr->name, i, hide, chr->hdr->modelCount);
        CH_FUNC_ASSERT(i < chr->hdr->modelCount, g_ChFuncIndexExpr, 577, g_ChFuncHideError);
    }
    DebugPrintf(g_ChFuncHideTrace, chr->name, i, hide);
#endif
    old = chr->ents[i].hidden;
    chr->ents[i].hidden = hide & 1;
    return old;
}

s8 Ch_ModelGetHide(Chr *chr, s32 i)
{
    CH_FUNC_CHECK(chr, 585);
#ifdef FFX_TARGET_OPM
    CH_FUNC_ASSERT(i < chr->hdr->modelCount, g_ChFuncIndexExpr, 586, g_ChFuncHideError);
#endif
    return chr->ents[i].hidden;
}

sptr Ch_ModelGetNromPtr(Chr *chr, s32 i)
{
    CH_FUNC_CHECK(chr, 591);
#ifdef FFX_TARGET_OPM
    if (i >= chr->hdr->modelCount) {
        sprintf(g_SgStringWorkBuf, g_ChFuncNormFmt, chr->name, i, chr->hdr->modelCount);
        CH_FUNC_ASSERT(i < chr->hdr->modelCount, g_ChFuncIndexExpr, 595, g_SgStringWorkBuf);
    }
#endif
    return (sptr)chr->ents[i].normals;
}

sptr Ch_ModelGetVtexPtr(Chr *chr, s32 i)
{
    CH_FUNC_CHECK(chr, 602);
#ifdef FFX_TARGET_OPM
    if (i >= chr->hdr->modelCount) {
        sprintf(g_SgStringWorkBuf, g_ChFuncVtexFmt, chr->name, i, chr->hdr->modelCount);
        CH_FUNC_ASSERT(i < chr->hdr->modelCount, g_ChFuncIndexExpr, 606, g_SgStringWorkBuf);
    }
#endif
    return (sptr)chr->ents[i].positions;
}

void Ch_ModelSetAlpha(Chr *chr, s32 i, float alpha)
{
    CH_FUNC_CHECK(chr, 614);
#ifdef FFX_TARGET_OPM
    if (i >= chr->hdr->modelCount) {
        DebugPrintf(g_ChFuncAlphaFmt, chr->name, i, alpha, chr->hdr->modelCount);
        CH_FUNC_ASSERT(i < chr->hdr->modelCount, g_ChFuncIndexExpr, 620, g_ChFuncAlphaError);
    }
#endif
    chr->ents[i].alpha = alpha;
}

void Ch_SetHitHeight(Chr *chr, float height)
{
    CH_FUNC_CHECK(chr, 625);
    chr->hitHeight = height;
}

void Ch_SetChocobo(Chr *chr, s32 on)
{
    CH_FUNC_CHECK(chr, 630);
    FLAGS_SET(chr, CHR_FLAG_CHOCOBO, on);
}

void Ch_ClothSetEnable(Chr *chr, s32 on)
{
    CH_FUNC_CHECK(chr, 635);
    FLAGS_SET(chr, CHR_FLAG_CLOTH_ON, on);
}

void Ch_Vu1SetClipmode(Chr *chr, s32 on)
{
    CH_FUNC_CHECK(chr, 640);
    FLAGS_SET(chr, CHR_FLAG_CLIP_MODE, on);
}
