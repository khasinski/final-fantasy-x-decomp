/* The Magus Sisters appear one by one, take their places and glide to the front (09555, 09646, the dark ones 09633).
 * The includer has the type MagusSummonWork, defines MAGUS_SISTERS (pose of the left sister; center and right follow)
 * and MAGUS_GLIDE_FRAMES, and declares the externs. */
void magus_summon_reveal_sister_center(void)
{
    MagusSummonWork *work = g_scene_work;
    P8PppMgr *mgr = &g_particle_mgr;
    MagusParticle *particle;
    ColorTrack *flash;
    ScreenProjection *blur;

    particle_mgr_free(mgr, &work->particles[5]);
    particle_mgr_free(mgr, &work->particles[8]);
    particle_mgr_free(mgr, &work->particles[7]);
    particle_mgr_free(mgr, &work->particles[6]);

    particle = &work->particles[1];
    particle_mgr_start(mgr, particle, 1, 0.01f, 6, 0, 0);
    copy_vec(particle->trans, work->poses[MAGUS_SISTERS + 1].position.f);
    particle->rot[1] = work->yaw;
    particle->trans[1] -= 12.0f;

    flash = &work->flashes[0];
    flash->delay = 10;
    flash->start[2] = 0x80;
    flash->start[1] = 0x80;
    flash->start[0] = 0x80;
    flash->start[3] = 0x80;
    flash->blend = 0x48;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->fix = 0;
    effect_color_flash_start(flash, 10);

    blur = &work->blurs[0];
    blur->rgba[0] = 0x80;
    blur->rgba[1] = 0x80;
    blur->rgba[2] = 0x80;
    blur->rgba[3] = 0x40;
    blur->mode = 4;
    blur->params[0] = 0.02f;
    blur->params[1] = 0.01f;
    blur->target = 0;
    blur->startDelay = 0;
    blur->params[2] = 0;
    effect_zoom_blur_start(blur, 50);

    effect_screen_fade_gray_start(&work->fades[1], 20, 10, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_left(void)
{
    MagusSummonWork *work = g_scene_work;
    MagusParticle *particle = &work->particles[2];
    ColorTrack *flash;
    ScreenProjection *blur;

    particle_mgr_start(&g_particle_mgr, particle, 2, 0.012f, 6, 0, 0);
    copy_vec(particle->trans, work->poses[MAGUS_SISTERS].position.f);
    particle->rot[1] = work->yaw;
    particle->trans[1] -= 10.0f;

    flash = &work->flashes[0];
    flash->delay = 10;
    flash->start[2] = 0x80;
    flash->start[1] = 0x80;
    flash->start[0] = 0x80;
    flash->start[3] = 0x80;
    flash->blend = 0x48;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->fix = 0;
    effect_color_flash_start(flash, 10);

    blur = &work->blurs[1];
    blur->rgba[0] = 0x80;
    blur->rgba[1] = 0x80;
    blur->rgba[2] = 0x80;
    blur->rgba[3] = 0x40;
    blur->mode = 4;
    blur->params[0] = 0.02f;
    blur->params[1] = 0.01f;
    blur->target = 0;
    blur->startDelay = 0;
    blur->params[2] = 0;
    effect_zoom_blur_start(blur, 50);

    effect_screen_fade_gray_start(&work->fades[0], 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(&work->fades[1], 20, 10, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_right(void)
{
    MagusSummonWork *work = g_scene_work;
    MagusParticle *particle = &work->particles[3];
    ColorTrack *flash;
    ScreenProjection *blur;

    particle_mgr_start(&g_particle_mgr, particle, 3, 0.008f, 6, 0, 0);
    copy_vec(particle->trans, work->poses[MAGUS_SISTERS + 2].position.f);
    particle->rot[1] = work->yaw;
    particle->trans[1] -= 6.0f;

    flash = &work->flashes[0];
    flash->delay = 10;
    flash->start[2] = 0x80;
    flash->start[1] = 0x80;
    flash->start[0] = 0x80;
    flash->start[3] = 0x80;
    flash->blend = 0x48;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->fix = 0;
    effect_color_flash_start(flash, 10);

    blur = &work->blurs[2];
    blur->rgba[0] = 0x80;
    blur->rgba[1] = 0x80;
    blur->rgba[2] = 0x80;
    blur->rgba[3] = 0x40;
    blur->mode = 4;
    blur->params[0] = 0.02f;
    blur->params[1] = 0.01f;
    blur->target = 0;
    blur->startDelay = 0;
    blur->params[2] = 0;
    effect_zoom_blur_start(blur, 50);

    effect_screen_fade_gray_start(&work->fades[0], 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(&work->fades[1], 20, 10, 0.34f, 1.0f);
}

void magus_summon_start_trio_formation(void)
{
    float rot[4];
    float offset[4];
    MagusSummonWork *work = g_scene_work;
    MagusParticle *particle = &work->particles[0];
    ColorTrack *flash;

    particle_mgr_start(&g_particle_mgr, particle, 0, 0.01f, 0, 0, 0);
    copy_vec(particle->trans, work->origin.f);
    particle->rot[1] = work->yaw;
    particle->trans[1] -= 0.5f;

    flash = &work->flashes[1];
    flash->start[2] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[0] = 0xFF;
    flash->start[3] = 0x80;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->delay = 0;
    flash->blend = 0x48;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x2D);

    rot[0] = 0.0f;
    rot[1] = work->yaw;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;

    copy_vec(work->poses[MAGUS_SISTERS].position.f, work->origin.f);
    offset[0] = -8.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rot, work->poses[MAGUS_SISTERS].position.f, offset);

    copy_vec(work->poses[MAGUS_SISTERS + 1].position.f, work->origin.f);
    offset[0] = 0.0f;
    offset[2] = 13.0f;
    vec3_add_rotated_offset(rot, work->poses[MAGUS_SISTERS + 1].position.f, offset);

    copy_vec(work->poses[MAGUS_SISTERS + 2].position.f, work->origin.f);
    offset[0] = 8.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rot, work->poses[MAGUS_SISTERS + 2].position.f, offset);
}

void magus_summon_start_glide_in(void)
{
    float rot[4];
    float offset[4];
    MagusSummonWork *work = g_scene_work;
    MagusParticle *particle;
    float *dst;

    rot[0] = 0.0f;
    rot[1] = work->yaw;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;

    copy_vec(work->glideStart[0].f, work->poses[MAGUS_SISTERS].position.f);
    copy_vec(work->glideEnd[0].f, work->origin.f);
    offset[0] = -16.5f;
    offset[2] = -20.0f;
    vec3_add_rotated_offset(rot, work->glideEnd[0].f, offset);

    copy_vec(work->glideStart[1].f, work->poses[MAGUS_SISTERS + 1].position.f);
    copy_vec(work->glideEnd[1].f, work->origin.f);
    offset[0] = 0.0f;
    offset[2] = -25.0f;
    vec3_add_rotated_offset(rot, work->glideEnd[1].f, offset);

    dst = work->glideStart[2].f;
    copy_vec(dst, work->poses[MAGUS_SISTERS + 2].position.f);
    copy_vec(work->glideEnd[2].f, work->origin.f);
    offset[0] = 16.5f;
    offset[2] = -20.0f;
    vec3_add_rotated_offset(rot, work->glideEnd[2].f, offset);

    work->glideFrames[0] = 0x43;
    work->glideFrames[1] = 0x1C;
    work->glideFrames[2] = 0x23;

    particle = &work->particles[17];
    particle_mgr_start(&g_particle_mgr, particle, 0xD, 0.015f, 0x13, 0, 0);
    dst = particle->trans;
    copy_vec(dst, work->glideEnd[0].f);
    particle->rot[1] = work->yaw;
    particle->trans[1] -= 0.5f;

    particle = &work->particles[18];
    particle_mgr_start(&g_particle_mgr, particle, 0xD, 0.015f, 0x1B, 0, 0);
    dst = particle->trans;
    copy_vec(dst, work->glideEnd[1].f);
    particle->rot[1] = work->yaw;
    particle->trans[1] -= 0.5f;
}

void magus_summon_update_glide_in(void)
{
    P8Vec pos[3];
    MagusSummonWork *work = g_scene_work;
    int i;

    for (i = 0; i < 3; i++) {
        float remaining, progress;

        if (work->glideFrames[i] > 0) {
            work->glideFrames[i]--;
        }
        remaining = (float)work->glideFrames[i] / MAGUS_GLIDE_FRAMES[i];
        progress = 1.0f - remaining;
        pos[i].f[0] = work->glideEnd[i].f[0] * progress + work->glideStart[i].f[0] * remaining;
        pos[i].f[1] = work->glideEnd[i].f[1];
        pos[i].f[2] = work->glideEnd[i].f[2] * progress + work->glideStart[i].f[2] * remaining;
        pos[i].f[3] = 1.0f;
    }

    copy_vec(work->poses[MAGUS_SISTERS].position.f, pos[0].f);
    copy_vec(work->poses[MAGUS_SISTERS + 1].position.f, pos[1].f);
    copy_vec(work->poses[MAGUS_SISTERS + 2].position.f, pos[2].f);
}
