#include "underwater_coin_motion.h"
#include "shared/math/effect_interpolation.h"

void particle_step_euler_angles_cb(ParticleProjectile *obj)
{
    CoinEffect *p = &g_coins[obj->index];

    obj->object.rot.v.x = wrapped_angle(obj->object.rot.v.x + p->spin[0]);
    obj->object.rot.v.y = wrapped_angle(obj->object.rot.v.y + p->spin[1]);
    obj->object.rot.v.z = wrapped_angle(obj->object.rot.v.z + p->spin[2]);
}
