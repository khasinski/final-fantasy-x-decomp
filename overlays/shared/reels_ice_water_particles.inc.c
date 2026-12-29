/* Particles of the ice ball and of the water ball in the reels scenes. The including file defines the numbers of the shapes:
 *   REELS_ICE_SHAPE, REELS_WATER_DROP_SHAPE, REELS_WATER_MIST_SHAPE (names by role) */
void reels_elem_spawn_ice_particles(float *origin) {
    ShapeAnimation *shape;
    AnimatedParticleSlot *p;

    shape = *particle_mgr_get_shape_anim(&g_particle_mgr, 0);
    p = animated_particle_pool_alloc();
    if (p != 0) {
        shape_player_init(&p->animation, shape);
        p->pos[0] = origin[0] + op_random(2.0f);
        p->pos[1] = origin[1];
        p->pos[2] = origin[2] + op_random(2.0f);
        p->pos[3] = 1.0f;
        p->velocity[0] = op_random(0.1f);
        p->velocity[1] = -(op_random_p(0.1f) + 0.2f);
        p->velocity[2] = op_random(0.1f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.01f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.2f;
        p->life = -1;
        p->colorDuration = 0;
        p->endColor.rgba[0] = 0x8C;
        p->endColor.rgba[1] = 0x96;
        p->endColor.rgba[2] = 0xB4;
        p->endColor.rgba[3] = 0x18;

        if ((g_SgFrameCount & 7) == 0) {
            p = animated_particle_pool_alloc();
            if (p != 0) {
                shape = *particle_mgr_get_shape_anim(&g_particle_mgr, REELS_ICE_SHAPE);
                shape_player_init(&p->animation, shape);
                p->pos[0] = origin[0] + op_random(2.0f);
                p->pos[1] = origin[1];
                p->pos[2] = origin[2] + op_random(2.0f);
                p->pos[3] = 1.0f;
                p->velocity[0] = op_random(0.25f);
                p->velocity[1] = -op_random_p(0.5f);
                p->velocity[2] = op_random(0.25f);
                p->angle = op_random(3.1415927f);
                p->acceleration[0] = 0.0f;
                p->acceleration[1] = 0.025f;
                p->acceleration[2] = 0.0f;
                p->accelerationScale = 1.0f;
                p->baseScale = (op_random(0.2f) + 1.0f) * 0.02f;
                p->life = -1;
                p->colorDuration = 0;
            }
        }
    }
}

void reels_elem_spawn_water_particles(float *origin) {
    AnimatedParticleSlot *p;
    ShapeAnimation *shape;

    if ((g_SgFrameCount & 3) == 0) {
        p = animated_particle_pool_alloc();
        if (p != 0) {
            shape = *particle_mgr_get_shape_anim(&g_particle_mgr, REELS_WATER_DROP_SHAPE);
            shape_player_init(&p->animation, shape);
            p->pos[0] = origin[0] + op_random(2.0f);
            p->pos[1] = origin[1];
            p->pos[2] = origin[2] + op_random(2.0f);
            p->pos[3] = 1.0f;
            p->velocity[0] = op_random(0.25f);
            p->velocity[1] = -(op_random_p(0.5f) + 0.5f);
            p->velocity[2] = op_random(0.25f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = 0.05f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            p->baseScale = (op_random(0.2f) + 1.0f) * 0.08f;
            p->endColor.rgba[3] = 0;
            p->startColor.rgba[3] = 0xA0;
            p->life = 0x20;
            p->colorDuration = 0x20;

            p = animated_particle_pool_alloc();
            if (p != 0) {
                shape = *particle_mgr_get_shape_anim(&g_particle_mgr, REELS_WATER_MIST_SHAPE);
                shape_player_init(&p->animation, shape);
                p->pos[0] = origin[0] + op_random(2.0f);
                p->pos[1] = origin[1];
                p->pos[2] = origin[2] + op_random(2.0f);
                p->pos[3] = 1.0f;
                p->velocity[0] = op_random(0.1f);
                p->velocity[1] = -(op_random_p(0.3f) + 0.2f);
                p->velocity[2] = op_random(0.1f);
                p->angle = op_random(3.1415927f);
                p->acceleration[0] = 0.0f;
                p->acceleration[1] = 0.01f;
                p->acceleration[2] = 0.0f;
                p->accelerationScale = 1.0f;
                p->baseScale = (op_random(0.2f) + 1.0f) * 0.1f;
                p->colorDuration = 0;
                p->life = -1;
                p->endColor.rgba[0] = 0xA0;
                p->endColor.rgba[1] = 0xC8;
                p->endColor.rgba[2] = 0xB4;
                p->endColor.rgba[3] = 0x40;
            }
        }
    }
}
