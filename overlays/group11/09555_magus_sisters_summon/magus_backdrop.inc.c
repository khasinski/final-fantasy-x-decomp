/* The sky behind the summon of the Magus Sisters, then the magic circle, a pillar of light for each sister, the models
 * that grow to their size and the auras (09555, the dark ones 09633). The includer has the type MagusSummonWork, defines
 * MAGUS_SISTERS (pose of the left sister; center and right follow, then the poses of the models), includes effect_interpolation.h
 * and declares the externs. */
void magus_summon_prepare_sky_backdrop(void)
{
    MagusSummonWork *work = g_scene_work;
    MagusParticle *particle = &work->particles[11];

    particle_mgr_start(&g_particle_mgr, particle, 0xB, 0.01f, 0, 0, 0);
    copy_vec(particle->trans, work->origin.f);
    particle->trans[1] -= 5000.0f;
    particle->rot[1] = work->yaw;
}

void magus_summon_show_sky_backdrop(void)
{
    MagusSummonWork *work = g_scene_work;

    work->particles[12].on_tick = 0;
    copy_vec(work->particles[11].trans, work->origin.f);
    magus_summon_set_back_color(0x40, 0x50, 0x80);
}

void magus_summon_restore_battle_backdrop(void)
{
    MagusSummonWork *work = g_scene_work;
    MagusParticle *particle = &work->particles[10];
    int color[4];

    particle_mgr_free(&g_particle_mgr, &work->particles[11]);
    particle_mgr_start(&g_particle_mgr, particle, 0xA, 0.01f, 0, 0, 0);
    copy_vec(particle->trans, work->origin.f);
    particle->trans[1] -= 100.0f;
    particle->rot[1] = work->yaw;
    effect_get_saved_back_color(color);
    magus_summon_set_back_color(color[0], color[1], color[2]);
    effect_screen_fade_gray_start(&work->fades[1], 0x1E, 0, 0.0f, 0.34f);
}

void magus_summon_start_magic_circle(void)
{
    MagusSummonWork *work = g_scene_work;
    MagusParticle *particle = &work->particles[9];

    particle_mgr_free(&g_particle_mgr, &work->particles[10]);
    particle_mgr_start(&g_particle_mgr, particle, 9, 0.008f, 0, 0, 0);
    copy_vec(particle->trans, work->origin.f);
    particle->rot[1] = wrapped_angle(work->yaw + 3.1415927f);
    particle->offset[2] = -5.0f;
    particle->trans[1] -= 0.5f;
}

void magus_summon_start_sister_pillars(void)
{
    float rot[4];
    float offset[4];
    MagusSummonWork *work = g_scene_work;
    MagusParticle *particle;

    rot[0] = 0.0f;
    rot[1] = work->yaw;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;

    particle = &work->particles[8];
    particle_mgr_start(&g_particle_mgr, particle, 8, 0.013f, 0, 0, 0);
    copy_vec(particle->trans, work->origin.f);
    offset[0] = -16.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rot, particle->trans, offset);
    copy_vec(work->poses[MAGUS_SISTERS].position.f, particle->trans);
    particle->rot[1] = wrapped_angle(work->yaw - 0.7853982f);
    particle->trans[1] -= 0.5f;

    particle = &work->particles[7];
    particle_mgr_start(&g_particle_mgr, particle, 7, 0.013f, 0, 0, 0);
    copy_vec(particle->trans, work->origin.f);
    offset[0] = 0.0f;
    offset[2] = 15.5f;
    vec3_add_rotated_offset(rot, particle->trans, offset);
    copy_vec(work->poses[MAGUS_SISTERS + 1].position.f, particle->trans);
    particle->rot[1] = work->yaw;
    particle->trans[1] -= 0.5f;

    particle = &work->particles[6];
    particle_mgr_start(&g_particle_mgr, particle, 6, 0.013f, 0, 0, 0);
    copy_vec(particle->trans, work->origin.f);
    offset[0] = 16.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rot, particle->trans, offset);
    copy_vec(work->poses[MAGUS_SISTERS + 2].position.f, particle->trans);
    particle->rot[1] = wrapped_angle(work->yaw + 0.7853982f);
    particle->trans[1] -= 0.5f;
}

void magus_summon_scale_in_sisters_task(EffectScript *script)
{
    MagusSummonWork *work = g_scene_work;
    float remaining;
    float progress;

    if (script->reg[0].number > 0) {
        script->reg[0].number--;
    }
    remaining = (float)script->reg[0].number / 20.0f;
    effect_target_make_scale_rot_mtx(MAGUS_LEFT_TARGET, &work->chrMatrices[MAGUS_MODELS], work->poses[MAGUS_MODELS].rotation.f);
    progress = 1.0f - remaining;
    mtx_scale_xyz(&work->chrMatrices[MAGUS_MODELS], progress * 2.2f + remaining * 0.0f);
    effect_target_set_org_mtx_scale(MAGUS_LEFT_TARGET, progress * 2.2f + remaining * 0.0001f);

    effect_target_make_scale_rot_mtx(MAGUS_CENTER_TARGET, &work->chrMatrices[MAGUS_MODELS + 1], work->poses[MAGUS_MODELS + 1].rotation.f);
    mtx_scale_xyz(&work->chrMatrices[MAGUS_MODELS + 1], progress * 2.0f + remaining * 0.0f);
    effect_target_set_org_mtx_scale(MAGUS_CENTER_TARGET, progress * 2.0f + remaining * 0.0001f);

    effect_target_make_scale_rot_mtx(MAGUS_RIGHT_TARGET, &work->chrMatrices[MAGUS_MODELS + 2], work->poses[MAGUS_MODELS + 2].rotation.f);
    mtx_scale_xyz(&work->chrMatrices[MAGUS_MODELS + 2], progress * 2.0f + remaining * 0.0f);
    effect_target_set_org_mtx_scale(MAGUS_RIGHT_TARGET, progress * 2.0f + remaining * 0.0001f);
}

void magus_summon_start_sister_auras(void)
{
    MagusSummonWork *work = g_scene_work;
    MagusParticle *particle;

    particle = &work->particles[14];
    particle_mgr_start(&g_particle_mgr, particle, 4, 0.007f, 0, 0, 0);
    copy_vec(particle->trans, work->poses[MAGUS_SISTERS].position.f);
    particle->rot[1] = work->yaw;
    particle->trans[1] -= 0.5f;

    particle = &work->particles[15];
    particle_mgr_start(&g_particle_mgr, particle, 4, 0.007f, 0, 0, 0);
    copy_vec(particle->trans, work->poses[MAGUS_SISTERS + 1].position.f);
    particle->rot[1] = work->yaw;
    particle->trans[1] -= 0.5f;

    particle = &work->particles[16];
    particle_mgr_start(&g_particle_mgr, particle, 4, 0.007f, 0, 0, 0);
    copy_vec(particle->trans, work->poses[MAGUS_SISTERS + 2].position.f);
    particle->rot[1] = work->yaw;
    particle->trans[1] -= 0.5f;
}
