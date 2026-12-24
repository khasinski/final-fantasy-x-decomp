/* The ball hits: particle of the weapon, damage, vibration and sound. */
void reels_attack_hit_start_with_se(TrailFlight *ball, float *angles) {
    P8PObj *object;
    s32 weapon;
    s32 sound;

    weapon = MsGetSaveChrWeaponModel(effect_target_get_chr_id(-1)) - 16425;
    object = &ball->impact;
    particle_mgr_start(&g_particle_mgr, object, g_attack_hit_particle_ids[weapon], 0, 0, particle_apply_damage, g_attack_hit_scales[weapon]);
    MMI_COPY_VEC_A3(&object->trans, ball->end);
    *object->rot.f = angles[0];
    *(object->rot.f + 1) = angles[1];
    object->param.chr = effect_target_get_chr_id(ball->target);

    if (g_scene->bounce.mode == 0) {
        sound = 13;
        effect_vibrate_stream_play(g_effect_oef2_data, 1, 0);
    } else {
        sound = 11;
        effect_vibrate_stream_play(g_effect_oef2_data, 1, 1);
    }
    effect_se_3d_play(g_tex_se_oef2_data, sound, &object->trans, 256);
}
