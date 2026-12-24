/* Throws one status ball at every target of the current script. The including file defines REELS_STATUS_FLIGHT_TASK, the task of a ball. */
void reels_status_throw_selected_targets(void) {
    float startPos[4];
    ReelsScene *scene = g_scene;
    TrailVolley *volley = &scene->volley;
    TrailFlight *item = volley->items;
    s32 count = scene->current->count;
    s32 i;

    effect_caster_weapon_get_pos(startPos);
    for (i = 0; i < count; i++, item++) {
        u8 target = scene->current->targets[i];
        P8Task *task;

        MMI_COPY_VEC_A3(item->start, startPos);
        effect_target_get_pos(target, item->end, 4);
        vec3_dir_to_pitch_yaw(item->angles, item->start, item->end);
        item->remaining = (s32)(vec3_distance(item->start, item->end) / 8.0f);
        if (item->remaining < 0) {
            item->remaining = 1;
        }
        item->duration = item->remaining;
        reels_status_ball_aura_start(item, volley->mode);
        MMI_COPY_VEC_A3(item->moving.rot.f, item->angles);
        item->index = i;
        item->target = target;
        task = effect_task_alloc(REELS_STATUS_FLIGHT_TASK);
        task->arg.work = item;
        effect_task_enqueue(task);
    }
    volley->count = count;
    volley->completed = 0;
    particle_mgr_free(&g_particle_mgr, volley->source);
    effect_caster_weapon_hide();
    Ch_SetTransparent(effect_caster_weapon_get_handle(), 0.0f, 1);
}
