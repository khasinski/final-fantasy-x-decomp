#include "shared/particle/model_particle_scene.h"
#include "shared/particle/animated/animated_particle_slot.h"
#include "vu0.h"

extern void particle_model_track_caster_bone(ParticleModel *);
extern u8 g_particle_mgr[];
extern ParticleScene9607 *g_scene_work;

float op_random(float range);

void effect_task_free(P8Task *task);
ParticleModel *particle_mgr_start(void *mgr, void *obj, int idx, float scale, int delay, int trigger, int on_frame);
int particle_mgr_free(void *mgr, void *particle);
ShapeAnimation **particle_mgr_get_shape_anim(void *mgr, int index);
float bezier_eval_cubic(float p0, float p1, float p2, float p3, float t);
void shape_player_init(ShapePlayer *, ShapeAnimation *);
AnimatedParticleSlot *animated_particle_pool_alloc(void);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

ParticleModel *hellfire_hand_flames_start(void)
{
    ParticleScene9607 *w = g_scene_work;
    ParticleModel *s, *started;

    s = &w->pair[0];
    particle_mgr_start(g_particle_mgr, s, 1, 0.05f, 0, 0, 0);
    s->arg.value = 0x11;
    s->update = particle_model_track_caster_bone;

    s = &w->pair[1];
    started = particle_mgr_start(g_particle_mgr, s, 1, 0.05f, 0, 0, 0);
    s->arg.value = 0x37;
    s->update = particle_model_track_caster_bone;
    return started;
}

void hellfire_bezier_beams_task(P8Task *task)
{
    float v[4];
    ParticleScene9607 *w = g_scene_work;
    BeamPath *it;
    int i;
    int done = 0;

    it = w->beams;
    for (i = 0; i < 2; i++, it++) {
        int j;
        it->progress += it->step;
        if (it->progress > 1.0f) {
            it->progress = 1.0f;
        }
        v[0] = bezier_eval_cubic(it->control[0][0], it->control[1][0], it->control[2][0], it->control[3][0], it->progress);
        v[1] = bezier_eval_cubic(it->control[0][1], it->control[1][1], it->control[2][1], it->control[3][1], it->progress);
        v[2] = bezier_eval_cubic(it->control[0][2], it->control[1][2], it->control[2][2], it->control[3][2], it->progress);
        v[3] = 1.0f;
        copy_vec(it->model.position, v);

        if (it->remaining == 0) {
            particle_mgr_free(g_particle_mgr, it);
            done = 1;
        } else {
            it->remaining--;
        }

        for (j = 0; j < 4; j++) {
            AnimatedParticleSlot *p = animated_particle_pool_alloc();
            if (p == 0) {
                break;
            }
            shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 5));
            copy_vec(p->pos, v);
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
        effect_task_free(task);
    }
}
