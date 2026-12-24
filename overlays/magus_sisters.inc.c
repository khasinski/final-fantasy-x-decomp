/* The Magus Sisters appear one by one, take their places and glide to the front (09646, the dark ones 09633).
 * The includer defines MagusWork, MAGUS_SISTERS (pose of the left sister; center and right follow) and MAGUS_GLIDE_FRAMES,
 * and declares the externs. */
void magus_summon_reveal_sister_center(void)
{
    MagusWork *work = g_scene_work;
    P8PppMgr *mgr = &g_particle_mgr;
    ParticlePoseView *particle;
    ColorTrack *flash;
    ScreenProjection *blur;

    particle_mgr_free(mgr, &work->particles.poses[5]);
    particle_mgr_free(mgr, &work->particles.poses[8]);
    particle_mgr_free(mgr, &work->particles.poses[7]);
    particle_mgr_free(mgr, &work->particles.poses[6]);

    particle = &work->particles.poses[1];
    particle_mgr_start(mgr, particle, 1, 6, 0, 0, 0.01f);
    copy_vec(particle->translation, work->poses[MAGUS_SISTERS + 1].position);
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 12.0f;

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
    blur->w110 = 0;
    blur->params[2] = 0;
    effect_zoom_blur_start(blur, 50);

    effect_screen_fade_gray_start(&work->fades[1], 20, 10, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_left(void)
{
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle = &work->particles.poses[2];
    ColorTrack *flash;
    ScreenProjection *blur;

    particle_mgr_start(&g_particle_mgr, particle, 2, 6, 0, 0, 0.012f);
    copy_vec(particle->translation, work->poses[MAGUS_SISTERS].position);
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 10.0f;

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
    blur->w110 = 0;
    blur->params[2] = 0;
    effect_zoom_blur_start(blur, 50);

    effect_screen_fade_gray_start(&work->fades[0], 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(&work->fades[1], 20, 10, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_right(void)
{
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle = &work->particles.poses[3];
    ColorTrack *flash;
    ScreenProjection *blur;

    particle_mgr_start(&g_particle_mgr, particle, 3, 6, 0, 0, 0.008f);
    copy_vec(particle->translation, work->poses[MAGUS_SISTERS + 2].position);
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 6.0f;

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
    blur->w110 = 0;
    blur->params[2] = 0;
    effect_zoom_blur_start(blur, 50);

    effect_screen_fade_gray_start(&work->fades[0], 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(&work->fades[1], 20, 10, 0.34f, 1.0f);
}

void magus_summon_start_trio_formation(void)
{
    float rot[4];
    float offset[4];
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle = &work->particles.poses[0];
    ColorTrack *flash;

    particle_mgr_start(&g_particle_mgr, particle, 0, 0, 0, 0, 0.01f);
    copy_vec(particle->translation, work->origin);
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 0.5f;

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
    rot[1] = work->heading;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;

    copy_vec(work->poses[MAGUS_SISTERS].position, work->origin);
    offset[0] = -8.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rot, work->poses[MAGUS_SISTERS].position, offset);

    copy_vec(work->poses[MAGUS_SISTERS + 1].position, work->origin);
    offset[0] = 0.0f;
    offset[2] = 13.0f;
    vec3_add_rotated_offset(rot, work->poses[MAGUS_SISTERS + 1].position, offset);

    copy_vec(work->poses[MAGUS_SISTERS + 2].position, work->origin);
    offset[0] = 8.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rot, work->poses[MAGUS_SISTERS + 2].position, offset);
}

void magus_summon_start_glide_in(void)
{
    float *dst;
    float (*glideTo)[4];
    float rot[4];
    float offset[4];
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle;

    rot[0] = 0.0f;
    rot[1] = work->heading;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;

    copy_vec(&work->glideFrom[0], work->poses[MAGUS_SISTERS].position);
    copy_vec(&work->glideTo[0], work->origin);
    offset[0] = -16.5f;
    offset[2] = -20.0f;
    vec3_add_rotated_offset(rot, &work->glideTo[0].x, offset);

    copy_vec(&work->glideFrom[1], work->poses[MAGUS_SISTERS + 1].position);
    copy_vec(&work->glideTo[1], work->origin);
    offset[0] = 0.0f;
    offset[2] = -25.0f;
    vec3_add_rotated_offset(rot, &work->glideTo[1].x, offset);

    dst = &work->glideFrom[2].x;
    copy_vec(dst, work->poses[MAGUS_SISTERS + 2].position);
    copy_vec(&work->glideTo[2], work->origin);
    offset[0] = 16.5f;
    offset[2] = -20.0f;
    vec3_add_rotated_offset(rot, &work->glideTo[2].x, offset);

    work->glideFrames[0] = 0x43;
    work->glideFrames[1] = 0x1C;
    work->glideFrames[2] = 0x23;

    particle = &work->particles.poses[17];
    particle_mgr_start(&g_particle_mgr, particle, 0xD, 0x13, 0, 0, 0.015f);
    {
        glideTo = work->glideTo;
        dst = particle->translation;
        copy_vec(dst, glideTo[0]);
    }
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 0.5f;

    particle = &work->particles.poses[18];
    particle_mgr_start(&g_particle_mgr, particle, 0xD, 0x1B, 0, 0, 0.015f);
    {
        dst = particle->translation;
        copy_vec(dst, glideTo[1]);
    }
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 0.5f;
}

void magus_summon_update_glide_in(void)
{
    MagusVec pos[3];
    MagusWork *work = g_scene_work;
    int i;

    for (i = 0; i < 3; i++) {
        float remaining, progress;

        if (work->glideFrames[i] > 0) {
            work->glideFrames[i]--;
        }
        remaining = (float)work->glideFrames[i] / MAGUS_GLIDE_FRAMES[i];
        progress = 1.0f - remaining;
        pos[i].x = work->glideTo[i].x * progress + work->glideFrom[i].x * remaining;
        pos[i].y = work->glideTo[i].y;
        pos[i].z = work->glideTo[i].z * progress + work->glideFrom[i].z * remaining;
        pos[i].w = 1.0f;
    }

    copy_vec(work->poses[MAGUS_SISTERS].position, &pos[0]);
    copy_vec(work->poses[MAGUS_SISTERS + 1].position, &pos[1]);
    copy_vec(work->poses[MAGUS_SISTERS + 2].position, &pos[2]);
}
