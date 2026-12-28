/* tu_216 0x1ef4e8-0x1ef910: low; unk_1EF4E8 (config/tu_map.tsv) */
/* ATEL script functions of the battle group (0x70xx and 0x71xx) that wait for the normal, hit and petrification
 * effects of a character, or return how many normal or hit effects are running; ms_1CCC10.c counts these down. Others
 * update or clear the visible status effects, send a signal to an effect, show the Shield or Sentinel effect, and set
 * other magic effects for a command. At the end are a debug print and the build date string. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/battle_ui_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"

int Native_70bc_btlWaitNomEff(Actor *a, int *p, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    return *p = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), v, 0, 1);
}

int Native_70bc_btlWaitNomEff_Poll(Actor *ctx, int *p)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (MsGetChr(*p)->normalEffectCount != 0) {
        r = 0;
    }
    return r;
}

int Native_70d1_btlGetNomEff(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    return MsGetChr(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), v, 0, 1))->normalEffectCount;
}

int Native_7063_btlWaitHitEffect(Actor *ctx)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (MsGetChr(*AtelGetBattleIdAdrs2(ctx))->hitEffectCount != 0) {
        r = 0;
    }
    return r;
}

int Native_70bd_btlWaitHitEff(Actor *a, int *p, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    return *p = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), v, 0, 1);
}

int Native_70bd_btlWaitHitEff_Poll(Actor *ctx, int *p)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (MsGetChr(*p)->hitEffectCount != 0) {
        r = 0;
    }
    return r;
}

int Native_70d2_btlGetHitEff(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v = AtelPopStackInteger(a, ctx);

    return MsGetChr(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), v, 0, 1))->hitEffectCount;
}

int Native_7060_btlSetStatEff(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
        MsStatusEffectCheck(id);
    }
    return 0;
}

int Native_7061_btlClearStatEff(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
        MsStatusEffectClear(id);
    }
    return 0;
}

int Native_70ef_btlSetEffSignal(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    MsEffectSendSignal(Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), y, 0, 1), x);
    return 0;
}

int Native_7104_btlSetCommandEffect(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    return MsComBufAdd(AtelPopStackInteger(a, ctx), y, x);
}

int Native_7105_btlWaitStone(Actor *ctx)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (MsGetChr(*AtelGetBattleIdAdrs2(ctx))->stoneEffectDone == 0) {
        r = 0;
    }
    return r;
}

int Native_7116_btlSetSummonDefenseEffect(Actor *a)
{
    return MsEffectSetGuard(*AtelGetBattleIdAdrs2(a));
}

int Native_9000_DebugPrint(void)
{
    printf(g_AtelTestPrintMsg);
    return 0;
}

void *MsNativeGetBuildDateString(void)
{
    return &g_MsNativeBuildDateString;
}

#ifndef FFX_PARTIAL_EE
#include "../atel/native_table.h"

AtelOperation g_AtelNativeTableId9[1] __attribute__((section(".data.atel9"))) = {
    ATEL_INT(Native_9000_DebugPrint),
};
#endif
