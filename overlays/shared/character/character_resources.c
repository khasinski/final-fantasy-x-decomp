#include "shared/target/effect_targets.h"

/* F3 TU rank 43: chr data load / dispose and misc wrappers. */

void effect_chr_load_start(int a0)
{
    Ch_DataRead(a0);
    ChN_ReadSystemMGRPstart(a0, 1);
}

int effect_chr_load_poll(int a0)
{
    if (Ch_DataReadSync(a0) != 0) {
        return 0;
    }
    return ChN_ReadSystemMGRPsync(a0, 1) == 0;
}

void *effect_chr_alloc_with_mgrp(int a0)
{
    void *r = Ch_Allocate(a0);

    ChN_ReadSystemMGRP(a0, 1);
    return r;
}

void effect_chr_dispose_with_mgrp(int a0)
{
    ChN_DisposeSystemMGRP(a0, 1);
    ChN_DataDispose(a0, 0);
}

void effect_tex_clut_cue_range(struct Oef2Hdr *a0, u16 a1, u16 a2)
{
    op_oef2_tex_clut_cue_multi(a0, a1, a2, 1);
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
