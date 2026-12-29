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
    int enabled = AtelPopStackInteger(a, ctx) != 0;

    return Sg_SetTkAntiEnable(enabled);
}

int Native_00b3_SetTkAntiX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x, y, blend;

    Sg_GetTkAntiXYB(&x, &y, &blend);
    x = AtelPopStackInteger(a, ctx);
    Sg_SetTkAntiXYB(x, y, blend);
    return x;
}

int Native_00b4_SetTkAntiY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x, y, blend;

    Sg_GetTkAntiXYB(&x, &y, &blend);
    y = AtelPopStackInteger(a, ctx);
    Sg_SetTkAntiXYB(x, y, blend);
    return y;
}

int Native_00b5_SetTkAntiB(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int x, y, blend;

    Sg_GetTkAntiXYB(&x, &y, &blend);
    blend = AtelPopStackInteger(a, ctx);
    Sg_SetTkAntiXYB(x, y, blend);
    return blend;
}

int Native_00b6_GetTkAntiX(void) {
    int x;

    Sg_GetTkAntiXYB(&x, 0, 0);
    return x;
}

int Native_00b7_GetTkAntiY(void) {
    int y;

    Sg_GetTkAntiXYB(0, &y, 0);
    return y;
}

int Native_00b8_GetTkAntiB(void) {
    int blend;

    Sg_GetTkAntiXYB(0, 0, &blend);
    return blend;
}

/* The setter returns the previous state. Restore it after querying. */
int Native_00b9_SgTkAntiEnabled(void) {
    int enabled = Sg_SetTkAntiEnable(0);

    Sg_SetTkAntiEnable(enabled);
    return enabled;
}

int Native_00ba_ClearSystemEntries(Actor *a) {
    a->systemEntries = 0;
    return 1;
}

int Native_00bc_SetMapFadeType(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int fadeType = AtelPopStackInteger(a, ctx);

    AtelSetMapFadeType(fadeType);
    return fadeType;
}

int Native_00bb_SetMapFadeFrames(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int frames = AtelPopStackInteger(a, ctx);

    AtelSetMapFadeFrames(frames);
    return frames;
}

int Native_00bd_SkipRequestLevels(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int levels = AtelPopStackInteger(a, ctx);

    if (levels <= 0) {
        levels = 1;
    }
    AtelSkipReqLevel2(a->id, levels - 1);
    return levels;
}

int Native_00be_SetEventJumpEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    s32 *flags = &AtelGetCurCtrlWork()->flags.w;
    int enabled = AtelPopStackInteger(a, ctx) != 0;

    *flags = (*flags & ~ATEL_CTRL_EVENT_JUMP) | (enabled << ATEL_CTRL_EVENT_JUMP_SHIFT);
    return enabled;
}

float Native_00bf_GetEntranceAtX(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int entrance = AtelPopStackInteger(a, ctx);

    return AtelGetCameraInfo(a, entrance)->x;
}

float Native_00c0_GetEntranceAtY(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int entrance = AtelPopStackInteger(a, ctx);

    return AtelGetCameraInfo(a, entrance)->y;
}

float Native_00c1_GetEntranceAtZ(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int entrance = AtelPopStackInteger(a, ctx);

    return AtelGetCameraInfo(a, entrance)->z;
}

float Native_00c2_GetEntranceAtYaw(Actor *a, AtelOpState *op, ScriptCtx *ctx) {
    int entrance = AtelPopStackInteger(a, ctx);

    return AtelGetCameraInfo(a, entrance)->yaw;
}
