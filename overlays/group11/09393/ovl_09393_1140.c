/* EE Battle-Effect Overlay: group 0x11, file 09393 (0x01B01140..0x01B012D4)
 * Load base: 0x01B00000, .text: 0x01B01140..0x01B012D4 (1 function)
 */
#include "scene.h"
#include "vu0.h"

extern P8Vec g_impact_particle_offsets[5];
extern int g_impact_particle_delay_frames[5];
extern u8 g_particle_mgr[];
extern HellbiterWork *g_scene_work;

float op_random_p(float);
void particle_mgr_start(void *, P8PObj *, int, int, float, int, void *);
void effect_screen_shake_start(ParticleShake *, int);
void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);

void hellbiter_boss_impact_cb(void)
{
    HellbiterWork *w = g_scene_work;
    P8PObj *ctx = w->impact;
    P8Vec *vpos = &w->casterPos;
    ParticleShake *sub = &w->shake;
    P8Fade *sub2 = &w->fade;
    int i;

    for (i = 0; i < 5; i++) {
        particle_mgr_start(g_particle_mgr, ctx, 2, g_impact_particle_delay_frames[i],
                      (op_random_p(0.5f) + 1.0f) * 0.15f, 0, 0);
        ctx->rot.v.y = w->casterYaw;
        {
            P8Vec *vp = &ctx->trans;
            MMI_COPY_VEC_A3(vp, vpos);
        }
        {
            P8Vec *ve = &ctx->offset;
            P8Vec *vs = &g_impact_particle_offsets[i];
            MMI_COPY_VEC_A3(ve, vs);
        }
        ctx++;
    }

    effect_screen_shake_start(sub, 0x19);
    sub->curve[0][0] = 0.0f;
    sub->curve[0][2] = 0.0f;
    sub->curve[1][2] = 0.0f;
    sub->curve[0][1] = 0.2f;
    sub->curve[1][0] = 5.0f;
    sub->curve[1][1] = 5.0f;
    sub->flags |= 3;
    sub->delay = 0xC;
    effect_screen_fade_gray_start(sub2, 0x1E, 0, 1.0f, 0.5f);
    sub2->end[1] = 0.65f;
}
