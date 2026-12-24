/* tu_094 0x1530d8-0x1531c8: low; unk_1530D8 (config/tu_map.tsv) */
/* Script functions 5010 and 5001 of the Atel scripts: they load character motions. 5010 loads a system motion group
 * for a given model, 5001 an event motion group by its number. Each has a start step that keeps the arguments in the
 * state of the call, a poll step and a result step that does the loading through ch_104718.c. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

int Native_5010_ChrLoadSystemMgrp(Actor *a, int *p, ScriptCtx *ctx)
{
    int v1 = AtelPopStackInteger(a, ctx);
    int v0 = AtelPopStackInteger(a, ctx);

    p[1] = v1;
    return p[0] = v0;
}

int Native_5010_ChrLoadSystemMgrp_Poll(void) {
    return ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}

int Native_5010_ChrLoadSystemMgrp_Result(Actor *a, int *p, ScriptCtx *ctx)
{
    ChN_ReadSystemMGRP(p[0], p[1]);
    return 0;
}

int Native_5001_ChrLoadMotionGroup(Actor *a, int *p, ScriptCtx *ctx)
{
    return *p = AtelPopStackInteger(a, ctx);
}

int Native_5001_ChrLoadMotionGroup_Poll(void) {
    return ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}

int Native_5001_ChrLoadMotionGroup_Result(Actor *a, int *p, ScriptCtx *ctx)
{
    Chr_LoadMotionGroup(p[0]);
    return 0;
}
