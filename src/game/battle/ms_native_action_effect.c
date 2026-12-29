/* tu_215 0x1ea000-0x1ef4e8: low; unk_1EA000 (config/tu_map.tsv) */
/* ATEL script functions of the battle group (0x70xx and 0x71xx) that start visual effects on a character: normal and
 * hit effects, critical hits, the weapon afterimage and the bind effect. They also start magic effects and wait until
 * the normal effects of a character are over. The first four do other work: two read the result of Wakka's overdrive
 * reels, one forces the camera at the end of an action, one returns the number of Doublecast actions. */
#include "common.h"
#include "ffx/effect_overlay.h"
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

/* Both queries report the first reel with a result, skipping empty rows. */
int Native_710e_btlGetWakkaLimitSkill(void)
{
    int i;
    BattleReelEntry *p;

    for (i = 0; i < 4; i++) {
        p = MsGetReelEntry(i);
        if (p->result) {
            return p->result;
        }
    }
    return 0;
}

int Native_710f_btlGetWakkaLimitNum(void)
{
    int i;
    BattleReelEntry *p;

    for (i = 0; i < 4; i++) {
        p = MsGetReelEntry(i);
        if (p->result != 0) {
            return p->hitCount;
        }
    }
    return 0;
}

void Native_711b_btlSetCameraStandard(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    g_BtlForceActionEndCamera = v & 1;
}

s8 Native_711e_BtlGetCommand3029Count(void)
{
    return g_BtlDoublecastActions;
}

int Native_7017_btlSetNormalEffect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int entry = AtelPopStackInteger(a, ctx);
    int table = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);

    if (MsSetChrEffect(id, table, EFFECT_KIND_NORMAL, entry, 1) != 0) {
        MsGetChr(id)->normalEffectCount++;
    }
    return 0;
}

int Native_7082_btlSetFreeEffect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int entry = AtelPopStackInteger(a, ctx);
    int table = AtelPopStackInteger(a, ctx);

    return MsSetChrEffect(*AtelGetBattleIdAdrs2(a), table, EFFECT_KIND_CHARACTER, entry, 1);
}

int Native_7083_btlSetAfterImage(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int enable = AtelPopStackInteger(a, ctx);
    BtlChr *c;
    int v;

    AtelPopStackInteger(a, ctx);
    c = MsGetChr(*AtelGetBattleIdAdrs2(a));
    if (enable > 0 && c->afterimageAllowed != 0 && c->afterimageId == 0) {
        v = op_et_weapon_afterimage(c->chr, 0, 0, 0, 0, 0, 0);
        if (v != 0) {
            c->afterimageId = v;
        }
    }
    return 0;
}

int Native_7084_btlResetAfterImage(Actor *ctx)
{
    MsResetAfterImage(MsGetChr(*AtelGetBattleIdAdrs2(ctx)));
    return 0;
}

int Native_7062_btlSetHitEffect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int entry = AtelPopStackInteger(a, ctx);
    int table = AtelPopStackInteger(a, ctx);

    return MsSetChrEffect8(*AtelGetBattleIdAdrs2(a), table, entry, 1);
}

int Native_7090_btlSetCriticalEffect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    MsEtCriticalEffect(*AtelGetBattleIdAdrs2(a), v);
    return 0;
}

int Native_70d3_btlSetNomEff(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int entry = AtelPopStackInteger(a, ctx);
    int table = AtelPopStackInteger(a, ctx);
    int target = AtelPopStackInteger(a, ctx);

    target = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), target, 0, 1);
    if (MsSetChrEffect(target, table, EFFECT_KIND_NORMAL, entry, 1) != 0) {
        MsGetChr(target)->normalEffectCount++;
    }
    return 0;
}

int Native_70e5_btlSetNomEffReg(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int entry = AtelPopStackInteger(a, ctx);
    int table = AtelPopStackInteger(a, ctx);
    int selector = AtelPopStackInteger(a, ctx);

    MsSetCommonEffect7(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), selector, 0, 1), table, entry);
    return 0;
}

int Native_70e6_btlSetHitEffReg(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int entry = AtelPopStackInteger(a, ctx);
    int table = AtelPopStackInteger(a, ctx);
    int selector = AtelPopStackInteger(a, ctx);

    MsSetCommonEffect8(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), selector, 0, 1), table, entry);
    return 0;
}

int Native_70d4_btlSetHitEff(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int entry = AtelPopStackInteger(a, ctx);
    int table = AtelPopStackInteger(a, ctx);
    int selector = AtelPopStackInteger(a, ctx);

    return MsSetChrEffect8(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), selector, 0, 1), table, entry, 1);
}

int Native_705d_btlSetBindEffect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int id;

    AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    id = *AtelGetBattleIdAdrs2(a);
    MsGetChr(id)->bindEffectRequested = 1;
    return id;
}

int Native_705e_btlResetBindEffect(Actor *a)
{
    MsResetBindEffect(*AtelGetBattleIdAdrs2(a));
    return 0;
}

int Native_7020_btlCheckStartEffect(Actor *a)
{
    int id = *AtelGetBattleIdAdrs2(a);

    return id == BTL_NO_ACTOR ? 0 : MsCheckStartEffect(id, MsGetChr(id)->targets);
}

int Native_7040_btlMagicStart(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int summon = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);

    return id == BTL_NO_ACTOR ? 0 : MsMagicEffectStart(id, summon);
}

int Native_7041_btlMagicEnd(Actor *a)
{
    AtelGetBattleIdAdrs2(a);
    return 0;
}

int Native_7051_btlWaitNormalEffect(Actor *ctx)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (MsGetChr(*AtelGetBattleIdAdrs2(ctx))->normalEffectCount != 0) {
        r = 0;
    }
    return r;
}
