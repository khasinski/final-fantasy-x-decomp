/* tu_066 0x137a00-0x138220: low; unk_137A00 (config/tu_map.tsv) */
/* Atel script functions of table 12, which the script interpreter calls by opcode. They read and write any value in
 * the save event data by its offset, copy a loaded save file over the current save data, allocate and free memory,
 * read a file from CD, stop a movie, print a number as debug text, and set the language. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

int Native_c042_GetSoundType(void) {
    return SndGetSoundType();
}

int Native_c043_SepClearAll(void) {
    SndSepClearAll();
    return 1;
}

int Native_c044_RestartSyncH(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    TkFlushSyncH(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_c045_GetSyncH(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return TkGetSyncH(AtelPopStackInteger(a, ctx));
}

int Native_c046_DropArg(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    TkRestartSyncH(AtelPopStackInteger(a, ctx));
    return 0;
}

float Native_c047_SaveEventGetFloat(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int off = AtelPopStackInteger(a, ctx);

    return *(float *)atelSaveEventField(off);
}

int Native_c049_SaveEventGetU32(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int off = AtelPopStackInteger(a, ctx);

    return *(int *)atelSaveEventField(off);
}

int Native_c04b_SaveEventGetI16(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int off = AtelPopStackInteger(a, ctx);

    return *(s16 *)atelSaveEventField(off);
}

int Native_c04d_SaveEventGetI8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int off = AtelPopStackInteger(a, ctx);

    return *(s8 *)atelSaveEventField(off);
}

float Native_c048_SaveEventSetFloat(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int off = AtelPopStackInteger(a, ctx);

    *(float *)atelSaveEventField(off) = f;
    return f;
}

int Native_c04a_SaveEventSetU32(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = (int)AtelPopStackFloat(a, ctx);
    int off = AtelPopStackInteger(a, ctx);

    *(int *)atelSaveEventField(off) = v;
    return v;
}

int Native_c04c_SaveEventSetU16(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = (int)AtelPopStackFloat(a, ctx);
    int off = AtelPopStackInteger(a, ctx);

    *(s16 *)atelSaveEventField(off) = v;
    return v;
}

int Native_c04e_SaveEventSetU8(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = (int)AtelPopStackFloat(a, ctx);
    int off = AtelPopStackInteger(a, ctx);

    *(s8 *)atelSaveEventField(off) = v;
    return v;
}

int Native_c04f_AlwaysTrue(void) {
    return 1;
}

int Native_c050_MovieStop(void) {
    if (MovieIsActive() != 0) {
        MovieStopAndRelease();
    }
    return 1;
}

int Native_c051_SetTgs(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int on = AtelPopStackInteger(a, ctx) != 0;

    TkSetTGS(on);
    return on;
}

int Native_c052_GetTGS(void) {
    return TkGetTGS();
}

int Native_c053_DropFour(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    char buf[0x200]; /* DEBT(PADDING): unused local buffer, only reserves the frame (8 off without it) */

    AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    return 0;
}

sptr Native_c054_MemAlloc(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return (sptr)TkMalloc(AtelPopStackInteger(a, ctx));
}

int Native_c055_MemFree(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    TkFree((void *)AtelPopStackInteger(a, ctx));
    return 1;
}

int Native_c057_CopyToSaveRam(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    SaveFile *src = (SaveFile *)AtelPopStackInteger(a, ctx);

    printf(g_AtelMsgCopyToSaveRam);
    __builtin_memcpy(&g_SaveData, &src->body, sizeof(src->body));
    abmap_copy_to_save_ram_hook_stub();
    return 1;
}

int Native_c056_CdRead(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    sptr x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);

    printf(g_AtelCdReadDebugFmt, z, y, x);
    TkCdRead(z, y, (void *)x);
    return 1;
}

sptr Native_c058_GetVarAddress(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    return (sptr)AtelGetRealVarAdrs(a, v);
}

int Native_c059_SetCmdMenuPanel(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int r;

    if (x != 0) {
        x = 1;
    }
    r = MsGetSaveCommandMenuPanel(y);
    MsSetSaveCommandMenuPanel(y, x);
    return r;
}

int Native_c05a_SndKickEvent(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);

    SndKickFoot(0xFF, y, 0, x);
    return 1;
}

int Native_c05b_DebugPs2String(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    char buf[32];
    int v = AtelPopStackInteger(a, ctx);

    sprintf(buf, g_AtelDebugPs2DecFmt, a->id, v);
    AtelPs2DebugString2(buf);
    return v;
}

int Native_c05c_DebugPs2String(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    char buf[32];
    int v = AtelPopStackInteger(a, ctx);

    sprintf(buf, g_AtelDebugPs2HexFmt, a->id, v);
    AtelPs2DebugString2(buf);
    return v;
}

int Native_c05d_SetLang(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    FFXSetLang(v);
    return v;
}
