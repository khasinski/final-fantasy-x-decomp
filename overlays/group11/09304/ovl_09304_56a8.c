#include "particle_projectile.h"

#include "ovl_resident.h"
extern void func_01B049A0(float *, float *, float *);
extern P8Task *func_01B03910(P8TaskFn);
extern void func_01B03AD8(P8Task *);
extern void fn_5778(P8Task *);

void ovl_09304_56a8(ParticleProjectile *o, int mode, float speed)
{
    float mat[16];
    float ang[4];
    P8Task *t;

    o->velocity[0] = 0.0f;
    o->velocity[1] = 0.0f;
    o->velocity[2] = -speed;
    o->velocity[3] = 0.0f;
    func_01B049A0(ang, o->object.trans.f, o->target);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, ang[0]);
    sceVu0RotMatrixY(mat, mat, ang[1]);
    sceVu0ApplyMatrix(o->velocity, mat, o->velocity);
    if (mode == 1) {
        o->object.rot.v.x = ang[0];
        o->object.rot.v.y = ang[1];
    }
    o->speed = speed;
    t = func_01B03910(fn_5778);
    t->arg.work = o;
    func_01B03AD8(t);
}
