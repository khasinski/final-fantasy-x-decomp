/* One function shared by containers 09487, 09730: the includer defines SHARED_REAPER_ROTATION and SHARED_REAPER_SCALE and declares the types and externs. */
int reaper_chr_init(void)
{
    g_reaper_fade_done = 0;
    if (g_reaper_chr == 0) {
        g_reaper_chr = Ch_Allocate(0x3015);
        ChN_ReadSystemMGRP(0x3015, 1);
        Ch_SetMotionType(g_reaper_chr, 1);
        Ch_SetFieldMode(g_reaper_chr, 1);
        Ch_SetGravMode(g_reaper_chr, 0);
    }
    SHARED_REAPER_SCALE[2] = SHARED_REAPER_SCALE[1] = SHARED_REAPER_SCALE[0] = g_reaper_scale;
    SHARED_REAPER_SCALE[3] = 1.0f;
    SHARED_REAPER_ROTATION[0] = 0.0f;
    SHARED_REAPER_ROTATION[1] = 0.0f;
    SHARED_REAPER_ROTATION[2] = 0.0f;
    SHARED_REAPER_ROTATION[3] = 0.0f;
    effect_sys_motion_seq_init(&g_reaper_motion_seq, &g_reaper_motion_cmds, g_reaper_chr);
    return 1;
}
