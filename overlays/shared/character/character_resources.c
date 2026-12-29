#include "shared/target/effect_targets.h"

/* F3 TU rank 43: chr data load / dispose and misc wrappers. */

void effect_chr_load_start(int chrId)
{
    Ch_DataRead(chrId);
    ChN_ReadSystemMGRPstart(chrId, 1);
}

int effect_chr_load_poll(int chrId)
{
    if (Ch_DataReadSync(chrId) != 0) {
        return 0;
    }
    return ChN_ReadSystemMGRPsync(chrId, 1) == 0;
}

void *effect_chr_alloc_with_mgrp(int chrId)
{
    void *chr = Ch_Allocate(chrId);

    ChN_ReadSystemMGRP(chrId, 1);
    return chr;
}

void effect_chr_dispose_with_mgrp(int chrId)
{
    ChN_DisposeSystemMGRP(chrId, 1);
    ChN_DataDispose(chrId, 0);
}

void effect_tex_clut_cue_range(struct Oef2Hdr *res, u16 from, u16 to)
{
    op_oef2_tex_clut_cue_multi(res, from, to, 1);
}

int effect_tex_clut_cue_poll(void)
{
    int r = 1;

    if (op_oef2_tex_clut_cue_check(1) != 0) {
        op_oef2_tex_clut_cue_trans(1);
        r = 0;
    }
    return r;
}

void effect_pause_special_camera(void)
{
    MsBattleSpecialCameraPause(1);
}
