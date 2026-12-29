/* Cuts the hit targets of Yojimbo's Zanmato in two halves (long form 09478, short form 09654). The includer defines
 * ZanmatoScene. */
#include "shared/battle/resident_api.h"
#include "shared/target/effect_target_table.h"
#include "shared/battle/attack/paired_scene.h"
#include "slice_api.h"

extern EffectTargetTable g_targets;
extern ZanmatoScene *g_scene;
extern void zanmato_sliced_targets_task(P8Task *);

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void zanmato_slice_targets_start(void)
{
    float identity[16];
    float model[16];
    float turn[16];
    float lightMatrix[16];
    float casterPos[4];
    float targetPos[4];
    float angles[4];
    void *vertices;
    ZanmatoScene *work;
    ReflectionItem *item;
    void *mesh_buf;
    int i;

    vertices = g_slice_vertex_buf;
    work = g_scene;
    mesh_buf = g_slice_tri_buf;
    item = work->scene.effects.items;
    sceVu0UnitMatrix(identity);
    effect_target_get_pos(-1, casterPos, 0);

    for (i = 1; i < g_targets.count; i++, item++) {
        int mode;
        effect_target_set_motion_speed(i, 0);
        mode = work->mode;
        item->mode = mode;
        if (mode == 1) {
            float *modelPtr = model;
            float *turnPtr;
            float ang;
            float r;

            sceVu0RotMatrixY(modelPtr, identity, effect_target_get_yaw(i));
            sceVu0CopyMatrix(lightMatrix, modelPtr);
            effect_target_get_pos(i, targetPos, 0);
            vec3_dir_to_pitch_yaw(angles, casterPos, targetPos);
            ang = -angles[1] + 3.1415927f;
            turnPtr = turn;
            if (ang > 3.1415927f) {
                ang -= 6.2831855f;
            } else if (ang < -3.1415927f) {
                ang += 6.2831855f;
            }
            sceVu0RotMatrixY(turnPtr, identity, ang);
            sceVu0MulMatrix(modelPtr, turnPtr, modelPtr);
            item->vertices = vertices;
            mesh_buf = zanmato_slice_target_mesh(effect_target_get_handle(i), modelPtr, lightMatrix, mesh_buf, &vertices, &item->upperMesh, &item->lowerMesh, &item->planeY, &item->height);
            effect_target_get_root_mtx(i, item);
            effect_target_get_root_mtx(i, item->m1);
            targetPos[0] = 0.0f;
            targetPos[1] = item->height;
            targetPos[2] = 0.0f;
            targetPos[3] = 1.0f;
            sceVu0ApplyMatrix(targetPos, item, targetPos);
            item->height = targetPos[1];
            item->rot[0] = 0;
            item->rot[1] = 0;
            item->rot[2] = 0;
            item->drot[0] = 0;
            item->drot[1] = op_random(0.08f);
            item->drot[2] = op_random(0.1f);
            r = op_random_p(1.0f) + 2.0f;
            item->fadeDelay = 0x14;
            item->fadeFrames = 0x1E;
            item->alpha = 0x80;
            item->speed = r;
            item->deceleration = r * 0.02f;
            effect_target_set_visible_appear(i, 0);
            effect_target_draw_flags_save(i);
        } else {
            effect_target_set_visible(i, 1);
        }
        item->delay = 0x37;
    }

    work->scene.reflectionTask = effect_task_alloc(zanmato_sliced_targets_task);
    effect_task_enqueue(work->scene.reflectionTask);
}
