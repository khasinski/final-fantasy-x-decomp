/* Task of the Reels overdrives: the window with the reels, then one script for every symbol that was won. */
void reels_overdrive_script_task(P8Task *task) {
    ReelsScene *work = g_scene;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;

    switch (work->state) {
    case 0:
        effect_script_start(&g_scene_script, &g_limit_window_script_code);
        work->state = 1;
        break;
    case 1:
        effect_controller_poll_history();
        if (effect_script_run(&g_scene_script) == 1) {
            MsRestartMagicCamera(effect_target_get_chr_id(-1));
            reels_overdrive_build_target_slots();
            work->state = 2;
        }
        break;
    case 2: {
        FlightSlot *slot = &work->slots[work->next];
        work->current = slot;
        effect_script_start(&g_scene_script, g_reel_result_scripts[slot->scriptIndex]);
        work->state = 3;
        work->next++;
    }
    case 3:
        if (effect_script_run(&g_scene_script) == 1) {
            if (work->next >= work->count) {
                work->done = 1;
                reels_scene_cleanup_unpause();
                effect_task_free(task);
            } else {
                work->state = 2;
            }
        }
        break;
    }

    effect_motion_seq_update(&g_caster_motion_seq);
}
