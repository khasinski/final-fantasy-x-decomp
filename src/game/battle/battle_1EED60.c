/* tu_215 0x1ea000-0x1ef4e8: low; unk_1EA000 (config/tu_map.tsv) */
#define Native_711a_btlSetWind _hdr_Native_711a_btlSetWind
#define Native_70c2_btlGetTargetDirH _hdr_Native_70c2_btlGetTargetDirH
#define Native_709c_btlGetTargetDir _hdr_Native_709c_btlGetTargetDir
#define Native_70d6_btlGetAssumeDamage _hdr_Native_70d6_btlGetAssumeDamage
#include "common.h"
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
#undef Native_70d6_btlGetAssumeDamage
#undef Native_711a_btlSetWind
#undef Native_70c2_btlGetTargetDirH
#undef Native_709c_btlGetTargetDir

int Native_710e_btlGetWakkaLimitSkill(void)
{
    int i;
    u8 *p;

    for (i = 0; i < 4; i++) {
        p = MsGetReelEntry(i);
        if (*p) {
            return *p;
        }
    }
    return 0;
}

int Native_710f_btlGetWakkaLimitNum(void)
{
    int i;
    u8 *p;

    for (i = 0; i < 4; i++) {
        p = MsGetReelEntry(i);
        if (p[0] != 0) {
            return p[1];
        }
    }
    return 0;
}

int Native_711b_btlSetCameraStandard(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);

    if (MsSetChrEffect(id, y, 7, x, 1) != 0) {
        MsGetChr(id)->fAD2++;
    }
    return 0;
}

int Native_7082_btlSetFreeEffect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return MsSetChrEffect(*AtelGetBattleIdAdrs2(a), y, 1, x, 1);
}

int Native_7083_btlSetAfterImage(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int n = AtelPopStackInteger(a, ctx);
    BtlChr *c;
    int v;

    AtelPopStackInteger(a, ctx);
    c = MsGetChr(*AtelGetBattleIdAdrs2(a));
    if (n > 0 && c->fAD5 != 0 && c->afterimageId == 0) {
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
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return MsSetChrEffect8(*AtelGetBattleIdAdrs2(a), y, x, 1);
}

int Native_7090_btlSetCriticalEffect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    MsEtCriticalEffect(*AtelGetBattleIdAdrs2(a), v);
    return 0;
}

int Native_70d3_btlSetNomEff(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int i = AtelPopStackInteger(a, ctx);

    i = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), i, 0, 1);
    if (MsSetChrEffect(i, y, 7, x, 1) != 0) {
        MsGetChr(i)->fAD2++;
    }
    return 0;
}

int Native_70e5_btlSetNomEffReg(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    MsSetCommonEffect7(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), z, 0, 1), y, x);
    return 0;
}

int Native_70e6_btlSetHitEffReg(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    MsSetCommonEffect8(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), z, 0, 1), y, x);
    return 0;
}

int Native_70d4_btlSetHitEff(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    return MsSetChrEffect8(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), z, 0, 1), y, x, 1);
}

int Native_705d_btlSetBindEffect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int id;

    AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    id = *AtelGetBattleIdAdrs2(a);
    MsGetChr(id)->f36 = 1;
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

    return id == 255 ? 0 : MsCheckStartEffect(id, MsGetChr(id)->fA80);
}

int Native_7040_btlMagicStart(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);

    return id == 255 ? 0 : MsMagicEffectStart(id, v);
}

int Native_7041_btlMagicEnd(Actor *a)
{
    AtelGetBattleIdAdrs2(a);
    return 0;
}

int Native_7051_btlWaitNormalEffect(Actor *ctx)
{
    int r = 5;

    if (MsGetChr(*AtelGetBattleIdAdrs2(ctx))->fAD2 != 0) {
        r = 0;
    }
    return r;
}
