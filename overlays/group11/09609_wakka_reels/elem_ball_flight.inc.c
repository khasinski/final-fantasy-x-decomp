/* Flight of an element ball; a fire ball leaves a trail that runs out after the hit. The including file defines
 *   REELS_ELEM_FLIGHT_TASK   the function
 *   REELS_BALL_DRAW          draws the ball
 *   REELS_TRAIL_DRAW         draws the trail */
void REELS_ELEM_FLIGHT_TASK(P8Task *task)
{
    float basis[4][4];
    float pos[4];
    TrailFlight *item = task->arg.work;
    TrailGroup *group = &g_scene->group;
    SeededTrail *trail = &item->trail;

    if (item->remaining > 0) {
        item->remaining--;
    }

    if (item->remaining >= 0) {
        float t = (float)item->remaining / (float)item->duration;
        float passed = 1.0f - t;
        s32 i;
        for (i = 0; i < 3; i++) {
            pos[i] = item->end[i] * passed + item->start[i] * t;
        }
        pos[3] = 1.0f;
        reels_elem_spawn_particles(group->mode, pos);
        REELS_BALL_DRAW(item->angles, pos, 0x80);
        MMI_COPY_VEC_A3(item->moving.trans.f, pos);
        if (item->remaining == 0) {
            s32 mode;
            reels_elem_hit_start_with_se(item, item->angles, group->mode);
            particle_mgr_free(&g_particle_mgr, &item->moving);
            mode = group->mode;
            if (mode == 0) {
                item->remaining--;
            } else {
                group->completed++;
                effect_task_free(task);
                return;
            }
        }
    } else {
        if (trail->steps <= 0) {
            group->completed++;
            effect_task_free(task);
            return;
        }
        trail->steps--;
        MMI_COPY_VEC_A3(pos, item->end);
    }

    if (group->mode == 0) {
        sceVu0UnitMatrix(basis);
        basis[2][2] = 0.2f;
        basis[1][1] = 0.2f;
        basis[0][0] = 0.2f;
        REELS_TRAIL_DRAW(trail, basis, pos);
    }
}
