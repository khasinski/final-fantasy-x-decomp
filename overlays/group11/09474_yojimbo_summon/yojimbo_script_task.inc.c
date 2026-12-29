/* The task that runs the scene in which Yojimbo is summoned (09474, 09644).
 * SCRIPT_TASK   its name
 * SCENE_CLEANUP the function that ends the scene
 * FULL_SCENE    only in the long version, in which Yuna and Daigoro move too */
void SCRIPT_TASK(P8Task *task)
{
    YojimboWork *work = g_scene;
    s32 done;

    done = run_scene_scripts();
    if (done == 0) {
        copy_vec(&work->yunaMatrix.r[3], &work->yunaPosition);
        copy_vec(&work->casterMatrix.r[3], &work->casterPosition);
        copy_vec(&work->daigoroMatrix.r[3], &work->daigoroPosition);
        copy_vec(&work->gateMatrix.r[3], &work->gatePosition);
#ifdef FULL_SCENE
        effect_motion_seq_update(&g_yuna_motion_seq);
#endif
        effect_motion_seq_update(&g_caster_motion_seq);
#ifdef FULL_SCENE
        effect_motion_seq_update(&g_daigoro_motion_seq);
#endif
        effect_motion_seq_update(&g_gate_motion_seq);
        effect_camera_update_all();
    } else {
        work->finished = 1;
        SCENE_CLEANUP();
        effect_task_free(task);
    }
}
