/* tu_215 0x1ea000-0x1ef4e8: low; unk_1EA000 (config/tu_map.tsv) */
/* ATEL script functions of the battle group (0x70xx and 0x71xx), used by battle scripts. They give commands and
 * search targets, read and set character properties, move characters straight or along splines, and play voices and
 * sounds. Others set and read the debug switches, or return angles and sizes for the camera. Most act on the
 * character of the calling script or on characters it selects. */
#include "common.h"
#include "ffx/chr_shade.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_ids.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_queue.h"
#include "ffx/battle_ui_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ms_move.h"

int Native_7080_btlChangeAuron(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    Chr *c = MsGetChrHandle(BTL_AURON);
    if (c != 0) {
        TkChPatchM160(c, v);
    }
    return 0;
}

int Native_7086_btlUseChrMpLimit(Actor *a) {
    MsUseChrMpLimit(*AtelGetBattleIdAdrs2(a));
    return 0;
}

int Native_7098_btlCheckDefenseMotion(Actor *a) {
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
        return MsCheckDefenseMotion(MsGetChr(id));
    }
    return 0;
}

int Native_709a_btlCheckPoison(Actor *a) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR && g_BtlTurnEndActor == id) {
        return 0;
    }
    return 1;
}

int Native_70b5_btlResetMotionSpeed(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        MsGetChr(id)->motionSpeedNormal = 0xFFFF;
    }
    return 0;
}

int Native_709e_btlSetMotionSignal(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    return MsEffectSignal(Battle_FirstSelectedActor(id, z, 0, 1), y, x);
}

int Native_70d7_btlSetDamageMotion(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);
    int other = id != h;
    if (MsGetChr(MsGetChr(h)->damageChr)->condition.bytes.death == 0) {
        MsDamageSetMotion(h, x, other);
    }
    return 0;
}

int Native_70e2_btlSetTexAnime(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    BtlChr *c = MsGetChr(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1));
    if (c->chr != 0) {
        Ch_TextureSetAnim(c->chr, 4, x);
    }
    return 0;
}

int Native_70d8_btlSetAnimaChainOff(Actor *a, AtelOpState *u, ScriptCtx *c) {
    int v = AtelPopStackInteger(a, c);
    g_BtlAnimaChainOff = v & 1;
    return v;
}

s8 Native_70db_btlGetAnimaChainOff(void) {
    return g_BtlAnimaChainOff;
}

int Native_70d9_btlExeAnimaChainOff(void) {
    BtlChr *c = MsGetChr(BTL_ANIMA);
    if (c->chr != 0) {
        Ch_ModelSetHide(c->chr, 1, btl.animaChainOff);
    }
    return btl.animaChainOff;
}

int Native_7102_btlFaseTarget(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);
    BtlChr *c;
    x = Battle_FirstSelectedActor(id, x, 0, 1);
    c = MsGetChr(h);
    if (x < 0) {
        x = BTL_NO_ACTOR;
    }
    c->headTargetDelay = 1;
    c->headTargetId = x;
    return x;
}

int Native_7103_btlFaseTargetXYZ(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    float v[3];
    int id = *AtelGetBattleIdAdrs2(a);
    Chr *o;
    v[2] = AtelPopStackFloat(a, ctx);
    v[1] = AtelPopStackFloat(a, ctx);
    v[0] = AtelPopStackFloat(a, ctx);
    o = MsGetChrHandle(Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1));
    if (o != 0) {
        Ch_NeckSetTargetPos(o, v);
    }
    return 0;
}

s8 Native_710a_btlSetSummonTiming(void) {
    s8 r = btl.chrMotionOutStarted;
    btl.chrMotionOutStarted = 1;
    return r;
}

int Native_710b_btlWaitSummonTiming(Actor *a) {
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    AtelGetBattleIdAdrs2(a);
    if (g_BtlChrMotionOutStarted == 0) {
        r = 0;
    }
    return r;
}

int Native_710d_btlDefensePosOff(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        MsGetChr(id)->defensePosOn = 0;
    }
    return 0;
}

int Native_7110_btlMouseOn(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);
    int v = AtelPopStackInteger(ctx, arg);
    int r = Battle_FirstSelectedActor(id, v, 0, 1);
    void *p = MsGetChrHandle(r);

    if (p != 0) {
        Ch_MouthSetAutoTalk(p, 1);
    }
    return r;
}

#ifndef FFX_TARGET_JP
int Native_7122_ChrSetAutoTalk(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);
    int v = AtelPopStackInteger(ctx, arg);
    int r = Battle_FirstSelectedActor(id, v, 0, 1);
    void *p = MsGetChrHandle(r);

    if (p != 0) {
        Ch_MouthSetAutoTalk(p, 1);
    }
    return r;
}
#endif

int Native_7111_btlMouseOff(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);
    int v = AtelPopStackInteger(ctx, arg);
    int r = Battle_FirstSelectedActor(id, v, 0, 1);
    void *p = MsGetChrHandle(r);

    if (p != 0) {
        Ch_MouthSetAutoTalk(p, 0);
    }
    return r;
}

int Native_711a_btlSetWind(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    Chr *c = MsGetChrHandle(Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1));

    if (c != 0) {
        Ch_WindSet(c, x, y, z);
    }
    return 0;
}

int Native_711d_btlSetShadowHeight(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    float v = AtelPopStackFloat(a, ctx);
    if (id != BTL_NO_ACTOR) {
        Chr *c = MsGetChrHandle(id);
        if (c != 0) {
            Ch_ShadowSetHeight(c, v);
        }
    }
    return 0;
}

#if !defined(FFX_BTL_LEGACY) || defined(FFX_TARGET_SEP28)
#define BTL_NATIVE_TRACE
#endif
#if defined(BTL_NATIVE_TRACE) || defined(FFX_TARGET_OPM)
#define BTL_COMMAND_TRACE
#endif

int Native_700b_btlSetDirectCommand(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    int r = 0;
    int v;
    BtlChr *c;

    if (id != BTL_NO_ACTOR) {
        c = MsGetChr(id);
        v = MsAutoCommandStatusCheck(c, 0, c->params.provokeCommandFlag == 0, 1);
#ifdef BTL_NATIVE_TRACE
        printf(g_MsDirectCommandFmt, id, x, MsGetChrBit(id, y, 0, 1), v);
#endif
        if (v != 0 && g_BtlAutoOff == 0) {
            MsActCommandAdd(id, x, MsGetChrBit(id, y, 0, 1), 0, -1);
            r = 1;
        }
    }
    return r;
}

int Native_705a_btlSetAbsCommand(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int r = 0;
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
        r = 1;
        MsActCommandAdd(id, x, MsGetChrBit(id, y, 0, 1), 1, -1);
    }
    return r;
}

s32 Native_7117_btlSetDeathCommand(Actor *actor, AtelOpState *unused, ScriptCtx *ctx)
{
#ifndef FFX_BTL_LEGACY
    BtlChr *chr;
#endif
    s32 target;
    s32 cmd;
    s32 ok;
    u8 id;

    ok = 0;
    cmd = AtelPopStackInteger(actor, ctx);
    target = AtelPopStackInteger(actor, ctx);
    id = *AtelGetBattleIdAdrs2(actor);
    if (id != BTL_NO_ACTOR) {
        ok = 1;
#ifndef FFX_BTL_LEGACY
        chr = MsGetChr(id);
        if (chr->deathReturn != 0) {
            MsMotionPosCheck(id, chr);
        }
#endif
        MsActCommandAdd(id, cmd, MsGetChrBit(id, target, 0, 1), 1, 0x40);
    }
    return ok;
}

int Native_700f_GetActorProperty(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int a = AtelPopStackInteger(ctx, arg);
    int b = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);
    int out;

    MsGetChrStatInfo(id, a, b, &out);
    return out;
}

int Native_70aa_GetSelfProperty(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);
    int out;

    MsGetChrStatInfo(id, v, BTL_SELECT_SELF, &out);
    return out;
}

int Native_7018_SetActorsProperty(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    return MsSetChrStatInfo(*AtelGetBattleIdAdrs2(a), y, z, x);
}

int Native_SetActorProperty(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int a = AtelPopStackInteger(ctx, arg);
    int b = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    return MsSetChrStatInfo(id, b, BTL_SELECT_SELF, a);
}

float Native_70a7_btlGetMotionData(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int a = AtelPopStackInteger(ctx, arg);
    int b = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    return MsGetChrMotionInfo(Battle_FirstSelectedActor(id, b, 0, 1), a);
}

float Native_70ac_ChrGetMotionInfo(Actor *a, int unused, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    return MsGetChrMotionInfo(*AtelGetBattleIdAdrs2(a), v);
}

s32 Native_70a8_ChrSetMotionInfo(Actor *actor, AtelOpState *unused, ScriptCtx *ctx)
{
    float value;
    s32 selector;
    s32 property;

    value = AtelPopStackFloat(actor, ctx);
    property = AtelPopStackInteger(actor, ctx);
    selector = AtelPopStackInteger(actor, ctx);
    MsSetChrMotionInfo(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(actor), selector, 0, 1), property, value);
    return 0;
}

int Native_70b2_SetSelfFloatProperty(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int i = AtelPopStackInteger(a, ctx);
    MsSetChrMotionInfo(*AtelGetBattleIdAdrs2(a), i, f);
    return 0;
}

/* This search first excludes dead actors and actors without a targeting cursor.
 * The following search variants leave that filtering to the script. */
int Native_7010_btlSearchChr(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int d = AtelPopStackInteger(a, ctx);
    int c = AtelPopStackInteger(a, ctx);
    int b = AtelPopStackInteger(a, ctx);
    int m = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    int out;

    m = MsActTargetSearch(id, m, 4, 0, 5, 0, 0, 0);
    m = MsActTargetSearch(id, m, 0x52, 0, 5, 0, 1, 0);
    m = MsActTargetSearch(id, m, b, c, 4, d, 1, &out);
    MsSetChrTarget(id, m);
    return out;
}

int Native_7025_btlSearchChr2(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int w = AtelPopStackInteger(a, ctx);
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    int out;
    MsSetChrTarget(id, MsActTargetSearch(id, z, y, x, 4, w, 0, &out));
    return out;
}

int MsSearchScriptTarget(int id, int commandId, int selector, int stat, int unused, int mode)
{
    int out;
    int candidates = MsGetChrBit(id, selector, 0, 1);
    int matches = MsActTargetSearch(id, selector, stat, unused, 4, mode, 0, &out);

    MsSetChrTarget(id, MsGetSameTarget(id, candidates, matches, commandId));
    return out;
}

int Native_70f9_btlSearchChr3(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int r = AtelPopStackInteger(a, ctx);
    int s = AtelPopStackInteger(a, ctx);
    int t = AtelPopStackInteger(a, ctx);
    return MsSearchScriptTarget(*AtelGetBattleIdAdrs2(a), t, s, r, q, p);
}

int Native_7069_btlSearchChrCamera(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int out;
    int p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int r = AtelPopStackInteger(a, ctx);
    int s = AtelPopStackInteger(a, ctx);
    MsActTargetSearch(0, s, r, q, 7, p, 0, &out);
    return out;
}

int Native_7019_btlGetReCom(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        return MsActReCommand(id);
    }
    return 0;
}

int Native_701a_GetComInfo(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    return MsGetComInfo(id, y, x);
}

int Native_7078_ChrGetComInfo(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    return MsGetComInfo(Battle_FirstSelectedActor(id, z, 0, 1), y, x);
}

int Native_701b_btlChangeReCom(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
        MsActChangeCommand(id, x, MsGetChrBit(id, y, 0, 1));
    }
    return 0;
}

int Native_701e_btlCountChr(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int n = 0;
    int y = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    int i;
    y = MsGetChrBit(id, y, 0, 1);
    x = MsGetChrBit(id, x, 0, 1);
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((y >> i) & 1) {
            n += (x >> i) & 1;
        }
    }
    return n;
}

int Native_7021_btlGetChrNum(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int i = AtelPopStackInteger(a, ctx);

    i = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), i, 0, 1);
    if (i >= 0) {
        return MsGetChr(i)->chrNum;
    }
    return -1;
}

int Native_70a1_btlGetChrNum2(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int i;
    int h = AtelPopStackInteger(a, ctx);
    h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), h, 0, 1);
    if (h < 0) {
        return BTL_NO_ACTOR;
    }
    if (MsGetRamChrMonster(h) != 0) {
        return MsGetChr(h)->id;
    }
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        if (g_BtlParty[i] == h) {
            return BTL_SELECT_PARTY_SLOT_0 - i;
        }
    }
    return BTL_NO_ACTOR;
}

int Native_7037_btlAddCom(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    return MsChrAddExtraCommand(*AtelGetBattleIdAdrs2(a), x, y, 1);
}

int Native_7038_btlDelCom(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    return MsChrDelExtraCommand(*AtelGetBattleIdAdrs2(a), x, y);
}

int Native_703b_btlSetCommandUse(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int n = 0;
    int i = 0;
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    z = MsGetChrBit(*AtelGetBattleIdAdrs2(a), z, 0, 1);
    for (; i < BTL_CHR_MAX; i++) {
        if ((z >> i) & 1) {
            MsSetCommandUse(i, y, x);
            n++;
        }
    }
    return n;
}

int Native_704f_btlSetEventChrFlag(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);
    int mask = AtelPopStackInteger(a, ctx);
    int i;

    mask = MsGetChrBit(*AtelGetBattleIdAdrs2(a), mask, 0, 1);
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            MsGetChr(i)->eventChr = v;
        }
    }
    return 0;
}

extern char g_MsChrStatusResetFmt[];
extern char g_MsEffectCheckFmt[];

/* International and PAL split the reset loop out of the script handler. */
#ifdef FFX_BTL_LEGACY
void Native_7050_btlResetParam(Actor *actor, int *result, ScriptCtx *ctx)
#else
int MsChrRelifeByMask(Actor *actor, int mask, int resetStatusEffects)
#endif
{
    int ret = 0;
    int i;

#ifdef FFX_BTL_LEGACY
    int mask = AtelPopStackInteger(actor, ctx);
    mask = MsGetChrBit(*AtelGetBattleIdAdrs2(actor), mask, 0, 1);
#endif
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            BtlChr *c = MsGetChr(i);
            u8 iconType = c->params.iconType;
            u8 iconNumber = c->params.iconNumber;
            int ctb;
            Chr *chr;
            int out;

            MsSetRamChr(0, i);
            c->params.iconType = iconType;
            c->params.iconNumber = iconNumber;
            MsRelife(i, c, 1);
            c->liveMotion = 0;
            ctb = MsGetRomCTBcount(c->params.agility) * 3;
            c->params.baseCtb = ctb;
            c->params.ctb = ctb;
            chr = c->chr;
            if (chr != 0) {
                Ch_SetShadeCol(chr, 1.0f, 1.0f, 1.0f, 0);
                Ch_SetTransparent(chr, 1.0f, 0);
                Ch_SetHideEffect(chr, 0);
#ifdef FFX_BTL_LEGACY
                op_chr_status_reset_exception(chr);
#else
                if (resetStatusEffects != 0) {
                    printf(g_MsChrStatusResetFmt, chr);
                    op_chr_status_reset_exception_wrap(chr);
                    printf(g_MsEffectCheckFmt, i);
                }
#endif
            }
            MsStatusEffectCheck(i);
            MsSetMotion(i, 0x27, 0, 0, 1, actor, &out);
            if (out != 0) {
                ret = 1;
            }
        }
    }
#ifdef FFX_BTL_LEGACY
    *result = ret;
#else
    return ret;
#endif
}

#ifndef FFX_BTL_LEGACY
int Native_7050_btlResetParam(Actor *a, int *out, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int r = MsChrRelifeByMask(a, MsGetChrBit(*AtelGetBattleIdAdrs2(a), v, 0, 1), -1);
    *out = r;
    return r;
}
#endif

int Native_7050_btlResetParam_Poll(int a, int *b) {
    return MsGetNativePollResult(b);
}

int Native_706a_btlCheckTargetOwn(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    BtlChr *c;
    v = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), v, 0, 1);
    if (v >= 0) {
        c = MsGetChr(v);
        v = 1 << v;
        if (v == c->targets) return 0;
    }
    return -1;
}

s8 Native_708d_btlGetLastActionChr(void) {
    return g_MsTurnActor;
}

s8 Native_70ae_btlGetLastDeathChr(void) {
    return g_MsDyingChr;
}

int Native_7091_btlChangeChrName(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *dst, *src;
    int i;
    y = Battle_FirstSelectedActor(id, y, 0, 1);
    x = Battle_FirstSelectedActor(id, x, 0, 1);
    dst = MsGetChr(y);
    src = MsGetChr(x);
    for (i = 0; i < BTL_NAME_SIZE; i++) {
        dst->params.name[i] = src->params.name[i];
    }
#ifndef FFX_BTL_LEGACY
    dst->nameConvertOn = src->nameConvertOn;
#endif
    return 0;
}

int Native_70dc_btlChangeChrNameID(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    BtlChr *c = MsGetChr(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1));
    u8 *t = g_BtlFileText;
    u8 *src = 0;
    int i;
    if (t != 0) {
        src = t + ((BattleTextOffset *)t)[x * 2 + MsGetSaveConfigHiragana()].offset;
    }
    if (src != 0) {
        for (i = 0; i < BTL_NAME_SIZE; i++) {
            c->params.name[i] = src[i];
        }
    }
    return 0;
}

s8 Native_7096_btlGetReflect(void) {
    return g_BtlReflected;
}

int Native_70c5_btlCheckRetBtlPos(void) {
    return g_BtlCheckPartyPos != 0;
}

int Native_70cc_btlSetOwnTarget(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int v = MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1);
    MsGetChr(id)->targets = v;
    return v;
}

int Native_70cd_btlAddOwnTarget(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int v = AtelPopStackInteger(a, ctx);
    int r = MsGetChrBit(id, v, 0, 1);
    MsGetChr(id)->targets |= r;
    return r;
}

int Native_70ce_btlSubOwnTarget(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int v = AtelPopStackInteger(a, ctx);
    int r = MsGetChrBit(id, v, 0, 1);
    MsGetChr(id)->targets &= ~r;
    return r;
}

int Native_70d5_btlSetSummoner(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    v = Battle_FirstSelectedActor(id, v, 0, 1);
    MsGetChr(id)->params.summonerId = v;
    return v;
}

void Native_70d6_btlGetAssumeDamage(Actor *a, void *unused, ScriptCtx *ctx) {
    int command = AtelPopStackInteger(a, ctx);
    int target = AtelPopStackInteger(a, ctx);
    int user = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    BattleActionData *cmd;

    user = Battle_FirstSelectedActor(id, user, 0, 1);
    target = Battle_FirstSelectedActor(id, target, 0, 1);
    cmd = MsGetCommand(user, 0, -1, 0, &command);
    MsCalcDamageCommand(MsGetChr(user), MsGetChr(target), cmd, cmd->damageFormula, cmd->power, 0, cmd->damageFlags, 0, 0, 0, 0);
}

static inline int battleCheckSource(Actor *a, int checkStatus)
{
    int r = 0;
    int source;
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c;
    BtlChr *t;

    if (id != BTL_NO_ACTOR) {
        c = MsGetChr(id);
        source = c->actionSourceId;
        if (source != BTL_NO_ACTOR) {
            t = MsGetChr(source);
            if (!checkStatus || MsAutoCommandStatusCheck(c, 0, 0, 1) != 0) {
                r = t->activeCommandSub == 0;
            }
        }
    }
    return r;
}

int Native_70e0_btlGetReaction(Actor *a)
{
    return battleCheckSource(a, 1);
}

int Native_70e1_btlGetNormalAttack(Actor *a)
{
    return battleCheckSource(a, 0);
}

void Native_70e7_btlSetRandomTarget(Actor *a, void *unused, ScriptCtx *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c = MsGetChr(id);
    s32 v = AtelPopStackInteger(a, ctx);
    BattleActionData *r = MsGetCommand(id, 0, -1, 0, &v);

    c->targets = MsGetCommandTarget(id, v, ((r->targeting >> 1) & 1) ^ 1, 1);
}

int MsSetCommandScriptTarget(int id, int commandId, int mode)
{
    int i;
    BtlChr *c = MsGetChr(id);
    int mask = MsGetCommandTarget2(id, commandId, mode, 1);
    int v;

    c->targets = mask;
    v = MsCheckUseCommand(id, MsGetComData(commandId, 0), 0);
    if (v < 0) {
        mask = 0;
    }
#ifdef BTL_COMMAND_TRACE
    printf(g_MsCommandTargetDebugFmt, id, commandId, v, c->targets, mask);
#endif
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
#ifdef BTL_COMMAND_TRACE
            printf(g_MsCommandTargetIdFmt, i);
#endif
        }
    }
#ifdef BTL_COMMAND_TRACE
    printf(g_MsCommandScriptTargetNewlineStr);
#endif
    return mask;
}

int Native_70f4_btlGetCommandTarget(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    return MsSetCommandScriptTarget(id, y, x);
}

int Native_70ec_btlGetItemNum(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    return MsGetSaveItemNum(AtelPopStackInteger(ctx, arg));
}

int Native_70ed_btlGetItem(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    return MsSaveItemUse(y, x);
}

int Native_70f1_btlCommandClear(Actor *a) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlPlyWin *win = &btl_ply_win[id];
    int i;
    for (i = 0; i < 20; i++) {
        win->commands[i] = SLOT_EMPTY;
    }
    return 0;
}

int Native_70f2_btlCommandSet(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);
    u16 *list = btl_ply_win[*AtelGetBattleIdAdrs2(a)].commands;
    int i;

    for (i = 0; i < 20; i++) {
        if (list[i] == SLOT_EMPTY) {
            list[i] = v;
            break;
        }
    }
    return 0;
}

int Native_70f5_btlCheckUseCommand(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int h = AtelPopStackInteger(a, ctx);
    int v;

    h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), h, 0, 1);
    v = MsCheckUseCommand(h, MsGetComData(x, 0), 0);
#ifdef BTL_COMMAND_TRACE
    printf(g_MsUseCommandDebugFmt, h, x, v);
#endif
    return v;
}

int Native_7106_btlCheckGetCommand(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    return MsGetSaveCommand(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1), x);
}

int MsRandCheck(int commandId, int threshold)
{
    int roll;

    if (threshold < 0) {
        return 1;
    }
    if (commandId == 0 || g_BtlRandFixed == 0) {
        roll = (u8)brnd(0x12);
#ifdef BTL_COMMAND_TRACE
        printf(g_MsRandCheckDebugFmt, commandId, roll, threshold);
#endif
        return roll < threshold;
    }
    return commandId == g_BtlRandFixed;
}

int Native_70f3_btlCheckMegasRandom(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    return MsRandCheck(y, x);
}

int Native_70fa_btlSetMegasRandomCommand(Actor *a, AtelOpState *u, ScriptCtx *c) {
    g_BtlRandFixed = AtelPopStackInteger(a, c);
    return 0;
}

u16 Native_70fc_btlGetMegasRandomCommand(void) {
    return g_BtlRandFixed;
}

int Native_70f6_btlInitCommandBuffer(void) {
    g_BtlScriptListCount = 0;
    g_BtlScriptListIndex = 0;
    return 0;
}

int Native_70f7_btlSetCommandBuffer(Actor *a, AtelOpState *u, ScriptCtx *c) {
    int v = AtelPopStackInteger(a, c);
    if (g_BtlScriptListCount < 16) {
        g_BtlScriptList[g_BtlScriptListCount] = v;
        g_BtlScriptListCount++;
    }
    return v;
}

int Native_70f8_btlGetCommandBuffer(void) {
    int r = 0;
    if (g_BtlScriptListIndex < g_BtlScriptListCount) {
        int i = g_BtlScriptListIndex;
        g_BtlScriptListIndex++;
        r = g_BtlScriptList[i];
    }
    return r;
}

int Native_70fb_btlGetCommandTargetSearch(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int r = BTL_NO_ACTOR;
    u8 id = *AtelGetBattleIdAdrs2(a);
    int t = AtelPopStackInteger(a, ctx);
    int s = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int p = AtelPopStackInteger(a, ctx);
    int x = AtelPopStackInteger(a, ctx);

    if (MsSetCommandScriptTarget(id, x, p) != 0 && MsRandCheck(x, t) != 0) {
        int v = MsSearchScriptTarget(id, x, BTL_SELECT_TARGETS, q, 0, s);

        if (v != BTL_NO_ACTOR) {
            r = v;
        }
    }
    return r;
}

int Native_70fd_btlSetUpLimit(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c = MsGetChr(id);
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    if (g_BtlRandFixed == 0) {
        c->params.gainPending = 1;
        c->params.gainHit = 0;
        c->params.energyGain[0] = x;
        c->params.energyGain[1] = x;
        c->params.overdriveGain[0] = y;
        c->params.overdriveGain[1] = y;
    }
    return id;
}

int Native_70fe_btlSetUpLimit2(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    BtlChr *c = MsGetChr(*AtelGetBattleIdAdrs2(a));
    int p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int r = AtelPopStackInteger(a, ctx);
    int s = AtelPopStackInteger(a, ctx);
    c->params.overdriveGain[1] = s;
    c->params.gainPending = 1;
    c->params.energyGain[0] = p;
    c->params.overdriveGain[0] = q;
    c->params.energyGain[1] = r;
    c->params.gainHit = 0;
    return 0;
}

int Native_70ff_btlSetDeltaTarget(Actor *a) {
    int v = MsGetChr(*AtelGetBattleIdAdrs2(a))->targets;
    g_BtlScriptTargets = v;
    return v;
}

s32 Native_7109_btlSetAppear(Actor *actor, AtelOpState *unused, ScriptCtx *script)
{
    BtlChr *chr;
    float value;
    s32 kind;
    s32 mask;
    s32 id;
    s32 count;
    u8 actor_id;

    count = 0;
    id = 0;
    actor_id = *AtelGetBattleIdAdrs2(actor);
    MsGetChr(actor_id);
    value = AtelPopStackFloat(actor, script);
    kind = AtelPopStackInteger(actor, script);
    mask = MsGetChrBit(actor_id, AtelPopStackInteger(actor, script), 0, 1);
    do
    {
        if ((mask >> id) & 1)
        {
            count += 1;
            chr = MsGetChr(id);
            if (chr->chr != 0)
            {
                chr->appearSet = 1;
                if (kind != 0)
                {
                    MsSetChrGravity(id, 0);
                    chr->flying = 1;
                    chr->heightMode = 0;
                }
                chr->battleHeightOffset = value;
                chr->appearMotionFlag = 0;
            }
        }
        id += 1;
    } while (id < BTL_CHR_MAX);
    return count;
}

void MsSetMove(int id, int mode, int targetId, float initialSpeed, int frames, int accelRatio, int brakeRatio,
               float targetOffset, float offset14C, float heightScale, float verticalAccel);

BtlChr *Atel_BtlMoveTargetDist(Actor *actor, void *unused, ScriptCtx *ctx, float verticalAccel)
{
    BtlChr *chr = 0;
    float heightScale = AtelPopStackFloat(actor, ctx);
    float offset14C = AtelPopStackFloat(actor, ctx);
    float targetOffset = AtelPopStackFloat(actor, ctx);
    int brakeRatio = AtelPopStackInteger(actor, ctx);
    int accelRatio = AtelPopStackInteger(actor, ctx);
    int frames = AtelPopStackInteger(actor, ctx);
    float initialSpeed = AtelPopStackFloat(actor, ctx);
    int mode = AtelPopStackInteger(actor, ctx);
    u8 id = *AtelGetBattleIdAdrs2(actor);

    if (id != BTL_NO_ACTOR && frames > 0) {
        chr = MsGetChr(id);
        MsSetMove(id, mode, chr->moveTargetId, initialSpeed, frames, accelRatio, brakeRatio,
                  targetOffset, offset14C, heightScale, verticalAccel);
    }
    return chr;
}

int Native_700c_btlMove(Actor *a, AtelOpState *b, ScriptCtx *c) {
    Atel_BtlMoveTargetDist(a, b, c, 0.0f);
    return 0;
}

int Native_7085_btlMoveAttack(Actor *a, AtelOpState *b, ScriptCtx *ctx) {
    BtlChr *c = Atel_BtlMoveTargetDist(a, b, ctx, 0.0f);
    if (c != 0) {
        c->moveAttack = 1;
    }
    return 0;
}

int Native_7053_btlMoveJump(Actor *a, AtelOpState *b, ScriptCtx *c) {
    Atel_BtlMoveTargetDist(a, b, c, AtelPopStackFloat(a, c));
    return 0;
}

extern float sqrtf(float);
extern int MsGetDirDivide(float *, float *, int, int, int);

int Native_702c_btlSetHoming(Actor *a, AtelOpState *b, ScriptCtx *ctx)
{
    float pos0[4];
    float pos1[4];
    float polar0;
    float polar1;
    float dir;
    u8 id = *AtelGetBattleIdAdrs2(a);
    float f26 = AtelPopStackFloat(a, ctx);
    float f24 = AtelPopStackFloat(a, ctx);
    float f27 = AtelPopStackFloat(a, ctx);
    float f23 = AtelPopStackFloat(a, ctx);
    float f25 = AtelPopStackFloat(a, ctx);
    float f21 = AtelPopStackFloat(a, ctx);
    float f22 = AtelPopStackFloat(a, ctx);
    float f20 = AtelPopStackFloat(a, ctx);
    int mode = AtelPopStackInteger(a, ctx);
    int ret = 0;

    if (id != BTL_NO_ACTOR) {
        BtlChr *chr = MsGetChr(id);
        float t_off;
        float dist;
        float f_frames;
        int frames;
        float diff;
        float ff;
        float ff2;

        chr->maxSpeed = f22;
        chr->moveTargetPosSet = 0;
        chr->moveSpeed = f20;
        chr->moveAccel = f21;
        chr->targetOffset = 0.0f;
        chr->moveHeightScale = 0.0f;
        chr->moveMode = mode | BTL_MOVE_HOMING;
        MsGetChrPos(id, pos0);
        t_off = MsGetMoveTargetPos(id, chr, mode, pos1, 0);
        if (chr->gravityMode == 0) {
            dist = MsPointLen(pos0, pos1);
        } else {
            dist = MsPointLen2D(pos0, pos1);
        }
        dist -= t_off;
        if (f21 == 0.0f) {
            frames = (int)(dist / f20);
        } else {
            float disc = f20 * f20 + (f21 + f21) * dist;
            frames = (int)((-f20 + sqrtf(disc)) / f21);
        }
        chr->moveFrame = 0;
        chr->moveFrames = frames;
        MsVectorRect2Polar(pos1, pos0, &polar0, &polar1, 0);
        MsGetChrDir(id, &dir);
        dir = MsNearRag(0.0f, dir);
        polar0 = MsNearRag(dir, polar0);
        diff = polar0 - dir;
        chr->turnDelta = diff;
        if ((double)diff < 0.0) {
            diff = -diff;
        }
        chr->direction = dir;
        if (chr->directionFixFlag != 0) {
            chr->homingRate = 0.0f;
            ff = (float)frames;
        } else {
            ff = (float)frames;
            chr->homingRate = (diff * f26) / ff;
        }
        diff = (polar0 - dir) * f25;
        polar0 -= diff;
        if ((double)diff < 0.0) {
            diff = -diff;
        }
        ff2 = (float)(frames * 2);
        chr->moveYaw = polar0;
        chr->yawAccel = f23;
        chr->yawSpeed = ((diff + diff) - f23 * ff * ff) / ff2;
        polar1 = MsNearRag(0.0f, polar1);
        diff = polar1 * f27;
        polar1 -= diff;
        if ((double)diff < 0.0) {
            diff = -diff;
        }
        chr->movePitch = polar1;
        chr->pitchAccel = f24;
        chr->pitchSpeed = ((diff + diff) - f24 * ff * ff) / ff2;
        ret = MsGetDirDivide(pos1, pos0, id, 0x10, 1);
    }
    return ret;
}

int Native_70bb_btlMoveLeave(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c;
    if (id != BTL_NO_ACTOR) {
        c = MsGetChr(id);
        c->moveFrames = v;
        c->moveMode = BTL_MOVE_VELOCITY;
        c->moveFrame = 0;
        c->moveTargetPosSet = 0;
    }
    return 0;
}

int Native_702d_btlResetMove(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        MsMotionSpeedReset(MsGetChr(id));
    }
    return 0;
}

int Native_7030_btlGetMoveFlag(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        return MsGetChr(id)->moveFlag;
    }
    return 0;
}

int Native_7046_btlSplineStart(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsMoveSplineSet(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_7047_btlSplineRegist(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    MsMoveSplineRegist(AtelPopStackInteger(a, ctx), id, x, 0);
    return 0;
}

int Native_7048_btlSplineRegistPos(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    float v[4]; /* MsMoveSplineRegist copies a quadword, only XYZ are used. */
    v[2] = AtelPopStackFloat(a, ctx);
    v[1] = AtelPopStackFloat(a, ctx);
    v[0] = AtelPopStackFloat(a, ctx);
    MsMoveSplineRegist(AtelPopStackInteger(a, ctx), 0, 0, v);
    return 0;
}

int Native_7049_btlSplineMove(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    float f = AtelPopStackFloat(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    MsMoveSpline(AtelPopStackInteger(a, ctx), id, y, f, x);
    return 0;
}

s32 Native_7076_btlBallSplineMove(Actor *actor, AtelOpState *unused, ScriptCtx *ctx)
{
    BtlChr *chr;
    float homingRate;
    s32 frames;
    s32 turnSign;
    u8 id;

    id = *AtelGetBattleIdAdrs2(actor);
    turnSign = AtelPopStackInteger(actor, ctx);
    homingRate = AtelPopStackFloat(actor, ctx);
    frames = AtelPopStackInteger(actor, ctx);
    MsInitBallSpline(id);
    chr = MsGetChr(id);
    chr->moveFrames = frames;
    chr->moveFrame = 0;
    MsSetBallSpline(id);
    MsMoveSpline(2, id, frames, homingRate, turnSign);
    chr->moveFrame = 1;
    return 0;
}

int Native_704a_btlCheckMove(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int n = 0;
    int i;
    int id = *AtelGetBattleIdAdrs2(a);
    int bits = MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1);
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((bits >> i) & 1) {
            if (MsGetChr(i)->moveMode != BTL_MOVE_IDLE) {
                n++;
            }
        }
    }
    return n;
}

int Native_702a_btlCheckBtlPos(Actor *a)
{
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c = MsGetChr(id);

    if (id != BTL_NO_ACTOR) {
        return c->adjustPos;
    }
    return 0;
}

s8 Native_708e_btlCheckBtlPos2(Actor *actor)
{
    BtlChr *chr;
    float savedTolerance;
    s8 savedGravity;
    u8 id;

    id = *AtelGetBattleIdAdrs2(actor);
    chr = MsGetChr(id);
    if ((chr->params.statusTurns[BTL_SLEEP] != 0) && (chr->flying != 0))
    {
        savedGravity = chr->gravityMode;
        savedTolerance = chr->battlePosTolerance;
        chr->gravityMode = 1;
        chr->battlePosTolerance = 10.0f;
        MsMotionPosCheck(id, chr);
        chr->gravityMode = savedGravity;
        chr->battlePosTolerance = savedTolerance;
    }
    else
    {
        MsMotionPosCheck(id, chr);
    }
    return chr->adjustPos;
}

int Native_707f_btlSetBtlPos(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int v = AtelPopStackInteger(a, ctx);
    MsSetBtlPosReset(Battle_FirstSelectedActor(id, v, 0, 1));
    return 0;
}

int Native_7092_btlGetGroundDist(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int h = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);
    float pos[3];
    MsGetChrPos(h, pos);
    return (int)((MsGetChrGround(h) - pos[1]) * 100.0f);
}

int Native_7093_btlCheckDirFlag(Actor *a)
{
    u8 id = *AtelGetBattleIdAdrs2(a);

    if (id != BTL_NO_ACTOR) {
        return MsCheckRestMotion(id, MsGetChr(id));
    }
    return 0;
}

int Native_7095_btlGetMoveFrameRest(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        return MsGetChrMoveFrameRest(id);
    }
    return 0;
}

int MsBattleStatusMenuless(void)
{
    s8 s = g_BtlStatus;

    if (s == BTL_PHASE_MAIN || s == BTL_PHASE_CONFIRM_RESULT || s == BTL_PHASE_PREPARE_END_MUSIC ||
        s == BTL_PHASE_WAIT_ACTOR_POSITIONS || s == BTL_PHASE_WAIT_RESULT) {
        return 1;
    }
    return 0;
}

void Native_7064_btlVoiceStandby(Actor *ctx, int *out, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    *out = v;
#ifndef FFX_BTL_LEGACY
    g_BtlStreamStandbyId = v;
#endif
}

int Native_7064_btlVoiceStandby_Poll(void) {
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    GetCD();
    if (MsBattleStatusMenuless() != 0) {
        if (msVoiceCheckStanby(1) != 0) {
            r = 0;
        }
    } else {
        r = 0;
    }
    return r;
}

int Native_7064_btlVoiceStandby_Result(Actor *a, int *p) {
    if (*p >= 0) {
        SndStandbyStream(*p);
    }
    return 0;
}

int Native_7065_btlVoiceStart_Poll(void) {
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    GetCD();
    if (MsBattleStatusMenuless() != 0) {
        if (msVoiceCheckStanby(0) != 0) {
            r = 0;
        }
    } else {
        r = 0;
    }
    return r;
}

int Native_7065_btlVoiceStart_Result(void)
{
    SndStartStream();
    return 0;
}

int Native_7066_btlVoiceStop(void)
{
    return MsVoiceStop();
}

int Native_7067_btlGetVoiceStatus(void)
{
    return MsVoiceStatus() != 0;
}

s32 Native_7068_btlVoiceSync_Poll(void) {
    int status = MsVoiceStatus();

    if (status == 0) {
        status = 1;
    } else {
        status = 0;
    }
    return status;
}

int Native_706c_btlSoundEffectNormal(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int slot = AtelPopStackInteger(a, ctx);
    int sel = AtelPopStackInteger(a, ctx);
    int target = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), sel, 0, 1);
    int owner;
    BtlChr *c;
    int h;

    if (target >= 0) {
        owner = MsGetChr(target)->ownerId;
        c = MsGetChr(owner);
        if (c->soundReady != 0 && slot >= 0 && slot < 0x20) {
            h = c->sepIds[slot];
            /* JP retains the trace check with the print removed. */
#if defined(BTL_NATIVE_TRACE) || defined(FFX_TARGET_JP)
            if (btl.debugTrace != 0) {
#ifdef BTL_NATIVE_TRACE
                printf(g_MsSePlayDebugFmt, h, target, owner);
#endif
            }
#endif
            if (h != 0 && btl.lastChrSound != h) {
                MsSEP3Dregist(3, target, h, 0, 0);
                btl.lastChrSound = h;
            }
        }
    }
    return 0;
}

int Native_706d_btlSoundStreamNormal(Actor *a, int *out, ScriptCtx *c) {
    int x = AtelPopStackInteger(a, c);
    int y = AtelPopStackInteger(a, c);
    out[0] = x;
    out[1] = y;
    return y;
}

int Native_706d_btlSoundStreamNormal_Poll(void) {
    int r = 0;
    if (SndSyncMusicStandby(0) == 0 || g_BtlUnderwater != 0) {
        r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    }
    return r;
}

int Native_706d_btlSoundStreamNormal_Result(Actor *a, int *args) {
    if (g_BtlUnderwater == 0) {
        if (MsBattleStatusMenuless() != 0) {
            MsSoundStreamPlay(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), args[1], 0, 1), args[0]);
            return 0;
        }
    }
    return 1;
}

void Native_706e_btlReqVoice(Actor *a, int *out, ScriptCtx *ctx)
{
    int res;
    int found = 0;
    int i;
    u8 id = *AtelGetBattleIdAdrs2(a);
    int v = AtelPopStackInteger(a, ctx);
    int mask = MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1);

    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            MsSetVoice(i, v, 1, a, &res);
            if (res != 0) {
                found = 1;
            }
        }
    }
    *out = found;
}

int Native_706e_btlReqVoice_Poll(int unused, int *p) {
    return MsGetNativePollResult(p);
}

int Native_707c_btlWaitSound(Actor *a) {
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c;
    if (id != BTL_NO_ACTOR) {
        c = MsGetChr(id);
        if (c->ownsResources == 0) {
            c = MsGetChr(c->ownerId);
        }
        if (c->soundReady == 0) {
            if (c->soundTransferCount != 0) {
                r = 0;
            }
        }
    }
    return r;
}

int Native_707b_btlSoundEffect(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1);
    int r = 0;
    if (h >= 0) {
        r = MsChrSePlay(h, x);
    }
    return r;
}

int Native_70c8_btlSoundEffect2(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1);
    int r = 0;
    if (h >= 0) {
        r = MsChrSePlay2(h, x);
    }
    return r;
}

int Native_70c9_btlSoundEffect3(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int key = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);
    int i = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), v, 0, 1);
    int r = 0;

    if (i >= 0) {
        r = MsChrSePlayUnhasted(i, key);
    }
    return r;
}

int Native_7087_btlSoundEffectFade(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), z, 0, 1);
    int r = 0;
    if (h >= 0) {
        r = MsChrSeFade(h, y, x);
    }
    return r;
}

int Native_7088_btlRegSoundEffect(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1);
    int r = 0;
    if (h >= 0) {
        r = MsRegSEplay(h, x);
    }
    return r;
}

int Native_70ca_btlRegSoundEffect2(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1);
    int r = 0;
    if (h >= 0) {
        r = MsRegSEplay2(h, x);
    }
    return r;
}

int Native_70cb_btlRegSoundEffect3(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int key = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);
    int i = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), v, 0, 1);
    int r = 0;

    if (i >= 0) {
        r = MsRegSEplay3(i, key);
    }
    return r;
}

int Native_7089_btlRegSoundEffectFade(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), z, 0, 1);
    int r = 0;
    if (h >= 0) {
        r = MsRegSEfade(h, y, x);
    }
    return r;
}

int Native_70b3_btlVoiceSet(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsSetVoiceWait(AtelPopStackInteger(a, ctx));
}

#ifndef FFX_TARGET_JP
int Native_7124_SetVoiceId(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

#ifndef FFX_BTL_LEGACY
    g_BtlMessageLast = v;
#endif
#ifdef FFX_BTL_EARLY
    return MsSetVoiceId(v);
#else
    if (MsGetBattleMessageFlag() != 0) {
        MsSetVoiceId(v);
    }
    return v;
#endif
}
#endif

s8 Native_70cf_btlGetReverbe(void)
{
    return g_BtlVoiceEvent[1];
}

int Native_707d_btlSetDebug(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);
    int sel = AtelPopStackInteger(a, ctx);
    s8 f = v & 1;

    switch (sel) {
    case 0:
        MsDebugFullItem();
        return v;
    case 1:
        g_BtlDebugNoDamageParty = f;
        break;
    case 2:
        btl.debugNoDamageParty = f;
        btl.debugNoDamageMonster = f;
        break;
    case 3:
        g_BtlAutoOff = f;
        break;
    case 4:
        g_BtlDebugFreeMp = f;
        break;
    case 5:
        g_BtlDebugNoCost = f;
        break;
    case 6:
        g_BtlDebugNoVariance = f;
        break;
    case 7:
        g_BtlDebugNoCrit = f;
        break;
    case 8:
        g_BtlDebugAlwaysHit = f;
        break;
    case 9:
        g_BtlDebugTrace = f;
        break;
    case 10:
        MsDebugSetAllSP();
        MsDebugFullGill();
        return v;
    case 11: {
        SaveEquipment *p = MsGetSaveWeapon(g_SavePartySlot0Weapon, 0);

        while (MsAddEquipment(p) != 0) {
        }
        return v;
    }
    case 12:
        g_BtlDebugNoDamageMonster = f;
        break;
    case 13:
        g_BtlDebugAlwaysCrit = f;
        break;
    case 14:
        g_BtlDebugDamage1 = f;
        break;
    case 15:
        g_BtlDebugDamage10000 = f;
        break;
    case 16:
        g_BtlDebugDamage100000 = f;
        break;
    case 17:
        g_BtlDebugRareSteal = f;
        break;
    case 18:
        g_BtlDebugApX100 = f;
        break;
    case 19:
        g_BtlDebugGilX100 = f;
        break;
    case 20:
        g_BtlNoOverkill = f;
        break;
    case 21:
        MsDebugFullCommand();
        return v;
    case 22:
        MsDebugFullSummon();
        return v;
    case 23:
        g_BtlMenuSkipAll = f;
        break;
    case 24:
        g_BtlDebugLookAll = f;
        break;
    case 25:
        g_BtlFirstAttackSet = v;
        break;
    }
    return v;
}

int Native_707e_btlGetDebug(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int r;
    int v = AtelPopStackInteger(a, ctx);

    r = 0;
    switch (v) {
    case 0:
        break;
    case 1:
        r = g_BtlDebugNoDamageParty;
        break;
    case 2:
        if (btl.debugNoDamageParty != 0) {
            r = btl.debugNoDamageMonster != 0;
        }
        break;
    case 3:
        r = g_BtlAutoOff;
        break;
    case 4:
        r = g_BtlDebugFreeMp;
        break;
    case 5:
        r = g_BtlDebugNoCost;
        break;
    case 6:
        r = g_BtlDebugNoVariance;
        break;
    case 7:
        r = g_BtlDebugNoCrit;
        break;
    case 8:
        r = g_BtlDebugAlwaysHit;
        break;
    case 9:
        r = g_BtlDebugTrace;
        break;
    case 12:
        r = g_BtlDebugNoDamageMonster;
        break;
    case 13:
        r = g_BtlDebugAlwaysCrit;
        break;
    case 14:
        r = g_BtlDebugDamage1;
        break;
    case 15:
        r = g_BtlDebugDamage10000;
        break;
    case 16:
        r = g_BtlDebugDamage100000;
        break;
    case 17:
        r = g_BtlDebugRareSteal;
        break;
    case 18:
        r = g_BtlDebugApX100;
        break;
    case 19:
        r = g_BtlDebugGilX100;
        break;
    case 20:
        r = g_BtlNoOverkill;
        break;
    case 23:
        r = g_BtlMenuSkipAll;
        break;
    case 24:
        r = g_BtlDebugLookAll;
        break;
    case 25:
        r = g_BtlFirstAttackSet;
        break;
    }
    return r;
}

int Native_70c4_btlEquipWakkaWeapon(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int found = 0;
    int i;
    int id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c = MsGetChr(Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1));
    SaveEquipment *q;

    for (i = 0; i < 2; i++) {
        q = MsGetSaveWeapon(c->params.equipmentIds[i], 0);
        if (q != 0 && (q->flags >> 3 & 1)) {
            found = 1;
        }
    }
    return found;
}

int Native_70ad_btlCheckWakkaWeapon(void)
{
    return MsEquipmentHasUnmarked();
}

float Native_705b_btlGetCamWidth(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int id = *AtelGetBattleIdAdrs2(a);
    int r = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);

    return r >= 0 ? MsGetChrCamWidth(r) : 0.0f;
}

float Native_705c_btlGetCamHeight(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int id = *AtelGetBattleIdAdrs2(a);
    int r = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);
    BtlChr *c;

    if (r >= 0) {
        c = MsGetChr(r);
        if (c->chr != 0) {
            return Ch_GetCamHeight(c->chr) * c->scaleY;
        }
    }
    return 0;
}

float Native_70b9_btlGetCamWidth2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float v[4];
    int id = *AtelGetBattleIdAdrs2(a);

    MsGetChrInfo(BTL_INFO_CAMERA_WIDTH, MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1), 0, v);
    return v[0];
}

float Native_70ba_btlGetCamHeight2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float v[4];
    int id = *AtelGetBattleIdAdrs2(a);

    MsGetChrInfo(BTL_INFO_CAMERA_HEIGHT, MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1), 0, v);
    return v[0];
}

float Native_709b_btlGetChrPosY(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float pos[4];
    int id = *AtelGetBattleIdAdrs2(a);

    MsGetChrPos(Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1), pos);
    return pos[1];
}

float Native_70c2_btlGetTargetDirH(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float from[4];
    float to[4];
    float angle;
    u8 id = *AtelGetBattleIdAdrs2(a);
    int target = AtelPopStackInteger(a, ctx);

    MsGetChrInfo(BTL_INFO_BATTLE_POSITION, MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1), 0, from);
    MsGetChrInfo(BTL_INFO_BATTLE_POSITION, MsGetChrBit(id, target, 0, 1), 0, to);
    MsVectorRect2Polar(from, to, &angle, 0, 0);
    angle = MsNearRag(0.0f, angle) * 180.0f / 3.1415927f;
    return angle;
}

float Native_709c_btlGetTargetDir(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float from[4];
    float to[4];
    float angle;
    u8 id = *AtelGetBattleIdAdrs2(a);
    int target = AtelPopStackInteger(a, ctx);

    MsGetChrInfo(BTL_INFO_BATTLE_POSITION, MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1), 0, from);
    MsGetChrInfo(BTL_INFO_BATTLE_POSITION, MsGetChrBit(id, target, 0, 1), 0, to);
    MsVectorRect2Polar(from, to, 0, &angle, 0);
    angle = MsNearRag(0.0f, angle) * 180.0f / 3.1415927f;
    return angle;
}

float Native_709f_btlGetChrTargetDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float zero = 0;
    float v;
    float f;
    int id = *AtelGetBattleIdAdrs2(a);
    int r = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);

    f = MsGetChrTargetDir(r, zero);
    MsGetChrDir(r, &v);
    return MsNearRag(zero, f - v) * 180.0f / 3.14159274f;
}

float Native_70c3_btlGetChrTargetDir2(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float zero = 0;
    int id = *AtelGetBattleIdAdrs2(a);
    int r = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);

    return MsNearRag(zero, MsGetChrTargetDir(r, zero)) * 180.0f / 3.14159274f;
}

float Native_70be_btlGetChrDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float v;
    int id = *AtelGetBattleIdAdrs2(a);
    int r = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);

    MsGetChrDir(r, &v);
    v = MsNearRag(0, v) * 180.0f / 3.14159274f;
    return v;
}

int Native_70c6_btlGetCameraBuffer(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsEffectGetCameraBuf(AtelPopStackInteger(a, ctx));
}

float Native_70c7_btlGetCameraBufferFloat(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsEffectGetCameraBufFloat(AtelPopStackInteger(a, ctx));
}
