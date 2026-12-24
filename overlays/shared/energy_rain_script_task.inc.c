/* The script task of the two Energy Rain scenes, 09436 and 09493 (under water). The includer has included scene.h and defines
 * ENERGY_RAIN_CLEANUP. */
void energy_rain_script_task(void *task)
{
    EnergyRainWork *w = g_scene_work;
    int scriptDone;
    int motionDone;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    scriptDone = effect_script_run(&g_scene_script);
    motionDone = effect_motion_seq_update(&g_caster_motion_seq);
    if (scriptDone != 0 && motionDone != 0) {
        w->finished = 1;
        ENERGY_RAIN_CLEANUP();
        effect_task_free(task);
    } else {
        copy_vec(&w->casterMatrix.r[3], &w->casterPosition);
    }
}
