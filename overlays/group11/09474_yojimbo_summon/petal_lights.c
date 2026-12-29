#include "shared/math/vector_ops.h"
#include "shared/yojimbo_scene.h"

extern void yojimbo_summon_emit_point_light(struct ScriptWork *, void *);

void yojimbo_summon_petals_lights_start(void)
{
    YojimboWork *s = g_scene;
    P8PObj *obj;
    int i;

    obj = &s->particles[1];
    particle_mgr_start(&g_particle_mgr, obj, 1, 0.01f, 0, 0, 0);
    copy_vec(obj->trans.f, s->origin.f);
    obj->rot.v.y = s->yaw;
    obj->trans.v.y -= 3000.0f;
    obj = &s->particles[0];
    particle_mgr_start(&g_particle_mgr, obj, 0, 0.02f, 0, 0, 0);
    copy_vec(obj->trans.f, s->origin.f);
    obj->rot.v.y = s->yaw;
    obj->trans.v.y -= 3000.0f;
    obj = &s->particles[7];
    particle_mgr_start(&g_particle_mgr, obj, 7, 0.005f, 80, 0, 0);
    copy_vec(obj->trans.f, s->origin.f);
    obj->trans.v.y += 10.0f;
    obj->rot.v.y = s->yaw;
    obj->trans.v.y -= 3000.0f;
    for (i = 4; i >= 0; i--) {
        s->lightCallbacks[i] = 0;
    }
    s->lightCallbacks[2] = yojimbo_summon_emit_point_light;
    s->lightCallbacks[1] = yojimbo_summon_emit_point_light;
    s->lightCallbacks[0] = yojimbo_summon_emit_point_light;
    obj->partCallbacks = s->lightCallbacks;
}
