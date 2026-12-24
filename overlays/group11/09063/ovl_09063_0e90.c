#include "scene.h"

void particle_step_euler_angles_cb(ParticleProjectile *obj)
{
    CoinEffect *p;
    float a;

    p = &g_coins[obj->index];
    a = obj->object.rot.v.x + p->spin[0];
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    obj->object.rot.v.x = a;

    a = obj->object.rot.v.y + p->spin[1];
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    obj->object.rot.v.y = a;

    a = obj->object.rot.v.z + p->spin[2];
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    obj->object.rot.v.z = a;
}
