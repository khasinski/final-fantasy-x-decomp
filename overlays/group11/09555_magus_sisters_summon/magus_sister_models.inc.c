/* The models of the Magus Sisters: removed, loaded, and placed in the target list, too small to be seen (09555, the dark
 * ones 09633). The includer has the type MagusSummonWork, defines MAGUS_SISTERS (pose of the left sister; center and
 * right follow, then the poses of the models) and declares the externs. */
void magus_summon_cleanup(void)
{
    Ch_Dispose(effect_target_get_handle(MAGUS_LEFT_TARGET));
    Ch_Dispose(effect_target_get_handle(MAGUS_CENTER_TARGET));
    Ch_Dispose(effect_target_get_handle(MAGUS_RIGHT_TARGET));
    effect_chr_dispose_with_mgrp(MAGUS_LEFT_MODEL);
    effect_chr_dispose_with_mgrp(MAGUS_CENTER_MODEL);
    effect_chr_dispose_with_mgrp(MAGUS_RIGHT_MODEL);
    effect_set_map_render(1);
    effect_camera_free();
}

void magus_summon_load_sisters(void)
{
    effect_chr_load_start(MAGUS_LEFT_MODEL);
    effect_chr_load_start(MAGUS_CENTER_MODEL);
    effect_chr_load_start(MAGUS_RIGHT_MODEL);
}

void magus_summon_spawn_sisters_hidden(void)
{
    MagusSummonWork *work = g_scene_work;
    EffectTargetTable *targets = &g_targets;
    void *chr;

    chr = effect_chr_alloc_with_mgrp(MAGUS_LEFT_MODEL);
    targets->handles[MAGUS_LEFT_CHR] = (uptr)chr;
    targets->ids[MAGUS_LEFT_TARGET] = MAGUS_LEFT_CHR;
    Ch_EnClip(chr, 0);

    chr = effect_chr_alloc_with_mgrp(MAGUS_CENTER_MODEL);
    targets->handles[MAGUS_CENTER_CHR] = (uptr)chr;
    targets->ids[MAGUS_CENTER_TARGET] = MAGUS_CENTER_CHR;
    Ch_EnClip(chr, 0);

    chr = effect_chr_alloc_with_mgrp(MAGUS_RIGHT_MODEL);
    targets->handles[MAGUS_RIGHT_CHR] = (uptr)chr;
    targets->ids[MAGUS_RIGHT_TARGET] = MAGUS_RIGHT_CHR;
    Ch_EnClip(chr, 0);

    targets->count += 3;

    effect_target_set_org_mtx(MAGUS_LEFT_TARGET, &work->chrMatrices[MAGUS_MODELS]);
    copy_vec(work->poses[MAGUS_MODELS].rotation.f, work->poses[MAGUS_SISTERS].rotation.f);
    copy_vec(work->poses[MAGUS_MODELS].position.f, work->poses[MAGUS_SISTERS].position.f);
    work->poses[MAGUS_MODELS].position.f[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(MAGUS_LEFT_TARGET, &work->chrMatrices[MAGUS_MODELS], work->poses[MAGUS_MODELS].rotation.f);
    mtx_scale_xyz(&work->chrMatrices[MAGUS_MODELS], 0.0f);
    effect_target_set_org_mtx_scale(MAGUS_LEFT_TARGET, 0.0001f);

    effect_target_set_org_mtx(MAGUS_CENTER_TARGET, &work->chrMatrices[MAGUS_MODELS + 1]);
    copy_vec(work->poses[MAGUS_MODELS + 1].rotation.f, work->poses[MAGUS_SISTERS + 1].rotation.f);
    copy_vec(work->poses[MAGUS_MODELS + 1].position.f, work->poses[MAGUS_SISTERS + 1].position.f);
    work->poses[MAGUS_MODELS + 1].position.f[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(MAGUS_CENTER_TARGET, &work->chrMatrices[MAGUS_MODELS + 1], work->poses[MAGUS_MODELS + 1].rotation.f);
    mtx_scale_xyz(&work->chrMatrices[MAGUS_MODELS + 1], 0.0f);
    effect_target_set_org_mtx_scale(MAGUS_CENTER_TARGET, 0.0001f);

    effect_target_set_org_mtx(MAGUS_RIGHT_TARGET, &work->chrMatrices[MAGUS_MODELS + 2]);
    copy_vec(work->poses[MAGUS_MODELS + 2].rotation.f, work->poses[MAGUS_SISTERS + 2].rotation.f);
    copy_vec(work->poses[MAGUS_MODELS + 2].position.f, work->poses[MAGUS_SISTERS + 2].position.f);
    work->poses[MAGUS_MODELS + 2].position.f[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(MAGUS_RIGHT_TARGET, &work->chrMatrices[MAGUS_MODELS + 2], work->poses[MAGUS_MODELS + 2].rotation.f);
    mtx_scale_xyz(&work->chrMatrices[MAGUS_MODELS + 2], 0.0f);
    effect_target_set_org_mtx_scale(MAGUS_RIGHT_TARGET, 0.0001f);
}
