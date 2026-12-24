#include "paired_scene.h"

#include "ovl_resident.h"
#include "externs.h"
extern Scene9478 *g_state_2f0;
extern void zanmato_sliced_targets_task(P8Task *);

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void zanmato_slice_targets_start(void)
{
    float m10[16];
    float m50[16];
    float m90[16];
    float mD0[16];
    float v110[4];
    float v120[4];
    float v130[4];
    void *p140;
    Scene9478 *st;
    ReflectionItem *it;
    void *mesh_buf;
    int i;

    p140 = g_slice_vertex_buf;
    st = g_state_2f0;
    mesh_buf = g_slice_tri_buf;
    it = st->scene.effects.items;
    sceVu0UnitMatrix(m10);
    effect_target_get_pos(-1, v110, 0);

    for (i = 1; i < g_cnt_ee8[1]; i++, it++) {
        int mode;
        effect_target_set_motion_speed(i, 0);
        mode = st->mode;
        it->mode = mode;
        if (mode == 1) {
            float *p_m50 = m50;
            float *p_m90;
            float ang;
            float r;

            sceVu0RotMatrixY(p_m50, m10, effect_target_get_yaw(i));
            sceVu0CopyMatrix(mD0, p_m50);
            effect_target_get_pos(i, v120, 0);
            vec3_dir_to_pitch_yaw(v130, v110, v120);
            ang = -v130[1] + 3.1415927f;
            p_m90 = m90;
            if (ang > 3.1415927f) {
                ang -= 6.2831855f;
            } else if (ang < -3.1415927f) {
                ang += 6.2831855f;
            }
            sceVu0RotMatrixY(p_m90, m10, ang);
            sceVu0MulMatrix(p_m50, p_m90, p_m50);
            it->vertices = p140;
            mesh_buf = zanmato_slice_target_mesh(effect_target_get_handle(i), p_m50, mD0, mesh_buf, &p140, &it->upperMesh, &it->lowerMesh, &it->planeY, &it->height);
            effect_target_get_root_mtx(i, it);
            effect_target_get_root_mtx(i, it->m1);
            v120[0] = 0.0f;
            v120[1] = it->height;
            v120[2] = 0.0f;
            v120[3] = 1.0f;
            sceVu0ApplyMatrix(v120, it, v120);
            it->height = v120[1];
            it->rot[0] = 0;
            it->rot[1] = 0;
            it->rot[2] = 0;
            it->drot[0] = 0;
            it->drot[1] = op_random(0.08f);
            it->drot[2] = op_random(0.1f);
            r = op_random_p(1.0f) + 2.0f;
            it->fadeDelay = 0x14;
            it->fadeFrames = 0x1E;
            it->alpha = 0x80;
            it->speed = r;
            it->deceleration = r * 0.02f;
            effect_target_set_visible_appear(i, 0);
            effect_target_draw_flags_save(i);
        } else {
            effect_target_set_visible(i, 1);
        }
        it->delay = 0x37;
    }

    st->scene.reflectionTask = effect_task_alloc(zanmato_sliced_targets_task);
    effect_task_enqueue(st->scene.reflectionTask);
}
