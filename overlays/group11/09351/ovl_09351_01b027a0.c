#include "vu0.h"
#include "model_particle_scene.h"
#include "animated_particle_slot.h"
#include "ovl_resident.h"

#define COPY_VEC(dst, src) MMI_COPY_VEC_A3(dst, src)

extern ParticleScene9351 *g_scene_work;
extern u8 g_particle_mgr[];
extern void particle_model_track_caster_bone(ParticleModel *);

extern void particle_mgr_start(void *a0, void *a1, s32 a2, float f0, s32 a3, s32 a4, s32 a5);
extern float bezier_eval_cubic(float a0, float a1, float a2, float a3, float a4);
extern void particle_mgr_free(void *a0, void *a1);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *a0, s32 a1);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void effect_task_free(P8Task *a0);

void hellfire_hand_flames_start(void)
{
    ParticleScene9351 *g = g_scene_work;
    ParticleModel *it = &g->items[8];

    particle_mgr_start(g_particle_mgr, it, 11, 0.05f, 0, 0, 0);
    it->arg.value = 0x11;
    it->update = particle_model_track_caster_bone;

    it = &g->items[9];
    particle_mgr_start(g_particle_mgr, it, 11, 0.05f, 0, 0, 0);
    BindSecondBeamModel(it, particle_model_track_caster_bone);
}

void hellfire_bezier_beams_task(P8Task *a0)
{
    float v00[4];
    BeamPath *beam = g_scene_work->beams;
    s32 done = 0;
    s32 i;

    for (i = 0; i < 2; i++, beam++) {
        s32 j;
        beam->progress += beam->step;
        if (beam->progress > 1.0f) {
            beam->progress = 1.0f;
        }
        v00[0] = bezier_eval_cubic(beam->control[0][0], beam->control[1][0], beam->control[2][0], beam->control[3][0], beam->progress);
        v00[1] = bezier_eval_cubic(beam->control[0][1], beam->control[1][1], beam->control[2][1], beam->control[3][1], beam->progress);
        v00[2] = bezier_eval_cubic(beam->control[0][2], beam->control[1][2], beam->control[2][2], beam->control[3][2], beam->progress);
        v00[3] = 1.0f;
        COPY_VEC(beam->model.position, v00);
        if (beam->remaining == 0) {
            particle_mgr_free(g_particle_mgr, beam);
            done = 1;
        } else {
            beam->remaining--;
        }

        for (j = 0; j < 4; j++) {
            AnimatedParticleSlot *p = animated_particle_pool_alloc();
            if (p == 0) {
                break;
            }
            shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 0));
            COPY_VEC(p->pos, v00);
            p->pos[0] += op_random(8.0f);
            p->pos[1] += op_random(8.0f);
            p->pos[2] += op_random(8.0f);
            p->velocity[0] = op_random(1.0f);
            p->velocity[1] = op_random(1.0f);
            p->velocity[2] = op_random(1.0f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = -0.1f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            p->baseScale = (op_random(0.2f) + 1.0f) * 0.08f;
            p->scaleFactor = 0.0f;
            p->scaleDuration = 0x10;
            p->scaleFrame = 0;
            p->life = 0x10;
            p->colorDuration = 0;
            p->delay = 0;
        }
    }

    if (done == 1) {
        effect_task_free(a0);
    }
}
