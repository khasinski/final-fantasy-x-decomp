/* tu_052 0x12bc40-0x12bec0: low; unk_12BC40 (config/tu_map.tsv) */
/* Atel script functions of table 0, which the script interpreter calls by opcode. They return random numbers, enable
 * or disable a worker, and read or set the battle status flags. The others write and read what the save event data
 * keeps about the place: the location id and the battle scene group. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

int Native_00a6_Random(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    int k = n > 0 ? n : 1;

    return __muldi3((u16)brnd(2), k) >> 16;
}

int Native_00a9_Random16(void) {
    return brnd(2) & 0xFFFF;
}

int Native_00a7_WorkerDisable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Actor *t = AtelGetBasicWork(AtelPopStackInteger(a, ctx));

    t->flags34.b.enabled = 0;
    return 0;
}

int Native_00a8_WorkerEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    Actor *t = AtelGetBasicWork(AtelPopStackInteger(a, ctx));

    t->flags34.b.enabled = 1;
    return 1;
}

int Native_00aa_SetBattleStatus(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetBattleStatus(v);
    return v;
}

int Native_00da_GetBattleStatus(void) {
    return AtelGetBattleStatus();
}

int Native_00e2_SetBattleStatusSys(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    Atel_SetSaveEvent13Bit1(v);
    return v;
}

int Native_00e1_GetBattleStatusSys(void) {
    return AtelGetBattleStatusSys();
}

int Native_00ac_SetSaveDicValue(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetSaveLocationArea(v);
    return v;
}

int Native_00ad_SetSaveDicIndex(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetSaveDicIndex(v);
    return v;
}

int Native_00ae_GetSaveDic(void) {
    return AtelGetPlaceId();
}

int Native_00af_SetBattleSceneGroup(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetBattleSceneGroup(v);
    return v;
}

int Native_00b0_GetBattleSceneGroup(void) {
    return AtelGetBattleSceneGroup();
}
