/* EE Battle-Effect Overlay: group 0x11, file 09393 (unique 0x01B017A0)
 * Load base: 0x01B00000, .text: 0x01B017A0..0x01B018DC (1 function)
 */
#include "scene.h"
#include "vu0.h"

extern P8Vec g_finish_particle_offsets[5];
extern int g_finish_particle_delay_frames[5];
extern u8 g_particle_mgr[];
extern HellbiterWork *g_scene_work;

float op_random_p(float a0);
void particle_mgr_start(void *a0, P8PObj *a1, int a2, float f0, int a3, int t0, void *t1);
void effect_screen_fade_gray_start(P8Fade *a0, int a1, int a2, float f0, float f1);

void hellbiter_boss_finish_cb(void)
{
    HellbiterWork *w = g_scene_work;
    P8PObj *p = w->impact;
    P8Fade *q = &w->fade;
    int i;

    for (i = 0; i < 5; i++) {
        float r = (op_random_p(0.5f) + 1.0f) * 0.15f;
        P8Vec *d0;
        P8Vec *d1;

        particle_mgr_start(g_particle_mgr, p, 3, r, g_finish_particle_delay_frames[i], 0, 0);
        p->rot.v.y = w->casterYaw;
        d0 = &p->trans;
        MMI_COPY_VEC_A3(d0, &w->casterPos);
        d1 = &p->offset;
        MMI_COPY_VEC_A3(d1, &g_finish_particle_offsets[i]);
        p++;
    }

    effect_screen_fade_gray_start(q, 0x1E, 0x28, 0.5f, 1.0f);
    q->start[1] = 0.65f;
}
