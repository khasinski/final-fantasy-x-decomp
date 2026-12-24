/* The ball bounces off the target, falls and bounces once more on the ground while it fades. The including file defines
 *   REELS_REBOUND_TASK   the function
 *   REELS_FRAME_RUNS     1, or the test that the scene is not paused */
void REELS_REBOUND_TASK(P8Task *task) {
    float t;
    EffectVec prev;
    TrailFlight *obj;
    ReelsScene *scene;
    BounceGroup *group;
    float *pos;
    float *vel;
    float floorY;
    float a;
    s32 alpha;

    obj = task->arg.work;
    scene = g_scene;
    group = &scene->bounce;

    if (obj->remaining > 0 && REELS_FRAME_RUNS) {
        obj->remaining--;
    }

    pos = obj->start;
    MMI_COPY_VEC_A3(&prev, pos);

    vel = obj->velocity;
    obj->velocity[1] += 0.4f;
    VU0_ADD_XYZ_INPLACE(pos, vel);

    floorY = scene->origin.v.y - 2.0f;
    if (obj->start[1] >= floorY) {
        float len;

        obj->end[1] = obj->velocity[1] * -0.75f;
        obj->end[0] = obj->velocity[0] * 0.95f;
        obj->end[2] = obj->velocity[2] * 0.95f;
        if (obj->end[1] > 0.0f) {
            obj->end[1] = 0.0f;
        }
        if (obj->direction[0] < 0.0f) {
            if (obj->end[0] < 0.0f) {
                obj->end[0] = 0.0f;
            }
        } else {
            if (obj->end[0] >= 0.0f) {
                obj->end[0] = 0.0f;
            }
        }
        if (obj->direction[2] < 0.0f) {
            if (obj->end[2] < 0.0f) {
                obj->end[2] = 0.0f;
            }
        } else {
            if (obj->end[2] >= 0.0f) {
                obj->end[2] = 0.0f;
            }
        }

        MMI_COPY_VEC_A3(vel, obj->end);

        if (obj->end[1] > 0.0f) {
            t = obj->start[1] - floorY;
            t /= obj->start[1] - prev.y;
            obj->start[0] = prev.x + (obj->start[0] - prev.x) * t;
            obj->start[2] = prev.z + (obj->start[2] - prev.z) * t;
        }
        obj->start[1] = floorY;

        VU0_LENGTH_XYZ_A3(len, vel);

        t = len / obj->end[3];
        obj->angularVelocity[0] *= t;
        obj->angularVelocity[1] *= t;
    }

    {
        float d = obj->angularVelocity[0];
        float *p = &obj->angles[0];
        a = *p + d;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        *p = a;
    }

    {
        float d = obj->angularVelocity[2];
        float *p = &obj->angles[1];
        a = *p + d;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        *p = a;
    }

    alpha = 0x80;
    if (obj->remaining < 20) {
        alpha = (obj->remaining * 0x80) / 20;
    }
    blitz_weapon_draw_mdc(obj->angles, pos, alpha);

    if (obj->remaining <= 0) {
        group->completed++;
        effect_task_free(task);
    }
}
