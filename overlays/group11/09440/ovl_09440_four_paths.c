/* Set up four curved paths from the effect origin to the target: two high arcs and two low side arcs. */
#include "paths.h"

void banishing_blade_four_paths_start(void)
{
    Vec point;
    Vec offset;
    Vec rotation;
    EffectWork *work = g_scene_work;
    void *shape = *particle_mgr_get_shape_anim(&g_particle_mgr, 3);
    float angle;
    CurvedPath *path;
    P8Task *task;
    int delay, i;

    rotation[0] = 0.0f;
    angle = work->angle - 0.31415927f;
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    rotation[1] = angle;
    rotation[2] = 0.0f;
    rotation[3] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;
    path = work->paths;
    delay = 0;
    for (i = 0; i < 4; i++, path++, delay += 5) {
        copyPathPoint(point, work->origin);
        switch (i) {
        case 0:
            /* High arc, bent slightly towards the +x side of the effect. */
            particle_mgr_start(&g_particle_mgr, &path->moving, 1, 0, 0, 0, 0.012f);
            path->moving.rot.f[1] = work->angle;
            offset[0] = 0.0f;
            offset[2] = -20.0f;
            vec3_add_rotated_offset(rotation, point, offset);
            point[1] += 1.0f;
            copyPathPoint(path->moving.trans.f, point);
            copyPathPoint(path->startCopy, point);
            copyPathPoint(path->spline.control[0], point);
            path->spline.control[0][1] = work->origin[1] - 18.0f;
            effect_target_get_pos(0, path->spline.control[4], 4);
            path->spline.control[4][1] -= 3.0f;
            offset[0] = 3.0f;
            offset[2] = 0.0f;
            vec3_add_rotated_offset(rotation, path->spline.control[4], offset);
            point[0] = 0.0f;
            point[1] = 0.0f;
            point[2] = 0.0f;
            point[3] = 1.0f;
            offset[0] = 10.0f;
            offset[2] = 0.0f;
            vec3_add_rotated_offset(rotation, point, offset);
            path_lerp(path->spline.control[1], path->spline.control[0], path->spline.control[4], 0.25f);
            path->spline.control[1][1] -= 30.0f;
            path->spline.control[1][0] += point[0];
            path->spline.control[1][2] += point[2];
            path_lerp(path->spline.control[2], path->spline.control[0], path->spline.control[4], 0.5f);
            path->spline.control[2][1] -= 10.0f;
            path->spline.control[2][0] += point[0];
            path->spline.control[2][2] += point[2];
            path_lerp(path->spline.control[3], path->spline.control[0], path->spline.control[4], 0.75f);
            path->spline.mode = 0;
            path->spline.center = 1;
            break;
        case 1:
            /* The same arc bent towards the -x side. */
            particle_mgr_start(&g_particle_mgr, &path->moving, 2, 0, 0, 0, 0.012f);
            path->moving.rot.f[1] = work->angle;
            offset[0] = 0.0f;
            offset[2] = -20.0f;
            vec3_add_rotated_offset(rotation, point, offset);
            point[1] += 1.0f;
            copyPathPoint(path->moving.trans.f, point);
            copyPathPoint(path->startCopy, point);
            copyPathPoint(path->spline.control[0], point);
            path->spline.control[0][1] = work->origin[1] - 18.0f;
            effect_target_get_pos(0, path->spline.control[4], 4);
            path->spline.control[4][1] -= 3.0f;
            offset[0] = -3.0f;
            offset[2] = 0.0f;
            vec3_add_rotated_offset(rotation, path->spline.control[4], offset);
            point[0] = 0.0f;
            point[1] = 0.0f;
            point[2] = 0.0f;
            point[3] = 1.0f;
            offset[0] = -10.0f;
            offset[2] = 0.0f;
            vec3_add_rotated_offset(rotation, point, offset);
            path_lerp(path->spline.control[1], path->spline.control[0], path->spline.control[4], 0.25f);
            path->spline.control[1][1] -= 30.0f;
            path->spline.control[1][0] += point[0];
            path->spline.control[1][2] += point[2];
            path_lerp(path->spline.control[2], path->spline.control[0], path->spline.control[4], 0.5f);
            path->spline.control[2][1] -= 10.0f;
            path->spline.control[2][0] += point[0];
            path->spline.control[2][2] += point[2];
            path_lerp(path->spline.control[3], path->spline.control[0], path->spline.control[4], 0.75f);
            path->spline.mode = 1;
            path->spline.center = 0;
            break;
        case 2:
            /* Low path: the bends swing out to the +x side. */
            particle_mgr_start(&g_particle_mgr, &path->moving, 0, 0, 0, 0, 0.008f);
            path->moving.rot.f[1] = work->angle;
            offset[0] = 2.0f;
            offset[2] = -18.0f;
            vec3_add_rotated_offset(rotation, point, offset);
            point[1] += 1.0f;
            copyPathPoint(path->moving.trans.f, point);
            copyPathPoint(path->startCopy, point);
            copyPathPoint(path->spline.control[0], point);
            copyPathPoint(path->spline.control[1], point);
            path->spline.control[0][1] = work->origin[1] - 18.0f;
            effect_target_get_pos(0, path->spline.control[4], 4);
            offset[0] = 3.0f;
            offset[2] = 0.0f;
            vec3_add_rotated_offset(rotation, path->spline.control[4], offset);
            point[0] = 0.0f;
            point[1] = 0.0f;
            point[2] = 0.0f;
            point[3] = 1.0f;
            offset[0] = 20.0f;
            offset[2] = 0.0f;
            vec3_add_rotated_offset(rotation, point, offset);
            path_lerp(path->spline.control[1], path->spline.control[0], path->spline.control[4], 0.25f);
            path->spline.control[1][1] -= 10.0f;
            path->spline.control[1][0] += point[0];
            path->spline.control[1][2] += point[2];
            path_lerp(path->spline.control[2], path->spline.control[0], path->spline.control[4], 0.5f);
            path->spline.control[2][1] -= 5.0f;
            path->spline.control[2][0] += point[0];
            path->spline.control[2][2] += point[2];
            path_lerp(path->spline.control[3], path->spline.control[0], path->spline.control[4], 0.75f);
            path->spline.mode = 2;
            path->spline.center = 0;
            break;
        default:
            /* The same path on the -x side. */
            particle_mgr_start(&g_particle_mgr, &path->moving, 0, 0, 0, 0, 0.008f);
            path->moving.rot.f[1] = work->angle;
            offset[0] = -2.0f;
            offset[2] = -18.0f;
            vec3_add_rotated_offset(rotation, point, offset);
            point[1] += 1.0f;
            copyPathPoint(path->moving.trans.f, point);
            copyPathPoint(path->startCopy, point);
            copyPathPoint(path->spline.control[0], point);
            copyPathPoint(path->spline.control[1], point);
            path->spline.control[0][1] = work->origin[1] - 18.0f;
            effect_target_get_pos(0, path->spline.control[4], 4);
            offset[0] = -3.0f;
            offset[2] = 0.0f;
            vec3_add_rotated_offset(rotation, path->spline.control[4], offset);
            point[0] = 0.0f;
            point[1] = 0.0f;
            point[2] = 0.0f;
            point[3] = 1.0f;
            offset[0] = -20.0f;
            offset[2] = 0.0f;
            vec3_add_rotated_offset(rotation, point, offset);
            path_lerp(path->spline.control[1], path->spline.control[0], path->spline.control[4], 0.25f);
            path->spline.control[1][1] -= 10.0f;
            path->spline.control[1][0] += point[0];
            path->spline.control[1][2] += point[2];
            path_lerp(path->spline.control[2], path->spline.control[0], path->spline.control[4], 0.5f);
            path->spline.control[2][1] -= 5.0f;
            path->spline.control[2][0] += point[0];
            path->spline.control[2][2] += point[2];
            path_lerp(path->spline.control[3], path->spline.control[0], path->spline.control[4], 0.75f);
            path->spline.mode = 2;
            path->spline.center = 0;
            break;
        }
        copyPathPoint(path->spline.endCopy[0], path->spline.control[4]);
        copyPathPoint(path->spline.endCopy[1], path->spline.control[4]);
        if (path->spline.mode == 2) {
            animated_trail_init(&path->trail, shape, path->startCopy);
            path->trail.spacing = 0.5f;
            path->trail.steps = 64;
            path->trail.startColor.rgba[0] = path->trail.startColor.rgba[1] = path->trail.startColor.rgba[2] = path->trail.startColor.rgba[3] = 64;
        }
        path->spline.delay = delay;
        path->spline.frames = 50;
        task = effect_task_alloc(banishing_blade_path_task);
        task->arg.work = path;
        effect_task_enqueue(task);
    }
}
