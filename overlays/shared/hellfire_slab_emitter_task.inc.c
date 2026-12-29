    switch (g_scene_work->emitter.phase) {
    case 0:
        hellfire_slab_emitter_hold_step();
        break;
    case 1:
        hellfire_slab_emitter_throw_step();
        break;
    case 2:
        hellfire_debris_particle_step();
        break;
    }
    hellfire_draw_slab_particles();
