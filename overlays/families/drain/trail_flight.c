/* Effect 09177 (Drain and Stamina Spring under water): task that moves the absorbed energy along a curve from the
 * target to the caster in 12 frames, draws its trail and scatters small particles. On arrival it starts the burst at
 * the caster. The task is started by the init in families/drain/beam_scene_init.c. Also used by 09179 (Osmose under water). */
#include "beam_projectile.h"
#include "shared/battle/resident_api.h"

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

struct Oef2Hdr;
extern struct Oef2Hdr g_ovl_res;

extern void drain_beam_uw_trail_init(BeamWork *);
extern void drain_beam_uw_emit_return_orbs(BeamWork *);
extern void effect_task_free(P8Task *);
extern float bezier_eval_cubic(float, float, float, float, float);
extern void animated_trail_draw(AnimatedTrail *, void *, void *);

void bezier_trail_flight_task(P8Task *task)
{
    sceVu0FMATRIX mat;
    sceVu0FVECTOR pos;
    BeamWork *work = task->arg.work;

    if (work->launchDelay > 0) {
        work->launchDelay--;
        if (work->launchDelay == 0) {
            drain_beam_uw_trail_init(work);
        }
        return;
    }
    if (work->flightDelay > 0) {
        work->flightDelay--;
        return;
    }

    work->t += work->dt;
    if (work->t > 1.0f) {
        work->t = 1.0f;
    }
    pos[0] = bezier_eval_cubic(work->control[0].f[0], work->control[1].f[0], work->control[2].f[0], work->control[3].f[0], work->t);
    pos[1] = bezier_eval_cubic(work->control[0].f[1], work->control[1].f[1], work->control[2].f[1], work->control[3].f[1], work->t);
    pos[2] = bezier_eval_cubic(work->control[0].f[2], work->control[1].f[2], work->control[2].f[2], work->control[3].f[2], work->t);
    pos[3] = 1.0f;

    if (work->flightFrames == 0) {
        if (work->trail.steps > 0) {
            work->trail.steps /= 2;
        } else {
            effect_task_free(task);
            return;
        }
    } else {
        int i;
        work->flightFrames--;
        if (work->flightFrames == 0) {
            drain_beam_uw_emit_return_orbs(work);
        }
        for (i = 0; i < 6; i++) {
            AnimatedParticleSlot *part = animated_particle_pool_alloc();
            if (part == 0) {
                break;
            }
            shape_player_init(&part->animation, op_oef2_a_get(&g_ovl_res, 9, 1));
            sceVu0CopyVector(part->pos, pos);
            part->velocity[0] = (frnd() - 1.5f) * 0.5f;
            part->velocity[1] = (frnd() - 1.0f) * 0.4f;
            part->velocity[2] = (frnd() - 1.5f) * 0.5f;
            part->angle = 0.0f;
            part->acceleration[0] = 0.0f;
            part->acceleration[1] = -0.02f;
            part->acceleration[2] = 0.0f;
            part->accelerationScale = 1.0f;
            part->baseScale = 0.015f;
            part->life = 32;
            part->colorDuration = 32;
            part->endColor.rgba[3] = 0;
        }
    }

    sceVu0UnitMatrix(mat);
    mat[2][2] = 0.03f;
    mat[1][1] = 0.03f;
    mat[0][0] = 0.03f;
    animated_trail_draw(&work->trail, mat, pos);
}
