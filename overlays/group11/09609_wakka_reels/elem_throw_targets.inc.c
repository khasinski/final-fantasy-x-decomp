/* Throws one element ball at every target of the current script. The including file defines REELS_ELEM_FLIGHT_TASK, the task of a ball. */
void reels_elem_throw_selected_targets(void) {
    float startPos[4];
    ReelsScene *scene = g_scene;
    TrailGroup *group = &scene->group;
    TrailFlight *item = group->items;
    s32 count = scene->current->count;
    s32 i;

    effect_caster_weapon_get_pos(startPos);
    for (i = 0; i < count; i++, item++) {
        u8 target = scene->current->targets[i];
        P8Task *task;

        MMI_COPY_VEC_A3(item->start, startPos);
        effect_target_get_pos(target, item->end, 4);
        vec3_dir_to_pitch_yaw(item->angles, item->start, item->end);
        item->remaining = (s32)(vec3_distance(item->start, item->end) / 6.0f);
        if (item->remaining < 0) {
            item->remaining = 1;
        }
        item->duration = item->remaining;
        if (group->mode == 0) {
            reels_elem_fire_trail_init(&item->trail);
        }
        reels_elem_ball_aura_start(item, group->mode);
        MMI_COPY_VEC_A3(item->moving.rot.f, item->angles);
        item->index = i;
        item->target = target;
        task = effect_task_alloc(REELS_ELEM_FLIGHT_TASK);
        task->arg.work = item;
        effect_task_enqueue(task);
    }
    group->count = count;
    group->completed = 0;
    effect_caster_weapon_hide();
    Ch_SetTransparent(effect_caster_weapon_get_handle(), 0.0f, 1);
}
