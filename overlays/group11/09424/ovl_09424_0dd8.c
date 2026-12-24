#include "desperado.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"
extern void desperado_blur_shake_reset(P8PObj *);

extern void particle_mgr_start(void *, void *, s32, s32, s32, P8PObjFn, float);
extern float vec3_distance(void *, void *);
extern float effect_target_get_ground_y(s32);
extern void particle_projectile_start(void *, s32, float);
extern void effect_task_free(void *);

void desperado_shot_task(P8Task *task)
{
    Vec4 point;
    Vec4 muzzle;
    Vec4 target;
    DesperadoShot *shot = task->arg.work;
    u8 *mgr;
    P8PObj *object;
    P8Vec *start;
    Vec4 *end;
    s32 frames;
    float ang;

    if (shot->delay > 0) {
        shot->delay--;
        return;
    }

    mgr = g_particle_mgr;
    object = &shot->bullet.object;
    particle_mgr_start(mgr, object, 1, 0, 0, 0, 0.1f);
    start = &object->trans;
    desperado_get_muzzle_pos(start);
    {
        Vec4 *from = &muzzle;
        MMI_COPY_VEC_A3(from, start);
        effect_target_get_pos(0, &target, 0);
        muzzle.y = 0.0f;
        target.y = 0.0f;
        end = (Vec4 *)shot->bullet.target;
        point.x = vec3_distance(from, &target) * 1000.0f + 1000.0f;
    }
    point.x += op_random(500.0f);
    point.y = 0.0f;
    point.z = 0.0f;
    point.w = 1.0f;
    effect_target_get_bone_pos(-1, 6, &point, end);
    shot->bullet.target[1] = effect_target_get_ground_y(-1) - 15.0f;
    shot->bullet.target[1] += op_random(2.0f);
    shot->bullet.target[3] = 1.0f;
    shot->bullet.manager = (P8PppMgr *)mgr;
    shot->bullet.onMove = 0;
    shot->bullet.onHit = 0;
    shot->bullet.delay = 0;
    shot->bullet.flags = 0;
    particle_projectile_start(&shot->bullet, 1, 6.0f);

    object = &shot->impact;
    frames = (s32)(vec3_distance(start, end) / 6.0f);
    {
        float rate = (op_random_p(0.25f) + 0.75f) * 0.1f;
        particle_mgr_start(mgr, object, 3, frames, 0, desperado_blur_shake_reset, rate);
    }
    MMI_COPY_VEC_A3(&object->trans, shot->bullet.target);

    ang = shot->bullet.object.rot.v.x + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    object->rot.v.x = ang;

    ang = shot->bullet.object.rot.v.y + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    object->rot.v.y = ang;

    effect_task_free(task);
}
