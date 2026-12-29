/* The element glows on the ball in the hand of Wakka and, for fire, draws a trail. The including file defines REELS_TRAIL_DRAW, the function that draws it. */
void reels_elem_charge_trail_task(P8Task *task)
{
    float basis[4][4];
    float pos[4];
    ReelsScene *scene = g_scene;
    TrailGroup *group = &scene->group;
    SeededTrail *trail;

    if (group->remaining > 0) {
        group->remaining--;
    }
    trail = &group->trail;
    effect_caster_weapon_get_pos(pos);
    if (group->remaining <= 0) {
        if (group->mode == 0 && trail->steps > 0) {
            trail->steps--;
            MMI_COPY_VEC_A3(pos, group->lastPosition);
        } else {
            effect_task_free(task);
            return;
        }
    } else {
        reels_elem_spawn_particles(group->mode, pos);
        MMI_COPY_VEC_A3(group->lastPosition, pos);
    }

    if (group->mode == 0) {
        sceVu0UnitMatrix(basis);
        basis[2][2] = 0.2f;
        basis[1][1] = 0.2f;
        basis[0][0] = 0.2f;
        REELS_TRAIL_DRAW(trail, basis, pos);
    }
}
