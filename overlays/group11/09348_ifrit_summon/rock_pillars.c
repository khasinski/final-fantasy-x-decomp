#include "particle_part_scene.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/effect_api.h"

extern PartScene9348 *g_scene_work;
extern u8 g_particle_mgr_cfg1[];
extern u8 g_particle_mgr_cfg2[];


void ifrit_summon_rock_pillars_start(void) {
    PartScene9348 *s = g_scene_work;
    P8PObj *obj;
    float yaw = s->yaw;
    float y;

    obj = &s->parts.objects[3];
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
    y = s->yunaPosition[1] + 1.5f;
    s->yunaPosition[1] = y;
    s->yunaTranslation[1] = y;
}
