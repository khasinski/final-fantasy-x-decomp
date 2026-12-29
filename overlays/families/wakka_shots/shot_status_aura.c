#include "shared/battle/overdrive/shot_scene_resources.h"
#include "vu0.h"

void reels_status_aura_start(void) {
    TrailScene *s = g_scene;
    P8PObj *w = &s->objects[17];

    particle_mgr_start(&g_particle_mgr, w, 0x11, 0.1f, 0, 0, 0);
    MMI_COPY_VEC_A3(&w->trans, &s->origin);
    w->rot.v.y = s->yaw;
}
