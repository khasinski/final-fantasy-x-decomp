#include "impact_particle.h"
#include "ffx/types.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
extern ShapeDrawParams D_01B00720;
extern ScaledImpactParticle *D_01B06D68;

void effect_copy_screen_camera_mtx(float *, float *);
void *op_shape_draw(void *, ShapeDrawParams *);

void stone_breath_particles_draw_task(P8Task *task) {
    float mat00[16];
    float mat40[16];
    float mat80[16];
    float matC0[16];
    float mat100[16];
    ScaledImpactParticle *e;
    ShapeDrawParams *draw;
    s32 i;
    s32 active = 0;

    e = D_01B06D68;
    effect_copy_screen_camera_mtx(mat40, mat80);
    draw = &D_01B00720;
    draw->matrix = matC0;
    draw->secondMatrix = mat100;
    sceVu0UnitMatrix(mat00);

    for (i = 0; i < D_01B06D70; i++, e++) {
        float s;
        float *position;
        if (e->active == 0) {
            continue;
        }
        if (e->delay > 0) {
            e->delay--;
            continue;
        }

        {
            float *velocity = e->motion.velocity;
            VU0_ADD_XYZ_INPLACE(velocity, e->motion.acceleration);

            position = e->motion.position;
            VU0_ADD_XYZ(position, position, velocity);
        }

        if (e->motion.colorHold > 0.0f) {
            float f = e->motion.colorHold - 1.0f;
            draw->color.word = e->motion.startColor.packed;
            e->motion.colorHold = f;
        } else if (e->colorDuration > 0) {
            s32 t = e->colorFrame;
            if (t < 0) {
                t = -t;
            }
            draw->color.channel[0] = ShapeChannel(&e->motion.startColor, &e->motion.endColor, 0, t, e->colorDuration);
            draw->color.channel[1] = ShapeChannel(&e->motion.startColor, &e->motion.endColor, 1, t, e->colorDuration);
            draw->color.channel[2] = ShapeChannel(&e->motion.startColor, &e->motion.endColor, 2, t, e->colorDuration);
            draw->color.channel[3] = ShapeChannel(&e->motion.startColor, &e->motion.endColor, 3, t, e->colorDuration);
            e->colorFrame++;
            if (e->colorFrame > e->colorDuration) {
                e->colorDuration = 0;
            }
        } else {
            draw->color.word = e->motion.endColor.packed;
            e->active = 0;
        }

        if (e->motion.position[1] > e->floorY) {
            e->motion.position[1] = e->floorY;
            e->motion.velocity[1] = 0.0f;
            e->motion.acceleration[1] = 0.0f;
            e->colorDuration <<= 1;
            e->motion.velocity[0] *= op_random_p(0.5f) + 1.0f;
            e->motion.velocity[2] *= op_random_p(0.5f) + 1.0f;
        }

        s = e->scale;
        if (e->scaleDuration > 0) {
            float ratio = (float)e->scaleFrame / (float)e->scaleDuration;
            s *= (e->startScale * (1.0f - ratio) + e->endScale * ratio);
            e->scaleFrame++;
            if (e->scaleFrame > e->scaleDuration) {
                e->scaleDuration = 0;
            }
        } else {
            s *= e->endScale;
        }

        mat00[10] = s;
        mat00[5] = s;
        mat00[0] = s;
        sceVu0RotMatrixZ(matC0, mat00, e->motion.velocity[3]);
        sceVu0ApplyMatrix(&matC0[12], mat80, position);
        sceVu0CopyMatrix(mat100, matC0);
        mat100[14] += e->zOffset;
        sceVu0MulMatrix(mat100, mat40, mat100);
        sceVu0MulMatrix(matC0, mat40, matC0);

        {
            ShapeAnimation *anim = e->motion.animation.data;
            ShapeFrame *fr = ShapePlayerTick(&e->motion.animation);
            if (e->stopOnLastFrame == 1 && e->motion.animation.playing == 0) {
                e->active = 0;
            }
            draw->packet = op_shape_draw((u8 *)anim + fr->offset, draw);
        }
        active++;
    }

    D_01B06D74 = active;
}
