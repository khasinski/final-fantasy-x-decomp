/* tu_215 0x1ea000-0x1ef4e8: low; unk_1EA000 (config/tu_map.tsv) */
#define Native_711a_ChrSetWind _hdr_Native_711a_ChrSetWind
#define Native_70c2_ChrGetAngleTo _hdr_Native_70c2_ChrGetAngleTo
#define Native_709c_ActorAngleTo _hdr_Native_709c_ActorAngleTo
#define Native_70d6_CalcDamageCommand _hdr_Native_70d6_CalcDamageCommand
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
#undef Native_70d6_CalcDamageCommand
#undef Native_711a_ChrSetWind
#undef Native_70c2_ChrGetAngleTo
#undef Native_709c_ActorAngleTo

int Native_710e_ReelFirstSetByte(void)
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

int func_001EEDA8(void)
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

int func_001EEDF8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    g_BtlForceActionEndCamera = v & 1;
}

s8 Native_711e_BtlGetCommand3029Count(void)
{
    return g_BtlDoublecastActions;
}

int Native_7017_ChrSetEffect7(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);

    if (MsSetChrEffect(id, y, 7, x, 1) != 0) {
        MsGetChr(id)->fAD2++;
    }
    return 0;
}

int Native_7082_ChrSetEffect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return MsSetChrEffect(*AtelGetBattleIdAdrs2(a), y, 1, x, 1);
}

int Native_7083_WeaponEffectCreate(Actor *a, AtelOpState *op, ScriptCtx *ctx)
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

int Native_7084_ResetAfterImage(Actor *ctx)
{
    MsResetAfterImage(MsGetChr(*AtelGetBattleIdAdrs2(ctx)));
    return 0;
}

int Native_7062_ChrSetEffect8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return MsSetChrEffect8(*AtelGetBattleIdAdrs2(a), y, x, 1);
}

int Native_7090_EtCriticalEffect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    MsEtCriticalEffect(*AtelGetBattleIdAdrs2(a), v);
    return 0;
}

int Native_70d3_ChrSetEffect7(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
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

int Native_70e5_SetCommonEffect7(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    MsSetCommonEffect7(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), z, 0, 1), y, x);
    return 0;
}

int Native_70e6_SetCommonEffect8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    MsSetCommonEffect8(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), z, 0, 1), y, x);
    return 0;
}

int Native_70d4_ChrSetEffect8(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    return MsSetChrEffect8(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), z, 0, 1), y, x, 1);
}

int func_001EF358(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int id;

    AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    id = *AtelGetBattleIdAdrs2(a);
    MsGetChr(id)->f36 = 1;
    return id;
}

int Native_705e_ResetBindEffect(Actor *a)
{
    MsResetBindEffect(*AtelGetBattleIdAdrs2(a));
    return 0;
}

int Native_7020_CheckStartEffect(Actor *a)
{
    int id = *AtelGetBattleIdAdrs2(a);

    return id == 255 ? 0 : MsCheckStartEffect(id, MsGetChr(id)->fA80);
}

int Native_7040_MagicEffectStart(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);

    return id == 255 ? 0 : MsMagicEffectStart(id, v);
}

int Native_7041_NoOp(Actor *a)
{
    AtelGetBattleIdAdrs2(a);
    return 0;
}

int Native_7051_WaitEffect7(Actor *ctx)
{
    int r = 5;

    if (MsGetChr(*AtelGetBattleIdAdrs2(ctx))->fAD2 != 0) {
        r = 0;
    }
    return r;
}
