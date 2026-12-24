/* The petals that fall while Yojimbo is there (09474, 09644): two new particles every 100 frames. */
void yojimbo_summon_petals_loop_task(P8Task *task)
{
    YojimboWork *work = g_scene;
    P8PObj *petals;

    if (--work->petalsFrames > 0) {
        return;
    }
    work->petalsFrames = 100;

    petals = particle_obj_pool_alloc();
    if (petals != 0) {
        particle_mgr_start(&g_particle_mgr, petals, 1, 0, 0, 0, 0.01f);
        copy_vec(&petals->trans, &work->origin);
        petals->rot.f[1] = work->yaw;

        petals = particle_obj_pool_alloc();
        if (petals != 0) {
            particle_mgr_start(&g_particle_mgr, petals, 0, 0, 0, 0, 0.02f);
            copy_vec(&petals->trans, &work->origin);
            petals->rot.f[1] = work->yaw;
        }
    }
}
