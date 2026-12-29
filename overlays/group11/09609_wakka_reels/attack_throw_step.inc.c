/* Throws the balls of Attack Reels one after the other, four to eleven frames apart, at the targets of the current script. The including file defines
 *   REELS_ATTACK_FLIGHT_TASK   the task of a ball
 *   REELS_ATTACK_AURA          the particle round Wakka, which fades with the last ball */
void reels_attack_throw_step_selected(EffectScript *script) {
    EffectVec startPos;
    EffectVec rot;
    EffectVec offset;
    ReelsScene *scene;
    BounceGroup *group;
    TrailFlight *ball;
    float *end;
    float *start;
    P8Task *task;
    s32 target;

    scene = g_scene;
    group = &scene->bounce;

    if (group->delay > 0) {
        group->delay--;
        return;
    }

    if (group->mode == 0) {
        MMI_COPY_VEC_A3(&startPos, &scene->origin);
    } else {
        effect_caster_weapon_get_pos(&startPos);
    }

    rot.x = 0.0f;
    ball = &group->items[group->next];
    rot.y = scene->yaw;
    rot.z = 0.0f;
    rot.w = 0.0f;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    offset.w = 1.0f;

    if (group->mode == 0) {
        offset.x = op_random(5.0f);
        offset.y = op_random(2.0f) + -16.0f;
        vec3_add_rotated_offset(&rot, &startPos, &offset);
    }

    start = ball->start;
    MMI_COPY_VEC_A3(start, &startPos);

    end = ball->end;
    target = scene->current->targets[group->next];
    effect_target_get_pos(target, end, 4);
    if (group->mode == 0) {
        ball->end[0] += op_random(4.0f);
        ball->end[1] += op_random(4.0f);
        ball->end[2] += op_random(4.0f);
    }

    vec3_dir_to_pitch_yaw(ball->angles, start, end);
    ball->remaining = (s32)(vec3_distance(start, end) / 10.0f) + 1;
    if (ball->remaining < 0) {
        ball->remaining = 1;
    }
    ball->duration = ball->remaining;
    ball->target = target;

    task = effect_task_alloc(REELS_ATTACK_FLIGHT_TASK);
    task->arg.work = ball;
    effect_task_enqueue(task);

    group->delay = (MsRnd() % 8) + 4;
    group->next++;
    if (group->next >= group->count) {
        P8PObj *aura = &scene->objects[REELS_ATTACK_AURA];
        aura->on_tick = particle_fade_out_60f_tick;
        aura->param.countdown = 60;
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}
