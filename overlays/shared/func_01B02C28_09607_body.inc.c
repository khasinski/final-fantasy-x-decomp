    switch (D_01B0A988->emitter.phase) {
    case 0:
        func_01B02200();
        break;
    case 1:
        func_01B02758();
        break;
    case 2:
        hellfire_debris_particle_step();
        break;
    }
    hellfire_draw_slab_particles();
