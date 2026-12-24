/* One function shared by containers 09745, 09746, 09747: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(void)
{
    if (g_cue_done == 0) {
        if (op_et_cue_busy_check(g_effect_id) != 0) {
            return 0;
        }
        g_cue_done++;
    }
    if (g_ready_sent == 0) {
        g_ready_sent = 1;
        MsEffectReady(g_effect_id, 1);
    }
    if (g_motion_ready == 0) {
        if (MsEffectMotionLevel(g_effect_id) <= 0) {
            return 0;
        }
        g_motion_ready++;
    }
    if (g_effect_frame < 0) {
        if ((MsGetChrMotionSignal(g_effect_id) & 1) == 0) {
            return 0;
        }
        MsSetDamage(g_effect_id, -5, 0);
        g_effect_frame = 0;
        op_oef2_se_on(g_extract_sound_cue, 64, 256);
    }
    op_chara_hsv_make(g_target_chr, g_target_hsv_palette);
    chr_hsv_fade_step(g_target_chr, g_target_hsv_palette, g_effect_frame, 0, 15, 0, 64);
    chr_hsv_fade_step(g_target_chr, g_target_hsv_palette, g_effect_frame, 15, 30, 64, 0);
    return 0;
}
