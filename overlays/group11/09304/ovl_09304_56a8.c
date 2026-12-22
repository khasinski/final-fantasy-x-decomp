#include "particle_projectile.h"

#include "ovl_resident.h"
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_projectile_move_task(P8Task *);

void particle_projectile_start(ParticleProjectile *o, int mode, float speed)
{
    float mat[16];
    float ang[4];
    P8Task *t;

    o->velocity[0] = 0.0f;
    o->velocity[1] = 0.0f;
    o->velocity[2] = -speed;
    o->velocity[3] = 0.0f;
    vec3_dir_to_pitch_yaw(ang, o->object.trans.f, o->target);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, ang[0]);
    sceVu0RotMatrixY(mat, mat, ang[1]);
    sceVu0ApplyMatrix(o->velocity, mat, o->velocity);
    if (mode == 1) {
        o->object.rot.v.x = ang[0];
        o->object.rot.v.y = ang[1];
    }
    o->speed = speed;
    t = effect_task_alloc(particle_projectile_move_task);
    t->arg.work = o;
    effect_task_enqueue(t);
}
