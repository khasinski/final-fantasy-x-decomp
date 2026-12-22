#include "trail_scene.h"
#include "vu0.h"

void reels_status_aura_start(void) {
    TrailScene *s = D_01B0B398;
    P8PObj *w = &s->objects[17];
    /* DEBT(REG): use v1 for the high scene offset after the copy. */

    particle_mgr_start(&D_01B0B2D0, w, 0x11, 0, 0, 0, 0.1f);
    MMI_COPY_VEC_A3((&w->trans), &s->origin);
    w->rot.v.y = s->yaw;
}
