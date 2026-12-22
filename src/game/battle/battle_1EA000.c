/* tu_215 0x1ea000-0x1ef4e8: low; unk_1EA000 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_shade.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_queue.h"
#include "ffx/battle_ui_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"

int Native_7080_ChrSetAltParts(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    Chr *c = MsGetChrHandle(2);
    if (c != 0) {
        TkChPatchM160(c, v);
    }
    return 0;
}

int Native_7086_ChrUseMpLimit(Actor *a) {
    MsUseChrMpLimit(*AtelGetBattleIdAdrs2(a));
    return 0;
}

int Native_7098_CheckDefenseMotion(Actor *a) {
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        return MsCheckDefenseMotion(MsGetChr(id));
    }
    return 0;
}

int Native_709a_BtlIsTurnEndActor(Actor *a) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF && g_BtlTurnEndActor == id) {
        return 0;
    }
    return 1;
}

int func_001EA0F8(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
        MsGetChr(id)->fC0 = 0xFFFF;
    }
    return 0;
}

int Native_709e_ChrEffectSignal(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    return MsEffectSignal(Battle_FirstSelectedActor(id, z, 0, 1), y, x);
}

int Native_70d7_DamageSetMotion(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);
    int other = id != h;
    if (MsGetChr(MsGetChr(h)->fE2)->condition.bytes.death == 0) {
        MsDamageSetMotion(h, x, other);
    }
    return 0;
}

int Native_70e2_ChrSetTextureAnim(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    BtlChr *c = MsGetChr(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1));
    if (c->chr != 0) {
        Ch_TextureSetAnim(c->chr, 4, x);
    }
    return 0;
}

int func_001EA318(Actor *a, AtelOpState *u, ScriptCtx *c) {
    int v = AtelPopStackInteger(a, c);
    g_BtlAnimaChainOff = v & 1;
    return v;
}

s8 func_001EA340(void) {
    return g_BtlAnimaChainOff;
}

int func_001EA350(void) {
    BtlChr *c = MsGetChr(0xD);
    if (c->chr != 0) {
        Ch_ModelSetHide(c->chr, 1, D_003172F0.f2136);
    }
    return D_003172F0.f2136;
}

int func_001EA3A0(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);
    BtlChr *c;
    x = Battle_FirstSelectedActor(id, x, 0, 1);
    c = MsGetChr(h);
    if (x < 0) {
        x = 0xFF;
    }
    c->fF9 = 1;
    c->fF8 = x;
    return x;
}

int Native_7103_ChrSetNeckTarget(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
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

s8 func_001EA508(void) {
    s8 r = D_003172F0.f2140;
    D_003172F0.f2140 = 1;
    return r;
}

int func_001EA520(Actor *a) {
    int r = 5;
    AtelGetBattleIdAdrs2(a);
    if (g_BtlChrMotionOutStarted == 0) {
        r = 0;
    }
    return r;
}

int func_001EA558(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
        MsGetChr(id)->fD1 = 0;
    }
    return 0;
}

int Native_7110_ChrSetMouthAutoTalk(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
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

int Native_7111_ChrClearMouthAutoTalk(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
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

int Native_711a_ChrSetWind(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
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

int Native_711d_ChrSetShadowHeight(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    float v = AtelPopStackFloat(a, ctx);
    if (id != 0xFF) {
        Chr *c = MsGetChrHandle(id);
        if (c != 0) {
            Ch_ShadowSetHeight(c, v);
        }
    }
    return 0;
}

int Native_700b_BtlUseCommand(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    int r = 0;
    int v;
    BtlChr *c;

    if (id != 0xFF) {
        c = MsGetChr(id);
        v = MsAutoCommandStatusCheck(c, 0, c->params.f28B == 0, 1);
        func_002EF240(g_MsDirectCommandFmt, id, x, MsGetChrBit(id, y, 0, 1), v);
        if (v != 0 && g_BtlAutoOff == 0) {
            MsActCommandAdd(id, x, MsGetChrBit(id, y, 0, 1), 0, -1);
            r = 1;
        }
    }
    return r;
}

int Native_705a_BtlQueueCommand(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int r = 0;
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        r = 1;
        MsActCommandAdd(id, x, MsGetChrBit(id, y, 0, 1), 1, -1);
    }
    return r;
}

s32 Native_7117_BtlQueueCommand(Actor *arg0, AtelOpState *unused1, ScriptCtx *arg2)
{
    BtlChr *chr;
    s32 target;
    s32 cmd;
    s32 ok;
    u8 id;

    ok = 0;
    cmd = AtelPopStackInteger(arg0, arg2);
    target = AtelPopStackInteger(arg0, arg2);
    id = *AtelGetBattleIdAdrs2(arg0);
    if (id != 0xFF) {
        ok = 1;
        chr = MsGetChr(id);
        if (chr->fB9 != 0) {
            MsMotionPosCheck(id, chr);
        }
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

    MsGetChrStatInfo(id, v, -0xD, &out);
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

    return MsSetChrStatInfo(id, b, -0xD, a);
}

int Native_70a7_ChrGetMotionInfo(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int a = AtelPopStackInteger(ctx, arg);
    int b = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    /* DEBT(FAKE): see Native_70ac_ChrGetMotionInfo */
    if (MsGetChrMotionInfo(Battle_FirstSelectedActor(id, b, 0, 1), a) != 0.0f) {
    }
}

int Native_70ac_ChrGetMotionInfo(Actor *a, int unused, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    /* DEBT(FAKE): empty test keeps the call from becoming a tail call; result (float in $f0) is unused */
    if (MsGetChrMotionInfo(*AtelGetBattleIdAdrs2(a), v) != 0.0f) {
    }
}

s32 Native_70a8_ChrSetMotionInfo(Actor *arg0, AtelOpState *unused1, ScriptCtx *arg2)
{
    float value;
    s32 index;
    s32 mode;

    value = AtelPopStackFloat(arg0, arg2);
    mode = AtelPopStackInteger(arg0, arg2);
    index = AtelPopStackInteger(arg0, arg2);
    MsSetChrMotionInfo(Battle_FirstSelectedActor((s32) *AtelGetBattleIdAdrs2(arg0), index, 0, 1), mode, value);
    return 0;
}

int Native_70b2_SetSelfFloatProperty(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int i = AtelPopStackInteger(a, ctx);
    MsSetChrMotionInfo(*AtelGetBattleIdAdrs2(a), i, f);
    return 0;
}

int Native_7010_BtlSelectTarget(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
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

int Native_7025_ActTargetSearch(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int w = AtelPopStackInteger(a, ctx);
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    int out;
    MsSetChrTarget(id, MsActTargetSearch(id, z, y, x, 4, w, 0, &out));
    return out;
}

int MsSearchScriptTarget(int id, int a, int b, int c, int d, int e)
{
    int out;
    int m = MsGetChrBit(id, b, 0, 1);
    int r = MsActTargetSearch_int(id, b, c, d, 4, e, 0, &out);

    MsSetChrTarget(id, MsGetSameTarget(id, m, r, a));
    return out;
}

int Native_70f9_SearchScriptTarget(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int r = AtelPopStackInteger(a, ctx);
    int s = AtelPopStackInteger(a, ctx);
    int t = AtelPopStackInteger(a, ctx);
    return MsSearchScriptTarget(*AtelGetBattleIdAdrs2(a), t, s, r, q, p);
}

int Native_7069_BtlFindActor(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int out;
    int p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int r = AtelPopStackInteger(a, ctx);
    int s = AtelPopStackInteger(a, ctx);
    MsActTargetSearch(0, s, r, q, 7, p, 0, &out);
    return out;
}

int Native_7019_ActReCommand(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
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

int Native_701b_CueAddCommand(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        MsActChangeCommand(id, x, MsGetChrBit(id, y, 0, 1));
    }
    return 0;
}

int Native_701e_BtlCountActorsInBoth(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int n = 0;
    int y = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    int i;
    y = MsGetChrBit(id, y, 0, 1);
    x = MsGetChrBit(id, x, 0, 1);
    for (i = 0; i < 0x1F; i++) {
        if ((y >> i) & 1) {
            n += (x >> i) & 1;
        }
    }
    return n;
}

int Native_7021_ActorGetId(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int i = AtelPopStackInteger(a, ctx);

    i = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), i, 0, 1);
    if (i >= 0) {
        return MsGetChr(i)->fE;
    }
    return -1;
}

int Native_70a1_ActorGetSlotRef(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int i;
    int h = AtelPopStackInteger(a, ctx);
    h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), h, 0, 1);
    if (h < 0) {
        return 0xFF;
    }
    if (MsGetRamChrMonster(h) != 0) {
        return MsGetChr(h)->f0C;
    }
    for (i = 0; i < 18; i++) {
        if (g_BtlParty[i] == h) {
            return -6 - i;
        }
    }
    return 0xFF;
}

int Native_7037_ChrAddExtraCommand(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    return MsChrAddExtraCommand(*AtelGetBattleIdAdrs2(a), x, y, 1);
}

int Native_7038_ChrDelExtraCommand(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    return MsChrDelExtraCommand(*AtelGetBattleIdAdrs2(a), x, y);
}

int func_001EB710(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int n = 0;
    int i = 0;
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    z = MsGetChrBit(*AtelGetBattleIdAdrs2(a), z, 0, 1);
    for (; i < 0x1F; i++) {
        if ((z >> i) & 1) {
            MsSetCommandUse(i, y, x);
            n++;
        }
    }
    return n;
}

int func_001EB7E8(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);
    int mask = AtelPopStackInteger(a, ctx);
    int i;

    mask = MsGetChrBit(*AtelGetBattleIdAdrs2(a), mask, 0, 1);
    for (i = 0; i < 31; i++) {
        if ((mask >> i) & 1) {
            MsGetChr(i)->fA9D = v;
        }
    }
    return 0;
}

extern char g_MsChrStatusResetFmt[];
extern char g_MsEffectCheckFmt[];

typedef struct {
    void *chr;
    u8 pad04[0xFA];
    u8 fFE;
    u8 padFF[0x16D];
    u8 f26C;
    u8 pad26D[0x15];
    u8 f282;
    u8 f283;
    u8 pad284[0x98];
    u8 f31C;
    u8 f31D;
} BtlChrRelife;

int MsChrRelifeByMask(Actor *a0, int mask, int a2)
{
    int ret = 0;
    int i;

    for (i = 0; i < 31; i++) {
        if ((mask >> i) & 1) {
            BtlChrRelife *c = (BtlChrRelife *)MsGetChr(i);
            u8 b282 = c->f282;
            u8 b283 = c->f283;
            int ctb;
            void *chr;
            int out;

            MsSetRamChr(0, i);
            c->f282 = b282;
            c->f283 = b283;
            MsRelife(i, (BtlChr *)c, 1);
            c->fFE = 0;
            ctb = MsGetRomCTBcount(c->f26C) * 3;
            c->f31D = ctb;
            c->f31C = ctb;
            chr = c->chr;
            if (chr != 0) {
                Ch_SetShadeCol(chr, 1.0f, 1.0f, 1.0f, 0);
                Ch_SetTransparent(chr, 1.0f, 0);
                func_00110718(chr, 0);
                if (a2 != 0) {
                    func_002EF240(g_MsChrStatusResetFmt, chr);
                    op_chr_status_reset_exception_wrap(chr);
                    func_002EF240(g_MsEffectCheckFmt, i);
                }
            }
            MsStatusEffectCheck(i);
            MsSetMotion(i, 0x27, 0, 0, 1, a0, &out);
            if (out != 0) {
                ret = 1;
            }
        }
    }
    return ret;
}

int Native_7050_ChrVisibleBtl2Event(Actor *a, int *out, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int r = MsChrRelifeByMask(a, MsGetChrBit(*AtelGetBattleIdAdrs2(a), v, 0, 1), -1);
    *out = r;
    return r;
}

int Native_7050_ChrVisibleBtl2Event_Poll(int a, int *b) {
    return func_001E6148(b);
}

int Native_706a_ActorCheckTargetBit(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    BtlChr *c;
    v = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), v, 0, 1);
    if (v >= 0) {
        c = MsGetChr(v);
        v = 1 << v;
        if (v == c->fA80) return 0;
    }
    return -1;
}

s8 Native_708d_BtlGetTurnActor(void) {
    return g_MsTurnActor;
}

s8 Native_70ae_BtlGetDying(void) {
    return g_MsDyingChr;
}

int Native_7091_ChrCopyName(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *dst, *src;
    int i;
    y = Battle_FirstSelectedActor(id, y, 0, 1);
    x = Battle_FirstSelectedActor(id, x, 0, 1);
    dst = MsGetChr(y);
    src = MsGetChr(x);
    for (i = 0; i < 0x28; i++) {
        dst->params.name[i] = src->params.name[i];
    }
    dst->fA95 = src->fA95;
    return 0;
}

int Native_70dc_ChrSetName(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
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
        for (i = 0; i < 0x28; i++) {
            c->params.name[i] = src[i];
        }
    }
    return 0;
}

s8 Native_7096_BtlGetReflected(void) {
    return g_BtlReflected;
}

int Native_70c5_BtlGetPartyLeaves(void) {
    return g_BtlCheckPartyPos != 0;
}

int Native_70cc_BtlSetTargets(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int v = MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1);
    MsGetChr(id)->fA80 = v;
    return v;
}

int Native_70cd_BtlAddTargets(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int v = AtelPopStackInteger(a, ctx);
    int r = MsGetChrBit(id, v, 0, 1);
    MsGetChr(id)->fA80 |= r;
    return r;
}

int Native_70ce_BtlRemoveTargets(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int v = AtelPopStackInteger(a, ctx);
    int r = MsGetChrBit(id, v, 0, 1);
    MsGetChr(id)->fA80 &= ~r;
    return r;
}

int func_001EBEB0(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    v = Battle_FirstSelectedActor(id, v, 0, 1);
    MsGetChr(id)->params.f391 = v;
    return v;
}

void Native_70d6_CalcDamageCommand(Actor *a, void *unused, ScriptCtx *ctx) {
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
    int none = 0xFF; /* DEBT(FAKE): the compares against 0xFF go through one register */
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c;
    BtlChr *t;

    if (id != none) {
        c = MsGetChr(id);
        if (c->actionSourceId != none) {
            t = MsGetChr(c->actionSourceId);
            if (!checkStatus || MsAutoCommandStatusCheck(c, 0, 0, 1) != 0) {
                r = t->activeCommandSub == 0;
            }
        }
    }
    return r;
}

int Native_70e0_ActorPartnerReady(Actor *a)
{
    return battleCheckSource(a, 1);
}

int func_001EC0B0(Actor *a)
{
    return battleCheckSource(a, 0);
}

int Native_70e7_SetCommandTargets(Actor *a, void *unused, ScriptCtx *ctx) /* DEBT(TYPE): no return value in the asm */
{
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c = MsGetChr(id);
    s32 v = AtelPopStackInteger(a, ctx);
    BattleActionData *r = MsGetCommand(id, 0, -1, 0, &v);

    c->fA80 = MsGetCommandTarget(id, v, ((r->targeting >> 1) & 1) ^ 1, 1);
}

int MsSetCommandScriptTarget(int id, int a, int b)
{
    int i;
    BtlChr *c = MsGetChr(id);
    int mask = MsGetCommandTarget2(id, a, b, 1);
    int v;

    c->fA80 = mask;
    v = MsCheckUseCommand(id, MsGetComData(a, 0), 0);
    if (v < 0) {
        mask = 0;
    }
    func_002EF240(g_MsCommandTargetDebugFmt, id, a, v, c->fA80, mask);
    for (i = 0; i < 0x1F; i++) {
        if ((mask >> i) & 1) {
            func_002EF240(g_MsCommandTargetIdFmt, i);
        }
    }
    func_002EF240(g_MsCommandScriptTargetNewlineStr);
    return mask;
}

int Native_70f4_SetCommandScriptTarget(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    return MsSetCommandScriptTarget(id, y, x);
}

int Native_70ec_GetItemCount(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    return MsGetSaveItemNum(AtelPopStackInteger(ctx, arg));
}

int Native_70ed_SaveItemUse(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    return MsSaveItemUse(y, x);
}

int Native_70f1_ItemSlotsClear(Actor *a) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlPlyWin *win = &btl_ply_win[id];
    int i;
    for (i = 0; i < 20; i++) {
        win->commands[i] = 0xFF;
    }
    return 0;
}

int Native_70f2_ItemSlotAdd(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);
    u16 *list = btl_ply_win[*AtelGetBattleIdAdrs2(a)].commands;
    int i;

    for (i = 0; i < 20; i++) {
        if (list[i] == 0xFF) {
            list[i] = v;
            break;
        }
    }
    return 0;
}

int Native_70f5_CheckUseCommand(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1);
    int v = MsCheckUseCommand(h, MsGetComData(x, 0), 0);
    func_002EF240(g_MsUseCommandDebugFmt, h, x, v);
    return v;
}

int Native_7106_GetSaveCommand(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    return MsGetSaveCommand(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1), x);
}

int MsRandCheck(int a, int b)
{
    int n;

    if (b < 0) {
        return 1;
    }
    if (a == 0 || g_BtlRandFixed == 0) {
        n = (u8)brnd(0x12);
        func_002EF240(g_MsRandCheckDebugFmt, a, n, b);
        return n < b;
    }
    return a == g_BtlRandFixed;
}

int Native_70f3_RandCheck(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    return MsRandCheck(y, x);
}

int Native_70fa_BtlSetRandFixed(Actor *a, AtelOpState *u, ScriptCtx *c) {
    g_BtlRandFixed = AtelPopStackInteger(a, c);
    return 0;
}

u16 Native_70fc_BtlGetRandFixed(void) {
    return g_BtlRandFixed;
}

int Native_70f6_BtlListClear(void) {
    g_BtlScriptListCount = 0;
    g_BtlScriptListIndex = 0;
    return 0;
}

int Native_70f7_BtlListAppend(Actor *a, AtelOpState *u, ScriptCtx *c) {
    int v = AtelPopStackInteger(a, c);
    if (g_BtlScriptListCount < 16) {
        g_BtlScriptList[g_BtlScriptListCount] = v;
        g_BtlScriptListCount++;
    }
    return v;
}

int Native_70f8_BtlListNext(void) {
    int r = 0;
    if (g_BtlScriptListIndex < g_BtlScriptListCount) {
        int i = g_BtlScriptListIndex;
        g_BtlScriptListIndex++;
        r = g_BtlScriptList[i];
    }
    return r;
}

int Native_70fb_SearchScriptTarget(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int r = 0xFF;
    u8 id = *AtelGetBattleIdAdrs2(a);
    int t = AtelPopStackInteger(a, ctx);
    int s = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int p = AtelPopStackInteger(a, ctx);
    int x = AtelPopStackInteger(a, ctx);

    if (MsSetCommandScriptTarget(id, x, p) != 0 && MsRandCheck(x, t) != 0) {
        int v = MsSearchScriptTarget(id, x, -0x10, q, 0, s);

        if (v != 0xFF) {
            r = v;
        }
    }
    return r;
}

int Native_70fd_ActorSetSlotPair(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c = MsGetChr(id);
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    if (g_BtlRandFixed == 0) {
        c->params.f3D4 = 1;
        c->params.f3D5 = 0;
        c->params.f3E6[0] = x;
        c->params.f3E6[1] = x;
        c->params.f3E8[0] = y;
        c->params.f3E8[1] = y;
    }
    return id;
}

int Native_70fe_ActorSetSlotQuad(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    BtlChr *c = MsGetChr(*AtelGetBattleIdAdrs2(a));
    int p = AtelPopStackInteger(a, ctx);
    int q = AtelPopStackInteger(a, ctx);
    int r = AtelPopStackInteger(a, ctx);
    int s = AtelPopStackInteger(a, ctx);
    c->params.f3E8[1] = s;
    c->params.f3D4 = 1;
    c->params.f3E6[0] = p;
    c->params.f3E8[0] = q;
    c->params.f3E6[1] = r;
    c->params.f3D5 = 0;
    return 0;
}

int Native_70ff_BtlGetTargets(Actor *a) {
    int v = MsGetChr(*AtelGetBattleIdAdrs2(a))->fA80;
    g_BtlScriptTargets = v;
    return v;
}

/* DEBT(CAST): explicit width views follow the existing shared interfaces. */
/* DEBT(ORDER): store the scalar before clearing the flag to retain the original schedule. */
s32 Native_7109_SelSetGravMode(Actor *actor, AtelOpState *unused, ScriptCtx *script)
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
    MsGetChr((s32) actor_id);
    value = AtelPopStackFloat(actor, script);
    kind = AtelPopStackInteger(actor, script);
    mask = MsGetChrBit((s32) actor_id, AtelPopStackInteger(actor, script), 0, 1);
    do
    {
        if ((mask >> id) & 1)
        {
            count += 1;
            chr = MsGetChr(id);
            if (chr->chr != 0)
            {
                chr->fC7 = 1;
                if (kind != 0)
                {
                    MsSetChrGravity(id, 0);
                    chr->f1C5 = 1;
                    chr->f1CC = 0;
                }
                chr->f1F8 = value;
                chr->fFD = 0;
            }
        }
        id += 1;
    } while (id < 0x1F);
    return count;
}

void MsSetMove(int id, int mode, int a2, float f12, int frames, int d0, int d1,
               float f13, float f14, float f15, float f16);

BtlChr *Atel_BtlMoveTargetDist(Actor *a, void *b, ScriptCtx *c, float f)
{
    BtlChr *chr = 0;
    float z = AtelPopStackFloat(a, c);
    float y = AtelPopStackFloat(a, c);
    float x = AtelPopStackFloat(a, c);
    int a5 = AtelPopStackInteger(a, c);
    int a4 = AtelPopStackInteger(a, c);
    int a3 = AtelPopStackInteger(a, c);
    float f0 = AtelPopStackFloat(a, c);
    int a1 = AtelPopStackInteger(a, c);
    u8 id = *AtelGetBattleIdAdrs2(a);

    if (id != 0xFF && a3 > 0) {
        chr = MsGetChr(id);
        MsSetMove(id, a1, chr->moveTargetId, f0, a3, a4, a5, x, y, z, f);
    }
    return chr;
}

int Native_700c_BtlMoveTargetDist(Actor *a, AtelOpState *b, ScriptCtx *c) {
    Atel_BtlMoveTargetDist(a, b, c, 0.0f);
    return 0;
}

int Native_7085_BtlMoveTargetDistMark(Actor *a, AtelOpState *b, ScriptCtx *ctx) {
    BtlChr *c = Atel_BtlMoveTargetDist(a, b, ctx, 0.0f);
    if (c != 0) {
        c->fD8 = 1;
    }
    return 0;
}

int Native_7053_BtlMoveTargetDist(Actor *a, AtelOpState *b, ScriptCtx *c) {
    Atel_BtlMoveTargetDist(a, b, c, AtelPopStackFloat(a, c));
    return 0;
}

extern float sqrtf(float);
extern int MsGetDirDivide(float *, float *, int, int, int);

int Native_702c_ChrMoveToTarget(Actor *a, AtelOpState *b, ScriptCtx *ctx)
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

    if (id != 0xFF) {
        BtlChr *chr = MsGetChr(id);
        float t_off;
        float dist;
        float f_frames;
        int frames;
        float diff;
        float ff;
        float ff2;

        chr->maxSpeed = f22;
        chr->fD7 = 0;
        chr->moveSpeed = f20;
        chr->moveAccel = f21;
        chr->targetOffset = 0.0f;
        chr->f150[2] = 0.0f;
        chr->fD5 = mode | 0x80;
        func_001B6790(id, pos0);
        t_off = MsGetMoveTargetPos(id, chr, mode, pos1, 0);
        if (chr->f34 == 0) {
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
        chr->f112 = 0;
        chr->f11A = frames;
        MsVectorRect2Polar(pos1, pos0, &polar0, &polar1, 0);
        MsGetChrDir(id, &dir);
        dir = MsNearRag(0.0f, dir);
        polar0 = MsNearRag(dir, polar0);
        diff = polar0 - dir;
        chr->f150[1] = diff;
        if ((double)diff < 0.0) {
            diff = -diff;
        }
        chr->f150[0] = dir;
        if (chr->fDB != 0) {
            chr->f12C = 0.0f;
            ff = (float)frames;
        } else {
            ff = (float)frames;
            chr->f12C = (diff * f26) / ff;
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

int func_001ED130(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c;
    if (id != 0xFF) {
        c = MsGetChr(id);
        c->f11A = v;
        c->fD5 = 0x10;
        c->f112 = 0;
        c->fD7 = 0;
    }
    return 0;
}

int Native_702d_MotionSpeedReset(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
        MsMotionSpeedReset(MsGetChr(id));
    }
    return 0;
}

int func_001ED1E0(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
        return MsGetChr(id)->fD2;
    }
    return 0;
}

int Native_7046_MoveSplineSet(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    MsMoveSplineSet(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_7047_MoveSplineRegist(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    MsMoveSplineRegist(AtelPopStackInteger(a, ctx), id, x, 0);
    return 0;
}

int Native_7048_MoveSplineRegistPos(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    float v[4]; /* MsMoveSplineRegist copies a quadword, only XYZ are used. */
    v[2] = AtelPopStackFloat(a, ctx);
    v[1] = AtelPopStackFloat(a, ctx);
    v[0] = AtelPopStackFloat(a, ctx);
    MsMoveSplineRegist(AtelPopStackInteger(a, ctx), 0, 0, v);
    return 0;
}

int Native_7049_ChrMoveSpline(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    float f = AtelPopStackFloat(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    MsMoveSpline(AtelPopStackInteger(a, ctx), id, y, f, x);
    return 0;
}

s32 Native_7076_MoveBallSpline(Actor *arg0, AtelOpState *unused1, ScriptCtx *arg2)
{
    BtlChr *chr;
    float speed;
    s32 frames;
    s32 mode;
    u8 id;

    id = *AtelGetBattleIdAdrs2(arg0);
    mode = AtelPopStackInteger(arg0, arg2);
    speed = AtelPopStackFloat(arg0, arg2);
    frames = AtelPopStackInteger(arg0, arg2);
    func_001E0410(id);
    chr = MsGetChr(id);
    chr->f11A = frames;
    chr->f112 = 0;
    MsSetBallSpline(id);
    MsMoveSpline(2, id, frames, speed, mode);
    chr->f112 = 1;
    return 0;
}

int func_001ED4B0(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int n = 0;
    int i;
    int id = *AtelGetBattleIdAdrs2(a);
    int bits = MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1);
    for (i = 0; i < 31; i++) {
        if ((bits >> i) & 1) {
            if (MsGetChr(i)->fD5 != 0) {
                n++;
            }
        }
    }
    return n;
}

int func_001ED568(Actor *a)
{
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c = MsGetChr(id);

    if (id != 0xFF) {
        return c->f1C8;
    }
    return 0;
}

s8 Native_708e_ActorMotionPosCheck(Actor *arg0)
{
    BtlChr *chr;
    float saved_value;
    s8 saved_flag;
    u8 id;

    id = *AtelGetBattleIdAdrs2(arg0);
    chr = MsGetChr((s32) id);
    if ((chr->params.statusTurns[BTL_SLEEP] != 0) && (chr->f1C5 != 0))
    {
        saved_flag = chr->f34;
        saved_value = chr->f1B0;
        chr->f34 = 1;
        chr->f1B0 = 10.0f;
        MsMotionPosCheck((s32) id, chr);
        chr->f34 = saved_flag;
        chr->f1B0 = saved_value;
    }
    else
    {
        MsMotionPosCheck((s32) id, chr);
    }
    return chr->f1C8;
}

int Native_707f_ChrResetBtlPos(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int v = AtelPopStackInteger(a, ctx);
    MsSetBtlPosReset(Battle_FirstSelectedActor(id, v, 0, 1));
    return 0;
}

int Native_7092_ChrGetGroundDist(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int h = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);
    float pos[3];
    func_001B6790(h, pos);
    return (int)((MsGetChrGround(h) - pos[1]) * 100.0f);
}

int Native_7093_CheckRestMotion(Actor *a)
{
    u8 id = *AtelGetBattleIdAdrs2(a);

    if (id != 0xFF) {
        return MsCheckRestMotion(id, MsGetChr(id));
    }
    return 0;
}

int Native_7095_GetMoveFrameRest(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
        return MsGetChrMoveFrameRest(id);
    }
    return 0;
}

int MsBattleStatusMenuless(void)
{
    s8 s = g_BtlStatus;

    if (s == 1 || s == 2 || s == 0x18 || s == 0x1B || s == 0x1E) {
        return 1;
    }
    return 0;
}

void Native_7064_BtlStreamStandby(Actor *ctx, int *out, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    *out = v;
    g_BtlStreamStandbyId = v;
}

int Native_7064_BtlStreamStandby_Poll(void) {
    int r = 5;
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

int Native_7064_BtlStreamStandby_Result(Actor *a, int *p) {
    if (*p >= 0) {
        SndStandbyStream(*p);
    }
    return 0;
}

int Native_7065_BtlStreamStart_Poll(void) {
    int r = 5;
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

int Native_7065_BtlStreamStart_Result(void)
{
    SndStartStream();
    return 0;
}

int Native_7066_SndStopStream(void)
{
    return MsVoiceStop();
}

int Native_7067_VoiceIsStreaming(void)
{
    return MsVoiceStatus() != 0;
}

s32 Native_7068_VoiceStreamWait_Poll(void) {
    if (MsVoiceStatus() == 0) {
        __asm__("");
        return 1;
    }
    return 0;
}

int Native_706c_ActorPlaySound(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int slot = AtelPopStackInteger(a, ctx);
    int sel = AtelPopStackInteger(a, ctx);
    int target = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), sel, 0, 1);
    int owner;
    BtlChr *c;
    int h;

    if (target >= 0) {
        owner = MsGetChr(target)->f14;
        c = MsGetChr(owner);
        if (c->soundReady != 0 && slot >= 0 && slot < 0x20) {
            h = c->sepIds[slot];
            if (D_003172F0.f3B != 0) {
                func_002EF240(g_MsSePlayDebugFmt, h, target, owner);
            }
            if (h != 0 && D_003172F0.f2010 != h) {
                MsSEP3Dregist(3, target, h, 0, 0);
                D_003172F0.f2010 = h;
            }
        }
    }
    return 0;
}

int Native_706d_SoundStreamPlay(Actor *a, int *out, ScriptCtx *c) {
    int x = AtelPopStackInteger(a, c);
    int y = AtelPopStackInteger(a, c);
    out[0] = x;
    out[1] = y;
    return y;
}

int Native_706d_SoundStreamPlay_Poll(void) {
    int r = 0;
    if (SndSyncMusicStandby(0) == 0 || g_BtlUnderwater != 0) {
        r = 5;
    }
    return r;
}

int Native_706d_SoundStreamPlay_Int(Actor *a, int *args) {
    if (g_BtlUnderwater == 0) {
        if (MsBattleStatusMenuless() != 0) {
            MsSoundStreamPlay(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), args[1], 0, 1), args[0]);
            return 0;
        }
    }
    return 1;
}

void Native_706e_ChrSetVoice(Actor *a, int *out, ScriptCtx *ctx)
{
    int res;
    int found = 0;
    int i;
    u8 id = *AtelGetBattleIdAdrs2(a);
    int v = AtelPopStackInteger(a, ctx);
    int mask = MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1);

    for (i = 0; i < 0x1F; i++) {
        if ((mask >> i) & 1) {
            MsSetVoice(i, v, 1, a, &res);
            if (res != 0) {
                found = 1;
            }
        }
    }
    *out = found;
}

int Native_706e_ChrSetVoice_Poll(int unused, int *p) {
    return func_001E6148(p);
}

int Native_707c_WaitActorSoundReady(Actor *a) {
    int r = 5;
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c;
    if (id != 0xFF) {
        c = MsGetChr(id);
        if (c->f11 == 0) {
            c = MsGetChr(c->f14);
        }
        if (c->soundReady == 0) {
            if (c->soundTransferCount != 0) {
                r = 0;
            }
        }
    }
    return r;
}

int Native_707b_ChrSePlay(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1);
    int r = 0;
    if (h >= 0) {
        r = MsChrSePlay(h, x);
    }
    return r;
}

int Native_70c8_ChrSePlay2(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1);
    int r = 0;
    if (h >= 0) {
        r = MsChrSePlay2(h, x);
    }
    return r;
}

int Native_70c9_ChrSePlayUnhasted(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int key = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);
    int i = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), v, 0, 1);
    int r = 0;

    if (i >= 0) {
        r = MsChrSePlayUnhasted_i(i, key);
    }
    return r;
}

int Native_7087_ChrSeFade(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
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

int Native_7088_RegSePlay(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1);
    int r = 0;
    if (h >= 0) {
        r = MsRegSEplay(h, x);
    }
    return r;
}

int Native_70ca_RegSePlay2(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1);
    int r = 0;
    if (h >= 0) {
        r = MsRegSEplay2(h, x);
    }
    return r;
}

int Native_70cb_RegSePlay3(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int key = AtelPopStackInteger(a, ctx);
    int v = AtelPopStackInteger(a, ctx);
    int i = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), v, 0, 1);
    int r = 0;

    if (i >= 0) {
        r = MsRegSEplay3_i(i, key);
    }
    return r;
}

int Native_7089_RegSeFade(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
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

int Native_70b3_SetVoiceWait(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsSetVoiceWait(AtelPopStackInteger(a, ctx));
}

int Native_7124_SetVoiceId(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    g_BtlMessageLast = v;
    if (MsGetBattleMessageFlag() != 0) {
        MsSetVoiceId(v);
    }
    return v;
}

s8 Native_70cf_BtlGetVoiceEvent(void)
{
    return g_BtlVoiceEvent[1];
}

int Native_707d_BtlSetFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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
        D_003172F0.f29 = f;
        D_003172F0.f28 = f;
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

int Native_707e_BtlGetFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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
        if (D_003172F0.f29 != 0) {
            r = D_003172F0.f28 != 0;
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

int Native_70c4_ActorHasWeaponFlag(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int Native_70ad_EquipmentHasUnmarked(void)
{
    return MsEquipmentHasUnmarked();
}

float Native_705b_ChrGetCamWidth(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int id = *AtelGetBattleIdAdrs2(a);
    int r = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);

    return r >= 0 ? MsGetChrCamWidth(r) : 0.0f;
}

float Native_705c_ChrGetCamHeight(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int id = *AtelGetBattleIdAdrs2(a);
    int r = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);
    BtlChr *c;

    if (r >= 0) {
        c = MsGetChr(r);
        if (c->chr != 0) {
            return Ch_GetCamHeight(c->chr) * c->f64;
        }
    }
    return 0;
}

float Native_70b9_ChrGetInfoB(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float v[4];
    int id = *AtelGetBattleIdAdrs2(a);

    MsGetChrInfo(11, MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1), 0, v);
    return v[0];
}

float Native_70ba_ChrGetInfoA(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float v[4];
    int id = *AtelGetBattleIdAdrs2(a);

    MsGetChrInfo(10, MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1), 0, v);
    return v[0];
}

float Native_709b_ChrGetPosY(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float pos[4];
    int id = *AtelGetBattleIdAdrs2(a);

    func_001B6790(Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1), pos);
    return pos[1];
}

float Native_70c2_ChrGetAngleTo(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float from[4];
    float to[4];
    float angle;
    u8 id = *AtelGetBattleIdAdrs2(a);
    int target = AtelPopStackInteger(a, ctx);

    MsGetChrInfo(5, MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1), 0, from);
    MsGetChrInfo(5, MsGetChrBit(id, target, 0, 1), 0, to);
    MsVectorRect2Polar(from, to, &angle, 0, 0);
    angle = MsNearRag(0.0f, angle) * 180.0f / 3.1415927f;
    return angle;
}

float Native_709c_ActorAngleTo(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float from[4];
    float to[4];
    float angle;
    u8 id = *AtelGetBattleIdAdrs2(a);
    int target = AtelPopStackInteger(a, ctx);

    MsGetChrInfo(5, MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1), 0, from);
    MsGetChrInfo(5, MsGetChrBit(id, target, 0, 1), 0, to);
    MsVectorRect2Polar(from, to, 0, &angle, 0);
    angle = MsNearRag(0.0f, angle) * 180.0f / 3.1415927f;
    return angle;
}

float Native_709f_GetTargetDirDiff(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

float Native_70c3_ChrGetTargetDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float zero = 0;
    int id = *AtelGetBattleIdAdrs2(a);
    int r = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);

    return MsNearRag(zero, MsGetChrTargetDir(r, zero)) * 180.0f / 3.14159274f;
}

float Native_70be_ChrGetDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float v;
    int id = *AtelGetBattleIdAdrs2(a);
    int r = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);

    MsGetChrDir(r, &v);
    v = MsNearRag(0, v) * 180.0f / 3.14159274f;
    return v;
}

int Native_70c6_GetEffectCameraWord(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsEffectGetCameraBuf(AtelPopStackInteger(a, ctx));
}

float Native_70c7_GetEffectCameraFloat(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return MsEffectGetCameraBufFloat(AtelPopStackInteger(a, ctx));
}
