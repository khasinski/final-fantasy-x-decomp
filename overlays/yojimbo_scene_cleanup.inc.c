/* End of the scene in which Yojimbo is summoned (09474, 09644).
 * SCENE_CLEANUP its name
 * FULL_SCENE    only in the long version, in which Yuna and Daigoro move too */
void SCENE_CLEANUP(void)
{
    Ch_Dispose(effect_target_get_handle(2));
    effect_chr_dispose_with_mgrp(0x3016);
    effect_target_set_org_mtx(0, 0);
    effect_target_set_org_mtx(-1, 0);
    effect_target_set_org_mtx(1, 0);
#ifdef FULL_SCENE
    effect_motion_seq_end(&g_yuna_motion_seq, 0);
#endif
    effect_motion_seq_end(&g_caster_motion_seq, 0);
    effect_target_set_visible(0, 1);
    effect_set_opponents_visible(1);
    effect_target_set_visible(-1, 1);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
    effect_camera_free();
    particle_mgr_free_all(&g_particle_mgr);
#ifdef FULL_SCENE
    op_et_notice3_origin_on();
#endif
}
