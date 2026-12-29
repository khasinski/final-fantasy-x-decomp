/* One function shared by containers 09437, 09494: the includer defines BlitzAceWork, the type of its scene. */
void blitz_ace_combo_slashes_start(void)
{
    float pos[4];
    BlitzAceWork *w = g_scene_work;
    P8PObj *slash;
    int i;

    effect_target_get_pos(0, pos, 4);
    slash = &w->particles[15];
    for (i = 0; i < 8; i++, slash++) {
        float scale = (op_random(0.2f) + 1.0f) * 0.02f;

        particle_mgr_start(&g_particle_mgr, slash, 6, scale, g_combo_slash_frames[i] - 0xC3, 0, effect_apply_damage_all);
        copy_vec(slash->trans.f, pos);
        slash->rot.f[0] = op_random(3.1415927410125732f);
        slash->rot.f[1] = op_random(3.1415927410125732f);
        slash->rot.f[2] = op_random(3.1415927410125732f);
        slash->trans.f[0] += op_random(2.0f);
        slash->trans.f[1] += op_random(2.0f);
        slash->trans.f[2] += op_random(2.0f);
    }
}
