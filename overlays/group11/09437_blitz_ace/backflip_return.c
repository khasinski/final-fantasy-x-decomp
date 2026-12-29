#include "shared/motion/motion_sequence.h"
#include "common.h"

#include "shared/math/effect_interpolation.h"
#include "shared/blitz_ace_scene.h"
extern const P8MotCmd g_landing_motion_cmds[];
extern P8Motion g_caster_motion_seq;

extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);

void blitz_ace_backflip_return_update(void)
{
    BlitzAceWork *w = g_scene_work;

    if (w->flipFrames > 0) {
        float t;
        w->flipFrames -= 1;
        t = (float)w->flipFrames / 20.0f;
        lerp_vec(&w->casterPosition, w->pathStart.f, w->origin.f, t);
        wrap_angle(&w->casterRotation.f[1], 0.31415927f);
        effect_target_make_scale_rot_mtx(-1, &w->casterMatrix, &w->casterRotation);

        if (w->flipFrames == 0) {
            effect_target_set_org_mtx(-1, 0);
            effect_motion_seq_init(-1, &g_caster_motion_seq, g_landing_motion_cmds);
            particle_mgr_start(&g_particle_mgr, &w->particles[0], 0, 0.02f, 0, 0, 0);
            copy_vec(&w->particles[0].trans, &w->origin);
            w->particles[0].rot.f[1] = w->yaw;
            w->particles[0].trans.f[1] -= 0.5f;
            effect_screen_fade_gray_start(&w->fades[1], 0.5f, 1.0f, 30, 0);
        }
    }
}
