/* tu_095 0x1531c8-0x153ea0: low; unk_1531C8 (config/tu_map.tsv) */
/* Script functions 506d to 508e of the Atel scripts, which work on the character of the calling actor or, in some of
 * them, of another actor given by number; 5087 works on all characters. They control the neck and its target,
 * automatic mouth movement, texture animation, cloth, model alpha, shading, shadow height, collision and clipping,
 * and start motions. Angles come from the script in degrees and are turned into radians here. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/chr_event_assert.h"

int Native_506d_ChrSetRotX(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    float v = AtelPopStackFloat(a, ctx);
    float deg = AtelPopStackFloat(a, ctx);
    float rad;

    CHR_EVENT_ASSERT(c, 1492);
    if (c == 0) {
        return 0;
    }
    rad = deg * 3.141592f / 180.0f;
    CHR_EVENT_ANGLE(rad) {
        while (rad > 3.141592f) {
            rad -= 6.283184f;
        }
        while (rad < -3.141592f) {
            rad += 6.283184f;
        }
    }
    Ch_SetRotX(c, rad, v);
    return 0;
}

int Native_506e_ChrSetBindScale(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    float r2;

    r1 = AtelGetCharHandle(a);
    r2 = AtelPopStackFloat(a, ctx);
    CHR_EVENT_ASSERT(r1, 1502);
    if (r1 == 0) {
        return 0;
    }
    Ch_BindSetScale(r1, r2);
    return 0;
}

int Native_506f_ChrSetHideCalc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    int r2;

    r1 = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(r1, 1513);
    if (r1 == 0) {
        return 0;
    }
    r2 = AtelPopStackInteger(a, ctx);
    Ch_SetHideCalc(r1, r2);
    return 0;
}

int Native_5070_ChrGetHideCalc(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 1521);
    if (chr == 0) {
        return 0;
    }
    return Ch_GetHideCalc(chr);
}

int Native_5071_ChrLoadTextureImage(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 1530);
    if (chr == 0) {
        return 0;
    }
    Ch_TextureLoadImage(chr, v1);
    return 0;
}

int Native_5072_ChrGetPNum(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 1550);
    if (chr == 0) {
        return 0;
    }
    return Ch_IdGetPNum(chr);
}

int Native_5073_ChrSetOverlapHit(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 1559);
    if (chr == 0) {
        return 0;
    }
    Ch_SetOverlapHit(chr, AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_5074_ChrGetOverlapHit(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 1567);
    if (chr == 0) {
        return 0;
    }
    return Ch_GetOverlapHit(chr);
}

int Native_5075_ChrGetMotionFrameOf(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(AtelGetBasicWork(AtelPopStackInteger(a, ctx)));
    CHR_EVENT_ASSERT(chr, 1577);
    if (chr == 0) {
        return 0;
    }
    return Ch_MotionGetFrame(chr);
}

int Native_5076_ChrSetAutoTalk(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *r1;
    int r2;

    r1 = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(r1, 1585);
    if (r1 == 0) {
        return 0;
    }
    r2 = AtelPopStackInteger(a, ctx);
    Ch_MouthSetAutoTalk(r1, r2);
    return 0;
}

int Native_5077_ChrGetAutoTalk(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 1593);
    if (chr == 0) {
        return 0;
    }
    return Ch_MouthGetAutoTalk(chr);
}

int Native_5078_ChrSetTextureAnim(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;
    int v2;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 1602);
    if (chr == 0) {
        return 0;
    }
    Ch_TextureSetAnim(chr, v2, v1);
    return 0;
}

int Native_5079_ChrSetNeckEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 1615);
    if (chr == 0) {
        return 0;
    }
    Ch_NeckSetEnable(chr, v1);
    return 0;
}

int Native_507a_ChrSetNeckTarget(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    Chr *chr2;

    chr = AtelGetCharHandle(a);
    chr2 = AtelGetCharHandle(AtelGetBasicWork(AtelPopStackInteger(a, ctx)));
    CHR_EVENT_ASSERT(chr, 1627);
    if (chr == 0) {
        return 0;
    }
    CHR_EVENT_ASSERT_BIND(chr2, 1628);
    Ch_NeckSetTarget(chr, chr2);
    return 0;
}

int Native_507b_ChrNeckTargetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    float v[3];

    v[2] = AtelPopStackFloat(a, ctx);
    v[1] = AtelPopStackFloat(a, ctx);
    v[0] = AtelPopStackFloat(a, ctx);
    CHR_EVENT_ASSERT(c, 1640);
    if (c == 0) {
        return 0;
    }
    Ch_NeckSetTargetPos(c, v);
    return 0;
}

int Native_507c_ChrNeckTargetCam(Actor *a)
{
    Chr *c = AtelGetCharHandle(a);

    CHR_EVENT_ASSERT(c, 1648);
    if (!c) {
        return 0;
    }
    Ch_NeckSetTargetCamera(c);
    return 0;
}

int Native_507d_ChrSetNeckRot(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    float deg2 = AtelPopStackFloat(a, ctx);
    float deg1 = AtelPopStackFloat(a, ctx);
    float r1;
    float r2;

    CHR_EVENT_ASSERT(c, 1659);
    if (c == 0) {
        return 0;
    }
    r1 = deg1 * 3.141592f / 180.0f;
    CHR_EVENT_ANGLE(r1) {
        while (r1 > 3.141592f) {
            r1 -= 6.283184f;
        }
        while (r1 < -3.141592f) {
            r1 += 6.283184f;
        }
    }
    r2 = deg2 * 3.141592f / 180.0f;
    CHR_EVENT_ANGLE(r2) {
        while (r2 > 3.141592f) {
            r2 -= 6.283184f;
        }
        while (r2 < -3.141592f) {
            r2 += 6.283184f;
        }
    }
    Ch_NeckSetRot(c, r1, r2);
    return 0;
}

int Native_507e_ChrSetAutoTalkOf(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int r1;
    int r2;
    Actor *r3;
    Chr *r4;

    r1 = AtelPopStackInteger(a, ctx);
    r2 = AtelPopStackInteger(a, ctx);
    r3 = AtelGetBasicWork(r2);
    r4 = AtelGetCharHandle(r3);
    CHR_EVENT_ASSERT(r4, 1671);
    if (r4 == 0) {
        return 0;
    }
    Ch_MouthSetAutoTalk(r4, r1);
    return 0;
}

int Native_507f_ChrSetModelAlpha(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float r1;
    int r2;
    Chr *r3;

    r1 = AtelPopStackFloat(a, ctx);
    r2 = AtelPopStackInteger(a, ctx);
    r3 = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(r3, 1682);
    if (r3 == 0) {
        return 0;
    }
    Ch_ModelSetAlpha(r3, r2, r1);
    return 0;
}

int Native_5080_ChrSetHitHeight(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float r1;
    Chr *r2;

    r1 = AtelPopStackFloat(a, ctx);
    r2 = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(r2, 1694);
    if (r2 == 0) {
        return 0;
    }
    Ch_SetHitHeight(r2, r1);
    return 0;
}

int Native_5081_ChrSetChocobo(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 1703);
    if (chr == 0) {
        return 0;
    }
    Ch_SetChocobo(chr, AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_5082_ChrSetClothEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 1712);
    if (chr == 0) {
        return 0;
    }
    Ch_ClothSetEnable(chr, AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_5083_ChrSetClipMode(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;

    chr = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(chr, 1721);
    if (chr == 0) {
        return 0;
    }
    Ch_Vu1SetClipmode(chr, AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_5084_ChrSetNeckSpeed(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float r1;
    Chr *r2;

    r1 = AtelPopStackFloat(a, ctx);
    r2 = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(r2, 1732);
    if (r2 == 0) {
        return 0;
    }
    Ch_NeckSetSpeed(r2, r1);
    return 0;
}

int Native_5085_ChrSetShadowHeight(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float r1;
    Chr *r2;

    r1 = AtelPopStackFloat(a, ctx);
    r2 = AtelGetCharHandle(a);
    CHR_EVENT_ASSERT(r2, 1742);
    if (r2 == 0) {
        return 0;
    }
    Ch_ShadowSetHeight(r2, r1);
    return 0;
}

int Native_5086_ChrRequestBoneUpdate(Actor *a)
{
    Chr *c = AtelGetCharHandle(a);

    CHR_EVENT_ASSERT(c, 1751);
    if (!c) {
        return 0;
    }
    Ch_ReserveCalcNorm(c);
    return 0;
}

int Native_5087_ChrRefreshAllBones(void) {
    Ch_AllReserveCalcNorm();
    return 0;
}

int Native_5088_ChrSetShadeId(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *c = AtelGetCharHandle(a);
    int n = AtelPopStackInteger(a, ctx);
    float v = AtelPopStackFloat(a, ctx);

    CHR_EVENT_ASSERT(c, 1770);
    if (c == 0) {
        return 0;
    }
    Ch_SetShadeID(c, v, n);
    return 0;
}

int Native_5089_ChrPlayMotionIncl(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_ChrPlayMotionByMode(a, c, 2, 0);
    return 0;
}

int Native_508a_ChrPlayInclOf(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_ChrPlayMotionByMode(a, c, 2, 1);
    return 0;
}

int Native_508b_ChrPlayMotionIncl(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_ChrPlayMotionByMode(a, c, 2, 0);
    return 0;
}

int Native_508c_ChrPlayInclOf(Actor *a, AtelOpState *b, ScriptCtx *c)
{
    Atel_ChrPlayMotionByMode(a, c, 2, 1);
    return 0;
}

int Native_508d_ChrTexAnimTimer(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 1806);
    if (chr == 0) {
        return 0;
    }
    Ch_TextureSetAnimTimer(chr, v1);
    return 0;
}

int Native_508e_ChrSetClothGravity(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Chr *chr;
    int v1;

    chr = AtelGetCharHandle(a);
    v1 = AtelPopStackInteger(a, ctx);
    CHR_EVENT_ASSERT(chr, 1817);
    if (chr == 0) {
        return 0;
    }
    Ch_ClothEnableGrav(chr, v1);
    return 0;
}
