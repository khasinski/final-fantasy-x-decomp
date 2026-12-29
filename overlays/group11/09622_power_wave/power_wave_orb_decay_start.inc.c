/* One function shared by containers 09622, 09693: the includer defines power_wave_orb_decay_start, power_wave_orb_decay_task (its task) and
 * g_particle_cfg and g_particle_heap_mgr (particle resource and heap of the overlay). */
void power_wave_orb_decay_start(EgoDecayEffect *w, EgoVec *target) {
    ego_task_init((EgoTask *)w, power_wave_orb_decay_task, w);
    ego_task_push_back(&g_task_tag, (EgoTask *)w);

    ego_th_line_init(&w->origin, &g_effect_root, target);
    w->remaining = 80.0f;
    ego_vec_init(&w->scale, &g_effect_root);
    w->scale.v.x = 1.0f;
    w->scale.v.y = 1.0f;
    w->scale.v.z = 1.0f;
    w->scale.v.w = 0.15f;
    ego_std_mat_init(&w->transform, &g_effect_root, &g_root_mat, &w->origin, &g_root_rot, &w->scale);
    w->transform.order = 1;
    ego_part_init(&w->effect, &g_effect_root, &w->transform, g_particle_cfg, &g_particle_heap_mgr, 6);
    w->state = 0;
}
