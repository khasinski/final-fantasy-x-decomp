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
    Vec4 local_ofs;
    Vec4 muzzle_xz;
    Vec4 target_xz;
    DesperadoShot *shot = task->arg.work;
    u8 *mgr;
    P8PObj *obj;
    P8Vec *start;
    Vec4 *end;
    s32 travel_frames;
    float ang;

    if (shot->delay > 0) {
        shot->delay--;
        return;
    }

    mgr = g_particle_mgr;
    obj = &shot->bullet.object;
    particle_mgr_start(mgr, obj, 1, 0, 0, 0, 0.1f);
    start = &obj->trans;
    desperado_get_muzzle_pos(start);
    {
        Vec4 *from = &muzzle_xz;
        MMI_COPY_VEC_A3(from, start);
        effect_target_get_pos(0, &target_xz, 0);
        muzzle_xz.y = 0.0f;
        target_xz.y = 0.0f;
        end = (Vec4 *)shot->bullet.target;
        local_ofs.x = vec3_distance(from, &target_xz) * 1000.0f + 1000.0f;
    }
    local_ofs.x += op_random(500.0f);
    local_ofs.y = 0.0f;
    local_ofs.z = 0.0f;
    local_ofs.w = 1.0f;
    effect_target_get_bone_pos(-1, 6, &local_ofs, end);
    shot->bullet.target[1] = effect_target_get_ground_y(-1) - 15.0f;
    shot->bullet.target[1] += op_random(2.0f);
    shot->bullet.target[3] = 1.0f;
    shot->bullet.manager = (P8PppMgr *)mgr;
    shot->bullet.onMove = 0;
    shot->bullet.onHit = 0;
    shot->bullet.delay = 0;
    shot->bullet.flags = 0;
    particle_projectile_start(&shot->bullet, 1, 6.0f);

    obj = &shot->impact;
    travel_frames = (s32)(vec3_distance(start, end) / 6.0f);
    {
        float rate = (op_random_p(0.25f) + 0.75f) * 0.1f;
        particle_mgr_start(mgr, obj, 3, travel_frames, 0, desperado_blur_shake_reset, rate);
    }
    MMI_COPY_VEC_A3(&obj->trans, shot->bullet.target);

    ang = shot->bullet.object.rot.v.x + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    obj->rot.v.x = ang;

    ang = shot->bullet.object.rot.v.y + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    obj->rot.v.y = ang;

    effect_task_free(task);
}
