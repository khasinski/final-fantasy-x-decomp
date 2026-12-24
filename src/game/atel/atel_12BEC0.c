/* tu_053 0x12bec0-0x12c2d0: low; unk_12BEC0 (config/tu_map.tsv) */
/* Atel script functions of table 0, which the script interpreter calls by opcode. They set and read the TkAnti
 * display mode (on or off, X and Y shift, blend value), set the type and length of the map change fade, and allow or
 * forbid map jumps. The last four return position and yaw of an entrance of the event by its number. */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_misc_ext.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

int Native_00b2_SgEnableTkAnti(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return Sg_SetTkAntiEnable(AtelPopStackInteger(a, ctx) != 0);
}

int Native_00b3_SetTkAntiX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v[3];

    Sg_GetTkAntiXYB(&v[0], &v[1], &v[2]);
    v[0] = AtelPopStackInteger(a, ctx);
    Sg_SetTkAntiXYB(v[0], v[1], v[2]);
    return v[0];
}

int Native_00b4_SetTkAntiY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x, y, z;

    Sg_GetTkAntiXYB(&x, &y, &z);
    y = AtelPopStackInteger(a, ctx);
    Sg_SetTkAntiXYB(x, y, z);
    return y;
}

int Native_00b5_SetTkAntiB(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x, y, z;

    Sg_GetTkAntiXYB(&x, &y, &z);
    z = AtelPopStackInteger(a, ctx);
    Sg_SetTkAntiXYB(x, y, z);
    return z;
}

int Native_00b6_GetTkAntiX(void) {
    int v;

    Sg_GetTkAntiXYB(&v, 0, 0);
    return v;
}

int Native_00b7_GetTkAntiY(void) {
    int v;

    Sg_GetTkAntiXYB(0, &v, 0);
    return v;
}

int Native_00b8_GetTkAntiB(void) {
    int v;

    Sg_GetTkAntiXYB(0, 0, &v);
    return v;
}

int Native_00b9_SgTkAntiEnabled(void) {
    int v = Sg_SetTkAntiEnable(0);

    Sg_SetTkAntiEnable(v);
    return v;
}

int Native_00ba_ClearSystemEntries(Actor *a) {
    a->systemEntries = 0;
    return 1;
}

int Native_00bc_SetMapFadeType(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetMapFadeType(v);
    return v;
}

int Native_00bb_SetMapFadeFrames(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);

    AtelSetMapFadeFrames(v);
    return v;
}

int Native_00bd_SkipRequestLevels(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int n = AtelPopStackInteger(a, ctx);

    if (n <= 0) {
        n = 1;
    }
    AtelSkipReqLevel2(a->id, n - 1);
    return n;
}

int Native_00be_SetEventJumpEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *w = &AtelGetCurCtrlWork()->flags.w;
    int on = AtelPopStackInteger(a, ctx) != 0;

    *w = (*w & ~0x80) | (on << 7);
    return on;
}

float Native_00bf_GetEntranceAtX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetCameraInfo(a, AtelPopStackInteger(a, ctx))->f0C;
}

float Native_00c0_GetEntranceAtY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetCameraInfo(a, AtelPopStackInteger(a, ctx))->f10;
}

float Native_00c1_GetEntranceAtZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetCameraInfo(a, AtelPopStackInteger(a, ctx))->f14;
}

float Native_00c2_GetEntranceAtYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    return AtelGetCameraInfo(a, AtelPopStackInteger(a, ctx))->f08;
}
