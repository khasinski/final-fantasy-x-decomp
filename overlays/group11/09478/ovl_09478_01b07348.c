#include "vu0.h"
#include "paired_scene.h"

extern Scene9478 *D_01B102F0;

extern void effect_target_make_scale_rot_mtx(int, void *);
extern void effect_task_free(void *);

void zanmato_blade_draw_stop(void)
{
    Scene9478 *s0 = D_01B102F0;
    P8Task *p;

    {
        /* DEBT(REG): Keep the vector destination in a2 through the quadword copy. */
        register u_long128 *dst __asm__("$6") = &s0->scene.poses[1].rotation.q;
        u_long128 *src = &s0->scene.poses[0].rotation.q;
        /* DEBT(ORDER): Form both vector addresses before the quadword load. */
        MMI_COPY_VEC_A3(dst, src);
    }
    {
        u_long128 *dst = &s0->scene.poses[1].position.q;
        u_long128 *src = &s0->scene.poses[0].position.q;
        /* DEBT(ORDER): Form both vector addresses before the quadword load. */
        MMI_COPY_VEC_A3(dst, src);
    }
    effect_target_make_scale_rot_mtx(0, s0->scene.transforms[1].r);
    p = s0->scene.poseTask;
    if (p != 0) {
        effect_task_free(p);
        s0->scene.poseTask = 0;
    }
}
