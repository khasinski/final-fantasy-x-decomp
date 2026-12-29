#include "group11/09348_ifrit_summon/particle_part_scene.h"
#include "shared/math/vector_ops.h"

extern PartScene9612 *g_scene_work;
extern u8 g_particle_mgr_cfg1[];
extern u8 g_particle_mgr_cfg2[];

P8PObj *particle_mgr_start(void *, P8PObj *, int, float, int, int, P8PObjFn);

void dark_ifrit_summon_rock_pillars_start(void) {
    PartScene9612 *s = g_scene_work;
    P8PObj *obj = &s->parts.objects[3];
    float yaw = s->yaw;

    particle_mgr_start(g_particle_mgr_cfg1, obj, 0, 0.04f, 0, 0, 0);
    copy_vec(obj->trans.f, s->eruption);
    obj->rot.v.y = yaw;
    obj->trans.f[1] += 65.0f;

    obj = &s->parts.objects[5];
    particle_mgr_start(g_particle_mgr_cfg2, obj, 0, 0.04f, 0, 0, 0);
    copy_vec(obj->trans.f, s->eruption);
    obj->rot.v.y = yaw;
    obj->trans.f[1] += 65.0f;
    s->phase = 0.0f;
}
